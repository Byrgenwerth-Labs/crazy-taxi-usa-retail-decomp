// ps2_objalpha.c -- objects that one can see through
//
// The functions to draw are those of naomi_stub.c with another function of the renderer at the end.

#include "common.h"
#include "mathtrig.h"
#include "vecmat.h"

float gObjDefaultAlpha = 1.0f;
float gObjAlpha = 1.0f;

/*
================
Ps2_SetObjDefaultAlpha

The alpha that Ps2_ResetObjAlpha goes back to, from 0, which can't be seen, to 1.
================
*/
void Ps2_SetObjDefaultAlpha(float alpha)
{
    if (alpha > 1.0f) {
        gObjDefaultAlpha = 1.0f;
    } else if (alpha < 0.0f) {
        gObjDefaultAlpha = 0.0f;
    } else {
        gObjDefaultAlpha = alpha;
    }
}

/*
================
Ps2_SetObjAlpha

The alpha for the objects from here on, from 0 to 1.
================
*/
void Ps2_SetObjAlpha(float alpha)
{
    if (alpha > 1.0f) {
        gObjAlpha = 1.0f;
    } else if (alpha < 0.0f) {
        gObjAlpha = 0.0f;
    } else {
        gObjAlpha = alpha;
    }
}

/*
================
Ps2_ResetObjAlpha
================
*/
void Ps2_ResetObjAlpha(void)
{
    gObjAlpha = gObjDefaultAlpha;
}

/*
================
Ps2_ObjPutAlpha

As nlObjPut, with the alpha of Ps2_SetObjAlpha.
================
*/
void Ps2_ObjPutAlpha(NLint *objname)
{
    static u32 frame = 0xFFFFFFFF;
    u32 obj = (u32) objname;
    sRdrVUShape *pShape;
    sMat33 m;
    sVec3 v;

    if (gUpdateCamera) {
        if (MainMode == 1 && SubMode == 5) {
            MAT33_FROM_NL_FLIP_Z(gCamera.mat, nlMatrixStack[MATRIX_VIEW].MatrixPtr);
            gCamera.pos.x = -nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[12];
            gCamera.pos.y = -nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[13];
            gCamera.pos.z = nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[14];
        } else if (gRdr.frameNumber != frame) {
            Mat33_SetRotZXY(&gCamera.mat, Cam_Angle.x, Cam_Angle.y, Cam_Angle.z);
            MAT33_FLIP_Z(&gCamera.mat);
            gCamera.pos.x = Cam_Pos.x;
            gCamera.pos.y = Cam_Pos.y;
            gCamera.pos.z = -Cam_Pos.z;

            frame = gRdr.frameNumber;
        }
    }

    pShape = gPs2_Obj[obj].pShape;

    v.x = XMTRX->f[12] - nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[12];
    v.y = XMTRX->f[13] - nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[13];
    v.z = XMTRX->f[14] - nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[14];

    MAT33_FROM_NL(m, nlMatrixStack[MATRIX_VIEW].MatrixPtr);
    Vec3_MulMatTransp(&pShape->pos, &v, &m);

    MAT33_FROM_NL_FLIP_Z(m, XMTRX);
    Mat33_Mul(&pShape->mat, &m, &gCamera.mat);

    pShape->pos.z = -pShape->pos.z;

    Rdr_VUStripShapeAlpha((sRdrVUStripShape *) pShape, &gCamera);
}

/*
================
Ps2_ObjPutAlphaArrow

As nlObjPutArrow, with the alpha of Ps2_SetObjAlpha
================
*/
void Ps2_ObjPutAlphaArrow(NLint *objname, NLfloat x, NLfloat y, NLfloat z, int ang, NLfloat scale)
{
    static u32 frame = 0xFFFFFFFF;
    u32 obj = (u32) objname;                                // our name
    sRdrVUShape *pShape;                                    // our name
    sVec3 pos;                                              // our name
    sMat33 m;                                               // our name
    sVec3 v;                                                // our name, the type is a guess; not used

    if (gUpdateCamera) {
        if (MainMode == 1 && SubMode == 5) {
            MAT33_FROM_NL_FLIP_Z(gCamera.mat, nlMatrixStack[MATRIX_VIEW].MatrixPtr);
            gCamera.pos.x = -nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[12];
            gCamera.pos.y = -nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[13];
            gCamera.pos.z = nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[14];
        } else if (gRdr.frameNumber != frame) {
            Mat33_SetRotZXY(&gCamera.mat, Cam_Angle.x, Cam_Angle.y, Cam_Angle.z);
            MAT33_FLIP_Z(&gCamera.mat);
            gCamera.pos.x = Cam_Pos.x;
            gCamera.pos.y = Cam_Pos.y;
            gCamera.pos.z = -Cam_Pos.z;

            frame = gRdr.frameNumber;
        }
    }

    pShape = gPs2_Obj[obj].pShape;

    MAT33_FROM_NL_FLIP_Z(m, XMTRX);
    Mat33_Mul(&pShape->mat, &m, &gCamera.mat);

    pos.x = x;
    pos.y = y;
    pos.z = -z;
    Vec3_MulMat(&pShape->pos, &pos, &gCamera.mat);
    Vec3_AddEq(&pShape->pos, &gCamera.pos);

    Rdr_VUStripShapeAlpha((sRdrVUStripShape *) pShape, &gCamera);
}

