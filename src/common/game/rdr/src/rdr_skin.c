// rdr_skin.c -- bodies that bend, whose skin follows the bones. Nothing in the game uses them: its people are made of separate parts

#include "common.h"
#include "vecmat.h"

/*
================
Rdr_SkinInit

Gets the memory for the data of two bodies in a frame, and fills each place with what is the same for all of them
================
*/
void Rdr_SkinInit(void)
{
    s32 lp;
    s32 skinDataSz;
    u8 *pSkinData;

    skinDataSz = (u8 *) Rdr_VUSkinProg - (u8 *) gRdr_SkinShapeData;
    pSkinData = Mem_Malloc(skinDataSz * 2, "Skin Render Data");
    gRdr.pSkinData = pSkinData;

    for (lp = 0; lp < 2; lp++) {
        memcpy(&pSkinData[lp * skinDataSz], gRdr_SkinShapeData, skinDataSz);
    }

    gRdr.currSkinData = 0;
    gRdr.skinDataSz = skinDataSz;
}

/*
================
Rdr_SkinConstruct

Prepares a body after loading: loads its textures, and makes the list of the places in its packet where the tex0 of each has to go
================
*/
void Rdr_SkinConstruct(sRdrVUSkin *pSkin, char *resName)
{
    sDmaTag *pDmaTag;
    sVifCode *pVifCode;
    char fixName[128];
    sRdrNameList *pNameList;
    s32 lp;
    s32 count;
    s32 vifSize;
    u8 *pWithinUpk;
    sGfxTexture *pTex;
    sRdrVUSkinTriList *pTriList;                            // our name

    Mat33_SetIdentity(&pSkin->mat);

    pSkin->pTri = (u128 *) ((u8 *) pSkin + ((sizeof(sRdrVUSkin) + 15) & ~15));

    strcpy(fixName, resName);
    Req_RepExt(fixName, "fix");
    pNameList = Res_Load(fixName, NULL, "Texture Name List");

    pSkin->ppTex = Mem_Malloc(pNameList->numUsed * sizeof(sGfxTexture *), "sRdrVUSkin");
    pSkin->numTex = pNameList->numUsed;

    pSkin->texNumPages = 0;

    for (lp = 0; lp < pNameList->numUsed; lp++) {
        pSkin->ppTex[lp] = Res_Load(pNameList->aNameStr[lp], NULL, "sGfxTexture");
        Gfx_TexConstruct(pSkin->ppTex[lp]);
        pSkin->texNumPages += pSkin->ppTex[lp]->texNumPages;
    }

    pSkin->pFixList = Mem_Malloc(pSkin->fixListSize * sizeof(sRdrTexFix), "sRdrTexFix");
    lp = 0;
    pDmaTag = (sDmaTag *) pSkin->pTri;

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
                while (count - vifSize <= 0) {
                    pTriList = (sRdrVUSkinTriList *) pWithinUpk;
                    if (pTriList->count == 0) {
                        break;
                    }

                    pTex = pSkin->ppTex[pTriList->texTag];

                    pSkin->pFixList[lp].pFixup = &pTriList->texTag;
                    pSkin->pFixList[lp].pTex = pTex;
                    lp++;

                    count += sizeof(sRdrVUSkinTriList) + pTriList->count * sizeof(sRdrVUSkinTri);
                    pWithinUpk += sizeof(sRdrVUSkinTriList) + pTriList->count * sizeof(sRdrVUSkinTri);
                }
            } else {
                break;
            }
        }

        if (pDmaTag->id != DMA_RET) {
            pDmaTag = pDmaTag + pDmaTag->qwc + 1;
        } else {
            break;
        }
    }

    Mem_Free(pNameList);
}

