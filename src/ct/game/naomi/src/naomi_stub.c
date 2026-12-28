// naomi_stub.c -- the graphics library of the Naomi board (nl), over the PlayStation 2's renderer
//
// The functions without a word of explanation do nothing here: the renderer has other ways for it, or none.

#include "common.h"
#include "mathtrig.h"
#include "vecmat.h"

sMat33 gFixMat = { 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f };
Sint32 nlli_transl_line[4];

/*
================
nlObjPutUseViewMatrix

Draws an object. The current matrix is the way from the object into the world: the view matrix isn't in it. objname is the object's number, though it
is declared as a pointer.
================
*/
NLvoid nlObjPutUseViewMatrix(NLint *objname)
{
    static u32 frame = 0xFFFFFFFF;
    u32 obj = (u32) objname;
    sRdrVUShape *pShape;
    sMat33 mat;                                             // unused in the original as well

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

    Rdr_VUStripShape((sRdrVUStripShape *) pShape, &gCamera);
}

/*
================
nlObjPutMvClosedVolumeUseViewMatrix

As nlObjPutUseViewMatrix, for a closed volume that isn't drawn itself: what is in it lies in the shadow.
================
*/
NLvoid nlObjPutMvClosedVolumeUseViewMatrix(int *objname)
{
    sRdrVUShape *pShape;
    sMat33 mat;                                             // unused in the original as well

    pShape = gPs2_Obj[(u32) objname].pShape;

    MAT33_FROM_NL_FLIP_Z(pShape->mat, XMTRX);
    pShape->pos.x = XMTRX->f[12];
    pShape->pos.y = XMTRX->f[13];
    pShape->pos.z = -XMTRX->f[14];

    Rdr_ShadowAddDyn((sRdrVUStripShape *) pShape);
}

/*
================
nlObjPutUseViewMatrixTrnsl

The same. trs, how much one should see through the object, isn't used here.
================
*/
NLvoid nlObjPutUseViewMatrixTrnsl(NLint *objname, NLfloat trs)
{
    static u32 frame = 0xFFFFFFFF;
    u32 obj = (u32) objname;
    sRdrVUShape *pShape;
    sMat33 mat;                                             // unused in the original as well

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

    Rdr_VUStripShape((sRdrVUStripShape *) pShape, &gCamera);
}

/*
================
nlObjPut

Draws an object. The current matrix is the way from the object to the camera. The renderer wants the way into the world, so the view matrix is
taken out of it again.
================
*/
NLvoid nlObjPut(NLint *objname)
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

    Rdr_VUStripShape((sRdrVUStripShape *) pShape, &gCamera);
}

/*
================
nlObjPutArrow

Draws the target arrow at (x, y, z) as seen from the camera, turned as the current matrix says. ang and scale aren't used
================
*/
NLvoid nlObjPutArrow(NLint *objname, NLfloat x, NLfloat y, NLfloat z, int ang, NLfloat scale)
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

    Rdr_VUStripShape((sRdrVUStripShape *) pShape, &gCamera);
}

/*
================
nlObjPutRemoveScale

As nlObjPut, for an object that the current matrix makes scale times as large: the renderer takes that out where it works out the light.
================
*/
NLvoid nlObjPutRemoveScale(NLint *objname, float scale)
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

    Rdr_VUStripShapeRemoveScale((sRdrVUStripShape *) pShape, &gCamera, scale);
}

/*
================
nlObjPutTrnsl

The same. trs isn't used here.
================
*/
NLvoid nlObjPutTrnsl(NLint *objname, NLfloat trs)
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

    Rdr_VUStripShape((sRdrVUStripShape *) pShape, &gCamera);
}

/*
================
nlObjPutSetLightDirectionV
================
*/
NLvoid nlObjPutSetLightDirectionV(NLvector *lv)
{
    gRdr.light.x = lv->x;
    gRdr.light.y = lv->y;
    gRdr.light.z = -lv->z;
}

/*
================
nlObjPutSetLightDirectionF
================
*/
NLvoid nlObjPutSetLightDirectionF(NLfloat x, NLfloat y, NLfloat z)
{
    gRdr.light.x = x;
    gRdr.light.y = y;
    gRdr.light.z = -z;
}

NLsint32 g_X = 0;
NLsint32 g_Y = 0;

