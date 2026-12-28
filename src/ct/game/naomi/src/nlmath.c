// nlmath.c -- the mathematics of the arcade board's library. An angle has 65536 units for the full circle

#include "common.h"
#include "mathtrig.h"

#define RAD_TO_ANGLE (65536.0f / (2.0f * PI))               // our name

static s32 nl_random_next;

/*
================
nlAbs
================
*/
float nlAbs(float n)
{
    return fabsf(n);
}

/*
================
nlRoundOff

Leaves out what stands behind the point.
================
*/
NLfloat nlRoundOff(NLfloat n)
{
    return (NLsint32) n;
}

/*
================
nlRoundUp

The next whole number away from 0, for a whole number, too.
================
*/
NLfloat nlRoundUp(NLfloat n)
{
    if (n < 0.0f) {
        return (NLsint32) (n - 1.0f);
    }
    return (NLsint32) (n + 1.0f);
}

/*
================
nlFraction
================
*/
NLfloat nlFraction(NLfloat n)
{
    return n - (NLsint32) n;
}

/*
================
nlCeil

For a whole number of 0 or more this gives the next one.
================
*/
NLfloat nlCeil(NLfloat n)
{
    if (n < 0.0f) {
        return (NLsint32) n;
    }
    return (NLsint32) (n + 1.0f);
}

/*
================
nlFloor

For a negative whole number this gives the next lower one.
================
*/
NLfloat nlFloor(NLfloat n)
{
    if (n < 0.0f) {
        return (NLsint32) (n - 1.0f);
    }
    return (NLsint32) n;
}

/*
================
nlLog
================
*/
NLfloat nlLog(NLfloat n)
{
    return logf(n);
}

/*
================
nlLog10
================
*/
NLfloat nlLog10(NLfloat n)
{
    return log10f(n);
}

/*
================
nlLog2
================
*/
NLfloat nlLog2(NLfloat n)
{
    return logf(n) * 1.442695f;                             // 1 / ln 2
}

/*
================
nlPow
================
*/
NLfloat nlPow(NLfloat x, NLfloat y)
{
    return pow(x, y);
}

/*
================
nlExp
================
*/
NLfloat nlExp(NLfloat x)
{
    return expf(x);
}

/*
================
nlLdexpf

Not written: always 0.
================
*/
NLfloat nlLdexpf(NLfloat x, NLsint32 k)
{
    return 0.0f;
}

/*
================
nlSin
================
*/
NLfloat nlSin(NLangle ang)
{
    return Math_Sin(ang);
}

/*
================
nlCos
================
*/
NLfloat nlCos(NLangle ang)
{
    return Math_Cos(ang);
}

/*
================
nlTan
================
*/
NLfloat nlTan(NLangle ang)
{
    return Math_Tan(ang);
}

/*
================
nlSinf
================
*/
NLfloat nlSinf(NLfloat rad)
{
    return sinf(rad);
}

/*
================
nlCosf
================
*/
NLfloat nlCosf(NLfloat rad)
{
    return cosf(rad);
}

/*
================
nlTanf
================
*/
NLfloat nlTanf(NLfloat rad)
{
    return tanf(rad);
}

/*
================
nlFastSin
================
*/
NLfloat nlFastSin(NLangle ang)
{
    return nlSin(ang);
}

/*
================
nlFastCos
================
*/
NLfloat nlFastCos(NLangle ang)
{
    return nlCos(ang);
}

/*
================
nlFastSinCos
================
*/
NLvoid nlFastSinCos(NLangle ang, NLfloat *s, NLfloat *c)
{
    *s = nlFastSin(ang);
    *c = nlFastCos(ang);
}

/*
================
nlSec
================
*/
NLfloat nlSec(NLangle ang)
{
    return 1.0f / nlCos(ang);
}

/*
================
nlCosec
================
*/
NLfloat nlCosec(NLangle ang)
{
    return 1.0f / nlSin(ang);
}

/*
================
nlCot
================
*/
NLfloat nlCot(NLangle ang)
{
    return 1.0f / nlTan(ang);
}