/*
================
Rdr_VUSkin

Hands a body to the renderer, bent as pAnimOut says: writes the camera and the place of each bone for the vector unit
================
*/
void Rdr_VUSkin(sRdrVUSkin *pSkin, sAnimOutput *pAnimOut, sRdrCamera *pCamera)
{
    sRdrItem rdrItem;
    f32 *pDstF;
    sVec3 vec;
    sMat33 mat;
    s32 idx;
    s32 lp;
    sMat33 *pMat;
    sVec3 *pPos;
    sRdr *pRdr;
    u8 *pSkinData;

    if (!pSkin || !pCamera) {
        return;
    }

    pRdr = &gRdr;

    // something was done here for each texture that left no instruction
    for (lp = 0; lp < pSkin->numTex; lp++) {
    }

    idx = pRdr->currSkinData;
    pRdr->currSkinData++;
    if (pRdr->currSkinData >= 2) {
        pRdr->currSkinData = 0;
    }

    pSkinData = &pRdr->pSkinData[idx * pRdr->skinDataSz];

    Vec3_Copy(&pSkin->pos, &pAnimOut->aPos[0]);
    Mat33_Copy(&pSkin->mat, &pAnimOut->aMat[0]);

    pDstF = (f32 *) (pSkinData + ((u8 *) gRdr_SkinCameraVectInShp - (u8 *) gRdr_SkinShapeData));
    Vec3_Copy(&vec, (sVec3 *) &pCamera->mat.Zx);
    Vec3_MulMatTransp((sVec3 *) pDstF, &vec, &pSkin->mat);
    pDstF[3] = 0.0f;

    pDstF = (f32 *) (pSkinData + ((u8 *) gRdr_SkinCameraPosInShp - (u8 *) gRdr_SkinShapeData));
    Vec3_Sub(&vec, &pCamera->pos, &pSkin->pos);
    Vec3_MulMatTransp((sVec3 *) pDstF, &vec, &pSkin->mat);
    pDstF[3] = 0.0f;

    pDstF = (f32 *) (pSkinData + ((u8 *) gRdr_SkinCameraPos - (u8 *) gRdr_SkinShapeData));
    Vec3_Copy((sVec3 *) pDstF, &pCamera->pos);
    pDstF[3] = 0.0f;

    pDstF = (f32 *) (pSkinData + ((u8 *) gRdr_SkinDvalVect - (u8 *) gRdr_SkinShapeData));
    pDstF[0] = pCamera->dValX;
    pDstF[1] = -pCamera->dValY;

    pDstF = (f32 *) (pSkinData + ((u8 *) gRdr_SkinShapeMatWithCamPos - (u8 *) gRdr_SkinShapeData));
    Vec3_Copy((sVec3 *) &pDstF[0], (sVec3 *) &pSkin->mat.Xx);
    Vec3_Copy((sVec3 *) &pDstF[4], (sVec3 *) &pSkin->mat.Yx);
    Vec3_Copy((sVec3 *) &pDstF[8], (sVec3 *) &pSkin->mat.Zx);
    Vec3_Sub(&vec, &pSkin->pos, &pCamera->pos);
    Vec3_Copy((sVec3 *) &pDstF[12], &vec);
    pDstF[15] = 1.0f;

    Mat33_CopyTransp(&mat, &pCamera->mat);
    pDstF = (f32 *) (pSkinData + ((u8 *) gRdr_SkinCameraMatTransp - (u8 *) gRdr_SkinShapeData));
    Vec3_Copy((sVec3 *) &pDstF[0], (sVec3 *) &mat.Xx);
    Vec3_Copy((sVec3 *) &pDstF[4], (sVec3 *) &mat.Yx);
    Vec3_Copy((sVec3 *) &pDstF[8], (sVec3 *) &mat.Zx);
    Vec3_Set(&vec, 0.0f, 0.0f, 0.0f);
    Vec3_Copy((sVec3 *) &pDstF[12], &vec);
    pDstF[15] = 1.0f;

    for (lp = 0; lp < pAnimOut->numNodes; lp++) {
        pMat = &pAnimOut->aMat[lp];
        pPos = &pAnimOut->aPos[lp];
        pDstF = (f32 *) (pSkinData + ((u8 *) gRdr_SkinMatricesData - (u8 *) gRdr_SkinShapeData) + lp * sizeof(sMat44));

        Vec3_Copy((sVec3 *) &pDstF[0], (sVec3 *) &pMat->Xx);
        Vec3_Copy((sVec3 *) &pDstF[4], (sVec3 *) &pMat->Yx);
        Vec3_Copy((sVec3 *) &pDstF[8], (sVec3 *) &pMat->Zx);
        Vec3_Copy((sVec3 *) &pDstF[12], pPos);
        pDstF[15] = 1.0f;
    }

    // BUG: clutSwap isn't set, but Rdr_AllItems reads it
    rdrItem.shapePtr = pSkin;
    rdrItem.callProg = Rdr_VUSkinProg;
    rdrItem.refData1 = pSkinData + ((u8 *) gRdr_SkinMatrices - (u8 *) gRdr_SkinShapeData);
    rdrItem.callData2 = pSkinData;
    rdrItem.callData3 = pSkin->pTri;
    rdrItem.fixListSize = pSkin->fixListSize;
    rdrItem.pFixList = pSkin->pFixList;
    rdrItem.numTexPages = pSkin->texNumPages;
    rdrItem.ppTex = pSkin->ppTex;
    rdrItem.numTex = pSkin->numTex;

    Rdr_AddItem(&rdrItem);
}
