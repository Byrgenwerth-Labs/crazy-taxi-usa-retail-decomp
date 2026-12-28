// borrow.c -- gives the release's executable the debug records of the older build
//
//   borrow OLDER RELEASE OUT [-v]                           in the project's folder: it reads config/new_records.csv and new_types.csv
//
// The release was compiled without -g but for a few files, so it has symbols, but neither types nor lines. OLDER, the build of 2001-04-08, has them. OUT is RELEASE with
// another .mdebug section behind it: the records of OLDER's own files, in which every address is the one of the release. All other bytes are the release's, its symbols too.
// All other tools read OUT.
//
// How an address is found:
// - Functions and static variables: the release's own .mdebug lists them for each file, with their names. Of several statics with one name the number behind the name (frame.208),
//   which counts up through the file, says which is which. Global variables: by their name.
// - Lines and blocks of a function that changed: its instructions are aligned with those of the older one. There they are only a hint.
// - A file that the release has records of (FM.c and six others) keeps the release's.
// config/new_records.csv has what only the release has, and what has another type or length there: file, function (of a static inside one), name, records, note. The records are written as
// in the debug info, with | between them and {NAME} for the number of a type.
// config/new_types.csv has the types that are others in the release: file, type, definition as in the debug info, note. Without a file it replaces the type in every file that has it;
// + in front adds members to the end of a structure.
// It writes config/record_source.csv, too: the files with records of the release's own, the functions whose code has changed since the older build, and the new ones.
// What the release doesn't have any more is dropped and listed (-v), as are its variables and functions that no record names.

#include "elf.h"
#include <ctype.h>

enum { N_GSYM = 0x20, N_FUN = 0x24, N_STSYM = 0x26, N_LCSYM = 0x28, N_RSYM = 0x40, N_SO = 0x64, N_LSYM = 0x80, N_SOL = 0x84, N_PSYM = 0xA0, N_LBRAC = 0xC0, N_RBRAC = 0xE0 };

typedef struct {
    const char *file, *name;
    uint32_t addr, size;
    int number;                                              // of a static: what stands behind its name
    int used;
} Item;

typedef struct {
    Item *at;
    int n, cap;
} List;

typedef struct {
    const char *file;
    uint32_t addr;
    const uint8_t *fd;
    int records;                                             // has it debug records of functions?
} Unit;

typedef struct {
    Elf elf;
    const uint8_t *debug;                                    // the header of .mdebug; its offsets count from the start of the file
    List function, variable;                                 // variable: static ones only
    Unit *unit;
    int nunit;
} Program;

typedef struct {
    const char *file, *function, *name, *records;
    int used;
} New;

static Program old, own;
static New *fresh, *retyped;                                 // retyped: `records` is the definition
static int nfresh, nretyped, verbose, dropped, changed;

static void add(List *l, Item item)
{
    if (l->n == l->cap && !(l->at = realloc(l->at, (size_t) (l->cap = l->cap ? 2 * l->cap : 1024) * sizeof *l->at))) {
        die("out of memory");
    }
    l->at[l->n++] = item;
}

static uint32_t symbol_size(const Elf *e, uint32_t addr)
{
    const ElfSymbol *s = elf_symbol_at(e, addr);
    return s && s->addr == addr ? s->size : 0;
}

// "frame.208" is frame, number 208
static Item named(const char *file, const char *name, uint32_t addr)
{
    size_t n = strcspn(name, ".:");
    char *base = strndup(name, n);
    return (Item) {file, base, addr, 0, name[n] == '.' ? atoi(name + n + 1) : 0, 0};
}

// ---------------------------------------------------------------- what both programs have

static const char *text_of(const Program *p, const uint8_t *fd, uint32_t iss)
{
    return iss == 0xFFFFFFFF ? "" : (const char *) p->elf.data + get32(p->debug + 60) + get32(fd + 8) + iss;
}

static const uint8_t *symbols_of(const Program *p, const uint8_t *fd)
{
    return p->elf.data + get32(p->debug + 36) + 12 * get32(fd + 16);
}

