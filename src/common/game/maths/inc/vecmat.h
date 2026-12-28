// vecmat.h -- vectors and matrices of 3 floats
//
// The debug info has the lines and the variables of these functions, not their names: no copy of one stands in the program. The names are those
// of the same functions in later games of the studio.

#ifndef VECMAT_H
#define VECMAT_H

#include "maths.h"
#include "mathtrig.h"

/*
================
Vec3_Set

Sets a vector
================
*/
static inline void Vec3_Set(sVec3 *pV, float x, float y, float z)
{
    pV->x = x;
    pV->y = y;
    pV->z = z;
}

/*
================
Vec3_Copy

Copies a vector
================
*/
static inline void Vec3_Copy(sVec3 *pDst, sVec3 *pSrc)
{
    *pDst = *pSrc;
}

/*
================
Vec3_Dot

The dot product
================
*/
static inline float Vec3_Dot(sVec3 *pV1, sVec3 *pV2)
{
    return pV1->x * pV2->x + pV1->y * pV2->y + pV1->z * pV2->z;
}

/*
================
Vec3_Cross

The cross product of pV2 and pV1, in this order. pDst must be neither of them
================
*/
static inline void Vec3_Cross(sVec3 *pDst, sVec3 *pV1, sVec3 *pV2)
{
    pDst->x = pV1->z * pV2->y - pV1->y * pV2->z;
    pDst->y = pV1->x * pV2->z - pV1->z * pV2->x;
    pDst->z = pV1->y * pV2->x - pV1->x * pV2->y;
}

/*
================
Vec3_Add

pDst = pV1 + pV2
================
*/
static inline void Vec3_Add(sVec3 *pDst, sVec3 *pV1, sVec3 *pV2)
{
    pDst->x = pV1->x + pV2->x;
    pDst->y = pV1->y + pV2->y;
    pDst->z = pV1->z + pV2->z;
}

/*
================
Vec3_Sub

pDst = pV1 - pV2
================
*/
static inline void Vec3_Sub(sVec3 *pDst, sVec3 *pV1, sVec3 *pV2)
{
    pDst->x = pV1->x - pV2->x;
    pDst->y = pV1->y - pV2->y;
    pDst->z = pV1->z - pV2->z;
}

/*
================
Vec3_AddEq

pDst += pV1
================
*/
static inline void Vec3_AddEq(sVec3 *pDst, sVec3 *pV1)
{
    pDst->x += pV1->x;
    pDst->y += pV1->y;
    pDst->z += pV1->z;
}

/*
================
Vec3_SubEq

pDst -= pV1
================
*/
static inline void Vec3_SubEq(sVec3 *pDst, sVec3 *pV1)
{
    pDst->x -= pV1->x;
    pDst->y -= pV1->y;
    pDst->z -= pV1->z;
}

/*
================
Vec3_Scale

pDst *= s
================
*/
static inline void Vec3_Scale(sVec3 *pDst, float s)
{
    pDst->x *= s;
    pDst->y *= s;
    pDst->z *= s;
}

/*
================
Vec3_ScaleCopy

pDst = pV1 * s
================
*/
static inline void Vec3_ScaleCopy(sVec3 *pDst, sVec3 *pV1, float s)
{
    pDst->x = pV1->x * s;
    pDst->y = pV1->y * s;
    pDst->z = pV1->z * s;
}

/*
================
Vec3_LenSquared

The square of the length
================
*/
static inline float Vec3_LenSquared(sVec3 *pVec)
{
    return pVec->x * pVec->x + pVec->y * pVec->y + pVec->z * pVec->z;
}

/*
================
Vec3_Len

The length of a vector
================
*/
static inline float Vec3_Len(sVec3 *pVec)
{
    return sqrt(pVec->x * pVec->x + pVec->y * pVec->y + pVec->z * pVec->z);
}

/*
================
Vec3_Normalise

Gives a vector the length 1
================
*/
static inline void Vec3_Normalise(sVec3 *pV)
{
    Vec3_Scale(pV, 1.0f / Vec3_Len(pV));
}

/*
================
Vec3_MulMat

Multiplies a vector by a matrix. pDst must be another vector
================
*/
static inline void Vec3_MulMat(sVec3 *pDst, sVec3 *pV1, sMat33 *pMat)
{
    pDst->x = pV1->x * pMat->Xx + pV1->y * pMat->Yx + pV1->z * pMat->Zx;
    pDst->y = pV1->x * pMat->Xy + pV1->y * pMat->Yy + pV1->z * pMat->Zy;
    pDst->z = pV1->x * pMat->Xz + pV1->y * pMat->Yz + pV1->z * pMat->Zz;
}

