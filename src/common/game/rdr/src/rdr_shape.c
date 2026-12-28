// rdr_shape.c -- shapes: prepares them after loading, and hands them to the renderer with all that the vector unit needs to draw them

#include "common.h"
#include "vecmat.h"
#include "maths.h"

void *Res_Load(char *fileName, s32 *pLen, char *typeStr);    // functions.h says why it isn't there

u32 frameNumber = 0;
sAffcNameList gFixList;
sRdrSplitShape gaRdrSplit[2];
sRdrVUStripShape splitShape;

/*
================
Req_RepExt

Puts another extension in the place of the one that the file's name has. The room behind dest_cp has to be large enough
================
*/
void Req_RepExt(char *dest_cp, char *newext_cp)
{
    char *pExt = strchr(dest_cp, '.');

    if (pExt) {
        strcpy(pExt + 1, newext_cp);
    }
}

/*
================
Rdr_ShapeInit

Gets the memory for the data of 640 shapes, and fills each place with what is the same for all of them
================
*/
void Rdr_ShapeInit(void)
{
    s32 lp;
    s32 shpDataSz;
    u8 *pShapeData;

    shpDataSz = (u8 *) gRdr_EndShapeData - (u8 *) gRdr_StartShapeData;
    pShapeData = (u8 *) Mem_Malloc(shpDataSz * 640, "Shape Render Data");
    gRdr.pShapeData = pShapeData;

    for (lp = 0; lp < 640; lp++) {
        memcpy(&pShapeData[lp * shpDataSz], gRdr_StartShapeData, shpDataSz);
    }

    gRdr.currShapeData = 0;
    gRdr.shapeDataSz = shpDataSz;
}

/*
================
SplitRender

The same as Rdr_VUStripShape for a shape that SplitConstruct has divided, because its textures don't fit into the GS's memory at the same time
================
*/
void SplitRender(sRdrVUStripShape *pShape, sRdrCamera *pCamera)
{
    sRdrItem rdrItem;
    f32 *pDstF;
    u32 *pDstU32;
    sVec3 vec;
    sVec3 vec2;
    sMat33 mat;
    s32 idx;
    u8 *pShapeData;
    sRdr *pRdr;
    sVec3 light;                                           // unused in the original
    sVec3 eyeVector;
    sVec3 halfVector;
    sRdrSplitShape *pSplit;

    if (pShape == (sRdrVUStripShape *) gPs2_Obj[2164].pShape) {
        pSplit = &gaRdrSplit[0];
    } else {
        pSplit = &gaRdrSplit[1];
    }

    pRdr = &gRdr;

    idx = pRdr->currShapeData;
    pRdr->currShapeData++;
    if (pRdr->currShapeData >= 640) {
        pRdr->currShapeData = 0;
    }
    pShapeData = &pRdr->pShapeData[idx * pRdr->shapeDataSz];

    pDstF = (f32 *) &pShapeData[(u8 *) gRdr_Fog - (u8 *) gRdr_StartShapeData];
    // BUG: the vector unit takes the first two as the least and the greatest value now, see Rdr_VUStripShape. Here the first becomes a distance, and
    // the second stays what it was
    pDstF[0] = pRdr->fogStart;
    pDstF[2] = pRdr->fogEnd;

    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTex - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = pRdr->zFBP;
    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTexAlpha - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = pRdr->zFBP;
    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTexFog - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = pRdr->zFBP;

    pDstF[3] = 255.0f / (pRdr->fogEnd - pRdr->fogStart);

    // BUG: without this flag pDstF still points to the fog, so the light from all sides lands behind it, in gRdr_FlipBackFace
    if (pShape->rdrFlags & 1) {
        pDstF = (f32 *) &pShapeData[(u8 *) gRdr_LightVec - (u8 *) gRdr_StartShapeData];
        Vec3_MulMatTransp((sVec3 *) pDstF, (sVec3 *) &pRdr->light, &pShape->mat);
    }

    if (pShape->rdrFlags & 2) {
        // it shines: the direction half way between the light and the camera
        Vec3_Sub(&eyeVector, &pCamera->pos, &pShape->pos);
        Vec3_Scale(&eyeVector, Math_Inv(Math_Sqrt(Vec3_LenSquared(&eyeVector))));
        Vec3_Add(&halfVector, (sVec3 *) &pRdr->light, &eyeVector);
        Vec3_Scale(&halfVector, Math_Inv(Math_Sqrt(Vec3_LenSquared(&halfVector))));
        Vec3_MulMatTransp((sVec3 *) &pDstF[8], &halfVector, &pShape->mat);

        pDstF[4] = 0.4f;
        pDstF[5] = 0.4f;
        pDstF[6] = 0.4f;
    } else {
        pDstF[4] = 0.4f;
        pDstF[5] = 0.4f;
        pDstF[6] = 0.4f;
    }

    pDstF = (f32 *) &pShapeData[(u8 *) gRdr_RGB - (u8 *) gRdr_StartShapeData];
    memcpy(pDstF, pShape->aRGB, pShape->numRGB * sizeof(sVec4));
    {
        u32 i;
        sVec4 *pRGBA = (sVec4 *) pDstF;

        for (i = 0; i < pShape->numRGB; i++, pRGBA++) {
            pRGBA->x *= gObjFadeColorFinalR;
            pRGBA->y *= gObjFadeColorFinalG;
            pRGBA->z *= gObjFadeColorFinalB;
        }
    }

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

    if (pShape->data.stripQwc) {
        // first part
        rdrItem.shapePtr = pShape;
        rdrItem.callProg = pRdr->fogOn && !(pShape->rdrFlags & 2) ? Rdr_VUFogShapeProg : Rdr_VUShapeProg;
        rdrItem.refData1 = pShapeData;
        rdrItem.refQwc1 = pRdr->shapeDataSz / 16;
        rdrItem.refUnpackAddr1 = ((u8 *) gRdr_StartShapeData - (u8 *) gRdr_ShapeData) / 16;
        rdrItem.callData2 = pShape->data.pStrip;
        rdrItem.fixListSize = pSplit->fixListPos;
        rdrItem.pFixList = pShape->data.pFixList;
        rdrItem.numTexPages = pSplit->texPages + 8;
        rdrItem.ppTex = pShape->data.ppTex;
        rdrItem.numTex = pSplit->texPos + 1;
        rdrItem.callData3 = NULL;
        rdrItem.clutSwap = 0;
        rdrItem.colourIdx = 0;

        Rdr_AddItem(&rdrItem);

        // second part
        splitShape.rdrFlags = 0;
        rdrItem.shapePtr = &splitShape;
        rdrItem.callProg = pRdr->fogOn && !(pShape->rdrFlags & 2) ? Rdr_VUFogShapeProg : Rdr_VUShapeProg;
        rdrItem.refData1 = pShapeData;
        rdrItem.refQwc1 = pRdr->shapeDataSz / 16;
        rdrItem.refUnpackAddr1 = ((u8 *) gRdr_StartShapeData - (u8 *) gRdr_ShapeData) / 16;
        rdrItem.callData2 = pSplit->pRemainder;
        rdrItem.fixListSize = pSplit->fixListSize;
        rdrItem.pFixList = pSplit->pFixList;
        rdrItem.numTexPages = pShape->data.texNumPages - pSplit->texPages + 8;
        rdrItem.ppTex = (sGfxTexture **) pSplit->ppTex;
        rdrItem.numTex = pSplit->numTex;
        rdrItem.callData3 = NULL;
        rdrItem.clutSwap = 0;
        rdrItem.colourIdx = 0;

        Rdr_AddItem(&rdrItem);
    }

    if (pShape->alphaData.stripQwc) {
        rdrItem.shapePtr = pShape;
        rdrItem.callProg = Rdr_VUAlphaShapeProg;
        rdrItem.refData1 = pShapeData;
        rdrItem.refQwc1 = pRdr->shapeDataSz / 16;
        rdrItem.refUnpackAddr1 = ((u8 *) gRdr_StartShapeData - (u8 *) gRdr_ShapeData) / 16;
        rdrItem.callData2 = pShape->alphaData.pStrip;
        rdrItem.fixListSize = pShape->alphaData.fixListSize;
        rdrItem.pFixList = pShape->alphaData.pFixList;
        rdrItem.numTexPages = pShape->alphaData.texNumPages;
        rdrItem.ppTex = pShape->alphaData.ppTex;
        rdrItem.numTex = pShape->alphaData.numTex;
        rdrItem.callData3 = NULL;
        rdrItem.clutSwap = 0;
        rdrItem.colourIdx = 0;

        Rdr_AlphaAddItem(&rdrItem);
    }
}

