// mathtrig.c -- the tables of sines and arc cosines that mathtrig.h reads. A full turn is 65536 steps

#include "common.h"

float gaSinTab[65536];
tAngle gaArcCosTab[65536];

/*
================
Trig_Init
================
*/
void Trig_Init(void)
{
    s32 lp;

    for (lp = 0; lp < 65536; lp++) {
        gaSinTab[lp] = sin(lp * (2.0 * 3.14159265358979323846 / 65536.0));
        gaArcCosTab[lp] = acos(lp * (1.0 / 65535.0)) * (65536.0 / (2.0 * 3.14159265358979323846));
    }
}

/*
================
Trig_Term
================
*/
void Trig_Term(void)
{
}
