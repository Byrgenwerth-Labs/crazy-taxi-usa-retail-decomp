// nlxmtr.c -- matrices, with the functions of the arcade board's library
//
// A vector is a row and stands in front of the matrix. The functions work on XMTRX, the current matrix. On the arcade board's processor that was the
// second bank of its floating point registers; here it is one of two matrices in fast memory. There is a stack of matrices for each mode.
// XMTRX is the highest matrix of the stack in use and goes back there only when something is put on top of it or the mode changes.

#include "common.h"
#include "vecmat.h"

#define RAD_TO_ANGLE (65536.0f / (2.0f * PI))               // our name

Sint8 nlCurrentMatrixMode;
NLmatrix_stack nlMatrixStack[4];
NLmatrix nlViewMatrices[3];
NLmatrix nlProjectionMatrices[3];
NLmatrix nl_modelviewMatrix;
NLmatrix nl_projectMatrix;
Float nl_projectMatrixWidth;
Float nl_projectMatrixHeight;
NLmatrix ModelStack[17];

/*
================
nlUnitRotation

Empty here. guess: the arcade version took the rotation out of the current matrix, so that a picture faces the camera.
================
*/
void nlUnitRotation(void)
{
}

/*
================
nlLookAtUp

Not written, and not called.
================
*/
void nlLookAtUp(NLvector *eye, NLvector *obj, NLvector *up)
{
}

// both in the scratchpad, the 16 KB of fast memory in the processor
NLmatrix *FloatRegBank = (NLmatrix *) 0x70000800;
NLmatrix *XMTRX = (NLmatrix *) 0x70000840;
u32 FPSCR = 0;
NLvector vecZero = { 0.0f };
NLmatrix IdentityMatrix =
        { { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f } };

// for each row and column of a 4 * 4 matrix the places of the nine numbers that are left without them
u32 CofactorTable[4][4][3][3] = {
    {
        {
            { 5, 6, 7 },
            { 9, 10, 11 },
            { 13, 14, 15 }
        },
        {
            { 4, 6, 7 },
            { 8, 10, 11 },
            { 12, 14, 15 }
        },
        {
            { 4, 5, 7 },
            { 8, 9, 11 },
            { 12, 13, 15 }
        },
        {
            { 4, 5, 6 },
            { 8, 9, 10 },
            { 12, 13, 14 }
        }
    },
    {
        {
            { 1, 2, 3 },
            { 9, 10, 11 },
            { 13, 14, 15 }
        },
        {
            { 0, 2, 3 },
            { 8, 10, 11 },
            { 12, 14, 15 }
        },
        {
            { 0, 1, 3 },
            { 8, 9, 11 },
            { 12, 13, 15 }
        },
        {
            { 0, 1, 2 },
            { 8, 9, 10 },
            { 12, 13, 14 }
        }
    },
    {
        {
            { 1, 2, 3 },
            { 5, 6, 7 },
            { 13, 14, 15 }
        },
        {
            { 0, 2, 3 },
            { 4, 6, 7 },
            { 12, 14, 15 }
        },
        {
            { 0, 1, 3 },
            { 4, 5, 7 },
            { 12, 13, 15 }
        },
        {
            { 0, 1, 2 },
            { 4, 5, 6 },
            { 12, 13, 14 }
        }
    },
    {
        {
            { 1, 2, 3 },
            { 5, 6, 7 },
            { 9, 10, 11 }
        },
        {
            { 0, 2, 3 },
            { 4, 6, 7 },
            { 8, 10, 11 }
        },
        {
            { 0, 1, 3 },
            { 4, 5, 7 },
            { 8, 9, 11 }
        },
        {
            { 0, 1, 2 },
            { 4, 5, 6 },
            { 8, 9, 10 }
        }
    }
};
float CofactorSignTable[4][4] = {
    { 1.0f, -1.0f, 1.0f, -1.0f },
    { -1.0f, 1.0f, -1.0f, 1.0f },
    { 1.0f, -1.0f, 1.0f, -1.0f },
    { -1.0f, 1.0f, -1.0f, 1.0f }
};

/*
================
nlInit

Has to come before everything else in this file.
================
*/
void nlInit(void)
{
    nlInitMatrix(ModelStack, 16);
    FloatRegBank[0] = IdentityMatrix;
    FloatRegBank[1] = IdentityMatrix;
}

/*
================
nlQuit

Nothing to do here.
================
*/
void nlQuit(void)
{
}

/*
================
nlInitMatrix

Sets up all stacks. m is the memory for the n matrices of the model's stack. Returns m.
================
*/
NLmatrix *nlInitMatrix(NLmatrix *m, Sint32 n)
{
    SetupStack(&nlMatrixStack[MATRIX_VIEW], nlViewMatrices, 3);
    SetupStack(&nlMatrixStack[MATRIX_PROJECTION], nlProjectionMatrices, 3);
    SetupStack(&nlMatrixStack[MATRIX_MODEL], m, n);

    nlCurrentMatrixMode = MATRIX_MODEL;
    _quick_odd_mvn(&nlMatrixStack[MATRIX_MODEL], &nlMatrixStack[MATRIX_CURRENT]);
    return m;
}