static void read_units(Program *p, const char *path)
{
    if (!elf_open(&p->elf, path)) {
        die("%s", elf_error);
    }
    const ElfSection *s = elf_section(&p->elf, ".mdebug");
    if (!s) {
        die("%s has no .mdebug", path);
    }
    p->debug = p->elf.data + s->offset;
    int n = (int) get32(p->debug + 72), waiting = 0;         // waiting: the first static of the temporary name in front
    uint32_t before = 0;                                     // and that one's address
    p->unit = xalloc((size_t) n * sizeof *p->unit);
    for (int i = 0; i < n; i++) {
        const uint8_t *fd = p->elf.data + get32(p->debug + 76) + 72 * i, *sym = symbols_of(p, fd);
        const char *folder = "C:/dev/ct/game/main/", *file = game_source(folder, text_of(p, fd, get32(fd + 4)));
        int count = (int) get32(fd + 20), records = 0, outside = 0;
        for (int j = 0; j < count; j++) {
            uint32_t index = get32(sym + 12 * j + 8) >> 12;
            const char *name = text_of(p, fd, get32(sym + 12 * j)), *colon = strchr(name, ':');
            records |= index == 0x8F300 + N_FUN && colon && (colon[1] == 'F' || colon[1] == 'f');
            outside |= index == 0x8F300 + N_SO && name[0] && name[strlen(name) - 1] == '/' && strncmp(name, "C:\\dev\\", 7);
        }
        if (outside) {                                       // the C library: its folder isn't the game's
            file = NULL;
        }
        if (file) {
            p->unit[p->nunit++] = (Unit) {file, get32(fd), fd, records};
        }
        int first = p->variable.n;
        for (int j = 0; j < count; j++) {
            const uint8_t *r = sym + 12 * j;
            uint32_t bits = get32(r + 8), value = get32(r + 4), type = bits & 63, class = bits >> 6 & 31;
            const char *name = text_of(p, fd, get32(r));
            if ((bits >> 12 & 0xFFF00) == 0x8F300) {
                continue;
            }
            if ((type == 6 || type == 14) && class == 1 && file) {
                add(&p->function, (Item) {file, name, value, symbol_size(&p->elf, value), 0, 0});
            } else if (type == 2 && class != 1 && name[0] && !strchr(name, ':') && !outside) {
                add(&p->variable, named(file, name, value));
            }
        }
        // The statics of a file stand under the temporary name in front of it. Two such names in a row: the first is a file without functions, which has no other name
        for (int k = waiting; file && before == get32(fd) && k < first; k++) {
            p->variable.at[k].file = file;
        }
        waiting = file ? p->variable.n : first;
        before = get32(fd);
    }
}

static Item *find_function(Program *p, const char *file, const char *name)
{
    Item *other = NULL;
    for (int i = 0; i < p->function.n; i++) {
        Item *f = &p->function.at[i];
        if (!strcmp(f->name, name)) {
            if (!strcmp(f->file, file)) {
                return f;
            }
            other = strstr(f->file, "/inc/") ? f : other;    // a function of an included file stands under that file's name
        }
    }
    return other;
}

static int same_file(const Item *v, const char *file, int how)       // how: 0 that file, 1 a file without a name, 2 an included one
{
    return how == 0 ? v->file && !strcmp(v->file, file) : how == 1 ? !v->file : v->file && strstr(v->file, "/inc/") != NULL;
}

// The statics called `name` in a file, in the order of their numbers; returns how many
static int find_statics(Program *p, const char *file, const char *name, Item **out, int max)
{
    int n = 0;
    for (int how = 0; how < 3 && !n; how++) {
        for (int i = 0; i < p->variable.n; i++) {
            Item *v = &p->variable.at[i];
            if (!strcmp(v->name, name) && same_file(v, file, how) && n < max) {
                int k = n++;
                for (; k && out[k - 1]->number > v->number; k--) {
                    out[k] = out[k - 1];
                }
                out[k] = v;
            }
        }
    }
    return n;
}

// ---------------------------------------------------------------- functions

static uint32_t word(const Elf *e, uint32_t addr)
{
    const uint8_t *p = elf_at(e, addr, 4);
    return p ? get32(p) : 0;
}

static uint32_t shape(uint32_t w)                            // an instruction without what can be part of an address
{
    uint32_t op = w >> 26;
    return op == 2 || op == 3 ? op << 26 : op == 15 || op == 9 || op == 13 || op == 25 || op == 30 || op == 31 || op >= 32 ? w & 0xFFFF0000 : w;
}

// Does a function use a variable? Small ones are reached from $gp, the others with lui and what is added to it
static int uses(const Program *p, const Item *f, uint32_t addr)
{
    uint32_t high[32] = {0};
    for (uint32_t at = f->addr; at < f->addr + f->size; at += 4) {
        uint32_t w = word(&p->elf, at), op = w >> 26, rs = w >> 21 & 31, low = (uint32_t) (int16_t) w;
        if (op == 15) {
            high[w >> 16 & 31] = w << 16;
        } else if ((op == 9 || op == 25 || op >= 32) && (rs == 28 ? p->elf.gp : high[rs]) + low == addr) {
            return 1;
        }
    }
    return 0;
}

