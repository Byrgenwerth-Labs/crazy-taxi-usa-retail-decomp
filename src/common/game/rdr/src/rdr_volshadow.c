// rdr_volshadow.c -- shadows: closed volumes are drawn into the picture's alpha, from the front and from behind, and what is inside gets darker

#include "common.h"
#include "vecmat.h"

void *Res_Load(char *fileName, s32 *pLen, char *typeStr);    // functions.h says why it isn't there

u32 gRdr_NumDynShad;
sRdrShadowDyn gRdr_DynShadows[128];
sRdrShadowShp gRdr_Shadows[256];
int gRdrShadTaxiOn;
u32 gRdrShadTaxiNum;
sRdrVUStripShape *gpRdrTaxiShp;
int gRdrShadWorldOn;
int gNoHighShadows;
u32 vNumShadow;
sShpDist vShadowDist[128];
u128 *pGifTag;
u128 *pGifPackets[2];
int gNumShad;

/*
================
Rdr_ShadowInit

Gets the memory for the packets of two frames
================
*/
void Rdr_ShadowInit(void)
{
    pGifPackets[0] = Mem_Malloc(0x10000, "Shadow Gif Data");
    pGifPackets[1] = Mem_Malloc(0x10000, "Shadow Gif Data");
}

/*
================
Rdr_ShadowLoad

Loads the volumes of the buildings' shadows, for the course of the arcade version (setNum 0) or that of the consoles, and works out where each is.
pData has to have room for the file
================
*/
void Rdr_ShadowLoad(u32 setNum, void *pData)
{
    sRdrShadowShp *pShadowShp;
    u32 lp;

    memset(gRdr_Shadows, 0, sizeof(gRdr_Shadows));

    if (setNum == 0) {
        Res_PureLoadAll(pData, "main\\shadAC.all", NULL);
    } else {
        Res_PureLoadAll(pData, "main\\shadDC.all", NULL);
    }

    pShadowShp = gRdr_Shadows;
    for (lp = 0; lp < ((sResAll *) pData)->numFiles; lp++, pShadowShp++) {
        pShadowShp->shapeName = ((sResAll *) pData)->pFiles[lp].fName;
    }

    for (pShadowShp = gRdr_Shadows; pShadowShp->shapeName; pShadowShp++) {
        pShadowShp->pShape = Res_Load(pShadowShp->shapeName, NULL, "Shadow Shapes");
        Rdr_ShapeConstruct((sRdrVUShape *) pShadowShp->pShape, "");
        Rdr_ShadowGetCentre(&pShadowShp->pos, pShadowShp->pShape);
    }
}

/*
================
Rdr_ShadowStartFrame

Forgets the moving shadows of the frame before
================
*/
void Rdr_ShadowStartFrame(void)
{
    gRdr_NumDynShad = 0;
}