/*
================
nlMatrixMode

Changes to another stack: mode is MATRIX_MODEL, MATRIX_VIEW or MATRIX_PROJECTION.
================
*/
void nlMatrixMode(int mode)
{
    *nlMatrixStack[MATRIX_CURRENT].MatrixPtr = *XMTRX;
    _quick_odd_mvn(&nlMatrixStack[MATRIX_CURRENT], &nlMatrixStack[nlCurrentMatrixMode]);

    nlCurrentMatrixMode = mode;
    _quick_odd_mvn(&nlMatrixStack[nlCurrentMatrixMode], &nlMatrixStack[MATRIX_CURRENT]);
    *XMTRX = *nlMatrixStack[MATRIX_CURRENT].MatrixPtr;
}

/*
================
nlPushMatrix

Puts the current matrix on the stack in use, and goes on with m, or with a copy of the current one if m is NULL. Returns 0 if the stack is too long
now.
================
*/
Bool nlPushMatrix(NLmatrix *m)
{
    NLmatrix_stack *stack;

    stack = &nlMatrixStack[nlCurrentMatrixMode];
    *stack->MatrixPtr = *XMTRX;
    stack->MatrixPtr++;
    stack->MatrixCount++;

    if (m) {
        *XMTRX = *m;
    }

    return stack->MatrixCount <= stack->MatrixMAX;
}

/*
================
nlPopMatrix

Goes back to the matrix that was the current one n nlPushMatrix ago. Returns 0 if there weren't that many; then it is the lowest one.
================
*/
Bool nlPopMatrix(int n)
{
    NLmatrix_stack *stack;

    stack = &nlMatrixStack[nlCurrentMatrixMode];
    if (n < stack->MatrixCount) {
        stack->MatrixPtr -= n;
        stack->MatrixCount -= n;
        *XMTRX = *stack->MatrixPtr;
        return 1;
    }
    stack->MatrixPtr = stack->MatrixBase;
    stack->MatrixCount = 0;
    *XMTRX = *stack->MatrixPtr;
    return 0;
}

/*
================
nlPushUnitMatrix

As nlPushMatrix, with the unit matrix.
================
*/
Bool nlPushUnitMatrix(void)
{
    NLmatrix_stack *stack;

    stack = &nlMatrixStack[nlCurrentMatrixMode];
    *stack->MatrixPtr = *XMTRX;
    stack->MatrixPtr++;
    stack->MatrixCount++;
    *XMTRX = IdentityMatrix;

    return stack->MatrixCount <= stack->MatrixMAX;
}

/*
================
nlUnitMatrix
================
*/
void nlUnitMatrix(void)
{
    *XMTRX = IdentityMatrix;
}

/*
================
nlClearMatrix

Empties the stack in use and makes the current matrix the unit matrix.
================
*/
void nlClearMatrix(void)
{
    NLmatrix_stack *stack;

    stack = &nlMatrixStack[nlCurrentMatrixMode];
    stack->MatrixPtr = stack->MatrixBase;
    stack->MatrixCount = 0;
    *XMTRX = IdentityMatrix;
}

/*
================
nlDecMatrixPtr

Takes n matrices from the stack in use without loading the one below into XMTRX. Returns 0 if there weren't that many; the stack is empty then.
================
*/
Bool nlDecMatrixPtr(int n)
{
    NLmatrix_stack *stack;

    stack = &nlMatrixStack[nlCurrentMatrixMode];
    if (n < stack->MatrixCount) {
        stack->MatrixCount -= n;
        stack->MatrixPtr = stack->MatrixPtr - n;
        return 1;
    }
    stack->MatrixCount = 0;
    stack->MatrixPtr = stack->MatrixBase;
    return 0;
}

/*
================
nlLoadMatrix

Makes ms the current matrix; nothing happens with NULL.
================
*/
void nlLoadMatrix(NLmatrix *ms)
{
    if (ms) {
        *XMTRX = *ms;
    }
}

/*
================
nlGetMatrix

Copies the current matrix to md, or with NULL to its place on the stack. Returns where it is.
================
*/
NLmatrix *nlGetMatrix(NLmatrix *md)
{
    NLmatrix_stack *stack;

    stack = &nlMatrixStack[nlCurrentMatrixMode];
    if (!md) {
        *stack->MatrixPtr = *XMTRX;
        return stack->MatrixPtr;
    }
    *md = *XMTRX;
    return md;
}

/*
================
nlGetPushedMatrix

Copies the matrix below the current one to md, or with NULL into the current one.
================
*/
void nlGetPushedMatrix(NLmatrix *md)
{
    NLmatrix_stack *stack;

    stack = &nlMatrixStack[nlCurrentMatrixMode];
    if (!md) {
        *XMTRX = stack->MatrixPtr[-1];
        return;
    }
    *md = stack->MatrixPtr[-1];
}

/*
================
nlGetTranslate

Where the current matrix moves the origin to.
================
*/
void nlGetTranslate(NLvector *vd)
{
    *vd = *(NLvector *) &XMTRX->f[12];
}

/*
================
nlAddMatrix

XMTRX += ms
================
*/
void nlAddMatrix(NLmatrix *ms)
{
    XMTRX->f[0] += ms->f[0];
    XMTRX->f[1] += ms->f[1];
    XMTRX->f[2] += ms->f[2];
    XMTRX->f[3] += ms->f[3];
    XMTRX->f[4] += ms->f[4];
    XMTRX->f[5] += ms->f[5];
    XMTRX->f[6] += ms->f[6];
    XMTRX->f[7] += ms->f[7];
    XMTRX->f[8] += ms->f[8];
    XMTRX->f[9] += ms->f[9];
    XMTRX->f[10] += ms->f[10];
    XMTRX->f[11] += ms->f[11];
    XMTRX->f[12] += ms->f[12];
    XMTRX->f[13] += ms->f[13];
    XMTRX->f[14] += ms->f[14];
    XMTRX->f[15] += ms->f[15];
}

