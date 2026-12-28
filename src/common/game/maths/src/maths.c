// maths.c -- starting the maths, and square roots without the unit for them

#include "common.h"
#include "maths.h"

static void dbg_msg(char *fmt, ...);
/*
================
Math_Init
================
*/
void Math_Init(void)
{
    Trig_Init();
}

/*
================
Math_Term
================
*/
void Math_Term(void)
{
    Trig_Term();
}

/*
================
Math_InitSqrtTable
================
*/
void Math_InitSqrtTable(void)
{
}

/*
================
Math_InitInvSqrtTable
================
*/
void Math_InitInvSqrtTable(void)
{
}

/*
================
Math_InitInvTable
================
*/
void Math_InitInvTable(void)
{
}

/*
================
Math_SqrtNoTable

The square root of a number, put together from its exponent and its mantissa: half of the first, the root of the second.
================
*/
float Math_SqrtNoTable(float f)
{
    s32 exp;
    s32 newexp;
    s32 mant;
    s32 newmant;
    float mant_f;
    float modret_f;
    s32 i;

    i = *(s32 *) &f;

    mant = (i >> 8) & 0x7FFF;
    exp = (i >> 23) & 0xFF;

    // the mantissa without its lowest bits, from 1 up to 2
    mant_f = 1.0f + mant / 32768.0f;
    mant_f = sqrt(mant_f);

    exp -= 127;

    if (exp >= 0) {
        newexp = exp >> 1;
    } else {
        newexp = -exp;
        newexp++;
        newexp >>= 1;
        newexp = -newexp;
    }

    if (exp & 1) {
        mant_f *= (float) sqrt(2.0);
    }
    newexp += 127;

    mant_f -= 1.0f;
    mant_f *= 8388608.0f;
    newmant = mant_f;

    *(s32 *) &modret_f = newmant | (newexp << 23);

    return modret_f;
}

/*
================
Math_InvSqrtNoTable

One divided by the square root of a number, in the same way.
================
*/
float Math_InvSqrtNoTable(float f)
{
    s32 exp;
    s32 newexp;
    s32 mant;
    s32 newmant;
    float mant_f;
    float modret_f;
    s32 i;

    i = *(s32 *) &f;

    mant = (i >> 8) & 0x7FFF;
    exp = (i >> 23) & 0xFF;

    mant_f = 1.0f + mant / 32768.0f;
    mant_f = 1.0f / (float) sqrt(mant_f);

    exp = 127 - exp;

    if (exp >= 0) {
        newexp = exp >> 1;
    } else {
        newexp = -exp;
        newexp++;
        newexp >>= 1;
        newexp = -newexp;
    }

    if (exp & 1) {
        mant_f *= (float) sqrt(2.0);
    }

    // the mantissa of a float is 1 or more
    if (mant_f < 1.0f) {
        mant_f *= 2.0f;
        newexp--;
    }

    newexp += 127;

    mant_f -= 1.0f;
    mant_f *= 32768.0f;
    newmant = mant_f;

    *(s32 *) &modret_f = (newmant << 8) | (newexp << 23);

    return modret_f;
}

/*
================
Math_Test

Compares Math_Inv with a division
================
*/
void Math_Test(void)
{
    s32 lp;

    srand(0);

    for (lp = 0; lp < 1000; lp++) {
        float f1;
        float f2;
        float f3;
        float f4;
        float f5;
        float f6;
        float f7;
        float f8;

        f1 = rand();
        f2 = rand();
        f3 = rand();
        f4 = rand();

        f5 = f1 / f2;
        f6 = f2 / (f1 * f3);
        f7 = f5 * f3;
        f8 = f7 / f4;

        if (fabs(1.0f / f5 - Math_Inv(f5)) > 0.0) {
            dbg_msg("Different %f %f", 1.0f / f5, Math_Inv(f5));
        }
        if (fabs(1.0f / f6 - Math_Inv(f6)) > 0.0) {
            dbg_msg("Different %f %f", 1.0f / f6, Math_Inv(f6));
        }
        if (fabs(1.0f / f7 - Math_Inv(f7)) > 0.0) {
            dbg_msg("Different %f %f", 1.0f / f7, Math_Inv(f7));
        }
        if (fabs(1.0f / f8 - Math_Inv(f8)) > 0.0) {
            dbg_msg("Different %f %f", 1.0f / f8, Math_Inv(f8));
        }
    }
}

/*
================
dbg_msg

printf with a line end
================
*/
static void dbg_msg(char *fmt, ...)
{
    char buff_ca[256];

    // BUG: the other arguments don't stand behind the first one, because this processor gets them in registers. The numbers are wrong
    vsprintf(buff_ca, fmt, &fmt + 1);

    strcat(buff_ca, "\n");
    printf(buff_ca);
}
