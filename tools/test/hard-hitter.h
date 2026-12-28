// hard-hitter.h -- what tools/game.h was for Hard Hitter Tennis. tools/selftest.sh puts it in game.h's place.

#ifndef HH_GAME_H
#define HH_GAME_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GAME_OLDER "2001"
#define GAME_ENCODING "CP932"

static __attribute__((unused)) int game_character(const unsigned char *s)
{
    return (s[0] >= 0x81 && s[0] <= 0x9F || s[0] >= 0xE0 && s[0] <= 0xFC) && s[1] >= 0x40 && s[1] <= 0xFC && s[1] != 0x7F ? 2 : 1;
}

#define GAME_FIRST_FLOAT 32
#define GAME_ASSERT "assert_line"

static __attribute__((unused)) int game_alignment(const char *type)
{
    (void) type;
    return 0;
}

// The hints of tools/game.h: this game needs none
static __attribute__((unused)) const char *game_header(const char *file, const char *type)
{
    (void) file;
    (void) type;
    return NULL;
}

static __attribute__((unused)) const char *game_view(const char *file, const char *variable)
{
    (void) file;
    (void) variable;
    return NULL;
}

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

// Every file of this game has its name in the records
static __attribute__((unused)) const char *game_unnamed(unsigned start)
{
    (void) start;
    return NULL;
}

static __attribute__((unused)) const char *game_source(const char *folder, const char *src)
{
    return strstr(folder, "tennis/program/") ? src : NULL;
}

static __attribute__((unused)) const char *file_name(const char *folder, const char *src)
{
    (void) folder;
    return src;
}

static __attribute__((unused)) const char *unit_name_in(const char *root, const char *typed)
{
    (void) root;
    return typed;
}

static __attribute__((unused)) const char *game_file_header(const char *file)
{
    (void) file;
    return NULL;
}

static __attribute__((unused)) int game_is_header(const char *name)
{
    size_t n = strlen(name);
    return n > 2 && !strcmp(name + n - 2, ".h");
}

static __attribute__((unused)) int game_ends_in(const char *name, const char *end)
{
    size_t n = strlen(name), tail = strlen(end);
    return n > tail && !strcmp(name + n - tail, end);
}

// It was compiled without optimisation
#define GAME_OPTIMISED 0

#endif