/*
================
nlLocate

Where nlPrintf writes, in letters and lines of 16 points
================
*/
NLvoid nlLocate(NLsint32 x, NLsint32 y)
{
    float fy;                                               // our name
    float scale;                                            // our name

    g_X = x * 16;
    fy = y * 16;
    scale = gRdr.drawHt / 480.0f;
    g_Y = fy * scale;
}

/*
================
nlPrintColor

The colour for nlPrintf.
================
*/
NLvoid nlPrintColor(NLuint32 c)
{
    gFntCtrl.colour = c;
}

/*
================
nlPrintf

Writes a text at the place of nlLocate.
================
*/
int nlPrintf(char *fmt, ...)
{
    char str[512];                                          // unused in the original as well

    // BUG: the values that belong into the text aren't passed on
    return Rdr_FntPrintf(&gFntCtrl, g_X, g_Y, fmt);
}

/*
================
nlPrnIndentOn
================
*/
NLvoid nlPrnIndentOn(void)
{
}

/*
================
nlSetFontSize
================
*/
NLvoid nlSetFontSize(NLsint32 xs, NLsint32 ys)
{
}

/*
================
nlInitPrint
================
*/
NLvoid nlInitPrint(void)
{
}

/*
================
nlProjectScreen3D

The point src as the camera sees it. The way from there onto the screen, after which the function is named, isn't done here.
================
*/
NLvoid nlProjectScreen3D(NLpoint3 *src, NLpoint3 *dst)
{
    nlPushMatrix(&nl_modelviewMatrix);
    nlCalcPoint(src, dst);
    nlPopMatrix(1);
}

/*
================
nlMakeModelViewMatrix

Keeps the current matrix together with the view matrix, for nlProjectScreen3D.
================
*/
NLvoid nlMakeModelViewMatrix(void)
{
    nlPushMatrix(nlMatrixStack[MATRIX_VIEW].MatrixPtr);
    nlMultiPushedMatrix();
    nlGetMatrix(&nl_modelviewMatrix);
    nlPopMatrix(1);
}

/*
================
nlPerspective

How wide the camera sees. The other arguments aren't used here.
================
*/
NLvoid nlPerspective(NLangle fovy, NLfloat aspect, NLfloat znear, NLfloat zfar)
{
    Rdr_SetupCameraAngle(&gCamera, fovy & 0xffff);
}

/*
================
nlFastScreenPoint
================
*/
NLvoid nlFastScreenPoint(NLpoint3 *s, NLpoint3 *d)
{
}

/*
================
nlPerspectiveX

Sets the camera's angle of view. fovx is the angle from side to side
================
*/
NLvoid nlPerspectiveX(NLangle fovx, NLfloat aspect, NLfloat znear, NLfloat zfar)
{
    Rdr_SetupCameraAngle(&gCamera, fovx / aspect);
}

/*
================
nlSetScaleFactor
================
*/
NLvoid nlSetScaleFactor(NLfloat s)
{
}

/*
================
nlMakeFastModelProjectMatrixVM
================
*/
NLvoid nlMakeFastModelProjectMatrixVM(void)
{
}

f32 gObjFadeColorFinalR = 0.0f;
f32 gObjFadeColorFinalG = 0.0f;
f32 gObjFadeColorFinalB = 0.0f;
f32 gObjFadeColorR = 0.0f;
f32 gObjFadeColorG = 0.0f;
f32 gObjFadeColorB = 0.0f;
f32 gObjFadeColorBaseR = 0.0f;
f32 gObjFadeColorBaseG = 0.0f;
f32 gObjFadeColorBaseB = 0.0f;
f32 gObjFadeOffsetR = 0.0f;
f32 gObjFadeOffsetG = 0.0f;
f32 gObjFadeOffsetB = 0.0f;

/*
================
nlObjPutSetFadeColor

The colour for the objects, as it is. The next two functions mix it instead.
================
*/
NLvoid nlObjPutSetFadeColor(NLfloat r, NLfloat g, NLfloat b)
{
    gObjFadeColorFinalR = r;
    gObjFadeColorFinalG = g;
    gObjFadeColorFinalB = b;
}