/*
================
nlSubMatrix

XMTRX -= ms
================
*/
void nlSubMatrix(NLmatrix *ms)
{
    XMTRX->f[0] -= ms->f[0];
    XMTRX->f[1] -= ms->f[1];
    XMTRX->f[2] -= ms->f[2];
    XMTRX->f[3] -= ms->f[3];
    XMTRX->f[4] -= ms->f[4];
    XMTRX->f[5] -= ms->f[5];
    XMTRX->f[6] -= ms->f[6];
    XMTRX->f[7] -= ms->f[7];
    XMTRX->f[8] -= ms->f[8];
    XMTRX->f[9] -= ms->f[9];
    XMTRX->f[10] -= ms->f[10];
    XMTRX->f[11] -= ms->f[11];
    XMTRX->f[12] -= ms->f[12];
    XMTRX->f[13] -= ms->f[13];
    XMTRX->f[14] -= ms->f[14];
    XMTRX->f[15] -= ms->f[15];
}

/*
================
nlMultiMatrix

XMTRX = ms * XMTRX: what ms does comes first.
================
*/
void nlMultiMatrix(NLmatrix *ms)
{
    NLmatrix temp_m;

    MatrixMultiply(&temp_m, ms, XMTRX);
    ChangeXMTRXBank();
    *XMTRX = temp_m;
}

/*
================
nlMultiMatrixRevOrder

XMTRX = XMTRX * ms: what ms does comes last.
================
*/
void nlMultiMatrixRevOrder(NLmatrix *ms)
{
    NLmatrix temp_m;

    MatrixMultiply(&temp_m, XMTRX, ms);
    *XMTRX = temp_m;
}

/*
================
nlMultiPushedMatrix

XMTRX = the matrix below it on the stack * XMTRX
================
*/
void nlMultiPushedMatrix(void)
{
    NLmatrix_stack *stack;
    NLmatrix temp_m;

    stack = &nlMatrixStack[nlCurrentMatrixMode];
    MatrixMultiply(&temp_m, &stack->MatrixPtr[-1], XMTRX);
    ChangeXMTRXBank();
    *XMTRX = temp_m;
}

/*
================
nlCopyMatrix
================
*/
void nlCopyMatrix(NLmatrix *md, NLmatrix *ms)
{
    *md = *ms;
}

/*
================
nlDetMatrix

The determinant.
================
*/
Float nlDetMatrix(NLmatrix *m)
{
    float det1;
    float det2;
    float det3;

    det1 = GetCofactorDeterminant(m, 0, 0);
    det2 = GetCofactorDeterminant(m, 0, 1);
    det3 = GetCofactorDeterminant(m, 0, 2);
    return m->f[0] * det1 + m->f[1] * det2 + m->f[2] * det3 + m->f[3] * GetCofactorDeterminant(m, 0, 3);
}

/*
================
nlInvertMatrix

Inverts m, or the current matrix if m is NULL. Returns the determinant that it had.
================
*/
NLfloat nlInvertMatrix(NLmatrix *m)
{
    u32 i;
    u32 j;
    NLmatrix m_i;
    float det;

    if (!m) {
        m = XMTRX;
    }

    det = nlDetMatrix(m);

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            m_i.a[j][i] = GetCofactorDeterminant(m, i, j) / det;
        }
    }

    *m = m_i;
    return det;
}

/*
================
nlQuickInvertMatrix

The same for the current matrix. It isn't any quicker here.
================
*/
NLvoid nlQuickInvertMatrix(void)
{
    u32 i;
    u32 j;
    NLmatrix m_i;
    float det;

    det = nlDetMatrix(XMTRX);

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            m_i.a[j][i] = GetCofactorDeterminant(XMTRX, i, j) / det;
        }
    }

    *XMTRX = m_i;
}

/*
================
nlGetNormalCalcMatrix

Makes a matrix for points into one for the normals of a surface: each of the nine numbers is replaced by its cofactor.
================
*/
void nlGetNormalCalcMatrix(NLmatrix *m)
{
    NLmatrix temp_m;

    temp_m.f[0] = m->f[5] * m->f[10] - m->f[6] * m->f[9];
    temp_m.f[1] = -(m->f[4] * m->f[10] - m->f[6] * m->f[8]);
    temp_m.f[2] = m->f[4] * m->f[9] - m->f[5] * m->f[8];

    temp_m.f[4] = -(m->f[1] * m->f[10] - m->f[2] * m->f[9]);
    temp_m.f[5] = m->f[0] * m->f[10] - m->f[2] * m->f[8];
    temp_m.f[6] = -(m->f[0] * m->f[9] - m->f[1] * m->f[8]);

    temp_m.f[8] = m->f[1] * m->f[6] - m->f[2] * m->f[5];
    temp_m.f[9] = -(m->f[0] * m->f[6] - m->f[2] * m->f[4]);
    temp_m.f[10] = m->f[0] * m->f[5] - m->f[1] * m->f[4];

    *(NLvector *) &m->f[0] = *(NLvector *) &temp_m.f[0];
    *(NLvector *) &m->f[4] = *(NLvector *) &temp_m.f[4];
    *(NLvector *) &m->f[8] = *(NLvector *) &temp_m.f[8];
}

