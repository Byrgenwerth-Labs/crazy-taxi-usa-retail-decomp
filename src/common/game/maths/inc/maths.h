// maths.h -- numbers
//
// The debug info has the lines and the variables of these functions, not their names: no copy of one stands in the program. The names are those
// of the same functions in later games of the studio.

#ifndef MATHS_H
#define MATHS_H

/*
================
Math_FToLTrunc

A number without its fraction
================
*/
static inline u32 Math_FToLTrunc(float f)
{
    return (u32) f;
}

/*
================
Math_Sqrt

The square root
================
*/
static inline float Math_Sqrt(float f)
{
    return sqrtf(f);
}

/*
================
Math_Inv

1 divided by the number
================
*/
static inline float Math_Inv(float f)
{
    return 1.0f / f;
}

#endif
