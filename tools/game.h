// game.h -- what is particular to this game, for the C tools. tools/stabs.py has the same for the Python scripts: change both.
// Its name and its executable stand in config/game.json.

#ifndef HH_GAME_H
#define HH_GAME_H

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define GAME_OLDER "the older build"    // what the comments at the places of config/older-tests.csv would call it. There is none so far

// The number of $f0 in the debug records: SN's compiler has six more special registers than Sony's early ones in front of it
#define GAME_FIRST_FLOAT 38

// The encoding of the game's texts, as iconv calls it. src/ is UTF-8; config/toolchain.json ("encoding") has Python's name for the same
#define GAME_ENCODING "CP932"

// The bytes of the character at s
static __attribute__((unused)) int game_character(const unsigned char *s)
{
    return ((s[0] >= 0x81 && s[0] <= 0x9F) || (s[0] >= 0xE0 && s[0] <= 0xFC)) && s[1] >= 0x40 && s[1] != 0x7F && s[1] <= 0xFC ? 2 : 1;
}

// Was the game compiled with optimisation? What `draft` concludes from the order of unoptimised instructions doesn't hold then
#define GAME_OPTIMISED 1

// The function behind the game's assert macro. It has none
#define GAME_ASSERT ""

// The alignment of a type that has one of its own, or 0. No record says so: tools/extract.py (ALIGNED) has the evidence.
static __attribute__((unused)) int game_alignment(const char *type)
{
    (void) type;
    return 0;
}

// The header that a file includes in place of common.h because of a type in its debug info, or NULL
static __attribute__((unused)) const char *game_header(const char *file, const char *type)
{
    (void) file;
    (void) type;
    return NULL;
}

// The same because of a type that can't stand in types.h (tools/extract.py, SEPARATE)
static __attribute__((unused)) const char *game_file_header(const char *file)
{
    return !strcmp(file, "ct/game/logic/src/collision.c") || !strcmp(file, "ct/game/logic/src/ps2_collision.c") ? "colli_index.h" : NULL;
}

// A variable that one file defines as raw memory and others use as a structure: the type those others give it, or NULL
static __attribute__((unused)) const char *game_view(const char *file, const char *variable)
{
    (void) file;
    (void) variable;
    return NULL;
}

// The type that a `void *` of the game points to in this file, or NULL
static __attribute__((unused)) const char *game_pointee(const char *file, const char *expression)
{
    (void) file;
    (void) expression;
    return NULL;
}

// Expressions for which include/library.h has a macro of ours: {what a draft would say, the macro}, the longest first
static __attribute__((unused)) const char *const game_phrase[][2] = {
    {NULL, NULL}
};

// Is this file of src/ one that others include? The original has two that aren't named .h: ct/game/logic/inc/adv_pack.c, which goi_packs.c includes, and inport_cam.inc
static __attribute__((unused)) int game_is_header(const char *name)
{
    size_t n = strlen(name);
    return (n > 2 && !strcmp(name + n - 2, ".h")) || (n > 4 && !strcmp(name + n - 4, ".inc")) || (n > 2 && !strcmp(name + n - 2, ".c") && strstr(name, "/inc/"));
}

// Has the name this ending? ".h" stands for all files that others include, and ".c" for those that the compiler gets
static __attribute__((unused)) int game_ends_in(const char *name, const char *end)
{
    size_t n = strlen(name), tail = strlen(end);
    if (!strcmp(end, ".h")) {
        return game_is_header(name);
    }
    return n > tail && !strcmp(name + n - tail, end) && !game_is_header(name);
}

// The folder on the disk of the original that src/ stands for, as game_source() writes it
#define GAME_TOP "/C:/dev/"

// The records name a temporary file as the source of each unit (tools/units.h). The real name is in the first record of a line, which a unit without functions doesn't have. The linker's
// map has it: the units stand in the records in the order in which the map lists the objects. By the unit's place in the records; tools/stabs.py (UNNAMED) has the same.
static __attribute__((unused)) const char *game_unnamed(unsigned unit)
{
    switch (unit) {
    case 10: return "..\\..\\game\\logic\\src\\nd_sprite_data.c";
    case 23: return "..\\..\\game\\logic\\src\\colli_data.c";
    case 58: return "..\\..\\game\\logic\\src\\nd_carsel_datac.c";
    case 61: return "..\\..\\game\\logic\\src\\nd_course_data.c";
    case 67: return "..\\..\\game\\logic\\src\\motion_tbl.c";
    case 68: return "..\\..\\game\\logic\\src\\resident_tbl.c";
    case 83: return "..\\..\\game\\logic\\src\\global.c";
    case 86: return "..\\..\\game\\logic\\src\\polydata.c";
    case 88: return "..\\..\\game\\logic\\src\\ps2_rin_motion.c";
    case 91: return "..\\..\\game\\logic\\src\\ps2_stream.c";
    case 97: return "..\\..\\game\\logic\\src\\polygon.c";
    case 99: return "..\\..\\..\\common\\game\\maths\\src\\qtn.c";
    }
    return NULL;
}