/*
================
nlTransposeMatrix

Exchanges rows and columns of the current matrix.
================
*/
void nlTransposeMatrix(void)
{
    u32 i;
    u32 j;
    NLmatrix temp_m;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            temp_m.a[j][i] = XMTRX->a[i][j];
        }
    }

    *XMTRX = temp_m;
}

/*
================
nlLookAt

Turns and moves the current matrix, so that it becomes the view from eye towards obj. angle tilts the picture.
================
*/
void nlLookAt(NLvector *eye, NLvector *obj, Angle angle)
{
    NLvector v;
    float inv_sqrt_xz;
    float inv_sqrt_xyz;

    if (angle) {
        nlRotateAZ(angle);
    }

    v.x = obj->x - eye->x;
    v.y = obj->y - eye->y;
    v.z = obj->z - eye->z;

    inv_sqrt_xz = nlInvertSqrt(v.x * v.x + v.z * v.z);
    inv_sqrt_xyz = nlInvertSqrt(v.x * v.x + v.y * v.y + v.z * v.z);

    nlRotateXSC(-v.y * inv_sqrt_xyz, inv_sqrt_xyz / inv_sqrt_xz);
    nlRotateYSC(v.x * inv_sqrt_xz, -v.z * inv_sqrt_xz);
    nlTranslateNV(eye);
}

/*
================
nlMultiViewMatrix

From the space of the course into that of the camera.
================
*/
void nlMultiViewMatrix(void)
{
    nlMultiMatrixRevOrder(nlMatrixStack[MATRIX_VIEW].MatrixPtr);
}

/*
================
nlPushMultiViewMatrix

Keeps the current matrix on the stack and goes on with a copy that leads to the camera.
================
*/
void nlPushMultiViewMatrix(void)
{
    nlPushMatrix(nlMatrixStack[MATRIX_VIEW].MatrixPtr);
    nlMultiPushedMatrix();
}

/*
================
nlCalcPoint

The point ps with the current matrix. pd may be ps.
================
*/
void nlCalcPoint(NLvector *ps, NLvector *pd)
{
    NLpoint4 temp_p;
    NLpoint4 local_p;

    temp_p.x = ps->x;
    temp_p.y = ps->y;
    temp_p.z = ps->z;
    temp_p.w = 1.0f;
    PointMatrixMultiply(&local_p, &temp_p, XMTRX);
    *pd = *(NLvector *) &local_p;
}

/*
================
nlCalcPoints

Should do nlCalcPoint for n points.
================
*/
void nlCalcPoints(NLpoint3 *ps, NLpoint3 *pd, Sint32 n)
{
    u32 i;

    for (i = 0; i < n; i++) {
        // BUG: this works out the one behind the last, n times: i is meant
        nlCalcPoint(&ps[n], &pd[n]);
    }
}

/*
================
nlCalcVector

Turns the direction vs with the current matrix. vd may be vs.
================
*/
void nlCalcVector(NLvector *vs, NLvector *vd)
{
    NLvector temp_v;

    VectorMatrixMultiply(&temp_v, vs, XMTRX);
    *vd = temp_v;
}

/*
================
nlCalcVectors

Should do nlCalcVector for n vectors.
================
*/
void nlCalcVectors(NLvector *vs, NLvector *vd, Sint32 n)
{
    u32 i;

    for (i = 0; i < n; i++) {
        // BUG: this works out the one behind the last, n times: i is meant
        nlCalcVector(&vs[n], &vd[n]);
    }
}

/*
================
nlCalcPoint4

The point ps with the current matrix, with its fourth number.
================
*/
void nlCalcPoint4(NLpoint3 *ps, NLpoint4 *pd)
{
    NLpoint4 temp_p;

    temp_p.x = ps->x;
    temp_p.y = ps->y;
    temp_p.z = ps->z;
    temp_p.w = 1.0f;
    PointMatrixMultiply(pd, &temp_p, XMTRX);
}

/*
================
nlCalcPoint44

The same for a point that has four numbers already. pd may be ps.
================
*/
void nlCalcPoint44(NLpoint4 *ps, NLpoint4 *pd)
{
    NLpoint4 temp_p;

    PointMatrixMultiply(&temp_p, ps, XMTRX);
    *pd = temp_p;
}

/*
================
nlTranslate

Moves the current matrix, in its own directions.
================
*/
void nlTranslate(float x, float y, float z)
{
    NLpoint4 temp_v;
    NLpoint4 local_v;

    temp_v.x = x;
    temp_v.y = y;
    temp_v.z = z;
    temp_v.w = 1.0f;
    PointMatrixMultiply(&local_v, &temp_v, XMTRX);
    *(NLpoint4 *) &XMTRX->f[12] = local_v;
}

/*
================
nlTranslateV

As nlTranslate.
================
*/
void nlTranslateV(NLvector *v)
{
    NLpoint4 temp_v;
    NLpoint4 local_v;

    temp_v.x = v->x;
    temp_v.y = v->y;
    temp_v.z = v->z;
    temp_v.w = 1.0f;
    PointMatrixMultiply(&local_v, &temp_v, XMTRX);
    *(NLpoint4 *) &XMTRX->f[12] = local_v;
}