/*
================
Ps2_ObjPutAlphaUseViewMatrix

As nlObjPutUseViewMatrix, with the alpha of Ps2_SetObjAlpha.
================
*/
void Ps2_ObjPutAlphaUseViewMatrix(NLint *objname)
{
    static u32 frame = 0xFFFFFFFF;
    u32 obj = (u32) objname;
    sRdrVUShape *pShape;

    if (gUpdateCamera) {
        if (MainMode == 1 && SubMode == 5) {
            MAT33_FROM_NL_FLIP_Z(gCamera.mat, nlMatrixStack[MATRIX_VIEW].MatrixPtr);

            gCamera.pos.x = -nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[12];
            gCamera.pos.y = -nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[13];
            gCamera.pos.z = nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[14];
        } else if (gRdr.frameNumber != frame) {
            Mat33_SetRotZXY(&gCamera.mat, Cam_Angle.x, Cam_Angle.y, Cam_Angle.z);
            MAT33_FLIP_Z(&gCamera.mat);
            gCamera.pos.x = Cam_Pos.x;
            gCamera.pos.y = Cam_Pos.y;
            gCamera.pos.z = -Cam_Pos.z;

            frame = gRdr.frameNumber;
        }
    }

    pShape = gPs2_Obj[obj].pShape;

    MAT33_FROM_NL_FLIP_Z(pShape->mat, XMTRX);

    pShape->pos.x = XMTRX->f[12];
    pShape->pos.y = XMTRX->f[13];
    pShape->pos.z = -XMTRX->f[14];

    Rdr_VUStripShapeAlpha((sRdrVUStripShape *) pShape, &gCamera);
}

/*
================
Ps2_PutSetDownBox

Draws the box on the street where the passenger wants to get out. The object is drawn on the num_points points of box_point.
================
*/
void Ps2_PutSetDownBox(NLint *objname, NLpoint3 *box_point, s32 num_points, f32 r, f32 g, f32 b, f32 a)
{
    static u32 frame = 0xFFFFFFFF;
    u32 obj = (u32) objname;
    sRdrVUShape *pShape;

    if (gUpdateCamera) {
        if (MainMode == 1 && SubMode == 5) {
            MAT33_FROM_NL_FLIP_Z(gCamera.mat, nlMatrixStack[MATRIX_VIEW].MatrixPtr);

            gCamera.pos.x = -nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[12];
            gCamera.pos.y = -nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[13];
            gCamera.pos.z = nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[14];
        } else if (gRdr.frameNumber != frame) {
            Mat33_SetRotZXY(&gCamera.mat, Cam_Angle.x, Cam_Angle.y, Cam_Angle.z);
            MAT33_FLIP_Z(&gCamera.mat);
            gCamera.pos.x = Cam_Pos.x;
            gCamera.pos.y = Cam_Pos.y;
            gCamera.pos.z = -Cam_Pos.z;

            frame = gRdr.frameNumber;
        }
    }

    pShape = gPs2_Obj[obj].pShape;

    MAT33_FROM_NL_FLIP_Z(pShape->mat, XMTRX);

    pShape->pos.x = XMTRX->f[12];
    pShape->pos.y = XMTRX->f[13];
    pShape->pos.z = -XMTRX->f[14];

    Rdr_VUSetDownBox((sRdrVUStripShape *) pShape, &gCamera, (sVec3 *) box_point, num_points, r, g, b, a);
}