// The address of a static variable of the older build in the release, or 0. g: the release's function that it stands in, or NULL
static uint32_t move_static(const char *file, const char *name, uint32_t addr, const Item *g)
{
    Item *a[64], *b[64], *only = NULL;
    int n = find_statics(&old, file, name, a, 64), m = find_statics(&own, file, name, b, 64), users = 0;
    for (int i = 0; n != m && g && i < m; i++) {             // one more or less than there were: the function's code says which is its own
        if (uses(&own, g, b[i]->addr)) {
            only = b[i];
            users++;
        }
    }
    if (n != m && m && users != 1) {
        printf("%s: %s stands %d times in the older build and %d times here, and %s doesn't show which it uses\n", file, name, n, m, g ? g->name : "no function");
    }
    for (int i = 0; users == 1 || (i < n && i < m); i++) {
        if (users == 1 || a[i]->addr == addr) {
            only = users == 1 ? only : b[i];
            only->used = 1;
            return only->addr;
        }
    }
    const ElfSymbol *single = NULL;                          // adv_mode stands in the symbols, but not in the list of its file
    for (int k = 0, found = 0; !m && n == 1 && k < own.elf.nsymbols; k++) {
        const ElfSymbol *s = &own.elf.symbols[k];
        if (s->type == ELF_OBJECT && !s->bind && !strcmp(s->name, name)) {
            single = found++ ? NULL : s;
        }
    }
    return single ? single->addr : 0;
}

// For each instruction of the older function the one that it is in the release's, or the next one that has a partner
// config/record_source.csv: whose records the tools read. What isn't listed has the older build's, and the same code there
static FILE *sources;

static void note_source(const char *file, const char *name, const char *source)
{
    if (!sources) {
        sources = fopen(hh_path("config/record_source.csv"), "wb");
        if (!sources) {
            die("can't write config/record_source.csv");
        }
        fputs("file,function,records\n", sources);
    }
    fprintf(sources, "%s,%s,%s\n", file, name, source);
}

static int *align(const Item *f, const Item *g, int *same)
{
    int n = (int) f->size / 4, m = (int) g->size / 4, w = m + 1;
    int *to = xalloc((size_t) (n + 1) * sizeof *to);
    *same = n == m;
    for (int i = 0; i < n && *same; i++) {
        *same = shape(word(&old.elf, f->addr + 4 * (uint32_t) i)) == shape(word(&own.elf, g->addr + 4 * (uint32_t) i));
    }
    for (int i = 0; *same && i <= n; i++) {
        to[i] = i;
    }
    if (*same) {
        return to;
    }
    int *len = xalloc((size_t) (n + 1) * (size_t) w * sizeof *len);
    for (int i = n - 1; i >= 0; i--) {
        uint32_t x = word(&old.elf, f->addr + 4 * (uint32_t) i);
        for (int j = m - 1; j >= 0; j--) {
            uint32_t y = word(&own.elf, g->addr + 4 * (uint32_t) j);
            int skip = len[(i + 1) * w + j] > len[i * w + j + 1] ? len[(i + 1) * w + j] : len[i * w + j + 1];
            int take = shape(x) == shape(y) ? len[(i + 1) * w + j + 1] + 2 + (x == y) : 0;
            len[i * w + j] = take > skip ? take : skip;
        }
    }
    int partners = 0;
    for (int i = 0, j = 0; i < n; i++) {
        to[i] = -1;
        while (j < m && len[i * w + j] == len[i * w + j + 1]) {
            j++;
        }
        if (j < m && len[i * w + j] != len[(i + 1) * w + j]) {
            to[i] = j++;
            partners++;
        }
    }
    to[n] = m;
    for (int i = n - 1; i >= 0; i--) {
        to[i] = to[i] < 0 ? to[i + 1] : to[i];
    }
    note_source(f->file, f->name, "changed");
    if (verbose) {
        printf("changed: %s %s, %d instructions, now %d; %d gone, %d new\n", f->file, f->name, n, m, n - partners, m - partners);
    }
    free(len);
    return to;
}

// ---------------------------------------------------------------- the new section

typedef struct {
    uint8_t *d;
    size_t n, cap;
} Out;

static Out syms, strs, fds;
static uint32_t string_base;                                 // of the file that is being written

static size_t put(Out *o, const void *p, size_t n)
{
    size_t at = o->n;
    if (o->n + n > o->cap && !(o->d = realloc(o->d, o->cap = 2 * (o->n + n)))) {
        die("out of memory");
    }
    memcpy(o->d + o->n, p, n);
    o->n += n;
    return at;
}

static void put32(Out *o, uint32_t v)
{
    put(o, &v, 4);
}

static void put_record(const char *text, uint32_t value, uint32_t bits)
{
    put32(&syms, (uint32_t) put(&strs, text, strlen(text) + 1) - string_base);
    put32(&syms, value);
    put32(&syms, bits);
}

static void put_stab(int code, const char *text, uint32_t value)
{
    put_record(text, value, (0x8F300u + (uint32_t) code) << 12);
}

// The records of one file, each as [code or -1, value, text, symbol bits]
typedef struct {
    int code;
    uint32_t value, bits;
    const char *text;
} Record;