/*
================
nlTranslateNV

As nlTranslateV, the other way.
================
*/
void nlTranslateNV(NLvector *v)
{
    NLpoint4 temp_v;
    NLpoint4 local_v;

    temp_v.x = -v->x;
    temp_v.y = -v->y;
    temp_v.z = -v->z;
    temp_v.w = 1.0f;
    PointMatrixMultiply(&local_v, &temp_v, XMTRX);
    *(NLpoint4 *) &XMTRX->f[12] = local_v;
}

/*
================
nlSetTranslate

The opposite of nlGetTranslate: vd is where the current matrix moves the origin to.
================
*/
void nlSetTranslate(NLvector *vd)
{
    *(NLvector *) &XMTRX->f[12] = *vd;
}

/*
================
nlReverseX

Turns the current matrix half around the X axis.
================
*/
void nlReverseX(void)
{
    NegateRow(&XMTRX->f[4]);
    NegateRow(&XMTRX->f[8]);
}

/*
================
nlReverseY

Turns it half around the Y axis.
================
*/
void nlReverseY(void)
{
    NegateRow(&XMTRX->f[0]);
    NegateRow(&XMTRX->f[8]);
}

/*
================
nlReverseZ

Turns it half around the Z axis.
================
*/
void nlReverseZ(void)
{
    NegateRow(&XMTRX->f[0]);
    NegateRow(&XMTRX->f[4]);
}

/*
================
nlReverseXY

Mirrors the current matrix: Z points the other way.
================
*/
void nlReverseXY(void)
{
    NegateRow(&XMTRX->f[8]);
}

/*
================
nlReverseYZ

Mirrors it: X points the other way.
================
*/
void nlReverseYZ(void)
{
    NegateRow(&XMTRX->f[0]);
}

/*
================
nlReverseZX

Mirrors it: Y points the other way.
================
*/
void nlReverseZX(void)
{
    NegateRow(&XMTRX->f[4]);
}

/*
================
nlRotate

Turns the current matrix around v, which can have any length but 0.
================
*/
void nlRotate(NLvector *v, Angle ang)
{
    NLvector temp_v;

    temp_v = *v;
    nlUnitVector(&temp_v);
    nlRotateAxe(&temp_v, ang);
}

/*
================
nlRotateV

Turns the current matrix as v has to turn to point where d points. Both have the length 1. If they point in opposite directions, the turn is a half
one around an axis that is made up of v.
================
*/
void nlRotateV(NLvector *v, NLvector *d)
{
    NLvector temp_v;
    float len_v;
    float v_dot_d;

    nlOuterProduct(v, d, &temp_v);
    len_v = nlUnitVector(&temp_v);
    v_dot_d = nlInnerProduct(v, d);

    if (len_v != 0.0f) {
        nlRotateAxeSC(&temp_v, len_v, v_dot_d);
    } else if (v_dot_d <= 0.0f) {
        temp_v.x = v->y;
        temp_v.y = v->z;
        temp_v.z = v->x;
        nlRotateAxeSC(&temp_v, 0.0f, -1.0f);
    }
}

/*
================
nlRotateAX

Turns the current matrix around the X axis.
================
*/
void nlRotateAX(Angle ang)
{
    float s;
    float c;                                                // our name

    ang += 65536;
    ang %= 65536;

    s = nlSin(ang);
    c = nlCos(ang);

    nlRotateXSC(s, c);
}

/*
================
nlRotateAY

The same around the Y axis.
================
*/
void nlRotateAY(Angle ang)
{
    float s;
    float c;                                                // our name

    ang += 65536;
    ang %= 65536;

    s = nlSin(ang);
    c = nlCos(ang);

    nlRotateYSC(s, c);
}

/*
================
nlRotateAZ

The same around the Z axis.
================
*/
void nlRotateAZ(Angle ang)
{
    float s;
    float c;                                                // our name

    ang += 65536;
    ang %= 65536;

    s = nlSin(ang);
    c = nlCos(ang);

    nlRotateZSC(s, c);
}

/*
================
nlRotateRX

As nlRotateAX, with the angle in radians.
================
*/
void nlRotateRX(Float rad)
{
    float ang = rad * RAD_TO_ANGLE;

    nlRotateAX(ang);
}

/*
================
nlRotateRY

As nlRotateAY, with the angle in radians.
================
*/
void nlRotateRY(Float rad)
{
    float ang = rad * RAD_TO_ANGLE;

    nlRotateAY(ang);
}

/*
================
nlRotateRZ

As nlRotateAZ, with the angle in radians.
================
*/
void nlRotateRZ(Float rad)
{
    float ang = rad * RAD_TO_ANGLE;

    nlRotateAZ(ang);
}

