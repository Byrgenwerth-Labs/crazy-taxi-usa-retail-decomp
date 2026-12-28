// rin_Pack.c -- small helpers: what the camera sees, random numbers, Bezier curves

#include "common.h"

static void PatchPOAvoid(Uint32 addr);

const NLvector vecAxisX = { 1.0f, 0.0f, 0.0f };
const NLvector vecAxisY = { 0.0f, 1.0f, 0.0f };
const NLvector vecAxisZ = { 0.0f, 0.0f, 1.0f };
const NLvector vecAxisNX = { -1.0f, 0.0f, 0.0f };
const NLvector vecAxisNY = { 0.0f, -1.0f, 0.0f };
const NLvector vecAxisNZ = { 0.0f, 0.0f, -1.0f };
static float InvClipSine = 0.35355338f;
static float ClipTangent = 1.0f;

/*
================
SetNewClippingAngle

NewAng is the camera's angle of view in degrees.
================
*/
void SetNewClippingAngle(float NewAng)
{
    InvClipSine = 1.0f / nlFastSin(((int) (NewAng / 2.0f * (65536.0f / 360.0f) + 0.5f) & 0xFFFF) - 1);
    ClipTangent = 1.0f / nlTan(((int) (NewAng / 2.0f * (65536.0f / 360.0f) + 0.5f) & 0xFFFF) - 1);
}

/*
================
CheckClipping

1 when a ball of the radius rClip around pPos is before the camera and at least partly in the picture. Only left and right are
checked.
================
*/
int CheckClipping(NLpoint3 *pPos, float rClip)
{
    NLvector pos;

    nlProjectScreen3D(pPos, &pos);

    if (rClip * InvClipSine - pos.z > nlAbs(pos.x) * ClipTangent) {
        return 1;
    }
    return 0;
}

/*
================
CheckClippingProject3D

The same for a place that nlProjectScreen3D has already worked out.
================
*/
int CheckClippingProject3D(NLpoint3 *pPos, float rClip)
{
    if (rClip * InvClipSine - pPos->z > nlAbs(pPos->x) * ClipTangent) {
        return 1;
    }
    return 0;
}

static Uint32 rin_random_next = 1;

/*
================
rinRandomSeed
================
*/
void rinRandomSeed(Uint32 n)
{
    rin_random_next = n;
}

/*
================
rinRand

A random number of 16 bits.
================
*/
Sint32 rinRand(void)
{
    rin_random_next = rin_random_next * 1103515245 + 12345;
    return rin_random_next >> 16;
}

/*
================
rinRandGetSeed
================
*/
Uint32 rinRandGetSeed(void)
{
    return rin_random_next;
}

/*
================
Bezier

The place *pPnt on the curve between the first and the last of four knots, for t from 0 to 1.
================
*/
void Bezier(NLpoint3 *pKnot, float t, NLpoint3 *pPnt)
{
    NLvector vec;
    float t1 = 1.0 - t;
    float t2 = t * t;
    float t1_2 = t1 * t1;

    nlScaleVector(pPnt, pKnot++, t1_2 * t1);

    nlScaleVector(&vec, pKnot++, 3.0 * t * t1_2);
    nlAddVector(pPnt, &vec);

    nlScaleVector(&vec, pKnot++, 3.0 * t2 * t1);
    nlAddVector(pPnt, &vec);

    nlScaleVector(&vec, pKnot, t2 * t);
    nlAddVector(pPnt, &vec);
}

/*
================
PatchMotion

Keeps the two motions of somebody who jumps out of the way at the place where they begin, sideways.
================
*/
void PatchMotion(void)
{
    PatchPOAvoid(289);
    PatchPOAvoid(290);
}

/*
================
PatchPOAvoid

Takes the way forward out of a motion of FCV_PO_...: sets z of every frame's position to 0. The motion itself is changed, for good.
================
*/
static void PatchPOAvoid(Uint32 addr)
{
    NLvector *ptr;
    int i;

    ptr = ((VSKLHEAD *) gAnimList[addr].pHead)->pMotion;
    for (i = 0; i < ((VSKLHEAD *) gAnimList[addr].pHead)->numFrames; i++) {
        ptr->z = 0.0f;
        ptr += ((((VSKLHEAD *) gAnimList[addr].pHead)->numParts + 1) << 1) + 1;
    }
}