static int type_number(const Record *r, int n, const char *name, size_t len)
{
    int tag = -1;
    for (int i = 0; i < n; i++) {
        const char *t = r[i].text;
        if (r[i].code == N_LSYM && !strncmp(t, name, len) && t[len] == ':' && (t[len + 1] == 't' || t[len + 1] == 'T')) {
            if (t[len + 1] == 't') {
                return atoi(t + len + 2);
            }
            tag = atoi(t + len + 2 + (t[len + 2] == 't'));
        }
    }
    return tag;
}

// {NAME} becomes the number of the type
static char *resolve(const char *text, size_t length, const Record *r, int n, const char *file)
{
    char *out = xalloc(length * 8 + 16), *o = out;
    for (const char *p = text, *end = text + length; p < end;) {
        const char *close = *p == '{' ? memchr(p, '}', (size_t) (end - p)) : NULL;
        if (!close) {
            *o++ = *p++;
            continue;
        }
        int number = type_number(r, n, p + 1, (size_t) (close - p - 1));
        if (number < 0) {
            die("config/new_records.csv: %s has no type %.*s", file, (int) (close - p - 1), p + 1);
        }
        o += sprintf(o, "%d", number);
        p = close + 1;
    }
    return out;
}

static int data_code(uint32_t addr)
{
    const ElfSection *s = elf_section_at(&own.elf, addr);
    return s && s->type == 8 ? N_LCSYM : N_STSYM;
}

static uint32_t global_address(const Elf *e, const char *name)
{
    const ElfSymbol *s = elf_symbol(e, name);
    return s && s->bind ? s->addr : 0;
}

static uint32_t fresh_address(New *f)
{
    const char *colon = strchr(f->records, ':');
    Item *found[64], *g;
    switch (colon ? colon[1] : 0) {
    case 'F':
    case 'f':
        g = find_function(&own, f->file, f->name);
        return g ? g->addr : 0;
    case 'G':
        return global_address(&own.elf, f->name);
    default:
        for (int k = 0, n = find_statics(&own, f->file, f->name, found, 64); k < n; k++) {
            if (!found[k]->used) {
                found[k]->used = 1;
                return found[k]->addr;
            }
        }
        return 0;
    }
}

// The original's way to write a file's name, from its place under src/
static const char *full_name(const char *file)
{
    char *p = xalloc(strlen(file) + 8);
    sprintf(p, "C:\\dev\\%s", file);
    for (char *q = p; *q; q++) {
        *q = *q == '/' ? '\\' : *q;
    }
    return p;
}

static void put_fresh(New *f, uint32_t addr, const Record *r, int n)
{
    for (const char *p = f->records; *p;) {
        size_t len = strcspn(p, "|");
        char *text = resolve(p, len, r, n, f->file), *colon = strchr(text, ':');
        char kind = colon ? colon[1] : 0;
        if (kind == 'F' || kind == 'f') {
            put_stab(N_SOL, full_name(f->file), 0);          // back from a header
            put_stab(N_FUN, text, addr);
        } else if (kind == 'G') {
            put_stab(N_GSYM, text, 0);
        } else if (kind == 'S' || kind == 'V') {
            if (p != f->records) {                           // a static of a new function
                New inner = {f->file, f->name, strndup(text, (size_t) (colon - text)), text, 0};
                addr = fresh_address(&inner);
            }
            put_stab(data_code(addr), text, addr);
        } else {
            put_stab(kind == 'p' ? N_PSYM : kind == 'P' || kind == 'r' ? N_RSYM : N_LSYM, text, 0);
        }
        p += len + (p[len] == '|');
    }
    f->used = 1;
}

static New *find_fresh(const char *file, const char *name, const char *function)
{
    for (int i = 0; i < nfresh; i++) {
        if (!strcmp(fresh[i].file, file) && !strcmp(fresh[i].name, name) && !strcmp(fresh[i].function, function)) {
            return &fresh[i];
        }
    }
    return NULL;
}

static Record *read_records(const Program *p, const uint8_t *fd, int *n)
{
    const uint8_t *s = symbols_of(p, fd);
    int count = (int) get32(fd + 20);
    Record *r = xalloc((size_t) count * sizeof *r);
    for (int j = 0; j < count; j++, s += 12) {
        uint32_t bits = get32(s + 8), index = bits >> 12;
        r[j] = (Record) {(index & 0xFFF00) == 0x8F300 ? (int) (index & 0xFF) : -1, get32(s + 4), bits, text_of(p, fd, get32(s))};
    }
    *n = count;
    return r;
}

static void begin_unit(const char *file)
{
    string_base = (uint32_t) strs.n;
    put(&strs, file, strlen(file) + 1);
}

