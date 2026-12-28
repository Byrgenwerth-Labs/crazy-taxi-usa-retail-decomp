// pack_jin.c -- small mathematics of the arcade version: rotations as two axes, shadows on slopes, values that follow an aim

#include "common.h"

const NLpoint3 ZERO_POINT = { 0.0f };
const NL_ANGLE ZERO_ANGLE = { 0 };
const RotateVector UNIT_ROTATEVECTOR = { { 0.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
const NLvector Exp = { 1.0f, 0.0f, 0.0f };
const NLvector Exm = { -1.0f, 0.0f, 0.0f };
const NLvector Eyp = { 0.0f, 1.0f, 0.0f };
const NLvector Eym = { 0.0f, -1.0f, 0.0f };
const NLvector Ezp = { 0.0f, 0.0f, 1.0f };
const NLvector Ezm = { 0.0f, 0.0f, -1.0f };

/*
================
GetAng4Mat

The three angles of the current matrix's rotation. The current matrix is lost.
================
*/
void GetAng4Mat(NL_ANGLE *ang)
{
    NLmatrix *mat;
    NLvector vec;

    mat = nlGetMatrix(NULL);
    ang->y = nlArcTan2(mat->f[8], mat->f[10]);
    ang->x = -nlArcTan2(mat->f[9], nlSqrt(mat->f[8] * mat->f[8] + mat->f[10] * mat->f[10]));

    vec = *(NLvector *) &mat->f[0];
    nlUnitMatrix();
    nlRotateAX(-ang->x);
    nlRotateAY(-ang->y);
    nlCalcVector(&vec, &vec);
    ang->z = nlArcTan2(vec.y, vec.x);
}

/*
================
MultiRot4Vec

Turns the current matrix so that its z axis points along rv->vz and its y axis along rv->vy.
================
*/
void MultiRot4Vec(RotateVector *rv)
{
    static NLmatrix mat =
            { { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f } };
    NLvector *vec;

    vec = (NLvector *) &mat.f[0];
    nlOuterProduct(&rv->vy, &rv->vz, vec);
    vec = (NLvector *) &mat.f[4];
    *vec = rv->vy;
    vec = (NLvector *) &mat.f[8];
    *vec = rv->vz;
    nlMultiMatrix(&mat);
}

/*
================
GetRotVec

The z axis and the y axis of the current matrix.
================
*/
void GetRotVec(RotateVector *rv)
{
    NLmatrix *mat;

    mat = nlGetMatrix(NULL);
    rv->vz = *(NLvector *) &mat->f[8];
    rv->vy = *(NLvector *) &mat->f[4];
}

/*
================
GetRotVec4Ang

The z axis and the y axis of what is turned by the three angles. The current matrix stays as it is.
================
*/
void GetRotVec4Ang(RotateVector *rv, Angle ax, Angle ay, Angle az)
{
    nlPushUnitMatrix();
    nlRotateAY(ay);
    nlRotateAX(ax);
    nlRotateAZ(az);
    GetRotVec(rv);
    nlPopMatrix(1);
}

/*
================
CalcShadow4Normal

The direction, down the slope of a plane with this normal, along which a flat shadow is stretched, and how far, as the length of vec. On level ground
it is the x axis.
================
*/
void CalcShadow4Normal(NLvector *vec, NLvector *normal)
{
    if (normal->y > 0.999999f) {
        vec->z = vec->y = 0.0f;
        vec->x = 1.0f;
    } else {
        Float inv = 1.0f / normal->y;

        vec->x = normal->x;
        vec->z = normal->z;
        vec->y = -(normal->x * normal->x + normal->z * normal->z) * inv;
        nlScaleUnitVector(vec, vec, inv);
    }
}

/*
================
CalcShadow2Matrix

Changes the current matrix so that a flat shadow lies on the slope that CalcShadow4Normal has given.
================
*/
void CalcShadow2Matrix(NLvector *vec)
{
    NLmatrix *mat;
    NLvector v;

    mat = nlGetMatrix(NULL);
    *(NLvector *) &mat->f[0] = *vec;
    v.x = -vec->z;
    v.z = vec->x;
    v.y = 0.0f;
    nlVoidUnitVector(&v);
    *(NLvector *) &mat->f[8] = v;
    nlLoadMatrix(NULL);
    nlSetScaleFactor(nlScalor(vec));
}

/*
================
CalcHomingVector

Lets hv->vec follow hv->aim for one frame.
================
*/
void CalcHomingVector(HomingVector *hv)
{
    NLvector v;

    nlSubVector3op(&v, &hv->aim, &hv->vec);
    nlGetAverageVector(&hv->d, &v, hv->i, hv->s, &hv->d);
    nlAddVector(&hv->vec, &hv->d);
}

/*
================
CalcHomingAngle

Lets the angles ha->ang follow ha->aim for one frame. They go the shorter way round because the difference is cut to 16 bits; the tests behind that
never hold.
================
*/
void CalcHomingAngle(HomingAngle *ha)
{
    Sint16 a;

    a = ha->aim.x - ha->ang.x;
    if (a + 0x8000 < a) {
        a = -a;
    }
    ha->d.x = ha->d.x * ha->i + a * ha->s;
    ha->ang.x = ha->ang.x + ha->d.x & 0xFFFF;

    a = ha->aim.y - ha->ang.y;
    if (a + 0x8000 < a) {
        a = -a;
    }
    ha->d.y = ha->d.y * ha->i + a * ha->s;
    ha->ang.y = ha->ang.y + ha->d.y & 0xFFFF;

    a = ha->aim.z - ha->ang.z;
    if (a + 0x8000 < a) {
        a = -a;
    }
    ha->d.z = ha->d.z * ha->i + a * ha->s;
    ha->ang.z = ha->ang.z + ha->d.z & 0xFFFF;
}

/*
================
InitHomingVector

Sets hv to vec, at rest there. A caller that wants it to follow its aim slowly changes s and i.
================
*/
void InitHomingVector(HomingVector *hv, NLvector *vec)
{
    hv->vec = hv->aim = *vec;
    hv->d = ZERO_POINT;
    hv->s = 1.0f;
    hv->i = 0.0f;
}

/*
================
InitHomingAngle

As InitHomingVector, for three angles.
================
*/
void InitHomingAngle(HomingAngle *ha, NL_ANGLE *ang)
{
    ha->ang = ha->aim = *ang;
    ha->d = ZERO_ANGLE;
    ha->s = 1.0f;
    ha->i = 0.0f;
}