/*
================
nlRotateXSC

Turns the current matrix around the X axis. s and c are the sine and the cosine of the angle.
================
*/
void nlRotateXSC(Float s, Float c)
{
    sceVu0FMATRIX m1;

    memset(m1, 0, sizeof(m1));

    m1[0][0] = 1.0f;
    m1[1][1] = c;
    m1[1][2] = s;
    m1[2][1] = -s;
    m1[2][2] = c;
    m1[3][3] = 1.0f;

    // XMTRX = m1 * XMTRX. Each row of the result is the four rows of XMTRX, multiplied by the four numbers in that row of m1 and added up
    __asm__(
        "lqc2         vf24, 0x00(%0)\n"
        "lqc2         vf25, 0x10(%0)\n"
        "lqc2         vf26, 0x20(%0)\n"
        "lqc2         vf27, 0x30(%0)\n"
        "lqc2         vf28, 0x00(%1)\n"
        "lqc2         vf29, 0x10(%1)\n"
        "lqc2         vf30, 0x20(%1)\n"
        "lqc2         vf31, 0x30(%1)\n"
        "vmulax.xyzw  ACC,  vf28, vf24x\n"                   // first row
        "vmadday.xyzw ACC,  vf29, vf24y\n"
        "vmaddaz.xyzw ACC,  vf30, vf24z\n"
        "vmaddw.xyzw  vf24, vf31, vf24w\n"
        "vmulax.xyzw  ACC,  vf28, vf25x\n"                   // second row
        "vmadday.xyzw ACC,  vf29, vf25y\n"
        "vmaddaz.xyzw ACC,  vf30, vf25z\n"
        "vmaddw.xyzw  vf25, vf31, vf25w\n"
        "vmulax.xyzw  ACC,  vf28, vf26x\n"                   // third row
        "vmadday.xyzw ACC,  vf29, vf26y\n"
        "vmaddaz.xyzw ACC,  vf30, vf26z\n"
        "vmaddw.xyzw  vf26, vf31, vf26w\n"
        "vmulax.xyzw  ACC,  vf28, vf27x\n"                   // fourth row
        "vmadday.xyzw ACC,  vf29, vf27y\n"
        "vmaddaz.xyzw ACC,  vf30, vf27z\n"
        "vmaddw.xyzw  vf27, vf31, vf27w\n"
        "sqc2         vf24, 0x00(%1)\n"
        "sqc2         vf25, 0x10(%1)\n"
        "sqc2         vf26, 0x20(%1)\n"
        "sqc2         vf27, 0x30(%1)\n"
        : : "r" (m1), "r" (XMTRX));
}

/*
================
nlRotateYSC

The same around the Y axis.
================
*/
void nlRotateYSC(Float s, Float c)
{
    sceVu0FMATRIX m1;

    memset(m1, 0, sizeof(m1));

    m1[0][0] = c;
    m1[0][2] = -s;
    m1[1][1] = 1.0f;
    m1[2][0] = s;
    m1[2][2] = c;
    m1[3][3] = 1.0f;

    // XMTRX = m1 * XMTRX. Each row of the result is the four rows of XMTRX, multiplied by the four numbers in that row of m1 and added up
    __asm__(
        "lqc2         vf24, 0x00(%0)\n"
        "lqc2         vf25, 0x10(%0)\n"
        "lqc2         vf26, 0x20(%0)\n"
        "lqc2         vf27, 0x30(%0)\n"
        "lqc2         vf28, 0x00(%1)\n"
        "lqc2         vf29, 0x10(%1)\n"
        "lqc2         vf30, 0x20(%1)\n"
        "lqc2         vf31, 0x30(%1)\n"
        "vmulax.xyzw  ACC,  vf28, vf24x\n"                   // first row
        "vmadday.xyzw ACC,  vf29, vf24y\n"
        "vmaddaz.xyzw ACC,  vf30, vf24z\n"
        "vmaddw.xyzw  vf24, vf31, vf24w\n"
        "vmulax.xyzw  ACC,  vf28, vf25x\n"                   // second row
        "vmadday.xyzw ACC,  vf29, vf25y\n"
        "vmaddaz.xyzw ACC,  vf30, vf25z\n"
        "vmaddw.xyzw  vf25, vf31, vf25w\n"
        "vmulax.xyzw  ACC,  vf28, vf26x\n"                   // third row
        "vmadday.xyzw ACC,  vf29, vf26y\n"
        "vmaddaz.xyzw ACC,  vf30, vf26z\n"
        "vmaddw.xyzw  vf26, vf31, vf26w\n"
        "vmulax.xyzw  ACC,  vf28, vf27x\n"                   // fourth row
        "vmadday.xyzw ACC,  vf29, vf27y\n"
        "vmaddaz.xyzw ACC,  vf30, vf27z\n"
        "vmaddw.xyzw  vf27, vf31, vf27w\n"
        "sqc2         vf24, 0x00(%1)\n"
        "sqc2         vf25, 0x10(%1)\n"
        "sqc2         vf26, 0x20(%1)\n"
        "sqc2         vf27, 0x30(%1)\n"
        : : "r" (m1), "r" (XMTRX));
}