static void end_unit(uint32_t addr, uint32_t first)
{
    uint32_t fd[18] = {addr, 0, string_base, (uint32_t) strs.n - string_base, first, (uint32_t) (syms.n / 12) - first};
    put(&fds, fd, sizeof fd);
}

static void copy_unit(const Unit *u)                         // the release's own records
{
    int n;
    Record *r = read_records(&own, u->fd, &n);
    begin_unit(full_name(u->file));
    uint32_t first = (uint32_t) (syms.n / 12);
    for (int i = 0; i < n; i++) {
        put_record(r[i].text, r[i].value, r[i].bits);
        const char *colon = strchr(r[i].text, ':');
        if (r[i].code >= 0 && colon && (colon[1] == 'S' || colon[1] == 'V')) {
            for (int k = 0; k < own.variable.n; k++) {
                own.variable.at[k].used |= own.variable.at[k].addr == r[i].value;
            }
        }
    }
    end_unit(u->addr, first);
}

static void drop(const char *what, const char *file, const char *name)
{
    dropped++;
    if (verbose) {
        printf("gone: %s %s, %s\n", what, name, file);
    }
}

// Gives a type of config/new_types.csv its new definition, in the record that has the old one. A long definition stands in several records; the others are left out
static void retype(Record *r, int n, New *t)
{
    size_t len = strlen(t->name);
    const char *number = NULL;
    for (int i = 0; i < n && !number; i++) {                 // NAME:t12=e... or NAME:t12=11, where 11 is a type without a name
        if (r[i].code == N_LSYM && !strncmp(r[i].text, t->name, len) && r[i].text[len] == ':' && r[i].text[len + 1] == 't') {
            const char *is = strchr(r[i].text, '=');
            number = is && isdigit((unsigned char) is[1]) ? is + 1 : r[i].text + len + 2;
        }
    }
    size_t digits = number ? strspn(number, "0123456789") : 0;
    for (int i = 0; i < n && number; i++) {
        const char *p = r[i].code == N_LSYM ? strchr(r[i].text, ':') : NULL;
        p = p ? p + 1 + strspn(p + 1, "tT") : NULL;
        if (!p || strncmp(p, number, digits) || p[digits] != '=' || isdigit((unsigned char) p[digits + 1])) {
            continue;
        }
        char *whole = strdup(r[i].text);
        for (int k = i; whole[0] && whole[strlen(whole) - 1] == '\\' && k + 1 < n; k++) {
            size_t have = strlen(whole) - 1;
            whole = realloc(whole, have + strlen(r[k + 1].text) + 1);
            if (!whole) {
                die("out of memory");
            }
            strcpy(whole + have, r[k + 1].text);
            r[k + 1].code = -2;
        }
        size_t head = (size_t) (p - r[i].text) + digits + 1;
        char *text = xalloc(strlen(whole) + 8 * strlen(t->records) + 32);
        if (t->records[0] == '+') {                          // further members at the end of a structure
            whole[strlen(whole) - 1] = 0;
            sprintf(text, "%s%s;", whole, resolve(t->records + 1, strlen(t->records + 1), r, n, t->name));
        } else {
            sprintf(text, "%.*s%s", (int) head, whole, t->records);
        }
        r[i].text = text;
        t->used = 1;
        return;
    }
}