/*
================
Vec3_MulMatTransp

Multiplies a vector by the transposed matrix, which turns it back. pDst must be another vector
================
*/
static inline void Vec3_MulMatTransp(sVec3 *pDst, sVec3 *pV1, sMat33 *pMat)
{
    pDst->x = pV1->x * pMat->Xx + pV1->y * pMat->Xy + pV1->z * pMat->Xz;
    pDst->y = pV1->x * pMat->Yx + pV1->y * pMat->Yy + pV1->z * pMat->Yz;
    pDst->z = pV1->x * pMat->Zx + pV1->y * pMat->Zy + pV1->z * pMat->Zz;
}

/*
================
Mat33_SetIdentity

Sets a matrix to the identity
================
*/
static inline void Mat33_SetIdentity(sMat33 *pMat)
{
    pMat->Xx = 1.0f;
    pMat->Xy = 0.0f;
    pMat->Xz = 0.0f;
    pMat->Yx = 0.0f;
    pMat->Yy = 1.0f;
    pMat->Yz = 0.0f;
    pMat->Zx = 0.0f;
    pMat->Zy = 0.0f;
    pMat->Zz = 1.0f;
}

/*
================
Mat33_Copy

Copies a matrix
================
*/
static inline void Mat33_Copy(sMat33 *pDst, sMat33 *pSrc)
{
    pDst->Xx = pSrc->Xx;
    pDst->Xy = pSrc->Xy;
    pDst->Xz = pSrc->Xz;
    pDst->Yx = pSrc->Yx;
    pDst->Yy = pSrc->Yy;
    pDst->Yz = pSrc->Yz;
    pDst->Zx = pSrc->Zx;
    pDst->Zy = pSrc->Zy;
    pDst->Zz = pSrc->Zz;
}

/*
================
Mat33_CopyTransp

Copies a matrix, transposed
================
*/
static inline void Mat33_CopyTransp(sMat33 *pDst, sMat33 *pSrc)
{
    pDst->Xx = pSrc->Xx;
    pDst->Xy = pSrc->Yx;
    pDst->Xz = pSrc->Zx;
    pDst->Yx = pSrc->Xy;
    pDst->Yy = pSrc->Yy;
    pDst->Yz = pSrc->Zy;
    pDst->Zx = pSrc->Xz;
    pDst->Zy = pSrc->Yz;
    pDst->Zz = pSrc->Zz;
}

/*
================
Mat33_Det

The determinant
================
*/
static inline float Mat33_Det(sMat33 *pMat)
{
    return pMat->Xx * (pMat->Yy * pMat->Zz - pMat->Yz * pMat->Zy) - pMat->Xy
            * (pMat->Yx * pMat->Zz - pMat->Yz * pMat->Zx) + pMat->Xz * (pMat->Yx * pMat->Zy - pMat->Yy * pMat->Zx);
}

/*
================
Mat33_SetRotX

A matrix that turns around the X axis. A whole turn is 65536
================
*/
static inline void Mat33_SetRotX(sMat33 *pMat, tAngle ang)
{
    float sinAngle = Math_Sin(ang);
    float cosAngle = Math_Cos(ang);

    pMat->Xx = 1.0f;
    pMat->Xy = 0.0f;
    pMat->Xz = 0.0f;

    pMat->Yx = 0.0f;
    pMat->Yy = cosAngle;
    pMat->Yz = sinAngle;

    pMat->Zx = 0.0f;
    pMat->Zy = -sinAngle;
    pMat->Zz = cosAngle;
}

/*
================
Mat33_SetRotY

A matrix that turns around the Y axis
================
*/
static inline void Mat33_SetRotY(sMat33 *pMat, tAngle ang)
{
    float sinAngle = Math_Sin(ang);
    float cosAngle;

    cosAngle = Math_Cos(ang);

    pMat->Xx = cosAngle;
    pMat->Xy = 0.0f;
    pMat->Xz = -sinAngle;

    pMat->Yx = 0.0f;
    pMat->Yy = 1.0f;
    pMat->Yz = 0.0f;

    pMat->Zx = sinAngle;
    pMat->Zy = 0.0f;
    pMat->Zz = cosAngle;
}

/*
================
Mat33_SetRotZXY

A matrix that turns around Z, then X and then Y, as the game's own camera does
================
*/
static inline void Mat33_SetRotZXY(sMat33 *pMat, tAngle x, tAngle y, tAngle z)    // our name
{
    float cx = Math_Cos(x);
    float sx = Math_Sin(x);
    float cy;
    float sy;
    float cz;
    float sz;

    cy = Math_Cos(y);
    sy = Math_Sin(y);

    cz = Math_Cos(z);
    sz = Math_Sin(z);

    pMat->Xx = cz * cy + sz * sx * sy;
    pMat->Xy = sz * cx;
    pMat->Xz = -cz * sy + cy * sz * sx;

    pMat->Yx = -sz * cy + cz * sx * sy;
    pMat->Yy = cz * cx;
    pMat->Yz = sz * sy + cz * sx * cy;

    pMat->Zx = cx * sy;
    pMat->Zy = -sx;
    pMat->Zz = cx * cy;
}

