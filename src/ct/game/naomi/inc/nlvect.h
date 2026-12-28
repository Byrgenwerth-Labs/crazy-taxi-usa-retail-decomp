// nlvect.h -- distances between points

#ifndef NLVECT_H
#define NLVECT_H

/*
================
nlLength

The distance between two points. The debug info doesn't name the function. An earlier build, of 2001-02-06, has one of this name in nlvect.c in C
================
*/
static inline Float nlLength(NLpoint3 *p0, NLpoint3 *p1)
{
    float ret;
    sceVu0FVECTOR v0;
    sceVu0FVECTOR v1;

    v0[0] = p0->x;
    v0[1] = p0->y;
    v0[2] = p0->z;
    v1[0] = p1->x;
    v1[1] = p1->y;
    v1[2] = p1->z;

    __asm__ __volatile__(
        "lqc2     vf4, 0x0(%1)\n"
        "lqc2     vf5, 0x0(%2)\n"
        "vsub.xyz vf5, vf5, vf4\n"
        "vmul.xyz vf4, vf5, vf5\n"
        "vmr32.xy vf5, vf4\n"
        "vmr32.x  vf6, vf5\n"
        "vadd.x   vf7, vf4, vf5\n"
        "vadd.x   vf5, vf6, vf7\n"
        "vsqrt    Q, vf5x\n"
        "vwaitq\n"
        "cfc2     $2, $vi22\n"
        "mtc1     $2, %0\n"
        : "=f" (ret) : "r" (v0), "r" (v1) : "$2");

    return ret;
}

/*
================
nlLength2

The square of that distance
================
*/
static inline Float nlLength2(NLpoint3 *p0, NLpoint3 *p1) // our name
{
    NLvector v;

    v.x = p1->x - p0->x;
    v.y = p1->y - p0->y;
    v.z = p1->z - p0->z;

    return v.x * v.x + v.y * v.y + v.z * v.z;
}

#endif