static void move_unit(const Unit *u, uint32_t addr)
{
    int n;
    Record *r = read_records(&old, u->fd, &n);
    for (int i = 0; i < nretyped; i++) {
        if (!retyped[i].file[0]) {
            retype(r, n, &retyped[i]);
        }
    }
    // the functions, in the order of the older build
    typedef struct {
        const Item *f, *g;
        int *to;
    } Pair;
    Pair *pair = xalloc((size_t) (n + 1) * sizeof *pair);
    int npair = 0, same;
    for (int i = 0; i < n; i++) {
        const char *colon = strchr(r[i].text, ':');
        if (r[i].code == N_FUN && colon && (colon[1] == 'F' || colon[1] == 'f')) {
            const char *name = strndup(r[i].text, (size_t) (colon - r[i].text));
            const Item *g = find_function(&own, u->file, name);
            Item *f = xalloc(sizeof *f);
            *f = (Item) {u->file, name, r[i].value, symbol_size(&old.elf, r[i].value), 0, 0};
            pair[npair] = (Pair) {f, g, NULL};
            if (g) {
                ((Item *) g)->used = 1;
                pair[npair].to = align(f, g, &same);
                changed += !same;
            } else {
                drop("function", u->file, name);
            }
            npair++;
        }
    }
    // new functions stand behind the one in front of them, new variables behind the variable in front of them
    New *mine[1024];
    uint32_t where[1024];
    int nmine = 0;
    for (int i = 0; i < nfresh; i++) {
        if (!strcmp(fresh[i].file, u->file) && !fresh[i].function[0] && nmine < 1024) {
            mine[nmine++] = &fresh[i];
        }
    }

    begin_unit(full_name(u->file));
    uint32_t first = (uint32_t) (syms.n / 12);
    for (int i = 0; i < nretyped; i++) {                     // types that only the release has. Their numbers are far above the others
        if (!strcmp(retyped[i].file, u->file)) {
            char *text = xalloc(strlen(retyped[i].name) + strlen(retyped[i].records) + 20);
            sprintf(text, "%s:t%d=%s", retyped[i].name, 100000 + i, retyped[i].records);
            put_stab(N_LSYM, text, 0);
            retyped[i].used = 1;
        }
    }
    const Pair *in = NULL;                                   // the function whose records these are
    // which variable of the older build a new one comes behind: found by the addresses, once the old ones are known
    uint32_t *moved = xalloc((size_t) n * sizeof *moved);
    int *follows = xalloc((size_t) (nmine + 1) * sizeof *follows);
    const Item *inside = NULL;
    for (int i = 0; i < n; i++) {
        const char *colon = strchr(r[i].text, ':');
        char kind = colon ? colon[1] : 0;
        char *name = colon ? strndup(r[i].text, (size_t) (colon - r[i].text)) : NULL;
        if (r[i].code == N_GSYM && kind == 'G') {
            moved[i] = global_address(&own.elf, name);
        } else if ((r[i].code == N_FUN || r[i].code == N_STSYM || r[i].code == N_LCSYM) && (kind == 'S' || kind == 'V')) {
            moved[i] = move_static(u->file, name, r[i].value, kind == 'V' ? inside : NULL);
        } else if (r[i].code == N_FUN && (kind == 'F' || kind == 'f')) {
            inside = find_function(&own, u->file, name);
            moved[i] = inside ? inside->addr : 0;
        }
    }
    for (int k = 0; k < nmine; k++) {
        const char *colon = strchr(mine[k]->records, ':');
        int function = colon && (colon[1] == 'F' || colon[1] == 'f');
        follows[k] = -1;
        for (int i = 0; i < n; i++) {                        // the same name: another type or length
            size_t len = strlen(mine[k]->name);
            if (moved[i] && function && r[i].code == N_FUN && !strncmp(r[i].text, mine[k]->name, len) && r[i].text[len] == ':') {
                follows[k] = -3 - i;                         // another prototype: the head and the parameters give way, the rest stays
                break;
            }
            if (moved[i] && !strncmp(r[i].text, mine[k]->name, len) && r[i].text[len] == ':' && !function) {
                where[k] = moved[i];
                follows[k] = -2;
                moved[i] = 0xFFFFFFFF;                       // this record gives way, but not the types that it defines
                if (strchr(r[i].text, '=')) {
                    char *type = xalloc(strlen(r[i].text) + 4);
                    sprintf(type, " :t%s", r[i].text + len + 2);
                    put_stab(N_LSYM, type, 0);
                }
                put_fresh(mine[k], where[k], r, n);
                break;
            }
        }
        if (follows[k] < -1) {
            continue;
        }
        where[k] = fresh_address(mine[k]);
        if (!where[k]) {
            die("config/new_records.csv: the release has no %s in %s", mine[k]->name, mine[k]->file);
        }
        const ElfSection *section = elf_section_at(&own.elf, where[k]);
        uint32_t best = 0;
        for (int i = 0; i < n; i++) {
            const char *c = strchr(r[i].text, ':');
            int f = c && (c[1] == 'F' || c[1] == 'f');
            if (moved[i] && moved[i] != 0xFFFFFFFF && c && c[1] != 'V' && f == function && moved[i] < where[k] && moved[i] > best && elf_section_at(&own.elf, moved[i]) == section) {
                best = moved[i];
                follows[k] = i;
            }
        }
        for (int i = follows[k]; function && i >= 0 && i < n; i++) {         // behind all records of that function
            if (r[i].code == N_FUN && !r[i].text[0]) {
                follows[k] = i;
                break;
            }
        }
    }
    int skip = 0;                                            // in the records of a function that is gone
    New *head = NULL;                                        // the new head of the function whose records these are
    for (int i = 0; i < n; i++) {
        uint32_t value = r[i].value;
        const char *colon = strchr(r[i].text, ':');
        char kind = colon ? colon[1] : 0;
        int code = r[i].code, starts = code == N_FUN && (kind == 'F' || kind == 'f');
        int line = code < 0 && (r[i].bits & 63) == 5 && !strncmp(r[i].text, "$LM", 3);
        if (starts) {
            in = NULL;
            for (int k = 0; k < npair; k++) {
                in = pair[k].f->addr == value ? &pair[k] : in;
            }
            skip = !in || !in->g;
            head = NULL;
            for (int k = 0; k < nmine; k++) {
                head = follows[k] == -3 - i ? mine[k] : head;
            }
        }
        int write = 1;
        if (code < 0) {                                      // -2: the rest of a type that has another definition now
            write = 0;
            for (int k = 0; line && k < npair; k++) {
                const Item *f = pair[k].f;
                if (pair[k].g && value >= f->addr && value < f->addr + f->size) {
                    value = pair[k].g->addr + 4 * (uint32_t) pair[k].to[(value - f->addr) / 4];
                    write = value < pair[k].g->addr + pair[k].g->size;
                    break;
                }
            }
        } else if (starts) {
            write = !skip && !head;
            value = moved[i];
            if (head) {
                put_fresh(head, value, r, n);
            }
        } else if (code == N_FUN && !r[i].text[0]) {         // the end of a function: its size
            write = !skip;
            value = in && in->g ? in->g->size : 0;
        } else if (code == N_LBRAC || code == N_RBRAC) {
            write = !skip && in;
            if (write) {
                uint32_t at = (value + u->addr - in->f->addr) / 4, last = in->f->size / 4;
                value = in->g->addr + 4 * (uint32_t) in->to[at < last ? at : last] - addr;
            }
        } else if (code == N_GSYM && kind == 'G') {
            write = moved[i] && moved[i] != 0xFFFFFFFF;
            if (!moved[i]) {
                drop("variable", u->file, r[i].text);
            }
        } else if ((code == N_FUN || code == N_STSYM || code == N_LCSYM) && (kind == 'S' || kind == 'V')) {
            write = moved[i] && moved[i] != 0xFFFFFFFF;
            value = moved[i];
            code = write && code != N_FUN ? data_code(value) : code;
            if (!moved[i]) {
                drop("static", u->file, r[i].text);
            }
        } else if (code == N_PSYM || code == N_RSYM || (code == N_LSYM && kind != 't' && kind != 'T')) {
            write = !skip && !(head && code == N_PSYM);
        } else if (code == N_SO || code == N_SOL) {
            value = 0;
        }
        if (write) {
            put_record(r[i].text, value, code < 0 ? r[i].bits : (r[i].bits & 0xFFF) | (0x8F300u + (uint32_t) code) << 12);
        }
        if (starts && !skip) {                               // new statics of a function that was there
            for (int k = 0; k < nfresh; k++) {
                if (!strcmp(fresh[k].file, u->file) && !strcmp(fresh[k].function, in->f->name)) {
                    put_fresh(&fresh[k], fresh_address(&fresh[k]), r, n);
                }
            }
        }
        for (int k = 0; k < nmine; k++) {
            if (follows[k] == i) {
                put_fresh(mine[k], where[k], r, n);
            }
        }
    }
    for (int k = 0; k < nmine; k++) {
        if (follows[k] == -1) {
            put_fresh(mine[k], where[k], r, n);
        }
    }
    end_unit(addr, first);
}