// Where a source file of the debug records stands under src/, or NULL when it isn't part of this project. Everything was compiled in C:\\dev\\ct\\game\\main, so
// a file is named relative to that: ..\\..\\game\\logic\\src\\menu.c is ct/game/logic/src/menu.c, and ..\\..\\..\\common\\game\\rdr\\src\\rdr.c is common/game/rdr/src/rdr.c.
//
// Not part of it: Sony's libraries, newlib and the compiler's own, which have other folders (README.md).
static __attribute__((unused)) const char *game_source(const char *folder, const char *src)
{
    // Windows doesn't tell capital letters from small ones: {a name in the records, the same file as its other users have it}
    static const char *const spelled[][2] = {{"common/game/maths/inc/Maths.h", "common/game/maths/inc/maths.h"}};
    char *p = malloc(strlen(folder) + strlen(src) + 2), *part[64], *out;
    const char *end = strrchr(src, '.');
    size_t top = strlen(GAME_TOP);
    int n = 0;
    if (!p || !end || (strcmp(end, ".c") && strcmp(end, ".h") && strcmp(end, ".inc"))) {
        return NULL;
    }
    sprintf(p, "%s%s", src[0] == '/' || (isalpha((unsigned char) src[0]) && src[1] == ':') ? "" : folder, src);
    for (char *q = p; *q; q++) {
        *q = *q == '\\' ? '/' : *q;
    }
    out = calloc(strlen(p) + 2, 1);
    for (char *q = strtok(p, "/"); q && n < 64; q = strtok(NULL, "/")) {
        if (!strcmp(q, "..") && n) {
            n--;
        } else if (strcmp(q, ".")) {
            part[n++] = q;
        }
    }
    for (int i = 0; out && i < n; i++) {
        strcat(strcat(out, "/"), part[i]);
    }
    if (!out || strncmp(out, GAME_TOP, top)) {
        return NULL;
    }
    out += top;
    for (size_t i = 0; i < sizeof spelled / sizeof *spelled; i++) {
        if (!strcmp(out, spelled[i][0])) {
            return spelled[i][1];
        }
    }
    return out;
}

// The same, but a file that isn't part of the project keeps the name it has in the records
static __attribute__((unused)) const char *file_name(const char *folder, const char *src)
{
    const char *own = game_source(folder, src);
    return own ? own : src;
}

// A source file as it was typed: its path below src/, with or without src/ in front, or only its last part. "menu.c" is ct/game/logic/src/menu.c. The files are
// those of the original, in config/functions.csv and variables.csv; a name that fits none of them, or several, comes back as it is
static __attribute__((unused)) const char *unit_name_in(const char *root, const char *typed)
{
    static const char *const lists[] = {"config/functions.csv", "config/variables.csv"};
    char *name = strdup(typed), *found = NULL;
    size_t n;
    for (char *p = name; p && *p; p++) {
        *p = *p == '\\' ? '/' : *p;
    }
    if (!name || !(n = strlen(name))) {
        return typed;
    }
    if (!strncmp(name, "src/", 4)) {
        name += 4;
        n -= 4;
    }
    for (int i = 0; i < 2; i++) {
        char *path = malloc(strlen(root) + strlen(lists[i]) + 2), *text = calloc(1 << 22, 1);
        FILE *in = path && text && sprintf(path, "%s/%s", root, lists[i]) > 0 ? fopen(path, "rb") : NULL;
        if (!in || !fread(text, 1, (1 << 22) - 1, in) || !feof(in)) {
            return name;
        }
        fclose(in);
        for (char *p = text; p && (p = strchr(p, '\n')); ) {
            char *file = strchr(++p, ',');
            file = file ? strchr(file + 1, ',') : NULL;
            size_t len = file ? strcspn(++file, ",\r\n") : 0;
            if (len < n || strncasecmp(file + len - n, name, n) || (len > n && file[len - n - 1] != '/')) {
                continue;
            }
            if (len == n) {
                return name;
            }
            if (found && (strlen(found) != len || strncmp(found, file, len))) {
                return name;
            }
            found = found ? found : strndup(file, len);
        }
        free(text);
    }
    return found ? found : name;
}

#endif