/*
================
Mat33_Mul

pDst = pMat1 * pMat2. pDst must be neither of them
================
*/
static inline void Mat33_Mul(sMat33 *pDst, sMat33 *pMat1, sMat33 *pMat2)
{
    pDst->Xx = pMat1->Xx * pMat2->Xx + pMat1->Xy * pMat2->Yx + pMat1->Xz * pMat2->Zx;
    pDst->Xy = pMat1->Xx * pMat2->Xy + pMat1->Xy * pMat2->Yy + pMat1->Xz * pMat2->Zy;
    pDst->Xz = pMat1->Xx * pMat2->Xz + pMat1->Xy * pMat2->Yz + pMat1->Xz * pMat2->Zz;

    pDst->Yx = pMat1->Yx * pMat2->Xx + pMat1->Yy * pMat2->Yx + pMat1->Yz * pMat2->Zx;
    pDst->Yy = pMat1->Yx * pMat2->Xy + pMat1->Yy * pMat2->Yy + pMat1->Yz * pMat2->Zy;
    pDst->Yz = pMat1->Yx * pMat2->Xz + pMat1->Yy * pMat2->Yz + pMat1->Yz * pMat2->Zz;

    pDst->Zx = pMat1->Zx * pMat2->Xx + pMat1->Zy * pMat2->Yx + pMat1->Zz * pMat2->Zx;
    pDst->Zy = pMat1->Zx * pMat2->Xy + pMat1->Zy * pMat2->Yy + pMat1->Zz * pMat2->Zy;
    pDst->Zz = pMat1->Zx * pMat2->Xz + pMat1->Zy * pMat2->Yz + pMat1->Zz * pMat2->Zz;
}

/*
================
Mat33_MulTranspRight

pDst = pMat1 * the transposed pMat2. pDst must be neither of them
================
*/
static inline void Mat33_MulTranspRight(sMat33 *pDst, sMat33 *pMat1, sMat33 *pMat2)
{
    pDst->Xx = pMat1->Xx * pMat2->Xx + pMat1->Xy * pMat2->Xy + pMat1->Xz * pMat2->Xz;
    pDst->Xy = pMat1->Xx * pMat2->Yx + pMat1->Xy * pMat2->Yy + pMat1->Xz * pMat2->Yz;
    pDst->Xz = pMat1->Xx * pMat2->Zx + pMat1->Xy * pMat2->Zy + pMat1->Xz * pMat2->Zz;

    pDst->Yx = pMat1->Yx * pMat2->Xx + pMat1->Yy * pMat2->Xy + pMat1->Yz * pMat2->Xz;
    pDst->Yy = pMat1->Yx * pMat2->Yx + pMat1->Yy * pMat2->Yy + pMat1->Yz * pMat2->Yz;
    pDst->Yz = pMat1->Yx * pMat2->Zx + pMat1->Yy * pMat2->Zy + pMat1->Yz * pMat2->Zz;

    pDst->Zx = pMat1->Zx * pMat2->Xx + pMat1->Zy * pMat2->Xy + pMat1->Zz * pMat2->Xz;
    pDst->Zy = pMat1->Zx * pMat2->Yx + pMat1->Zy * pMat2->Yy + pMat1->Zz * pMat2->Yz;
    pDst->Zz = pMat1->Zx * pMat2->Zx + pMat1->Zy * pMat2->Zy + pMat1->Zz * pMat2->Zz;
}

// The matrices of the arcade version's library in the renderer's form. There Z points the other way, which changes the sign of four of the nine
// numbers. The macros are ours
#define MAT33_FLIP_Z(pMat) \
    (pMat)->Xz = -(pMat)->Xz; \
    (pMat)->Yz = -(pMat)->Yz; \
    (pMat)->Zx = -(pMat)->Zx; \
    (pMat)->Zy = -(pMat)->Zy

#define MAT33_FROM_NL(mat, pNl) \
    (mat).Xx = (pNl)->f[0]; \
    (mat).Xy = (pNl)->f[1]; \
    (mat).Xz = (pNl)->f[2]; \
    (mat).Yx = (pNl)->f[4]; \
    (mat).Yy = (pNl)->f[5]; \
    (mat).Yz = (pNl)->f[6]; \
    (mat).Zx = (pNl)->f[8]; \
    (mat).Zy = (pNl)->f[9]; \
    (mat).Zz = (pNl)->f[10]

#define MAT33_FROM_NL_FLIP_Z(mat, pNl) \
    (mat).Xx = (pNl)->f[0]; \
    (mat).Xy = (pNl)->f[1]; \
    (mat).Xz = -(pNl)->f[2]; \
    (mat).Yx = (pNl)->f[4]; \
    (mat).Yy = (pNl)->f[5]; \
    (mat).Yz = -(pNl)->f[6]; \
    (mat).Zx = -(pNl)->f[8]; \
    (mat).Zy = -(pNl)->f[9]; \
    (mat).Zz = (pNl)->f[10]

#endif