static int is_own(const Program *p, const Unit *u)           // a file of the game's: its records name the game's folder
{
    int n, found = 0;
    Record *r = read_records(p, u->fd, &n);
    for (int i = 0; i < n && !found; i++) {
        found = r[i].code == N_SO && !strncmp(r[i].text, "C:\\dev\\", 7);
    }
    free(r);
    return found;
}

static void read_fresh(void)
{
    char *text = read_file(hh_path("config/new_records.csv"), NULL), *types = read_file(hh_path("config/new_types.csv"), NULL), *field[5];
    if (!text || !types) {
        die("there is no config/%s.csv", text ? "new_types" : "new_records");
    }
    fresh = xalloc(4096 * sizeof *fresh);
    csv_next(&text, field, 5);
    while (nfresh < 4096 && csv_next(&text, field, 5) >= 4) {
        fresh[nfresh++] = (New) {field[0], field[1], field[2], field[3], 0};
    }
    retyped = xalloc(256 * sizeof *retyped);
    csv_next(&types, field, 5);
    while (nretyped < 256 && csv_next(&types, field, 5) >= 3) {
        retyped[nretyped++] = (New) {field[0], "", field[1], field[2], 0};
    }
}

static void write_out(const char *path)
{
    Out o = {0};
    static const uint8_t zero[16];
    put(&o, own.elf.data, own.elf.size);
    put(&o, zero, (16 - o.n % 16) % 16);
    uint32_t base = (uint32_t) o.n, head[24] = {0x7009};
    put(&strs, zero, 4 - strs.n % 4);
    head[8] = (uint32_t) (syms.n / 12);
    head[9] = base + (uint32_t) sizeof head;
    head[14] = (uint32_t) strs.n;
    head[15] = head[9] + (uint32_t) syms.n;
    head[17] = head[15] + (uint32_t) strs.n;                 // no external symbols: .symtab has them
    head[18] = (uint32_t) (fds.n / 72);
    head[19] = head[17];
    put(&o, head, sizeof head);
    put(&o, syms.d, syms.n);
    put(&o, strs.d, strs.n);
    put(&o, fds.d, fds.n);
    uint32_t table = get32(o.d + 32), size = (uint32_t) o.n - base;
    for (int i = 0; i < own.elf.nsections; i++) {
        if (!strcmp(own.elf.sections[i].name, ".mdebug")) {
            memcpy(o.d + table + 40 * (uint32_t) i + 16, &base, 4);
            memcpy(o.d + table + 40 * (uint32_t) i + 20, &size, 4);
        }
    }
    FILE *f = fopen(path, "wb");
    if (!f || fwrite(o.d, 1, o.n, f) != o.n || fclose(f)) {
        die("can't write %s", path);
    }
}