/*
================
nlObjPutSetFadeColorBase

The colour that gObjFadeColorR, G and B are mixed with, as far as nlObjPutSetFadeColorOffset says.
================
*/
NLvoid nlObjPutSetFadeColorBase(NLfloat r, NLfloat g, NLfloat b)
{
    gObjFadeColorBaseR = r;
    gObjFadeColorBaseG = g;
    gObjFadeColorBaseB = b;

    gObjFadeColorFinalR = gObjFadeColorR * (1.0f - gObjFadeOffsetR) + r * gObjFadeOffsetR;
    gObjFadeColorFinalG = gObjFadeColorG * (1.0f - gObjFadeOffsetG) + g * gObjFadeOffsetG;
    gObjFadeColorFinalB = gObjFadeColorB * (1.0f - gObjFadeOffsetB) + b * gObjFadeOffsetB;
}

/*
================
nlObjPutSetFadeColorBaseNoOffset

Sets the colour as it is, whatever nlObjPutSetFadeColorOffset says
================
*/
NLvoid nlObjPutSetFadeColorBaseNoOffset(NLfloat r, NLfloat g, NLfloat b)
{
    gObjFadeColorFinalR = gObjFadeColorBaseR = r;
    gObjFadeColorFinalG = gObjFadeColorBaseG = g;
    gObjFadeColorFinalB = gObjFadeColorBaseB = b;
}

/*
================
nlObjPutSetFadeColorOffset

How much of the colour of nlObjPutSetFadeColorBase is mixed in, from 0 to 1.
================
*/
NLvoid nlObjPutSetFadeColorOffset(NLfloat r, NLfloat g, NLfloat b)
{
    gObjFadeOffsetR = r;
    gObjFadeOffsetG = g;
    gObjFadeOffsetB = b;
    gObjFadeColorFinalR = gObjFadeColorR * (1.0f - r) + gObjFadeColorBaseR * r;
    gObjFadeColorFinalG = gObjFadeColorG * (1.0f - g) + gObjFadeColorBaseG * g;
    gObjFadeColorFinalB = gObjFadeColorB * (1.0f - b) + gObjFadeColorBaseB * b;
}

/*
================
nlObjPutInit
================
*/
NLvoid nlObjPutInit(void)
{
}

/*
================
nlObjPutCheapEnvMap
================
*/
NLvoid nlObjPutCheapEnvMap(NLint *objname)
{
}

/*
================
nlObjPutSetGlobalAmbience
================
*/
NLvoid nlObjPutSetGlobalAmbience(NLfloat gamb)
{
}

/*
================
nlObjPutSetVtxColorMode
================
*/
NLvoid nlObjPutSetVtxColorMode(NLint type)
{
}

/*
================
nlObjPutMvInit
================
*/
NLvoid nlObjPutMvInit(NLint intensity)
{
}

/*
================
nlObjPutMvSetClosingMode
================
*/
NLvoid nlObjPutMvSetClosingMode(NLint closingmode)
{
}

void *_ISTACK_END = NULL;

/*
================
nlInitInterruptDC
================
*/
void nlInitInterruptDC(void)
{
}

/*
================
nlSetIntrFunction
================
*/
Sint32 nlSetIntrFunction(Sint32 code, Sint32 (*func)())
{
    return 0;
}

/*
================
nlSetIntrStack
================
*/
void nlSetIntrStack(void *addr)
{
}

/*
================
nlWaitVSync

Does what the game wants done after each picture. The waiting itself isn't here.
================
*/
void nlWaitVSync(void)
{
    TaxiBlankInterrupt();
}

/*
================
nlSetBackColor

The colour behind everything, 0xRRGGBB. There are three, but only the first is used here.
================
*/
NLvoid nlSetBackColor(NLuint32 col1, NLuint32 col2, NLuint32 col3)
{
    Rdr_SetBkColour((col1 >> 16) & 0xFF, (col1 >> 8) & 0xFF, col1 & 0xFF);
}

/*
================
nlInitLibraryDC
================
*/
NLvoid nlInitLibraryDC(NLint tvmode, NLint fbmode, NLint vwait)
{
}

/*
================
nlExitSystem
================
*/
NLvoid nlExitSystem(void)
{
}

/*
================
nlSetFogColor
================
*/
void nlSetFogColor(Uint32 argb)
{
}