/*
================
Rdr_StripShapeConstruct

Prepares a shape after loading. Behind its head lie the strips, the textures and the names of what doesn't shine through, then the same for what
does
================
*/
void Rdr_StripShapeConstruct(sRdrVUStripShape *pShape, char *resName)
{
    u8 *pData;

    Mat33_SetIdentity(&pShape->mat);

    pData = (u8 *) pShape + ((sizeof(sRdrVUStripShape) + 15) & ~15);

    Rdr_StripFixup(pShape, resName, &pData);
    Rdr_AlphaStripFixup(pShape, resName, &pData);
}

/*
================
Rdr_StripShapeConstructSplit

The same for a shape with too many textures, which is divided into two parts
================
*/
void Rdr_StripShapeConstructSplit(sRdrVUStripShape *pShape, char *resName)
{
    u8 *pData;

    Mat33_SetIdentity(&pShape->mat);

    pData = (u8 *) pShape + ((sizeof(sRdrVUStripShape) + 15) & ~15);

    Rdr_StripFixup(pShape, resName, &pData);
    Rdr_AlphaStripFixup(pShape, resName, &pData);
    SplitConstruct(pShape, resName);
}

/*
================
Rdr_StripFixup

Loads the textures of a shape, puts a white one in the place of each that is missing, and makes the list of the places in its packet where the tex0
of each has to go. *ppData is where its strips begin, and gets the place behind the names
================
*/
void Rdr_StripFixup(sRdrVUStripShape *pShape, char *resName, u8 **ppData)
{
    sDmaTag *pDmaTag;
    sVifCode *pVifCode;
    char fixName[128];                                      // unused in the original: the debug info and stack frame have it
    sAffcNameList *pNameList;
    s32 lp;
    s32 count;
    s32 vifSize;
    u8 *pWithinUpk;
    sGfxTexture *pTex;
    u64 *pTex1;
    u8 vertCount;
    u8 *pData = *ppData;

    if (pShape->data.stripQwc == 0) {
        pShape->data.pStrip = NULL;
        *ppData = pData;
        return;
    }

    pShape->data.pStrip = (u128 *) pData;
    pData += pShape->data.stripQwc * 16;

    pShape->data.ppTex = (sGfxTexture **) pData;
    pData += ((pShape->data.numTex + 3) >> 2) * 16;

    pShape->data.pFixList = (sRdrTexFix *) pData;
    pData += ((pShape->data.fixListSize * sizeof(sRdrTexFix) + 15) >> 4) * 16;

    pNameList = (sAffcNameList *) pData;
    pData += ((pNameList->numUsed * 64 + sizeof(s32) + 15) >> 4) * 16;

    pShape->data.texNumPages = 0;

    for (lp = 0; lp < pNameList->numUsed; lp++) {
        pShape->data.ppTex[lp] = (sGfxTexture *) Res_Load(pNameList->aNameStr[lp], NULL, "sGfxTexture");
        if (!pShape->data.ppTex[lp]) {
            printf("Missing texture %s in shape %s\n", pNameList->aNameStr[lp], resName);
            pShape->data.ppTex[lp] = gpWhiteTexture;
        }
        Gfx_TexConstruct(pShape->data.ppTex[lp]);

        pShape->data.texNumPages += pShape->data.ppTex[lp]->texNumPages;
    }

    lp = 0;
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

                    if (((sRdrVUStrip *) pWithinUpk)->tex1) {
                        pTex = pShape->data.ppTex[((sRdrVUStrip *) pWithinUpk)->tex0];
                        pShape->data.pFixList[lp].pFixup = (u64 *) pWithinUpk;
                        pShape->data.pFixList[lp].pTex = pTex;
                        lp++;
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

    for (lp = 0; lp < pShape->data.fixListSize; lp++) {
        pTex = pShape->data.pFixList[lp].pTex;
        pTex1 = &pShape->data.pFixList[lp].pFixup[1];

        if (pTex->mip_levels) {
            *pTex1 = (pTex->mip_levels << 2) | (1 << 5) | (5 << 6) | (1 << 9) | (pTex->lVal << 19);
            ((s32 *) pTex1)[1] = pTex->kVal;
        } else {
            *pTex1 = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
        }
    }

    *ppData = pData;
}

/*
================
Rdr_AlphaStripFixup

The same for the part of the shape that shines through
================
*/
void Rdr_AlphaStripFixup(sRdrVUStripShape *pShape, char *resName, u8 **ppData)
{
    u32 lp;
    sGfxTexture *pTex;
    u64 *pTex1;
    sVifCode *pVifCode;
    u128 *pSrc;
    u32 fixupNum;
    u32 unpackQwc;
    u32 stripQwc;
    u32 num;
    u8 *pData = *ppData;

    if (pShape->alphaData.stripQwc == 0) {
        pShape->alphaData.pStrip = NULL;
        *ppData = pData;
        return;
    }

    pShape->alphaData.pStrip = (u128 *) pData;
    pData += pShape->alphaData.stripQwc * 16;

    pShape->alphaData.ppTex = (sGfxTexture **) pData;
    pData += ((pShape->alphaData.numTex + 3) >> 2) * 16;

    pShape->alphaData.pFixList = (sRdrTexFix *) pData;
    pData += ((pShape->alphaData.fixListSize * sizeof(sRdrTexFix) + 15) >> 4) * 16;

    pShape->alphaData.texNumPages = 0;

    for (lp = 0; lp < ((sAffcNameList *) pData)->numUsed; lp++) {
        pShape->alphaData.ppTex[lp] = (sGfxTexture *) Res_Load(((sAffcNameList *) pData)->aNameStr[lp], NULL, "sGfxTexture");
        if (!pShape->alphaData.ppTex[lp]) {
            printf("Missing texture %s in shape %s\n", ((sAffcNameList *) pData)->aNameStr[lp], resName);
            pShape->alphaData.ppTex[lp] = gpWhiteTexture;
        }
        Gfx_TexConstruct(pShape->alphaData.ppTex[lp]);

        pShape->alphaData.texNumPages += pShape->alphaData.ppTex[lp]->texNumPages;
    }

    pSrc = pShape->alphaData.pStrip;
    fixupNum = 0;
    while (pSrc < pShape->alphaData.pStrip + pShape->alphaData.stripQwc) {
        pVifCode = &((sDmaTag *) pSrc)->vif[1];
        pSrc++;
        unpackQwc = 0;

        while (1) {
            if (pVifCode->cmd == VIF_UNPACK_V4_32) {
                num = pVifCode->num;
                if (num == 0) {
                    num = 256;
                }

                while (unpackQwc < num) {
                    stripQwc = *(u8 *) &((sRdrVUStripVert *) &pSrc[1])->norm.w;
                    stripQwc = stripQwc * 2 + 1;

                    if (stripQwc == 1) {
                        pSrc += 2;
                        break;
                    }

                    unpackQwc += stripQwc;
                    if (((sRdrVUStrip *) pSrc)->tex1) {
                        pTex = pShape->alphaData.ppTex[((sRdrVUStrip *) pSrc)->tex0];
                        pShape->alphaData.pFixList[fixupNum].pFixup = (u64 *) pSrc;
                        pShape->alphaData.pFixList[fixupNum].pTex = pTex;
                        fixupNum++;
                    }

                    pSrc += stripQwc;
                }

                pVifCode += (num + 1) * 4;
                unpackQwc -= num;
                pSrc++;
            } else {
                pSrc = (u128 *) (pVifCode + 1);
                break;
            }
        }
    }

    for (lp = 0; lp < pShape->alphaData.fixListSize; lp++) {
        pTex = pShape->alphaData.pFixList[lp].pTex;
        pTex1 = &pShape->alphaData.pFixList[lp].pFixup[1];

        if (pTex->mip_levels) {
            *pTex1 = (pTex->mip_levels << 2) | (1 << 5) | (5 << 6) | (1 << 9) | (pTex->lVal << 19);
            ((s32 *) pTex1)[1] = pTex->kVal;
        } else {
            *pTex1 = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
        }
    }

    *ppData = pData;
}

/*
================
Rdr_VUStripShape

Hands a shape to the renderer: writes all that the vector unit needs to draw it, such as its place as seen from the camera, the light and the colours,
and adds it to the list of its first texture. What shines through goes to a list of its own, which is drawn after everything else
================
*/
void Rdr_VUStripShape(sRdrVUStripShape *pShape, sRdrCamera *pCamera)
{
    sRdrItem rdrItem;
    f32 *pDstF;
    u32 *pDstU32;
    sVec3 vec;
    sVec3 vec2;
    sMat33 mat;
    s32 idx;
    u8 *pShapeData;
    sRdr *pRdr;
    sVec3 light;                                           // unused in the original
    sVec3 eyeVector;
    sVec3 halfVector;

    if (pShape->rdrFlags & 8) {
        SplitRender(pShape, pCamera);
        return;
    }

    pRdr = &gRdr;

    idx = pRdr->currShapeData;
    pRdr->currShapeData++;
    if (pRdr->currShapeData >= 640) {
        pRdr->currShapeData = 0;
    }
    pShapeData = &pRdr->pShapeData[idx * pRdr->shapeDataSz];

    pDstF = (f32 *) &pShapeData[(u8 *) gRdr_Fog - (u8 *) gRdr_StartShapeData];
    pDstF[2] = pRdr->fogEnd;
    pDstF[3] = 255.0f / (pRdr->fogEnd - pRdr->fogStart);
    // the least and the greatest value: 255 is no fog, 0 nothing but fog
    if (pRdr->fogStart > 1.0f) {
        pDstF[0] = 140.0f;
        pDstF[1] = 180.0f;
    } else {
        pDstF[0] = 0.0f;
        pDstF[1] = 255.0f;
    }

    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTex - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = pRdr->zFBP;
    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTexAlpha - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = pRdr->zFBP;
    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTexFog - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = pRdr->zFBP;

    // BUG: without this flag pDstF still points to the fog, so the light from all sides lands behind it, in gRdr_FlipBackFace
    if (pShape->rdrFlags & 1) {
        pDstF = (f32 *) &pShapeData[(u8 *) gRdr_LightVec - (u8 *) gRdr_StartShapeData];
        Vec3_MulMatTransp((sVec3 *) pDstF, (sVec3 *) &pRdr->light, &pShape->mat);
    }

    if (pShape->rdrFlags & 2) {
        // it shines: the direction half way between the light and the camera
        Vec3_Sub(&eyeVector, &pCamera->pos, &pShape->pos);
        Vec3_Scale(&eyeVector, Math_Inv(Math_Sqrt(Vec3_LenSquared(&eyeVector))));
        Vec3_Add(&halfVector, (sVec3 *) &pRdr->light, &eyeVector);
        Vec3_MulMatTransp((sVec3 *) &pDstF[8], &halfVector, &pShape->mat);
        Vec3_Scale((sVec3 *) &pDstF[8], Math_Inv(Math_Sqrt(Vec3_LenSquared((sVec3 *) &pDstF[8]))));

        pDstF[4] = 0.4f;
        pDstF[5] = 0.4f;
        pDstF[6] = 0.4f;
    } else if (pShape->rdrFlags & 0x40) {
        // the coins and a few others: full light from all sides
        pDstF[4] = 1.0f;
        pDstF[5] = 1.0f;
        pDstF[6] = 1.0f;
    } else {
        pDstF[4] = 0.4f;
        pDstF[5] = 0.4f;
        pDstF[6] = 0.4f;
    }

    pDstF = (f32 *) &pShapeData[(u8 *) gRdr_RGB - (u8 *) gRdr_StartShapeData];
    memcpy(pDstF, pShape->aRGB, pShape->numRGB * sizeof(sVec4));
    {
        u32 i;
        sVec4 *pRGBA = (sVec4 *) pDstF;

        for (i = 0; i < pShape->numRGB; i++, pRGBA++) {
            pRGBA->x *= gObjFadeColorFinalR;
            pRGBA->y *= gObjFadeColorFinalG;
            pRGBA->z *= gObjFadeColorFinalB;
        }
    }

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

    if (pShape->data.stripQwc) {
        rdrItem.shapePtr = pShape;
        rdrItem.callProg = pRdr->fogOn && !(pShape->rdrFlags & 2) ? Rdr_VUFogShapeProg : Rdr_VUShapeProg;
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
        rdrItem.clutSwap = 0;
        rdrItem.colourIdx = 0;

        Rdr_AddItem(&rdrItem);
    }

    if (pShape->alphaData.stripQwc) {
        rdrItem.shapePtr = pShape;
        rdrItem.callProg = Rdr_VUAlphaShapeProg;
        rdrItem.refData1 = pShapeData;
        rdrItem.refQwc1 = pRdr->shapeDataSz / 16;
        rdrItem.refUnpackAddr1 = ((u8 *) gRdr_StartShapeData - (u8 *) gRdr_ShapeData) / 16;
        rdrItem.callData2 = pShape->alphaData.pStrip;
        rdrItem.fixListSize = pShape->alphaData.fixListSize;
        rdrItem.pFixList = pShape->alphaData.pFixList;
        rdrItem.numTexPages = pShape->alphaData.texNumPages;
        rdrItem.ppTex = pShape->alphaData.ppTex;
        rdrItem.numTex = pShape->alphaData.numTex;
        rdrItem.callData3 = NULL;
        rdrItem.clutSwap = 0;
        rdrItem.colourIdx = 0;

        if (gAlphaObjectSort) {
            sVec3 vec1;
            sVec3 vec2;

            // how far in front of the camera it is
            Vec3_Sub(&vec1, &pShape->pos, &pCamera->pos);
            Vec3_MulMatTransp(&vec2, &vec1, &pCamera->mat);
            *(f32 *) &rdrItem.callData3 = vec2.z;
        }

        Rdr_AlphaAddItem(&rdrItem);
    }
}

/*
================
Rdr_VUStripShapeRemoveScale

The same for a shape whose matrix makes it larger or smaller by scale, which would make its light stronger or weaker
================
*/
void Rdr_VUStripShapeRemoveScale(sRdrVUStripShape *pShape, sRdrCamera *pCamera, float scale)
{
    sRdrItem rdrItem;
    f32 *pDstF;
    u32 *pDstU32;
    sVec3 vec;
    sVec3 vec2;
    sMat33 mat;
    s32 idx;
    u8 *pShapeData;
    sRdr *pRdr;
    sVec3 light;                                           // unused in the original
    sVec3 eyeVector;
    sVec3 halfVector;

    if (pShape->rdrFlags & 8) {
        SplitRender(pShape, pCamera);
        return;
    }

    pRdr = &gRdr;

    idx = pRdr->currShapeData;
    pRdr->currShapeData++;
    if (pRdr->currShapeData >= 640) {
        pRdr->currShapeData = 0;
    }
    pShapeData = &pRdr->pShapeData[idx * pRdr->shapeDataSz];

    pDstF = (f32 *) &pShapeData[(u8 *) gRdr_Fog - (u8 *) gRdr_StartShapeData];
    // BUG: the vector unit takes the first two as the least and the greatest value now, see Rdr_VUStripShape. Here the first becomes a distance, and
    // the second stays what it was
    pDstF[0] = pRdr->fogStart;
    pDstF[2] = pRdr->fogEnd;

    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTex - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = pRdr->zFBP;
    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTexAlpha - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = pRdr->zFBP;
    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTexFog - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = pRdr->zFBP;

    pDstF[3] = 255.0f / (pRdr->fogEnd - pRdr->fogStart);

    // BUG: without this flag pDstF still points to the fog, so the light from all sides lands behind it, in gRdr_FlipBackFace
    if (pShape->rdrFlags & 1) {
        sMat33 mat = pShape->mat;

        mat.Xx /= scale;
        mat.Xy /= scale;
        mat.Xz /= scale;
        mat.Yx /= scale;
        mat.Yy /= scale;
        mat.Yz /= scale;
        mat.Zx /= scale;
        mat.Zy /= scale;
        mat.Zz /= scale;

        pDstF = (f32 *) &pShapeData[(u8 *) gRdr_LightVec - (u8 *) gRdr_StartShapeData];
        Vec3_MulMatTransp((sVec3 *) pDstF, (sVec3 *) &pRdr->light, &mat);
    }

    if (pShape->rdrFlags & 2) {
        // it shines: the direction half way between the light and the camera
        Vec3_Sub(&eyeVector, &pCamera->pos, &pShape->pos);
        Vec3_Scale(&eyeVector, Math_Inv(Math_Sqrt(Vec3_LenSquared(&eyeVector))));
        Vec3_Add(&halfVector, (sVec3 *) &pRdr->light, &eyeVector);
        Vec3_Scale(&halfVector, Math_Inv(Math_Sqrt(Vec3_LenSquared(&halfVector))));
        Vec3_MulMatTransp((sVec3 *) &pDstF[8], &halfVector, &pShape->mat);

        pDstF[4] = 0.4f;
        pDstF[5] = 0.4f;
        pDstF[6] = 0.4f;
    } else {
        pDstF[4] = 0.4f;
        pDstF[5] = 0.4f;
        pDstF[6] = 0.4f;
    }

    pDstF = (f32 *) &pShapeData[(u8 *) gRdr_RGB - (u8 *) gRdr_StartShapeData];
    memcpy(pDstF, pShape->aRGB, pShape->numRGB * sizeof(sVec4));
    {
        u32 i;
        sVec4 *pRGBA = (sVec4 *) pDstF;

        for (i = 0; i < pShape->numRGB; i++, pRGBA++) {
            pRGBA->x *= gObjFadeColorFinalR;
            pRGBA->y *= gObjFadeColorFinalG;
            pRGBA->z *= gObjFadeColorFinalB;
        }
    }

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

    if (pShape->data.stripQwc) {
        rdrItem.shapePtr = pShape;
        rdrItem.callProg = pRdr->fogOn && !(pShape->rdrFlags & 2) ? Rdr_VUFogShapeProg : Rdr_VUShapeProg;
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
        rdrItem.clutSwap = 0;
        rdrItem.colourIdx = 0;

        Rdr_AddItem(&rdrItem);
    }

    if (pShape->alphaData.stripQwc) {
        rdrItem.shapePtr = pShape;
        rdrItem.callProg = Rdr_VUAlphaShapeProg;
        rdrItem.refData1 = pShapeData;
        rdrItem.refQwc1 = pRdr->shapeDataSz / 16;
        rdrItem.refUnpackAddr1 = ((u8 *) gRdr_StartShapeData - (u8 *) gRdr_ShapeData) / 16;
        rdrItem.callData2 = pShape->alphaData.pStrip;
        rdrItem.fixListSize = pShape->alphaData.fixListSize;
        rdrItem.pFixList = pShape->alphaData.pFixList;
        rdrItem.numTexPages = pShape->alphaData.texNumPages;
        rdrItem.ppTex = pShape->alphaData.ppTex;
        rdrItem.numTex = pShape->alphaData.numTex;
        rdrItem.callData3 = NULL;
        rdrItem.clutSwap = 0;
        rdrItem.colourIdx = 0;

        if (gAlphaObjectSort) {
            sVec3 vec1;
            sVec3 vec2;

            // how far in front of the camera it is
            Vec3_Sub(&vec1, &pShape->pos, &pCamera->pos);
            Vec3_MulMatTransp(&vec2, &vec1, &pCamera->mat);
            *(f32 *) &rdrItem.callData3 = vec2.z;
        }

        Rdr_AlphaAddItem(&rdrItem);
    }
}

/*
================
Rdr_VUStripShapeClutSwap

The same for a car: colourIdx is the number of its colour
================
*/
void Rdr_VUStripShapeClutSwap(sRdrVUStripShape *pShape, sRdrCamera *pCamera, u32 colourIdx)
{
    sRdrItem rdrItem;
    f32 *pDstF;
    u32 *pDstU32;
    sVec3 vec;
    sVec3 vec2;
    sMat33 mat;
    s32 idx;
    u8 *pShapeData;
    sRdr *pRdr;
    sVec3 light;                                           // unused in the original
    sVec3 eyeVector;
    sVec3 halfVector;

    if (!pShape || !pCamera) {
        return;
    }

    pRdr = &gRdr;

    idx = pRdr->currShapeData;
    pRdr->currShapeData++;
    if (pRdr->currShapeData >= 640) {
        pRdr->currShapeData = 0;
    }
    pShapeData = &pRdr->pShapeData[idx * pRdr->shapeDataSz];

    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTex - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = pRdr->zFBP;
    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTexAlpha - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = pRdr->zFBP;
    // BUG: without this flag pDstF hasn't got a value yet
    if (pShape->rdrFlags & 1) {
        pDstF = (f32 *) &pShapeData[(u8 *) gRdr_LightVec - (u8 *) gRdr_StartShapeData];
        Vec3_MulMatTransp((sVec3 *) pDstF, (sVec3 *) &pRdr->light, &pShape->mat);
    }

    if (pShape->rdrFlags & 2) {
        // it shines: the direction half way between the light and the camera
        Vec3_Sub(&eyeVector, &pCamera->pos, &pShape->pos);
        Vec3_Scale(&eyeVector, Math_Inv(Math_Sqrt(Vec3_LenSquared(&eyeVector))));
        Vec3_Add(&halfVector, (sVec3 *) &pRdr->light, &eyeVector);
        Vec3_Scale(&halfVector, Math_Inv(Math_Sqrt(Vec3_LenSquared(&halfVector))));
        Vec3_MulMatTransp((sVec3 *) &pDstF[8], &halfVector, &pShape->mat);

        pDstF[4] = 0.4f;
        pDstF[5] = 0.4f;
        pDstF[6] = 0.4f;
    } else {
        pDstF[4] = 0.4f;
        pDstF[5] = 0.4f;
        pDstF[6] = 0.4f;
    }

    pDstF = (f32 *) &pShapeData[(u8 *) gRdr_RGB - (u8 *) gRdr_StartShapeData];
    memcpy(pDstF, pShape->aRGB, pShape->numRGB * sizeof(sVec4));
    {
        u32 i;
        sVec4 *pRGBA = (sVec4 *) pDstF;

        for (i = 0; i < pShape->numRGB; i++, pRGBA++) {
            pRGBA->x *= gObjFadeColorFinalR;
            pRGBA->y *= gObjFadeColorFinalG;
            pRGBA->z *= gObjFadeColorFinalB;
        }
    }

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

    if (pShape->data.stripQwc) {
        rdrItem.shapePtr = pShape;
        // BUG: the program for fog reads gRdr_Fog, which nothing writes here: it gets the values of the shape that had this place before
        rdrItem.callProg = pRdr->fogOn && !(pShape->rdrFlags & 2) ? Rdr_VUFogShapeProg : Rdr_VUShapeProg;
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
        rdrItem.clutSwap = 1;
        rdrItem.colourIdx = colourIdx;

        Rdr_AddItem(&rdrItem);
    }

    if (pShape->alphaData.stripQwc) {
        rdrItem.shapePtr = pShape;
        rdrItem.callProg = Rdr_VUAlphaShapeProg;
        rdrItem.refData1 = pShapeData;
        rdrItem.refQwc1 = pRdr->shapeDataSz / 16;
        rdrItem.refUnpackAddr1 = ((u8 *) gRdr_StartShapeData - (u8 *) gRdr_ShapeData) / 16;
        rdrItem.callData2 = pShape->alphaData.pStrip;
        rdrItem.fixListSize = pShape->alphaData.fixListSize;
        rdrItem.pFixList = pShape->alphaData.pFixList;
        rdrItem.numTexPages = pShape->alphaData.texNumPages;
        rdrItem.ppTex = pShape->alphaData.ppTex;
        rdrItem.numTex = pShape->alphaData.numTex;
        rdrItem.callData3 = NULL;
        rdrItem.clutSwap = 0;
        rdrItem.colourIdx = 0;

        if (gAlphaObjectSort) {
            sVec3 vec1;
            sVec3 vec2;

            // how far in front of the camera it is
            Vec3_Sub(&vec1, &pShape->pos, &pCamera->pos);
            Vec3_MulMatTransp(&vec2, &vec1, &pCamera->mat);
            *(f32 *) &rdrItem.callData3 = vec2.z;
        }

        Rdr_AlphaAddItem(&rdrItem);
    }
}

/*
================
Rdr_VUStripShapeAlpha

The same for a shape without light that is transparent as a whole, by gObjAlpha
================
*/
void Rdr_VUStripShapeAlpha(sRdrVUStripShape *pShape, sRdrCamera *pCamera)
{
    sRdrItem rdrItem;
    f32 *pDstF;
    u32 *pDstU32;
    sVec3 vec;
    sVec3 vec2;
    sMat33 mat;
    s32 idx;
    u8 *pShapeData;
    sRdr *pRdr;
    sVec3 light;                                           // unused in the original
    sVec3 eyeVector;                                       // unused in the original
    sVec3 halfVector;                                      // unused in the original

    if (!pShape || !pCamera) {
        return;
    }

    pRdr = &gRdr;

    idx = pRdr->currShapeData;
    pRdr->currShapeData++;
    if (pRdr->currShapeData >= 640) {
        pRdr->currShapeData = 0;
    }
    pShapeData = &pRdr->pShapeData[idx * pRdr->shapeDataSz];

    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTex - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = pRdr->zFBP;
    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTexAlpha - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = pRdr->zFBP;
    pDstF = (f32 *) &pShapeData[(u8 *) gRdr_RGB - (u8 *) gRdr_StartShapeData];
    memcpy(pDstF, pShape->aRGB, pShape->numRGB * sizeof(sVec4));
    {
        u32 i;
        sVec4 *pRGBA = (sVec4 *) pDstF;

        for (i = 0; i < pShape->numRGB; i++, pRGBA++) {
            pRGBA->x *= gObjFadeColorFinalR;
            pRGBA->y *= gObjFadeColorFinalG;
            pRGBA->z *= gObjFadeColorFinalB;
            pRGBA->w *= gObjAlpha;
        }
    }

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

    if (pShape->data.stripQwc) {
        rdrItem.shapePtr = pShape;
        rdrItem.callProg = Rdr_VUEffectShapeProg;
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
        rdrItem.clutSwap = 0;
        rdrItem.colourIdx = 0;

        Rdr_AddItem(&rdrItem);
    }
}

/*
================
Rdr_VUSetDownBox

Draws the box at the place where a passenger wants to get out. Its num_points points form one strip, and all have the colour r, g, b with the alpha a.
Nothing happens if this frame has a box already
================
*/
void Rdr_VUSetDownBox(sRdrVUStripShape *pShape, sRdrCamera *pCamera, sVec3 *box_point, s32 num_points, f32 r, f32 g, f32 b, f32 a)
{
    sRdrItem rdrItem;
    f32 *pDstF;
    u32 *pDstU32;
    sVec3 vec;
    sVec3 vec2;
    sMat33 mat;
    s32 idx;
    u8 *pShapeData;
    sRdr *pRdr;
    sVec3 light;                                           // unused in the original
    sVec3 eyeVector;                                       // unused in the original
    sVec3 halfVector;                                      // unused in the original

    if (!pShape || !pCamera) {
        return;
    }

    pRdr = &gRdr;

    // there is only one box in a frame
    if (frameNumber == pRdr->frameNumber) {
        return;
    }
    frameNumber = pRdr->frameNumber;

    idx = pRdr->currShapeData;
    pRdr->currShapeData++;
    if (pRdr->currShapeData >= 640) {
        pRdr->currShapeData = 0;
    }
    pShapeData = &pRdr->pShapeData[idx * pRdr->shapeDataSz];

    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTex - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = pRdr->zFBP;

    pDstF = (f32 *) &pShapeData[(u8 *) gRdr_RGB - (u8 *) gRdr_StartShapeData];
    memcpy(pDstF, pShape->aRGB, pShape->numRGB * sizeof(sVec4));
    {
        u32 i;
        sVec4 *pRGBA = (sVec4 *) pDstF;

        for (i = 0; i < pShape->numRGB; i++, pRGBA++) {
            pRGBA->x = r * 255.0f;
            pRGBA->y = g * 255.0f;
            pRGBA->z = b * 255.0f;
            pRGBA->w = a * 127.0f;
        }
    }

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

    // the points go into the shape's only strip. Behind 256 vectors there is a new command for the vector unit's interface, of 8 bytes
    {
        u32 *pStripData = (u32 *) pShape->data.pStrip;
        u32 i;
        u32 unpackQwc;
        u32 memUsed;
        u8 *pFinalVifTags = (u8 *) pStripData + 24512;

        pStripData += 8;
        unpackQwc = 1;

        for (i = 0; i < num_points; i++) {
            pStripData += 3;
            *pStripData &= 0xFFFFFF00;
            *pStripData |= num_points & 0xFF;
            pStripData++;

            unpackQwc++;
            if (unpackQwc >= 256) {
                pStripData += 2;
                unpackQwc = 0;
            }

            ((f32 *) pStripData)[0] = box_point[i].x;
            ((f32 *) pStripData)[1] = box_point[i].y;
            ((f32 *) pStripData)[2] = -box_point[i].z;
            pStripData += 4;

            unpackQwc++;
            if (unpackQwc >= 256) {
                pStripData += 2;
                unpackQwc = 0;
            }
        }

        // an empty point is the end of the strip
        pStripData += 3;
        *pStripData &= 0xFFFFFF00;
        pStripData += 4;
        *pStripData &= 0xFFFFFF00;
        pStripData++;

        memUsed = (u8 *) pStripData - (u8 *) pShape->data.pStrip;
        memUsed = (memUsed + 15) & 0xFFFFFFF0;
        memUsed += 16;
        pStripData = (u32 *) ((u8 *) pShape->data.pStrip + memUsed);

        memcpy(pStripData, pFinalVifTags, 16);
    }

    rdrItem.shapePtr = pShape;
    rdrItem.callProg = Rdr_VUEffectShapeProg;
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
    rdrItem.clutSwap = 0;
    rdrItem.colourIdx = 0;

    Rdr_AddItem(&rdrItem);
}

/*
================
Rdr_ShapeUploadData

Sends what Rdr_VUStripShape writes for a shape to the vector unit at once, for triangles that follow with the same place and colours. pStream isn't
used
================
*/
void Rdr_ShapeUploadData(sRdrDmaStream *pStream, sRdrVUStripShape *pShape, sRdrCamera *pCamera)
{
    sRdrItem rdrItem;                                      // unused in the original
    f32 *pDstF;
    u32 *pDstU32;
    sVec3 vec;
    sVec3 vec2;
    sMat33 mat;
    s32 idx;
    u8 *pShapeData;
    sRdr *pRdr;
    sVec3 light;                                           // unused in the original
    sVec3 eyeVector;                                       // unused in the original
    sVec3 halfVector;                                      // unused in the original

    if (!pShape || !pCamera) {
        return;
    }

    pRdr = &gRdr;

    idx = pRdr->currShapeData;
    pRdr->currShapeData++;
    if (pRdr->currShapeData >= 640) {
        pRdr->currShapeData = 0;
    }
    pShapeData = &pRdr->pShapeData[idx * pRdr->shapeDataSz];

    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_FlipBackFace - (u8 *) gRdr_StartShapeData];
    pDstU32[0] = 1;

    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTex - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = pRdr->zFBP;
    pDstU32 = (u32 *) &pShapeData[(u8 *) gRdr_GifTexAlpha - (u8 *) gRdr_StartShapeData];
    pDstU32[8] = pRdr->zFBP;
    pDstF = (f32 *) &pShapeData[(u8 *) gRdr_LightVec - (u8 *) gRdr_StartShapeData];
    Vec3_MulMatTransp((sVec3 *) pDstF, (sVec3 *) &pRdr->light, &pShape->mat);
    pDstF[4] = 0.4f;
    pDstF[5] = 0.4f;
    pDstF[6] = 0.4f;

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

    Rdr_AddDmaRefUnpack(&pRdr->vifStream, gRdr_ShapeData, ((u8 *) gRdr_StartShapeData - (u8 *) gRdr_ShapeData) / 16, 0);
    Rdr_AddDmaRefUnpack(&pRdr->vifStream, pShapeData, pRdr->shapeDataSz / 16, ((u8 *) gRdr_StartShapeData - (u8 *) gRdr_ShapeData) / 16);
}