int main(int argc, char **argv)
{
    verbose = argc == 5 && !strcmp(argv[4], "-v");
    if (argc != 4 + verbose) {
        die("borrow OLDER RELEASE OUT [-v]");
    }
    read_units(&old, argv[1]);
    read_units(&own, argv[2]);
    read_fresh();
    int moved = 0, kept = 0;
    for (int i = 0; i < old.nunit; i++) {
        const Unit *u = &old.unit[i], *here = NULL;
        if (!is_own(&old, u)) {
            continue;
        }
        for (int k = 0; k < own.nunit; k++) {
            here = !strcmp(own.unit[k].file, u->file) && (!here || own.unit[k].records) ? &own.unit[k] : here;
        }
        if (here && here->records) {
            for (int k = 0; k < own.function.n; k++) {
                own.function.at[k].used |= !strcmp(own.function.at[k].file, u->file);
            }
            copy_unit(here);
            note_source(u->file, "", "release");
            kept++;
            continue;
        }
        uint32_t addr = here ? here->addr : 0;
        for (int k = i + 1; !here && k < old.nunit && !addr; k++) {          // a file without functions: as far in front of the next one as in the older build
            for (int j = 0; j < own.nunit; j++) {
                if (!strcmp(own.unit[j].file, old.unit[k].file)) {
                    addr = own.unit[j].addr - (old.unit[k].addr - u->addr);
                }
            }
        }
        move_unit(u, addr);
        moved++;
    }
    int left = 0;
    for (int i = 0; i < nfresh; i++) {
        if (!fresh[i].used) {
            die("config/new_records.csv: %s of %s has found no place", fresh[i].name, fresh[i].file);
        }
    }
    for (int i = 0; i < nretyped; i++) {
        if (!retyped[i].used) {
            die("config/new_types.csv: no file has the type %s", retyped[i].name);
        }
    }
    for (int k = 0; k < own.function.n; k++) {               // functions and statics of the game's files that no record names
        Item *f = &own.function.at[k];
        for (int i = 0; i < old.nunit && !f->used; i++) {
            if (!strcmp(old.unit[i].file, f->file) && is_own(&old, &old.unit[i]) && !(find_fresh(f->file, f->name, "") && find_fresh(f->file, f->name, "")->used)) {
                printf("without a record: function %s, %s, 0x%X, %u bytes\n", f->name, f->file, f->addr, f->size);
                left++;
                break;
            }
        }
    }
    for (int k = 0; k < own.variable.n; k++) {
        Item *v = &own.variable.at[k];
        for (int i = 0; i < old.nunit && !v->used && v->file; i++) {
            if (!strcmp(old.unit[i].file, v->file) && is_own(&old, &old.unit[i])) {
                printf("without a record: static %s.%d, %s, 0x%X, %u bytes\n", v->name, v->number, v->file, v->addr, symbol_size(&own.elf, v->addr));
                left++;
                break;
            }
        }
    }
    for (int k = 0; k < own.elf.nsymbols; k++) {
        const ElfSymbol *s = &own.elf.symbols[k];
        int known = !s->bind || s->type != ELF_OBJECT || !s->section || (elf_symbol(&old.elf, s->name) && elf_symbol(&old.elf, s->name)->bind);
        for (int i = 0; i < nfresh && !known; i++) {
            known = !strcmp(fresh[i].name, s->name);
        }
        if (!known) {
            printf("without a record: global %s, 0x%X, %u bytes\n", s->name, s->addr, s->size);
            left++;
        }
    }
    for (int i = 0; i < nfresh; i++) {
        const char *colon = strchr(fresh[i].records, ':');
        if ((colon[1] == 'F' || colon[1] == 'f') && !find_function(&old, fresh[i].file, fresh[i].name)) {
            note_source(fresh[i].file, fresh[i].name, "new");
        }
    }
    fclose(sources);
    write_out(argv[3]);
    printf("%d files with the older build's records, %d with the release's own; %d functions changed; %d records of the older build dropped; %d functions and statics without a record\n",
           moved, kept, changed, dropped, left);
    return 0;
}