/*
================
nlSetFogVertexColor
================
*/
void nlSetFogVertexColor(Uint32 argb)
{
}

/*
================
nlSetFogTable
================
*/
void nlSetFogTable(Float *tbl)
{
}

/*
================
nlSetBorderColor
================
*/
NLvoid nlSetBorderColor(NLuint32 rgb)
{
}

/*
================
nlSysSetTextureSize
================
*/
void nlSysSetTextureSize(NLint tex_size)
{
}

/*
================
nlSysUseLatency2V
================
*/
void nlSysUseLatency2V(void)
{
}

/*
================
nlSysSetDirectListTypeLatency2V
================
*/
void nlSysSetDirectListTypeLatency2V(NLint ListType)
{
}

/*
================
nlSysSetVertexBufferBaseAddress
================
*/
void nlSysSetVertexBufferBaseAddress(void *base_address)
{
}

/*
================
nlCreateVertexBuffer
================
*/
NLint nlCreateVertexBuffer(NLint opSz, NLint opMdSz, NLint trSz, NLint trMdSz)
{
    return 0;
}

/*
================
nlSysMetricsInit
================
*/
NLvoid nlSysMetricsInit(void)
{
}

/*
================
nlSysMetricsStart
================
*/
NLvoid nlSysMetricsStart(void)
{
}

/*
================
nlSysMetricsCpuPowerGet
================
*/
NLint nlSysMetricsCpuPowerGet(void)
{
    return 0;
}

/*
================
nlSetPalExtMode
================
*/
NLvoid nlSetPalExtMode(NL_PALEXTHEIGHT height)
{
}

/*
================
nlChangeDisplayMode
================
*/
NLint nlChangeDisplayMode(NLint tvmode, NLint fbmode, NLint vwait)
{
    return 0;
}

/*
================
nlLineBlendFunc
================
*/
NLvoid nlLineBlendFunc(NLuint32 src, NLuint32 dst)
{
}

/*
================
nlLineSetDiv
================
*/
NLvoid nlLineSetDiv(NLfloat div)
{
}

/*
================
nlLineSetThickness
================
*/
NLvoid nlLineSetThickness(NLfloat thickness)
{
}

/*
================
nlSingleLine

Draws a line from v1 to v2 in the colour argb, 0xAARRGGBB. The current matrix is as for nlObjPut. It should return something.
================
*/
int nlSingleLine(NLpoint3 *v1, NLpoint3 *v2, NLuint32 argb)
{
    static u32 frame = 0xFFFFFFFF;
    sMat33 mat;
    sVec3 pos;
    sVec3 line_points[2];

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

    {
        sMat33 m;
        sVec3 v;

        v.x = XMTRX->f[12] - nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[12];
        v.y = XMTRX->f[13] - nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[13];
        v.z = XMTRX->f[14] - nlMatrixStack[MATRIX_VIEW].MatrixPtr->f[14];

        MAT33_FROM_NL(m, nlMatrixStack[MATRIX_VIEW].MatrixPtr);
        Vec3_MulMatTransp(&pos, &v, &m);

        MAT33_FROM_NL_FLIP_Z(m, XMTRX);
        Mat33_Mul(&mat, &m, &gCamera.mat);

        pos.z = -pos.z;
    }

    {
        sVec3 NegZVec;
        u8 a;                                               // our name
        u8 r;                                               // our name
        u8 g;                                               // our name
        u8 b;                                               // our name

        NegZVec.x = v1->x;
        NegZVec.y = v1->y;
        NegZVec.z = -v1->z;
        Vec3_MulMat(&line_points[0], &NegZVec, &mat);
        Vec3_AddEq(&line_points[0], &pos);

        NegZVec.x = v2->x;
        NegZVec.y = v2->y;
        NegZVec.z = -v2->z;
        Vec3_MulMat(&line_points[1], &NegZVec, &mat);
        Vec3_AddEq(&line_points[1], &pos);

        a = (argb & 0xFF000000) >> 24;
        r = (argb & 0x00FF0000) >> 16;
        g = (argb & 0x0000FF00) >> 8;
        b = argb & 0x000000FF;

        Rdr_PrimLine(&line_points[0], &line_points[1], r, g, b, a, r, g, b, a);
    }
}