/*
================
Rdr_ShapeConstruct

Prepares a shape after loading. The two buffers for names are left from something that has gone
================
*/
void Rdr_ShapeConstruct(sRdrVUShape *pShape, char *resName)
{
    char fixName[128];                                     // unused in the original
    char tmp[64];                                          // unused in the original

    Rdr_StripShapeConstruct((sRdrVUStripShape *) pShape, resName);
}

/*
================
Rdr_VUShape

The same for the older kind of shape, which has single triangles instead of strips, no colours of its own, and always the same light
================
*/
void Rdr_VUShape(sRdrVUShape *pShape, sRdrCamera *pCamera)
{
    sRdrItem rdrItem;
    sVec3 light;
    f32 *pDstF;
    sVec3 vec;
    sVec3 vec2;
    sMat33 mat;
    s32 idx;
    u8 *pShapeData;
    sRdr *pRdr;

    if (!pShape || !pCamera) {
        return;
    }

    pRdr = &gRdr;

    pRdr->shapesDrawn++;

    idx = pRdr->currShapeData;
    pRdr->currShapeData++;
    if (pRdr->currShapeData >= 640) {
        pRdr->currShapeData = 0;
    }
    pShapeData = &pRdr->pShapeData[idx * pRdr->shapeDataSz];

    Vec3_Set(&light, 0.525709f, 0.782819f, -0.332902f);
    pDstF = (f32 *) &pShapeData[(u8 *) gRdr_LightVec - (u8 *) gRdr_StartShapeData];
    Vec3_MulMatTransp((sVec3 *) pDstF, &light, &pShape->mat);
    Vec3_Normalise((sVec3 *) pDstF);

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
    rdrItem.callProg = Rdr_VUShapeProg;
    rdrItem.refData1 = pShapeData;
    rdrItem.refQwc1 = pRdr->shapeDataSz / 16;
    rdrItem.refUnpackAddr1 = ((u8 *) gRdr_StartShapeData - (u8 *) gRdr_ShapeData) / 16;
    rdrItem.callData2 = pShape->pTri;
    rdrItem.fixListSize = pShape->fixListSize;
    rdrItem.pFixList = pShape->pFixList;
    rdrItem.callData3 = NULL;
    rdrItem.numTexPages = pShape->texNumPages;
    rdrItem.ppTex = pShape->ppTex;
    rdrItem.numTex = pShape->numTex;
    rdrItem.clutSwap = 0;
    rdrItem.colourIdx = 0;

    Rdr_AddItem(&rdrItem);
}
