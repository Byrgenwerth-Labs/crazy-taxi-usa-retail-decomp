// jis.c -- turns texts into Shift-JIS, the Japanese characters in which the memory card's browser wants the title of a saved game, and back

#include "common.h"

// the wide form of the 95 printable characters, from the space on
static u16 gAsciiToJISTable[] = {
    33088, 33097, 33128, 33172, 33168, 33171, 33173, 33126, 33129, 33130, 33174, 33147, 33091, 33148, 33092, 33118,
    33359, 33360, 33361, 33362, 33363, 33364, 33365, 33366, 33367, 33368, 33094, 33095, 33137, 33153, 33138, 33096,
    33175, 33376, 33377, 33378, 33379, 33380, 33381, 33382, 33383, 33384, 33385, 33386, 33387, 33388, 33389, 33390,
    33391, 33392, 33393, 33394, 33395, 33396, 33397, 33398, 33399, 33400, 33401, 33133, 33167, 33134, 33103, 33105,
    33125, 33409, 33410, 33411, 33412, 33413, 33414, 33415, 33416, 33417, 33418, 33419, 33420, 33421, 33422, 33423,
    33424, 33425, 33426, 33427, 33428, 33429, 33430, 33431, 33432, 33433, 33434, 33135, 33122, 33136, 33104, 0
};

/*
================
Jis_JISStringToASCII

`asciiLength` is the room for the result, with the 0 at its end
================
*/
void Jis_JISStringToASCII(u16 *pJIS, char *pASCII, s32 asciiLength)
{
    u8 *pString;
    u8 character;
    s32 space;

    pString = (u8 *) pJIS;
    space = asciiLength;

    do {
        if (space-- > 1) {
            character = *pString;
        } else {
            character = 0;
        }

        // the first byte of a wide character is 0x81 or more
        if (character >= 0x81) {
            *pASCII = Jis_JISToASCII((character << 8) | pString[1]);
            pString += 2;
        } else {
            *pASCII = character;
            pString++;
        }

        pASCII++;
    } while (character != 0);

    if (space > 0) {
        *pASCII = '\0';
    }
}

/*
================
Jis_ASCIIStringToJISPadded

`jisLength` is the length of the result in characters. The rest is filled with spaces, and there is no 0 at the end
================
*/
void Jis_ASCIIStringToJISPadded(char *pASCII, u16 *pJIS, s32 jisLength)
{
    s32 space;
    u16 jis;

    space = jisLength;

    while (*pASCII && space) {
        jis = Jis_ASCIIToJIS(*pASCII++);
        jis = ((jis & 0xFF) << 8) | ((jis & 0xFF00) >> 8);
        *pJIS++ = jis;
        space--;
    }

    jis = Jis_ASCIIToJIS(' ');
    jis = ((jis & 0xFF) << 8) | ((jis & 0xFF00) >> 8);
    while (space) {
        *pJIS = jis;
        space--;
        pJIS++;
    }
}

/*
================
Jis_ASCIIStringToJIS

The same with a 0 at the end, if there is room for it
================
*/
void Jis_ASCIIStringToJIS(char *pASCII, u16 *pJIS, s32 jisLength)
{
    s32 space;
    u16 jis; // our name

    space = jisLength;

    while (*pASCII && space) {
        jis = Jis_ASCIIToJIS(*pASCII++);
        *pJIS = ((jis & 0xFF) << 8) | ((jis & 0xFF00) >> 8);
        space--;
        pJIS++;
    }

    if (space > 0) {
        *pJIS = 0;
    }
}

/*
================
Jis_JISToASCII

Returns '?' for a character that has no narrow form
================
*/
char Jis_JISToASCII(u16 jis)
{
    u16 *p;
    char ascii;

    p = gAsciiToJISTable;
    ascii = ' ';

    while (*p) {
        if (*p == jis) {
            return ascii;
        }
        ascii++;
        p++;
    }

    return '?';
}

/*
================
Jis_ASCIIToJIS

Returns 0 for a character that can't be printed
================
*/
u16 Jis_ASCIIToJIS(u8 asciiCode)
{
    if (asciiCode >= 0x20 && asciiCode < 0x80) {
        return gAsciiToJISTable[asciiCode - 0x20];
    }

    return 0;
}
