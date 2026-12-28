// mathtrig.h -- sine and cosine from a table, for angles of 65536 units a turn
//
// The debug info has the lines and the variables of these functions, not their names: no copy of one stands in the program. The names are those
// of the same functions in later games of the studio.

#ifndef MATHTRIG_H
#define MATHTRIG_H

/*
================
Math_Sin

The sine
================
*/
static inline float Math_Sin(tAngle ang)
{
    return gaSinTab[ang];
}

/*
================
Math_Cos

The cosine
================
*/
static inline float Math_Cos(tAngle ang)
{
    return gaSinTab[(ang + 0x4000) & 0xFFFF];
}

/*
================
Math_Tan

The tangent
================
*/
static inline float Math_Tan(tAngle ang)
{
    return Math_Sin(ang) / Math_Cos(ang);
}

#endif