/*
================
nlMultiLineTrnsl

Draws a list of sLine as thick lines that are added to the picture. The list ends with a number of 0.
================
*/
int nlMultiLineTrnsl(NLuint32 *array)
{
    static u32 frame = 0xFFFFFFFF;
    sMat33 mat;                                             // unused in the original as well
    sVec3 pos;                                              // unused in the original as well
    sLine *pLine = (sLine *) array;
    sVec3 neg_z_vec;                                        // unused in the original as well
    sVec3 point[2];

    Rdr_PrimAdd();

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

    while (pLine->num != 0) {
        u8 a;                                               // our name
        u8 r;                                               // our name
        u8 g;                                               // our name
        u8 b;                                               // our name

        point[0].x = pLine->pos[0].x;
        point[0].y = pLine->pos[0].y;
        point[0].z = -pLine->pos[0].z;

        point[1].x = pLine->pos[1].x;
        point[1].y = pLine->pos[1].y;
        point[1].z = -pLine->pos[1].z;

        a = (pLine->argb & 0xFF000000) >> 24;
        r = (pLine->argb & 0x00FF0000) >> 16;
        g = (pLine->argb & 0x0000FF00) >> 8;
        b = pLine->argb & 0x000000FF;

        Rdr_PrimLineThick(&point[0], &point[1], r, g, b, a, r, g, b, a);

        pLine++;
    }

    Rdr_PrimDefault();
}

/*
================
nlMultiLineUseViewMatrixTrnsl

Draws a line through several points: the array has the number of its parts, the colour 0xAARRGGBB, and then the points, one more than parts, 255 parts
at most. It comes out lighter than the colour says, by 70 in red, green and blue. The matrix is as for nlObjPutUseViewMatrix.
================
*/
int nlMultiLineUseViewMatrixTrnsl(NLuint32 *array)
{
    static u32 frame = 0xFFFFFFFF;
    sMat33 mat;
    sVec3 pos;
    sVec3 line_points[256];
    u32 num_points;
    sVec3 *pVec;
    u32 i;
    u8 r;
    u8 g;
    u8 b;
    u8 a;

    num_points = array[0] + 1;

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

    MAT33_FROM_NL_FLIP_Z(mat, XMTRX);
    pos.x = XMTRX->f[12];
    pos.y = XMTRX->f[13];
    pos.z = -XMTRX->f[14];

    pVec = (sVec3 *) &array[2];

    for (i = 0; i < num_points; i++) {
        sVec3 NegZVec;

        NegZVec.x = pVec->x;
        NegZVec.y = pVec->y;
        NegZVec.z = -pVec->z;
        Vec3_MulMat(&line_points[i], &NegZVec, &mat);
        Vec3_AddEq(&line_points[i], &pos);
        pVec++;
    }

    a = (array[1] & 0xFF000000) >> 24;
    r = (array[1] & 0x00FF0000) >> 16;
    g = (array[1] & 0x0000FF00) >> 8;
    b = array[1] & 0x000000FF;

    r = MIN(r + 70, 255);
    g = MIN(g + 70, 255);
    b = MIN(b + 70, 255);

    for (i = 0; i < num_points - 1; i++) {
        Rdr_PrimLine(&line_points[i], &line_points[i + 1], r, g, b, a, r, g, b, a);
    }
}

/*
================
nlInitPalette
================
*/
NLvoid nlInitPalette(NL_PALETTE_PARAM *pb, NLint np)
{
}

/*
================
nlSetPaletteMode
================
*/
NLvoid nlSetPaletteMode(NLsint32 pmode)
{
}

/*
================
nlSetPaletteData
================
*/
NLvoid nlSetPaletteData(NLint pal, NLvoid *pd, NLint nb)
{
}

/*
================
nlLoadCorePaletteData
================
*/
NLvoid nlLoadCorePaletteData(void)
{
}

/*
================
nlPaletteDirectMode
================
*/
NLvoid nlPaletteDirectMode(NLboolean sw)
{
}

/*
================
nlLoadDummyTexture
================
*/
NLvoid nlLoadDummyTexture(void)
{
}

/*
================
nlSetCommonTextureOffset

Which group of textures the pictures of nlSprPut come from: the number of its first one.
================
*/
NLvoid nlSetCommonTextureOffset(NLsint32 ofs)
{
    gSpriteIndexTop = ofs;
}