/*
================
nlRotateZSC

The same around the Z axis.
================
*/
void nlRotateZSC(Float s, Float c)
{
    sceVu0FMATRIX m1;

    memset(m1, 0, sizeof(m1));

    m1[0][0] = c;
    m1[0][1] = s;
    m1[1][0] = -s;
    m1[1][1] = c;
    m1[2][2] = 1.0f;
    m1[3][3] = 1.0f;

    // XMTRX = m1 * XMTRX. Each row of the result is the four rows of XMTRX, multiplied by the four numbers in that row of m1 and added up
    __asm__(
        "lqc2         vf24, 0x00(%0)\n"
        "lqc2         vf25, 0x10(%0)\n"
        "lqc2         vf26, 0x20(%0)\n"
        "lqc2         vf27, 0x30(%0)\n"
        "lqc2         vf28, 0x00(%1)\n"
        "lqc2         vf29, 0x10(%1)\n"
        "lqc2         vf30, 0x20(%1)\n"
        "lqc2         vf31, 0x30(%1)\n"
        "vmulax.xyzw  ACC,  vf28, vf24x\n"                   // first row
        "vmadday.xyzw ACC,  vf29, vf24y\n"
        "vmaddaz.xyzw ACC,  vf30, vf24z\n"
        "vmaddw.xyzw  vf24, vf31, vf24w\n"
        "vmulax.xyzw  ACC,  vf28, vf25x\n"                   // second row
        "vmadday.xyzw ACC,  vf29, vf25y\n"
        "vmaddaz.xyzw ACC,  vf30, vf25z\n"
        "vmaddw.xyzw  vf25, vf31, vf25w\n"
        "vmulax.xyzw  ACC,  vf28, vf26x\n"                   // third row
        "vmadday.xyzw ACC,  vf29, vf26y\n"
        "vmaddaz.xyzw ACC,  vf30, vf26z\n"
        "vmaddw.xyzw  vf26, vf31, vf26w\n"
        "vmulax.xyzw  ACC,  vf28, vf27x\n"                   // fourth row
        "vmadday.xyzw ACC,  vf29, vf27y\n"
        "vmaddaz.xyzw ACC,  vf30, vf27z\n"
        "vmaddw.xyzw  vf27, vf31, vf27w\n"
        "sqc2         vf24, 0x00(%1)\n"
        "sqc2         vf25, 0x10(%1)\n"
        "sqc2         vf26, 0x20(%1)\n"
        "sqc2         vf27, 0x30(%1)\n"
        : : "r" (m1), "r" (XMTRX));
}

/*
================
nlRotateAxe

The same around v, which has the length 1.
================
*/
void nlRotateAxe(NLvector *v, Angle ang)
{
    float s;
    float c;                                                // our name

    ang += 65536;
    ang %= 65536;

    s = nlSin(ang);
    c = nlCos(ang);

    nlRotateAxeSC(v, s, c);
}

/*
================
nlRotateAxeSC

The same, with the sine and the cosine of the angle.
================
*/
void nlRotateAxeSC(NLvector *v, float s, float c)
{
    NLmatrix m;
    float a;
    float vx_sqr;
    float vy_sqr;
    float vz_sqr;

    a = 1.0f - c;
    vx_sqr = v->x * v->x;
    vy_sqr = v->y * v->y;
    vz_sqr = v->z * v->z;

    m.f[0] = vx_sqr + c * (1.0f - vx_sqr);
    m.f[1] = s * v->z + a * v->x * v->y;
    m.f[2] = a * v->x * v->z - s * v->y;
    m.f[4] = a * v->x * v->y - s * v->z;
    m.f[5] = vy_sqr + c * (1.0f - vy_sqr);
    m.f[6] = s * v->x + a * v->y * v->z;
    m.f[8] = s * v->y + a * v->x * v->z;
    m.f[9] = a * v->y * v->z - s * v->x;
    m.f[10] = vz_sqr + c * (1.0f - vz_sqr);

    m.f[14] = 0.0f;
    m.f[13] = 0.0f;
    m.f[12] = 0.0f;
    m.f[11] = 0.0f;
    m.f[7] = 0.0f;
    m.f[3] = 0.0f;
    m.f[15] = 1.0f;

    nlMultiMatrix(&m);
}

/*
================
nlScale

Makes everything that the current matrix is used for larger, x, y and z times.
================
*/
void nlScale(Float x, Float y, Float z)
{
    u32 i;
    float *x_row = &XMTRX->f[0];
    float *y_row = &XMTRX->f[4];                            // our name
    float *z_row = &XMTRX->f[8];                            // our name

    for (i = 0; i < 4; i++) {
        x_row[i] *= x;
        y_row[i] *= y;
        z_row[i] *= z;
    }
}

/*
================
nlScaleV

As nlScale.
================
*/
void nlScaleV(NLvector *v)
{
    nlScale(v->x, v->y, v->z);
}

/*
================
ChangeXMTRXBank

Makes the other of the two matrices the current one, as one bit of FPSCR did with the banks of registers on the arcade board's processor.
================
*/
void ChangeXMTRXBank(void)
{
    FPSCR ^= 1;
    XMTRX = &FloatRegBank[~FPSCR & 1];
}

/*
================
SetupStack

An empty stack with the unit matrix, in the memory m, which has room for max matrices.
================
*/
void SetupStack(NLmatrix_stack *m_stack, NLmatrix *m, s16 max)
{
    m_stack->MatrixMAX = max;
    m_stack->MatrixCount = 0;
    m_stack->MatrixPtr = m;
    m_stack->MatrixBase = m;

    nlUnitMatrix();
    nlGetMatrix(m_stack->MatrixPtr);
}

/*
================
_quick_odd_mvn

Copies a stack's pointers and counter.
================
*/
void _quick_odd_mvn(NLmatrix_stack *src_stack, NLmatrix_stack *dst_stack)
{
    *dst_stack = *src_stack;
}

