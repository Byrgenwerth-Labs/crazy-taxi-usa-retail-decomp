// ps2_objclut.c -- objects that come in several colours: the same shape with another palette
//
// The functions are those of naomi_stub.c with another function of the renderer at the end.

#include "common.h"
#include "mathtrig.h"
#include "vecmat.h"

/*
================
Ps2_ObjPutClut

As nlObjPut, with palette number colourIdx.
================
*/
void Ps2_ObjPutClut(NLint *objname, u32 colourIdx)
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

    Rdr_VUStripShapeClutSwap((sRdrVUStripShape *) pShape, &gCamera, colourIdx);
}

/*
================
Ps2_ObjPutClutUseViewMatrix

As nlObjPutUseViewMatrix, with palette number colourIdx & 31.
================
*/
void Ps2_ObjPutClutUseViewMatrix(NLint *objname, u32 colourIdx)
{
    static u32 frame = 0xFFFFFFFF;
    u32 obj = (u32) objname;
    sRdrVUShape *pShape;

    colourIdx &= 31;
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

    Rdr_VUStripShapeClutSwap((sRdrVUStripShape *) pShape, &gCamera, colourIdx);
}
