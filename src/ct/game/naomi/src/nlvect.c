// nlvect.c -- vectors, with the functions of the arcade board's library

#include "common.h"
#include "vecmat.h"

/*
================
nlAddVector

vd += vs
================
*/
void nlAddVector(NLvector *vd, NLvector *vs)
{
    vd->x += vs->x;
    vd->y += vs->y;
    vd->z += vs->z;
}

/*
================
nlSubVector

vd -= vs
================
*/
void nlSubVector(NLvector *vd, NLvector *vs)
{
    vd->x -= vs->x;
    vd->y -= vs->y;
    vd->z -= vs->z;
}

/*
================
nlAddVector3op

vd = vs1 + vs2
================
*/
void nlAddVector3op(NLvector *vd, NLvector *vs1, NLvector *vs2)
{
    vd->x = vs1->x + vs2->x;
    vd->y = vs1->y + vs2->y;
    vd->z = vs1->z + vs2->z;
}

/*
================
nlSubVector3op

vd = vs1 - vs2
================
*/
void nlSubVector3op(NLvector *vd, NLvector *vs1, NLvector *vs2)
{
    vd->x = vs1->x - vs2->x;
    vd->y = vs1->y - vs2->y;
    vd->z = vs1->z - vs2->z;
}

/*
================
nlGetAverageVector

vd = a1 * v1 + a2 * v2
================
*/
void nlGetAverageVector(NLvector *v1, NLvector *v2, NLfloat a1, NLfloat a2, NLvector *vd)
{
    vd->x = a1 * v1->x + a2 * v2->x;
    vd->y = a1 * v1->y + a2 * v2->y;
    vd->z = a1 * v1->z + a2 * v2->z;
}

/*
================
nlScalor

The length of a vector.
================
*/
NLfloat nlScalor(NLvector *v)
{
    return nlSqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

/*
================
nlScalor2

The square of the length.
================
*/
NLfloat nlScalor2(NLvector *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/*
================
nlUnitVector

Gives v the length 1, unless it is 0. Returns the length that it had.
================
*/
NLfloat nlUnitVector(NLvector *v)
{
    float len;

    len = nlSqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    if (len == 0.0f) {
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
    } else {
        v->x = v->x / len;
        v->y = v->y / len;
        v->z = v->z / len;
    }

    return len;
}

/*
================
nlUnitVectorsd

As nlUnitVector, with the result in d.
================
*/
NLfloat nlUnitVectorsd(NLvector *s, NLvector *d)
{
    float len;

    len = nlSqrt(s->x * s->x + s->y * s->y + s->z * s->z);

    if (len == 0.0f) {
        d->x = 0.0f;
        d->y = 0.0f;
        d->z = 0.0f;
    } else {
        d->x = s->x / len;
        d->y = s->y / len;
        d->z = s->z / len;
    }

    return len;
}

/*
================
nlScaleVector

vd = vs * sc
================
*/
void nlScaleVector(NLvector *vd, NLvector *vs, NLfloat sc)
{
    vd->x = vs->x * sc;
    vd->y = vs->y * sc;
    vd->z = vs->z * sc;
}

/*
================
nlScaleUnitVector

Gives vd the direction of vs and the length sc. Returns the length of vs, which must not be 0.
================
*/
NLfloat nlScaleUnitVector(NLvector *vd, NLvector *vs, NLfloat sc)
{
    float len;

    len = nlSqrt(vs->x * vs->x + vs->y * vs->y + vs->z * vs->z);
    vd->x = vs->x * sc / len;
    vd->y = vs->y * sc / len;
    vd->z = vs->z * sc / len;
    return len;
}

/*
================
nlVoidUnitVector

Gives v the length 1. It must not be 0.
================
*/
void nlVoidUnitVector(NLvector *v)
{
    float len;

    len = nlSqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x /= len;
    v->y /= len;
    v->z /= len;
}

/*
================
nlInnerProduct
================
*/
NLfloat nlInnerProduct(NLvector *v1, NLvector *v2)
{
    return v1->x * v2->x + v1->y * v2->y + v1->z * v2->z;
}

/*
================
nlOuterProduct

op may be one of the two.
================
*/
void nlOuterProduct(NLvector *v1, NLvector *v2, NLvector *op)
{
    NLvector op2;

    op2.x = v1->y * v2->z - v2->y * v1->z;
    op2.y = v2->x * v1->z - v1->x * v2->z;
    op2.z = v1->x * v2->y - v2->x * v1->y;
    *op = op2;
}

/*
================
nlOuterProductLength

The length of the outer product: the lengths of both and the sine of the angle between them, multiplied.
================
*/
NLfloat nlOuterProductLength(NLvector *v1, NLvector *v2)
{
    NLvector v;

    v.x = v1->y * v2->z - v2->y * v1->z;
    v.y = v2->x * v1->z - v1->x * v2->z;
    v.z = v1->x * v2->y - v2->x * v1->y;
    return nlSqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

/*
================
nlUnitNormalVectorCW

The normal of a triangle, (p1 - p0) x (p2 - p1), with the length 1. Returns 0 if the corners lie in one line.
================
*/
Bool nlUnitNormalVectorCW(NLpoint3 *p0, NLpoint3 *p1, NLpoint3 *p2, NLvector *n)
{
    sVec3 v1;
    sVec3 v2;

    Vec3_Sub(&v1, (sVec3 *) p1, (sVec3 *) p0);
    Vec3_Sub(&v2, (sVec3 *) p2, (sVec3 *) p1);
    nlOuterProduct((NLvector *) &v1, (NLvector *) &v2, n);

    // BUG: the sum is 0 for some directions, too
    if (n->x + n->y + n->z == 0.0f) {
        return 0;
    }

    Vec3_Normalise((sVec3 *) n);
    return 1;
}

/*
================
nlUnitNormalVectorCCW

The same, but it points to the other side.
================
*/
Bool nlUnitNormalVectorCCW(NLpoint3 *p0, NLpoint3 *p1, NLpoint3 *p2, NLvector *n)
{
    sVec3 v1;
    sVec3 v2;

    Vec3_Sub(&v1, (sVec3 *) p1, (sVec3 *) p0);
    Vec3_Sub(&v2, (sVec3 *) p2, (sVec3 *) p1);
    nlOuterProduct((NLvector *) &v2, (NLvector *) &v1, n);

    // BUG: the sum is 0 for some directions, too
    if (n->x + n->y + n->z == 0.0f) {
        return 0;
    }

    Vec3_Normalise((sVec3 *) n);
    return 1;
}