/*
================
nlCommonTextureReloadA
================
*/
NLboolean nlCommonTextureReloadA(NLint index, NLuint32 *texture)
{
    return 0;
}

/*
================
nlCommonTextureGetFreeMem
================
*/
NLuint32 nlCommonTextureGetFreeMem(void)
{
    return 0;
}

/*
================
nlInitCommonTexture
================
*/
NLvoid nlInitCommonTexture(NLsint32 *work, NLsint32 nbLoadTex, NLsint32 nbMaxTex)
{
}

/*
================
nlRenderTextureInit
================
*/
NLvoid nlRenderTextureInit(NLsint32 *work, NLint renderTextureIDnum)
{
}

/*
================
nlRenderTextureSet
================
*/
NLint nlRenderTextureSet(NLint renderTextureID, NLint index, NLint width, NLint height)
{
    return 0;
}

/*
================
nlRenderTextureBegin
================
*/
NLvoid nlRenderTextureBegin(NLint renderTextureID)
{
}

/*
================
nlRenderTextureEnd

Lets the renderer keep the picture as a texture at the end of the frame.
================
*/
NLvoid nlRenderTextureEnd(void)
{
    gRdr_RendTex = 1;
}

/*
================
nlObjPutLoadTexture
================
*/
NLint nlObjPutLoadTexture(NLint *objname, NLthd *thdbase)
{
    return 0;
}

/*
================
nlObjPutFreeTexture
================
*/
NLint nlObjPutFreeTexture(int *objname)
{
    return 0;
}

/*
================
nlObjPutLoadTextureGI
================
*/
NLint nlObjPutLoadTextureGI(NLint *objname, NLthd *thdbase)
{
    return 0;
}

/*
================
nlFogTableColor
================
*/
NLvoid nlFogTableColor(NLint argb)
{
}

/*
================
nlFogDensity
================
*/
NLvoid nlFogDensity(NLint density)
{
}

/*
================
nlFogTableSet
================
*/
NLvoid nlFogTableSet(NLfloat *table)
{
}

/*
================
nlFogDensityF
================
*/
NLint nlFogDensityF(NLfloat fdensity)
{
    return 0;
}

/*
================
nlMvSetShadowObjPutPol
================
*/
void nlMvSetShadowObjPutPol(void *p)
{
}

/*
================
nlMvNotShadowObjPutPol
================
*/
void nlMvNotShadowObjPutPol(void *p)
{
}

/*
================
nlDispStripLoadTexture
================
*/
Sint32 nlDispStripLoadTexture(Sint32 index, NLthd *thd)
{
    return 0;
}

/*
================
nlDispStripFreeTexture
================
*/
void nlDispStripFreeTexture(Sint32 index)
{
}

/*
================
kmSetFogDensity
================
*/
void kmSetFogDensity(Uint32 fogDensity)
{
}

/*
================
nlTriPutTextureInit
================
*/
void nlTriPutTextureInit(NLint *databuf, NLint texno, NLthd *thdbase)
{
}

/*
================
nlTriPutSetAttrib
================
*/
void nlTriPutSetAttrib(NLint *databuf, NLint culling, NLint gouraud, NLint specular_counter, NLfloat ambient, NLfloat polygon_transl, NLint use_tex_alpha, NLfloat polygon_R, NLfloat polygon_G, NLfloat polygon_B, NLfloat specular_R, NLfloat specular_G, NLfloat specular_B, NLint flipU, NLint flipV, NLint biliner, NLint triangle, NLint point_num)
{
}

/*
================
nlTriPutSetClipping
================
*/
void nlTriPutSetClipping(NLint *databuf, NLfloat cx, NLfloat cy, NLfloat cz, NLfloat cr)
{
}

/*
================
nlTriPutSetPoint
================
*/
void nlTriPutSetPoint(NLint *databuf, NLint n, NLfloat xp, NLfloat yp, NLfloat zp, NLfloat xn, NLfloat yn, NLfloat zn, NLfloat u, NLfloat v)
{
}

/*
================
nlTriPutSetAttribFaceColor
================
*/
void nlTriPutSetAttribFaceColor(NLint *databuf, NLfloat polygon_R, NLfloat polygon_G, NLfloat polygon_B)
{
}