/*
================
nlArcSin

The angle is 0 to 65535, as in the next three.
================
*/
NLangle nlArcSin(NLfloat n)
{
    return (NLsint32) (asinf(n) * RAD_TO_ANGLE + 0.5f) & 0xFFFF;
}

/*
================
nlArcCos

n may lie a little outside of -1 to 1.
================
*/
NLangle nlArcCos(NLfloat n)
{
    if (n > 1.0f) {
        n = 1.0f;
    }
    if (n < -1.0f) {
        n = -1.0f;
    }
    return (NLsint32) (acosf(n) * RAD_TO_ANGLE + 0.5f) & 0xFFFF;
}

/*
================
nlArcTan
================
*/
NLangle nlArcTan(NLfloat n)
{
    return (NLsint32) (atanf(n) * RAD_TO_ANGLE + 0.5f) & 0xFFFF;
}

/*
================
nlArcTan2
================
*/
NLangle nlArcTan2(NLfloat y, NLfloat x)
{
    return (NLsint32) (atan2f(y, x) * RAD_TO_ANGLE + 0.5f) & 0xFFFF;
}

/*
================
nlAtan256
================
*/
NLsint32 nlAtan256(NLfloat y, NLfloat x)
{
    return nlArcTan2(y, x);
}

/*
================
nlSinh
================
*/
NLfloat nlSinh(NLangle ang)
{
    return sinhf((NLfloat) ang * 9.5873799242852573e-05);        // 2 pi / 65536
}

/*
================
nlCosh
================
*/
NLfloat nlCosh(NLangle ang)
{
    return coshf((NLfloat) ang * 9.5873799242852573e-05);        // 2 pi / 65536
}

/*
================
nlTanh
================
*/
NLfloat nlTanh(NLangle ang)
{
    return tanhf((NLfloat) ang * 9.5873799242852573e-05);        // 2 pi / 65536
}

/*
================
nlArcSec

Not written: always 0.
================
*/
NLangle nlArcSec(NLfloat n)
{
    return 0;
}

/*
================
nlArcCosec
================
*/
NLangle nlArcCosec(NLfloat n)
{
    float sign = (n < 0.0f) ? -1.0f : 1.0f;

    // BUG: atan gives radians, and the circle has 65536 / (2 pi) units for one, not 65536
    return atan(sign / sqrtf(n * n - 1.0f)) * 65536.0;
}

/*
================
nlArcCot

Not written: always 0.
================
*/
NLangle nlArcCot(NLfloat n)
{
    return 0;
}

/*
================
nlSqrt
================
*/
float nlSqrt(NLfloat n)
{
    return sqrtf(n);
}

/*
================
nlAbsSqrt

The root of n without its sign.
================
*/
NLfloat nlAbsSqrt(NLfloat n)
{
    return sqrtf(fabs(n));
}

/*
================
nlInvertAbsSqrt

1 divided by the root of n without its sign; the largest number for 0.
================
*/
NLfloat nlInvertAbsSqrt(NLfloat n)
{
    if (n == 0.0f) {
        return FLT_MAX;
    }
    return 1.0f / sqrtf(fabs(n));
}

/*
================
nlInvertSqrt

1 divided by the root of n; the largest number for 0.
================
*/
NLfloat nlInvertSqrt(NLfloat n)
{
    if (n == 0.0f) {
        return FLT_MAX;
    }
    return 1.0f / sqrtf(n);
}

/*
================
nlRandomSeed

Where the row of nlRandom and nlRand starts.
================
*/
NLvoid nlRandomSeed(NLuint32 n)
{
    nl_random_next = n;
}

/*
================
nlRandom

A random number from 0 to 1, which is not reached.
================
*/
NLfloat nlRandom(void)
{
    return nlRand() / 32768.0f;
}

/*
================
nlRand

A random number from 0 to 32767. guess: the variables have the names of the registers of a version in assembly.
================
*/
NLsint32 nlRand(void)
{
    u32 r0;
    u32 r2;
    u32 r3;

    r3 = 0x41C64E6D;
    r2 = nl_random_next;
    r3 = r2 * r3;
    r3 += 0x3039;
    r0 = r3 >> 16;
    nl_random_next = r3;
    return r0 & 0x7FFF;
}