/*
================
MatrixMultiply

md = ms1 * ms2. md may be one of the two.
================
*/
void MatrixMultiply(NLmatrix *md, NLmatrix *ms1, NLmatrix *ms2)
{
    sceVu0FMATRIX mDst;
    sceVu0FMATRIX m1;
    sceVu0FMATRIX m2;

    // the vector unit needs addresses that can be divided by 16
    *(NLmatrix *) m1 = *ms1;
    *(NLmatrix *) m2 = *ms2;

    // mDst = m1 * m2. Each row of the result is the four rows of m2, multiplied by the four numbers in that row of m1 and added up
    __asm__(
        "lqc2         vf24, 0x00(%0)\n"
        "lqc2         vf25, 0x10(%0)\n"
        "lqc2         vf26, 0x20(%0)\n"
        "lqc2         vf27, 0x30(%0)\n"
        "lqc2         vf28, 0x00(%1)\n"
        "lqc2         vf29, 0x10(%1)\n"
        "lqc2         vf30, 0x20(%1)\n"
        "lqc2         vf31, 0x30(%1)\n"
        "vmulax.xyzw  ACC,  vf28, vf24x\n"                   // first row
        "vmadday.xyzw ACC,  vf29, vf24y\n"
        "vmaddaz.xyzw ACC,  vf30, vf24z\n"
        "vmaddw.xyzw  vf24, vf31, vf24w\n"
        "vmulax.xyzw  ACC,  vf28, vf25x\n"                   // second row
        "vmadday.xyzw ACC,  vf29, vf25y\n"
        "vmaddaz.xyzw ACC,  vf30, vf25z\n"
        "vmaddw.xyzw  vf25, vf31, vf25w\n"
        "vmulax.xyzw  ACC,  vf28, vf26x\n"                   // third row
        "vmadday.xyzw ACC,  vf29, vf26y\n"
        "vmaddaz.xyzw ACC,  vf30, vf26z\n"
        "vmaddw.xyzw  vf26, vf31, vf26w\n"
        "vmulax.xyzw  ACC,  vf28, vf27x\n"                   // fourth row
        "vmadday.xyzw ACC,  vf29, vf27y\n"
        "vmaddaz.xyzw ACC,  vf30, vf27z\n"
        "vmaddw.xyzw  vf27, vf31, vf27w\n"
        "sqc2         vf24, 0x00(%2)\n"
        "sqc2         vf25, 0x10(%2)\n"
        "sqc2         vf26, 0x20(%2)\n"
        "sqc2         vf27, 0x30(%2)\n"
        : : "r" (m1), "r" (m2), "r" (mDst));

    *md = *(NLmatrix *) mDst;
}

/*
================
PointMatrixMultiply

pd = ps * ms. pd may be ps.
================
*/
void PointMatrixMultiply(NLpoint4 *pd, NLpoint4 *ps, NLmatrix *ms)
{
    sceVu0FMATRIX mD;
    sceVu0FMATRIX m1;
    sceVu0FMATRIX m2;

    // the vector unit needs addresses that can be divided by 16
    *(NLmatrix *) m2 = *ms;
    m1[0][0] = ps->x;
    m1[0][1] = ps->y;
    m1[0][2] = ps->z;
    m1[0][3] = ps->w;

    // the first row of mD = the first row of m1 * m2: the four rows of m2, multiplied by its four numbers and added up
    __asm__(
        "lqc2         vf24, 0x00(%0)\n"
        "lqc2         vf28, 0x00(%1)\n"
        "lqc2         vf29, 0x10(%1)\n"
        "lqc2         vf30, 0x20(%1)\n"
        "lqc2         vf31, 0x30(%1)\n"
        "vmulax.xyzw  ACC,  vf28, vf24x\n"
        "vmadday.xyzw ACC,  vf29, vf24y\n"
        "vmaddaz.xyzw ACC,  vf30, vf24z\n"
        "vmaddw.xyzw  vf24, vf31, vf24w\n"
        "sqc2         vf24, 0x00(%2)\n"
        : : "r" (m1), "r" (m2), "r" (mD));

    pd->x = mD[0][0];
    pd->y = mD[0][1];
    pd->z = mD[0][2];
    pd->w = mD[0][3];
}

/*
================
VectorMatrixMultiply

vd = vs * ms, without what ms moves. vd must not be vs.
================
*/
void VectorMatrixMultiply(NLvector *vd, NLvector *vs, NLmatrix *ms)
{
    vd->x = vs->x * ms->f[0] + vs->y * ms->f[4] + vs->z * ms->f[8];
    vd->y = vs->x * ms->f[1] + vs->y * ms->f[5] + vs->z * ms->f[9];
    vd->z = vs->x * ms->f[2] + vs->y * ms->f[6] + vs->z * ms->f[10];
}

/*
================
GetCofactorDeterminant

The determinant of m44 without row x and column y, with its sign.
================
*/
float GetCofactorDeterminant(NLmatrix *m44, s32 x, s32 y)
{
    u32 i;
    sMat33 m33;
    float *p_m33;
    u32 *p_ct;

    p_m33 = (float *) &m33;
    p_ct = &CofactorTable[x][y][0][0];

    for (i = 0; i < 9; i++) {
        *p_m33++ = *(m44->f + *p_ct++);
    }

    return CofactorSignTable[x][y] * Mat33_Det(&m33);
}

/*
================
TransposeScaleMatrix44

Exchanges rows and columns of m and multiplies everything by scale.
================
*/
void TransposeScaleMatrix44(NLmatrix *m, float scale)
{
    u32 i;
    u32 j;
    NLmatrix m_ts;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            m_ts.a[i][j] = scale * m->a[j][i];
        }
    }

    *m = m_ts;
}

/*
================
NegateRow

Turns the sign of the four numbers of a row.
================
*/
void NegateRow(float *element)
{
    element[0] = -element[0];
    element[1] = -element[1];
    element[2] = -element[2];
    element[3] = -element[3];
}