sVec3 cubePoints[] = {
    { 1.0f, -1.0f, -1.0f },
    { -1.0f, 1.0f, -1.0f },
    { 1.0f, 1.0f, -1.0f },
    { -1.0f, -1.0f, -1.0f },
    { -1.0f, -1.0f, 1.0f },
    { 1.0f, -1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
    { -1.0f, 1.0f, 1.0f }
};

int cubeTris[] = {
    3, 1, 2, 2, 0, 3, 4, 5, 6, 6, 7, 4, 3, 0, 5, 5, 4, 3, 0, 2, 6, 6, 5, 0, 2, 1, 7, 7, 6, 2, 1, 3, 4, 4, 7, 1
};

/*
================
QuickTest

A test for the shadows' program: twenty cubes at one place in front of the camera. Nothing calls it
================
*/
void QuickTest(void)
{
    u32 lp;
    u32 lp2;
    sVec3 vec;
    sVec3 offset;                                          // unused in the original
    sRdrVUStripShape shape;
    sRdrVUStripShape *pShape = &shape;
    sRdrPrimTri tri;

    Vec3_Copy(&vec, (sVec3 *) &gCamera.mat.Zx);
    Vec3_Scale(&vec, 10.0f);
    Vec3_Add(&pShape->pos, &gCamera.pos, &vec);
    Vec3_Scale(&vec, 0.5f);
    Mat33_SetIdentity(&pShape->mat);

    pShape->numRGB = 2;
    pShape->aRGB[0].x = 128.0f;
    pShape->aRGB[0].y = 128.0f;
    pShape->aRGB[0].z = 128.0f;
    pShape->aRGB[0].w = 40.0f;
    pShape->aRGB[1].x = 128.0f;
    pShape->aRGB[1].y = 128.0f;
    pShape->aRGB[1].z = 128.0f;
    pShape->aRGB[1].w = 40.0f;

    Rdr_ShapeUploadData(&gRdr.vifStream, pShape, &gCamera);

    for (lp = 0; lp < 36; lp += 3) {
        for (lp2 = 0; lp2 < 20; lp2++) {
            tri.xyzw[0].x = cubePoints[cubeTris[lp]].x;
            tri.xyzw[0].y = cubePoints[cubeTris[lp]].y;
            tri.xyzw[0].z = cubePoints[cubeTris[lp]].z;
            tri.xyzw[0].w = 1.0f;

            tri.xyzw[1].x = cubePoints[cubeTris[lp + 1]].x;
            tri.xyzw[1].y = cubePoints[cubeTris[lp + 1]].y;
            tri.xyzw[1].z = cubePoints[cubeTris[lp + 1]].z;
            tri.xyzw[1].w = 1.0f;

            tri.xyzw[2].x = cubePoints[cubeTris[lp + 2]].x;
            tri.xyzw[2].y = cubePoints[cubeTris[lp + 2]].y;
            tri.xyzw[2].z = cubePoints[cubeTris[lp + 2]].z;
            tri.xyzw[2].w = 1.0f;

            tri.rgba[0] = 0;
            tri.rgba[1] = 0;
            tri.rgba[2] = 0;

            Rdr_PrimSpAddTri(&tri, 0);
        }
    }
}

int gFastShadows = 0;

/*
================
compDist

For qsort: the nearest shadow first
================
*/
int compDist(sShpDist *p1, sShpDist *p2)
{
    return p1->dist - p2->dist;
}

/*
================
Rdr_ShadowEndFrame

Draws all shadows of this frame: those of the buildings near the camera, that of the taxi, and the moving ones, without those high above the camera
when gNoHighShadows is set. A buffer gets marks for them: alpha 40 where the near side of a volume lies in front of what is seen there, and 128
again where its far side does, too. The marks go into the alpha of the picture, which is multiplied by it at the end
================
*/
void Rdr_ShadowEndFrame(void)
{
    sRdrShadowShp *pShadowShp;
    u32 qwc;
    sRdr *pRdr = &gRdr;
    sVec3 distVec;
    u32 lp;
    sVec3 screenPos;
    sRdrVUStripShape *pShape;
    u32 maxVol;
    sRdrVUStripShape shadowShape;

    pGifTag = pGifPackets[pRdr->frameNumber & 1];

    qwc = Rdr_GifShadowState((u64 *) pGifTag);
    Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
    pGifTag += qwc;

    Rdr_AddDmaCallProg(&pRdr->vifStream, Rdr_VUShadowShapeProg, 256, 384);

    vNumShadow = 0;
    for (pShadowShp = gRdr_Shadows; pShadowShp->shapeName; pShadowShp++) {
        vShadowDist[vNumShadow].pShape = pShadowShp->pShape;
        Vec3_Sub(&distVec, &gCamera.pos, &pShadowShp->pos);
        vShadowDist[vNumShadow].dist = sqrtf(Vec3_LenSquared(&distVec));
        vNumShadow++;
    }

    qsort(vShadowDist, vNumShadow, sizeof(sShpDist), compDist);

    qwc = Rdr_GifZWriteOff((u64 *) pGifTag);
    Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
    pGifTag += qwc;

    qwc = Rdr_GifDestAlphaFill((u64 *) pGifTag);
    Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
    pGifTag += qwc;

    Rdr_AddDmaRefDirect(&pRdr->vifStream, &gRdr_FsAA.shadEnv, 9);

    qwc = Rdr_GifDestAlphaFill((u64 *) pGifTag);
    Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
    pGifTag += qwc;

    qwc = Rdr_GifFlushTex((u64 *) pGifTag);
    Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
    pGifTag += qwc;

    // a place in front of the camera, so that a volume counts that only its picture is in
    Vec3_Copy(&screenPos, (sVec3 *) &gCamera.mat.Zx);
    Vec3_Scale(&screenPos, 2.0f);
    Vec3_AddEq(&screenPos, &gCamera.pos);

    if (gFastShadows) {
        for (lp = 0; lp < vNumShadow && vShadowDist[lp].dist <= 2000 && lp < 2; lp++) {
            pShape = vShadowDist[lp].pShape;

            if (Rdr_ShadowCamInVol(pShape, &gCamera.pos) || Rdr_ShadowCamInVol(pShape, &screenPos)) {
                qwc = Rdr_GifDestAlphaFillRect((u64 *) pGifTag);
                Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
                pGifTag += qwc;

                Rdr_Shadow(pShape, &gCamera, 128.0f, 0);
            } else {
                Rdr_Shadow(pShape, &gCamera, 40.0f, 1);
                Rdr_Shadow(pShape, &gCamera, 128.0f, 0);
            }
        }

        Rdr_AddDmaRefDirect(&pRdr->vifStream, &gRdr_FsAA.backEnv, 9);

        qwc = Rdr_GifFlushTex((u64 *) pGifTag);
        Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
        pGifTag += qwc;

        qwc = Rdr_GifCopyShadow((u64 *) pGifTag);
        Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
        pGifTag += qwc;

        Rdr_AddDmaRefDirect(&pRdr->vifStream, &gRdr_FsAA.shadEnv, 9);

        gNumShad = lp;
    } else if (gRdrShadWorldOn) {
        for (lp = 0; lp < vNumShadow; lp++) {
            if (vShadowDist[lp].dist > 2000) {
                break;
            }

            pShape = vShadowDist[lp].pShape;

            if (lp < 3) {
                if (Rdr_ShadowCamInVol(pShape, &gCamera.pos) || Rdr_ShadowCamInVol(pShape, &screenPos)) {
                    qwc = Rdr_GifDestAlphaFillRect((u64 *) pGifTag);
                    Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
                    pGifTag += qwc;

                    Rdr_Shadow(pShape, &gCamera, 128.0f, 0);
                } else {
                    Rdr_Shadow(pShape, &gCamera, 40.0f, 1);
                    Rdr_Shadow(pShape, &gCamera, 128.0f, 0);
                }
            } else {
                Rdr_Shadow(pShape, &gCamera, 40.0f, 1);
                Rdr_Shadow(pShape, &gCamera, 128.0f, 0);
            }

            Rdr_AddDmaRefDirect(&pRdr->vifStream, &gRdr_FsAA.backEnv, 9);

            qwc = Rdr_GifFlushTex((u64 *) pGifTag);
            Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
            pGifTag += qwc;

            qwc = Rdr_GifCopyShadow((u64 *) pGifTag);
            Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
            pGifTag += qwc;

            Rdr_AddDmaRefDirect(&pRdr->vifStream, &gRdr_FsAA.shadEnv, 9);
        }

        gNumShad = lp;
    }

    if (gRdrShadTaxiOn) {
        shadowShape.pos = gpRdrTaxiShp->pos;
        shadowShape.mat = gpRdrTaxiShp->mat;

        shadowShape.numRGB = 2;
        shadowShape.aRGB[0].x = 128.0f;
        shadowShape.aRGB[0].y = 128.0f;
        shadowShape.aRGB[0].z = 128.0f;
        shadowShape.aRGB[0].w = 40.0f;
        shadowShape.aRGB[1].x = 128.0f;
        shadowShape.aRGB[1].y = 128.0f;
        shadowShape.aRGB[1].z = 128.0f;
        shadowShape.aRGB[1].w = 128.0f;

        TSH_ShadowCabInit(gRdrShadTaxiNum, &gCamera.pos, &shadowShape.mat, &shadowShape.pos);

        maxVol = 0;

        Rdr_ShapeUploadData(&gRdr.vifStream, &shadowShape, &gCamera);

        // each call gives the volume of one part of the body
        while (TSH_ShadowCabDraw()) {
            qwc = Rdr_GifShadowState((u64 *) pGifTag);
            Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
            pGifTag += qwc;

            Rdr_PrimSpRender(&gRdr.vifStream);
            Rdr_PrimSpStartChain();

            Rdr_AddDmaRefDirect(&pRdr->vifStream, &gRdr_FsAA.backEnv, 9);

            qwc = Rdr_GifFlushTex((u64 *) pGifTag);
            Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
            pGifTag += qwc;

            qwc = Rdr_GifCopyShadow((u64 *) pGifTag);
            Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
            pGifTag += qwc;

            Rdr_AddDmaRefDirect(&pRdr->vifStream, &gRdr_FsAA.shadEnv, 9);

            maxVol++;
            if (maxVol > 8) {
                break;
            }
        }
    }

    for (lp = 0; lp < gRdr_NumDynShad; lp++) {
        pShape = gRdr_DynShadows[lp].pShape;
        pShape->mat = gRdr_DynShadows[lp].mat;
        pShape->pos = gRdr_DynShadows[lp].pos;

        if (gNoHighShadows && pShape->pos.y - gCamera.pos.y > 2.0f) {
            continue;
        }

        Rdr_Shadow(pShape, &gCamera, 40.0f, 0);
        Rdr_Shadow(pShape, &gCamera, 128.0f, 1);
    }

    Rdr_AddDmaRefDirect(&pRdr->vifStream, &gRdr_FsAA.backEnv, 9);

    qwc = Rdr_GifCopyShadow((u64 *) pGifTag);
    Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
    pGifTag += qwc;

    Rdr_AddDmaRefDirect(&pRdr->vifStream, &gRdr_FsAA.backEnv, 9);

    qwc = Rdr_GifDestAlphaOverlay((u64 *) pGifTag);
    Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
    pGifTag += qwc;

    qwc = Rdr_GifZWriteOn((u64 *) pGifTag);
    Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
    pGifTag += qwc;

    qwc = Rdr_GifFlushTex((u64 *) pGifTag);
    Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
    pGifTag += qwc;

    qwc = Rdr_GifFlush((u64 *) pGifTag);
    Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
    pGifTag += qwc;

    qwc = Rdr_GifDefState((u64 *) pGifTag);
    Rdr_AddDmaRefDirect(&pRdr->vifStream, pGifTag, qwc);
    pGifTag += qwc;

    gRdrTexMan.uploadNum++;                                // the shadow buffer lies where the textures are: all have to be loaded again
}

/*
================
Rdr_ShadowAddDyn

Notes the volume of a moving shadow, with its place and turn at this moment, for Rdr_ShadowEndFrame
================
*/
void Rdr_ShadowAddDyn(sRdrVUStripShape *pShape)
{
    gRdr_DynShadows[gRdr_NumDynShad].pShape = pShape;
    gRdr_DynShadows[gRdr_NumDynShad].pos = pShape->pos;
    gRdr_DynShadows[gRdr_NumDynShad].mat = pShape->mat;
    gRdr_NumDynShad++;
}

/*
================
DrawBox

Puts a wooden box at the place, to see where that is
================
*/
static void DrawBox(sVec3 *pPos)
{
    if (gPs2_Obj[1516].pShape) {                            // OY_wdboxA.shp
        Vec3_Copy(&gPs2_Obj[1516].pShape->pos, pPos);
        Rdr_VUStripShape((sRdrVUStripShape *) gPs2_Obj[1516].pShape, &gCamera);
    }
}

/*
================
Rdr_ShadowDrawCentres

Shows with a box where the volumes of the buildings' shadows are
================
*/
void Rdr_ShadowDrawCentres(void)
{
    sRdrShadowShp *pShadowShp;

    for (pShadowShp = gRdr_Shadows; pShadowShp->shapeName; pShadowShp++) {
        DrawBox(&pShadowShp->pos);
    }
}

/*
================
Rdr_ShadowCamInVol

Returns 1 if the place is inside the volume, which has to be closed and without dents: it lies behind each of the faces. The faces are read from the
packet that draws the volume: strips of triangles, in pieces that each have a tag of 8 bytes in front, which can stand in the middle of a triangle
================
*/
int Rdr_ShadowCamInVol(sRdrVUStripShape *pShape, sVec3 *pPos)
{
    sDmaTag *pDmaTag;
    sVifCode *pVifCode;
    s32 count;
    s32 vifSize;
    u8 *pWithinUpk;
    u8 vertCount;
    sVec3 *pFaceNorm;
    sVec3 *pVert;
    sVec3 vec;

    pDmaTag = (sDmaTag *) pShape->data.pStrip;

    while (1) {
        pVifCode = pDmaTag->vif;
        pWithinUpk = (u8 *) pVifCode;

        while (pVifCode < (sVifCode *) (pDmaTag + pDmaTag->qwc + 1)) {
            pWithinUpk += 8;

            if (pVifCode[1].cmd == VIF_UNPACK_V4_32) {
                vifSize = pVifCode[1].num;
                if (vifSize == 0) {
                    vifSize = 256;
                }
                vifSize *= 16;

                pVifCode = (sVifCode *) ((u8 *) pVifCode + (vifSize + 8));

                count = 0;

                while (count - vifSize < 0) {
                    if (count + sizeof(sRdrVUStrip) < vifSize) {
                        vertCount = pWithinUpk[28];
                    } else {
                        vertCount = pWithinUpk[36];
                    }

                    if (vertCount == 0) {
                        break;
                    }

                    // the third corner's normal and place. Commands can stand in front of them, where the data go on in the next piece
                    if (count + 80 >= (u64) (u32) vifSize) {
                        pFaceNorm = (sVec3 *) (pWithinUpk + 88);
                    } else {
                        pFaceNorm = (sVec3 *) (pWithinUpk + 80);
                    }

                    if (count + 96 >= (u64) (u32) vifSize) {
                        pVert = (sVec3 *) (pWithinUpk + 104);
                    } else {
                        pVert = (sVec3 *) (pWithinUpk + 96);
                    }

                    Vec3_Sub(&vec, pPos, pVert);
                    if (Vec3_Dot(&vec, pFaceNorm) < 0.0f) {
                        return 0;
                    }

                    count += sizeof(sRdrVUStrip) + vertCount * sizeof(sRdrVUStripVert);
                    pWithinUpk += sizeof(sRdrVUStrip) + vertCount * sizeof(sRdrVUStripVert);
                }
            } else {
                break;
            }
        }

        if (pDmaTag->id == DMA_RET) {
            break;
        }
        pDmaTag = pDmaTag + pDmaTag->qwc + 1;
    }

    return 1;
}

/*
================
Rdr_ShadowGetCentre

Works out the middle of a volume, as the average of all corners in the packet that draws it. The pieces are as in Rdr_ShadowCamInVol
================
*/
void Rdr_ShadowGetCentre(sVec3 *pPos, sRdrVUStripShape *pShape)
{
    sDmaTag *pDmaTag;
    sVifCode *pVifCode;
    s32 count;
    s32 vifSize;
    u8 *pWithinUpk;
    u8 vertCount;
    sVec3 *pVert;
    sVec3 vec;
    u32 numVert;
    u32 vlp;

    numVert = 0;
    Vec3_Set(&vec, 0.0f, 0.0f, 0.0f);
    pDmaTag = (sDmaTag *) pShape->data.pStrip;

    while (1) {
        pVifCode = pDmaTag->vif;
        pWithinUpk = (u8 *) pVifCode;

        while (pVifCode < (sVifCode *) (pDmaTag + pDmaTag->qwc + 1)) {
            pWithinUpk += 8;

            if (pVifCode[1].cmd == VIF_UNPACK_V4_32) {
                vifSize = pVifCode[1].num;
                if (vifSize == 0) {
                    vifSize = 256;
                }
                vifSize *= 16;

                pVifCode = (sVifCode *) ((u8 *) pVifCode + (vifSize + 8));

                count = 0;

                while (count - vifSize < 0) {
                    if (count + sizeof(sRdrVUStrip) < vifSize) {
                        vertCount = pWithinUpk[28];
                    } else {
                        vertCount = pWithinUpk[36];
                    }

                    if (vertCount == 0) {
                        break;
                    }

                    for (vlp = 0; vlp < vertCount; vlp++) {
                        if (count + sizeof(sRdrVUStrip) + sizeof(sVec4) + vlp * sizeof(sRdrVUStripVert) < vifSize) {
                            pVert = (sVec3 *) &((sRdrVUStripVert *) (pWithinUpk + sizeof(sRdrVUStrip)))[vlp].xyzw;
                        } else {
                            pVert = (sVec3 *) ((u8 *) &((sRdrVUStripVert *) (pWithinUpk + sizeof(sRdrVUStrip)))[vlp].xyzw + 8);
                        }

                        Vec3_AddEq(&vec, pVert);
                        numVert++;
                    }

                    count += sizeof(sRdrVUStrip) + vertCount * sizeof(sRdrVUStripVert);
                    pWithinUpk += sizeof(sRdrVUStrip) + vertCount * sizeof(sRdrVUStripVert);
                }
            } else {
                break;
            }
        }

        if (pDmaTag->id == DMA_RET) {
            break;
        }
        pDmaTag = pDmaTag + pDmaTag->qwc + 1;
    }

    Vec3_Scale(&vec, 1.0f / (float) numVert);
    Vec3_Copy(pPos, &vec);
}

/*
================
Rdr_ShadowVol

Draws one volume, once from each side. alpha is for the first of the two
================
*/
void Rdr_ShadowVol(sRdrVUStripShape *pShape, sRdrCamera *pCamera, f32 alpha)
{
    char str[10] = "In Volume";

    if (Rdr_ShadowCamInVol(pShape, (sVec3 *) pCamera)) {    // BUG: passes pCamera instead of &pCamera->pos
        Rdr_FntPrintf(&gFntCtrl, 18, 60, str);
    }

    Rdr_Shadow(pShape, pCamera, alpha, 1);
    Rdr_Shadow(pShape, pCamera, 128.0f, 0);
}

/*
================
Rdr_Shadow

Draws one side of a shadow's volume into the shadow buffer, which gets the value alpha there. flipBackFace says which side. What Rdr_TexFixup
changes in the shape's packet is put back at once, because the same shape is drawn several times in one frame
================
*/
void Rdr_Shadow(sRdrVUStripShape *pShape, sRdrCamera *pCamera, f32 alpha, int flipBackFace)
{
    sRdrTexFix *pFixList;
    u32 fixListSize;
    u32 fixlp;
    sRdrItem rdrItem;
    sRdrItem *pItem;
    f32 *pDstF;
    u32 *pDstU32;
    sVec3 vec;
    sVec3 vec2;
    sMat33 mat;
    s32 idx;
    u8 *pShapeData;
    sRdr *pRdr = &gRdr;
    sVec3 light;                                           // unused in the original, and so are the next two
    sVec3 eyeVector;                                       // unused in the original
    sVec3 halfVector;                                      // unused in the original

    idx = pRdr->currShapeData;
    pRdr->currShapeData++;
    if (pRdr->currShapeData >= 640) {
        pRdr->currShapeData = 0;
    }
    pShapeData = &pRdr->pShapeData[idx * pRdr->shapeDataSz];

    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_FlipBackFace - (u8 *) gRdr_StartShapeData];
    pDstU32[0] = flipBackFace;

    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTex - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = gRdr_FsAA.zFBP;
    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTexAlpha - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = gRdr_FsAA.zFBP;

    pDstF = (f32 *) &pShapeData[(u8 *) gRdr_LightVec - (u8 *) gRdr_StartShapeData];
    if (pShape->rdrFlags & 2) {
        pDstF[4] = 0.4f;
        pDstF[5] = 0.4f;
        pDstF[6] = 0.4f;
    } else {
        pDstF[4] = 0.4f;
        pDstF[5] = 0.4f;
        pDstF[6] = 0.4f;
    }

    pShape->aRGB[0].w = alpha;
    memcpy(&pShapeData[(u8 *) gRdr_RGB - (u8 *) gRdr_StartShapeData], pShape->aRGB, pShape->numRGB * sizeof(sVec4));

    pDstF = (f32 *) &pShapeData[(u8 *) gRdr_CameraPosInShp - (u8 *) gRdr_StartShapeData];
    Vec3_Sub(&vec, &pCamera->pos, &pShape->pos);
    Vec3_MulMatTransp((sVec3 *) pDstF, &vec, &pShape->mat);
    pDstF[3] = 0.0f;

    pDstF = (f32 *) &pShapeData[(u8 *) gRdr_DvalVect - (u8 *) gRdr_StartShapeData];
    pDstF[0] = pCamera->dValX;
    pDstF[1] = -pCamera->dValY;

    Mat33_MulTranspRight(&mat, &pShape->mat, &pCamera->mat);
    Vec3_Sub(&vec2, &pShape->pos, &pCamera->pos);
    Vec3_MulMatTransp(&vec, &vec2, &pCamera->mat);

    pDstF = (f32 *) &pShapeData[(u8 *) gRdr_ShapeMatWithCamPos - (u8 *) gRdr_StartShapeData];
    Vec3_Copy((sVec3 *) &pDstF[0], (sVec3 *) &mat.Xx);
    Vec3_Copy((sVec3 *) &pDstF[4], (sVec3 *) &mat.Yx);
    Vec3_Copy((sVec3 *) &pDstF[8], (sVec3 *) &mat.Zx);
    Vec3_Copy((sVec3 *) &pDstF[12], &vec);
    pDstF[15] = 1.0f;

    rdrItem.shapePtr = pShape;
    rdrItem.callProg = Rdr_VUShadowShapeProg;
    rdrItem.refData1 = pShapeData;
    rdrItem.refQwc1 = pRdr->shapeDataSz / 16;
    rdrItem.refUnpackAddr1 = ((u8 *) gRdr_StartShapeData - (u8 *) gRdr_ShapeData) / 16;
    rdrItem.callData2 = pShape->data.pStrip;
    rdrItem.fixListSize = pShape->data.fixListSize;
    rdrItem.pFixList = pShape->data.pFixList;
    rdrItem.numTexPages = pShape->data.texNumPages;
    rdrItem.ppTex = pShape->data.ppTex;
    rdrItem.numTex = pShape->data.numTex;
    rdrItem.callData3 = NULL;

    pItem = &rdrItem;

    Rdr_TexFixup(pItem->pFixList, pItem->fixListSize);

    pFixList = pItem->pFixList;
    fixListSize = pItem->fixListSize;
    for (fixlp = 0; fixlp < fixListSize; fixlp++) {
        u64 *pFixAddr = pFixList[fixlp].pFixup;

        *pFixAddr = pFixList[fixlp].fixVal;
    }

    Rdr_AddDmaRefUnpack(&pRdr->vifStream, gRdr_ShapeData, ((u8 *) gRdr_StartShapeData - (u8 *) gRdr_ShapeData) / 16, 0);
    Rdr_AddDmaRefUnpack(&pRdr->vifStream, pItem->refData1, pItem->refQwc1, pItem->refUnpackAddr1);
    Rdr_AddDmaCall(&pRdr->vifStream, pItem->callData2);
}
