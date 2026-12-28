// rdr.c -- the renderer: begins and ends each frame, gathers the shapes and the lists of DMA tags that draw them, and sets up the camera

#include "common.h"
#include "vecmat.h"
#include "mathtrig.h"
#include "qtn.h"
#include "maths.h"

sRdr gRdr;
sRdrCamera gRdrCamera;
sRdrCamera gRdrPrevCamera;
int gRdr_RendTex;
int gRdr_PutRendTex;
static u64 gifFromFrame[128];
static u64 gifToFrame[128];

/*
================
Rdr_InitGS

Sets up the graphics chip for pictures of wd by ht points, and the two pictures that it draws to and shows in turn. vidMode says NTSC or PAL
================
*/
void Rdr_InitGS(u32 wd, u32 ht, int vidMode)
{
    sRdr *pRdr = &gRdr;

    sceGsResetGraph(0, SCE_GS_INTERLACE, vidMode, SCE_GS_FRAME);

    sceGsSetDefDBuff(&pRdr->gsDBuff, SCE_GS_PSMCT32, wd, ht, 2, 0x30, SCE_GS_CLEAR);

    sceGsSetDefClear(&pRdr->gsDBuff.clear0, 2, 2048 - (wd >> 1), 2048 - (ht >> 1), wd, ht,
            pRdr->bkColour.r, pRdr->bkColour.g, pRdr->bkColour.b, 128, 0);
    sceGsSetDefClear(&pRdr->gsDBuff.clear1, 2, 2048 - (wd >> 1), 2048 - (ht >> 1), wd, ht,
            pRdr->bkColour.r, pRdr->bkColour.g, pRdr->bkColour.b, 128, 0);

    // behind the two pictures, in units of 8,192 bytes
    pRdr->zFBP = ((wd << 2) * (ht << 1)) >> 13;
}

/*
================
Rdr_Init

Starts the renderer and everything that belongs to it. The picture is wd by ht points; with fsAA it is drawn twice as high and made smaller when it is
shown
================
*/
void Rdr_Init(u32 wd, u32 ht, int vidMode, int fsAA)
{
    sRdr *pRdr = &gRdr;
    sVec3 pos = { 0.0f, 0.0f, 0.0f };

    pRdr->fsAA = fsAA;
    pRdr->scrWd = wd;
    pRdr->scrHt = ht;
    pRdr->drawWd = wd;
    pRdr->drawHt = ht << (fsAA & 1);
    pRdr->videoMode = vidMode;
    pRdr->bkColour.r = 0;
    pRdr->bkColour.g = 0;
    pRdr->bkColour.b = 0;

    pRdr->shadowsOn = 0;

    pRdr->fogOn = 0;
    pRdr->fogStart = 1.0f;
    pRdr->fogEnd = 400.0f;
    pRdr->fogR = 0;
    pRdr->fogG = 0;
    pRdr->fogB = 64;
    pRdr->fogA = 128;

    pRdr->linesOn = 1;

    Rdr_InitGS(wd, ht, vidMode);
    Rdr_AAInit();
    Rdr_TexInit();

    Rdr_SetupCamera(&gRdrCamera, 0x2AAA, &pos);            // 60 degrees
    pRdr->pCamera = &gRdrCamera;
    pRdr->frameNumber = 0;

    Rdr_InitDmaStream(&pRdr->vifStream, 8192);

    Rdr_ShapeInit();
    Rdr_PrimInit();
    Rdr_AlphaInit();
    Rdr_SpriteInit(0);

    pRdr->pDefRenderState = Mem_Malloc(256 * sizeof(u64), "u8");

    pRdr->pCurrVUProg = NULL;
    pRdr->maxShapesDrawn = 0;

    pRdr->light.x = 0.525709f;
    pRdr->light.y = 0.782819f;
    pRdr->light.z = -0.332902f;
    pRdr->light.w = 0.0f;

    pRdr->inFrame = 0;
}

/*
================
Rdr_Term
================
*/
void Rdr_Term(void)
{
    Rdr_FntTerm();
    Rdr_SpriteTerm();
    Rdr_TexTerm();
}

/*
================
Rdr_SetBkColour

The colour of what nothing is drawn over
================
*/
void Rdr_SetBkColour(u8 r, u8 g, u8 b)
{
    sRdr *pRdr = &gRdr;
    sRdr_FsAA *pFsAA = &gRdr_FsAA;

    pRdr->bkColour.r = r;
    pRdr->bkColour.g = g;
    pRdr->bkColour.b = b;

    sceGsSetDefClear(&pRdr->gsDBuff.clear0, 2, 2048 - (pRdr->scrWd >> 1), 2048 - (pRdr->scrHt >> 1), pRdr->scrWd, pRdr->scrHt, r, g, b, 255, 0);
    sceGsSetDefClear(&pRdr->gsDBuff.clear1, 2, 2048 - (pRdr->scrWd >> 1), 2048 - (pRdr->scrHt >> 1), pRdr->scrWd, pRdr->scrHt, r, g, b, 255, 0);
    sceGsSetDefClear(&pFsAA->backClrEnv.clear, pFsAA->zTest, 2048 - (pFsAA->drawWd >> 1), 2048 - (pFsAA->drawHt >> 1), pFsAA->drawWd, pFsAA->drawHt,
            pRdr->bkColour.r, pRdr->bkColour.g, pRdr->bkColour.b, pRdr->bkColour.a, 0);
}

/*
================
Rdr_StartFrame

Begins a frame: turns the sides of the view into the world, and starts new lists of everything that is drawn
================
*/
void Rdr_StartFrame(void)
{
    sRdr *pRdr = &gRdr;
    sRdrCamera *pCamera = pRdr->pCamera;

    Vec3_MulMat(&pCamera->rotRight, &pCamera->normRight, &pCamera->mat);
    Vec3_MulMat(&pCamera->rotLeft, &pCamera->normLeft, &pCamera->mat);
    Vec3_MulMat(&pCamera->rotBottom, &pCamera->normBottom, &pCamera->mat);
    Vec3_MulMat(&pCamera->rotTop, &pCamera->normTop, &pCamera->mat);

    Rdr_DmaStreamSetBuffer(&pRdr->vifStream, pRdr->frameNumber);

    Rdr_AddDmaRefDirect(&pRdr->vifStream, pRdr->pDefRenderState, Rdr_GifDefState(pRdr->pDefRenderState));

    Rdr_AddDmaCallProg(&pRdr->vifStream, Rdr_VUStartFrameProg, 256, 384);

    Rdr_TexStartFrame(pRdr->frameNumber);

    Rdr_PrimStartFrame();

    Rdr_AlphaStartFrame();

    Rdr_ShadowStartFrame();

    pRdr->numItems = 0;
    if (pRdr->shapesDrawn > pRdr->maxShapesDrawn) {
        pRdr->maxShapesDrawn = pRdr->shapesDrawn;
    }
    pRdr->shapesDrawn = 0;

    pRdr->inFrame = 1;
}

/*
================
Rdr_EndFrame

Draws what was gathered in this frame, shows the picture before it, and sends the new one off
================
*/
void Rdr_EndFrame(void)
{
    sRdr *pRdr = &gRdr;

    gRdrPrevCamera = gCamera;

    pRdr->inFrame = 0;

    Rdr_AllItems(0);

    Rdr_AlphaAllItems(0);

    if (!gRdr_FsNoClear && pRdr->shadowsOn) {
        Rdr_ShadowEndFrame();
    }

    Rdr_PrimEndFrame();

    Rdr_AllItems(0x20);
    Rdr_AlphaAllItems(0x20);

    Rdr_AddDmaCall(&pRdr->vifStream, Rdr_SpriteEndFrame());

    Rdr_AlphaEndFrame();

    Rdr_AddDmaEnd(&pRdr->vifStream);

    Rdr_AAEndFrame();

    Rdr_FixItems();

    if (gRdr_RendTex) {
        GrabVram();
        gRdr_RendTex = 0;
    } else if (gRdr_PutRendTex) {
        ReplaceVram();
        gRdr_PutRendTex = 0;

        sceGsSyncPath(0, 0);
        Rdr_Vif1Send(&pRdr->vifStream);
    } else {
        sceGsSyncPath(0, 0);
        Rdr_Vif1Send(&pRdr->vifStream);
    }

    pRdr->frameNumber++;
}

/*
================
GrabVram

Puts the picture that was drawn aside in the graphics chip's memory, half as bright, to be the background of a menu. The picture of this frame isn't
drawn
================
*/
void GrabVram(void)
{
    u32 qwc;
    u64 *pData = gifFromFrame;

    qwc = Rdr_GifFadeScreen(pData);

    FlushCache(WRITEBACK_DCACHE);
    sceGsSyncPath(0, 0);

    *D2_QWC = qwc;
    *D2_MADR = (u32) pData & 0x0FFFFFFF;
    *D2_CHCR = 0x101;                                      // start, from memory

    qwc = Rdr_GifCopyVram(pData);

    FlushCache(WRITEBACK_DCACHE);
    sceGsSyncPath(0, 0);

    *D2_QWC = qwc;
    *D2_MADR = (u32) pData & 0x0FFFFFFF;
    *D2_CHCR = 0x101;

    sceGsSyncPath(0, 0);
}

/*
================
ReplaceVram

Puts the picture that GrabVram has kept back, so that this frame is drawn over it
================
*/
void ReplaceVram(void)
{
    u32 qwc;
    u64 *pData = gifToFrame;

    qwc = Rdr_GifCopyVramBack(pData);

    FlushCache(WRITEBACK_DCACHE);
    sceGsSyncPath(0, 0);

    *D2_QWC = qwc;
    *D2_MADR = (u32) pData & 0x0FFFFFFF;
    *D2_CHCR = 0x101;

    sceGsSyncPath(0, 0);
}

/*
================
compItem

For qsort: things with the same vector program come together, and among them those with the same shape
================
*/
int compItem(sRdrItem **p1, sRdrItem **p2)
{
    int diff = (u8 *) (*p1)->callProg - (u8 *) (*p2)->callProg;

    if (diff == 0) {
        return (u8 *) (*p1)->shapePtr - (u8 *) (*p2)->shapePtr;
    }

    return diff;
}

/*
================
Rdr_AllItems

Draws the shapes that Rdr_AddItem has noted, those with 0x20 in their rdrFlags if shadFlag is 0x20, and those without if it is 0. The call
with 0 sorts them all first (compItem), so that a shape that stands in many places has its textures loaded once. Bodies with a skin always
come with 0x20
================
*/
void Rdr_AllItems(u32 shadFlag)
{
    sRdr *pRdr = &gRdr;
    u32 lp;
    sRdrItem *pItem;
    sRdrTexMan *pTexMan = &gRdrTexMan;
    u32 texLp;
    void *lastShape = NULL;

    if (pRdr->numItems == 0) {
        return;
    }

    if (shadFlag == 0) {
        qsort(pRdr->apItems, pRdr->numItems, sizeof(sRdrItem *), compItem);
    }

    for (lp = 0; lp < pRdr->numItems; lp++) {
        sRdrVUStripShape *pShape;

        pItem = pRdr->apItems[lp];
        pShape = pItem->shapePtr;

        if (pItem->callProg == Rdr_VUSkinProg || (pShape->rdrFlags & 0x20) == shadFlag) {
            if (pShape != lastShape) {
                lastShape = pShape;

                // when the room for textures is used up, it begins anew
                if (pTexMan->vramBuffPtr + pItem->numTexPages * 8192 > pTexMan->vramBuffEnd) {
                    pTexMan->vramBuffPtr = pTexMan->vramBuffStart;
                    pTexMan->uploadNum++;
                }

                for (texLp = 0; texLp < pItem->numTex; texLp++) {
                    Rdr_TexUploadPath2(&pRdr->vifStream, pItem->ppTex[texLp]);
                }

                Rdr_TexFixup(pItem->pFixList, pItem->fixListSize);
            }

            if (pItem->clutSwap) {
                for (texLp = 0; texLp < pItem->numTex; texLp++) {
                    if (pItem->ppTex[texLp]->flags & 8) {
                        Rdr_TexReplaceClut(&pRdr->vifStream, pItem, texLp, pTexMan->uploadNum);
                    }
                }
            }

            if (pItem->callProg == Rdr_VUSkinProg) {
                if (shadFlag == 0x20) {
                    Rdr_AddDmaCall(&pRdr->vifStream, pItem->callProg);
                    Rdr_AddDmaCall(&pRdr->vifStream, pItem->refData1);
                    Rdr_AddDmaCall(&pRdr->vifStream, pItem->callData2);
                    if (pItem->callData3) {
                        Rdr_AddDmaCall(&pRdr->vifStream, pItem->callData3);
                    }
                }
            } else {
                Rdr_AddDmaCallProg(&pRdr->vifStream, pItem->callProg, 256, 384);
                Rdr_AddDmaRefUnpack(&pRdr->vifStream, gRdr_ShapeData, ((u8 *) gRdr_GifTex - (u8 *) gRdr_ShapeData) / 16, 0);
                Rdr_AddDmaRefUnpack(&pRdr->vifStream, pItem->refData1, pItem->refQwc1, pItem->refUnpackAddr1);
                Rdr_AddDmaCall(&pRdr->vifStream, pItem->callData2);
                if (pItem->callData3) {
                    Rdr_AddDmaCall(&pRdr->vifStream, pItem->callData3);
                }
            }
        }
    }
}

/*
================
Rdr_AddItem

Notes a shape for Rdr_AllItems, which draws it at the end of the frame. One without data is left out
================
*/
void Rdr_AddItem(sRdrItem *pItem)
{
    sRdr *pRdr = &gRdr;

    if (!pItem->callData2) {
        return;
    }

    pRdr->aItems[pRdr->numItems] = *pItem;
    pRdr->apItems[pRdr->numItems] = &pRdr->aItems[pRdr->numItems];

    pRdr->numItems++;

    if (pRdr->numItems > 1024) {
        while (1) {
            printf("Too many render Items\n");
        }
    }
}

/*
================
Rdr_FixItems

Puts back what Rdr_TexFixup has changed in the packets of this frame's shapes, so that the next frame can change it again
================
*/
void Rdr_FixItems(void)
{
    u32 lp;
    u32 fixlp;
    sRdr *pRdr = &gRdr;
    sRdrItem *pItem;
    u64 *pFixAddr;

    for (lp = 0; lp < pRdr->numAlphaItems; lp++) {
        sRdrTexFix *pFixList;
        u32 fixListSize;

        pItem = pRdr->apAlphaItems[lp];
        pFixList = pItem->pFixList;
        fixListSize = pItem->fixListSize;

        for (fixlp = 0; fixlp < fixListSize; fixlp++) {
            pFixAddr = pFixList[fixlp].pFixup;
            *pFixAddr = pFixList[fixlp].fixVal;
        }
    }

    for (lp = 0; lp < pRdr->numItems; lp++) {
        sRdrTexFix *pFixList;
        u32 fixListSize;

        pItem = pRdr->apItems[lp];
        pFixList = pItem->pFixList;
        fixListSize = pItem->fixListSize;

        for (fixlp = 0; fixlp < fixListSize; fixlp++) {
            pFixAddr = pFixList[fixlp].pFixup;
            *pFixAddr = pFixList[fixlp].fixVal;
        }
    }
}

/*
================
Rdr_InitDmaStream

Makes a list with room for maxTag tags in each of two frames: one is filled while the other is sent
================
*/
void Rdr_InitDmaStream(sRdrDmaStream *pStream, int maxTag)
{
    pStream->maxDmaTag = maxTag;
    pStream->currDmaTag = 0;
    pStream->pDmaTag = Mem_Malloc(maxTag * 2 * sizeof(sDmaTag), "sDmaTag");
    pStream->pCurrBuff = pStream->pDmaTag;
}

/*
================
Rdr_DmaStreamSetBuffer

Begins the list of a new frame, in the half that frameNo says
================
*/
void Rdr_DmaStreamSetBuffer(sRdrDmaStream *pStream, u32 frameNo)
{
    frameNo &= 1;

    if (frameNo) {
        pStream->currDmaTag = pStream->maxDmaTag;
        pStream->pCurrBuff = &pStream->pDmaTag[pStream->maxDmaTag];
    } else {
        pStream->currDmaTag = 0;
        pStream->pCurrBuff = pStream->pDmaTag;
    }
}

/*
================
Rdr_Vif1Send

Sends a list to vector unit 1. The transfer before it has to be over
================
*/
void Rdr_Vif1Send(sRdrDmaStream *pStream)
{
    *D1_QWC = 0;
    *D1_TADR = (u32) pStream->pCurrBuff & 0x0FFFFFFF;
    *D_STAT = 0x2;                                         // channel 1 isn't done yet
    FlushCache(WRITEBACK_DCACHE);
    *D1_CHCR = 0x145;                                      // start, from memory, as a chain, with the VIF commands of the tags
}

/*
================
Rdr_GifSend

Sends a list straight to the graphics chip
================
*/
void Rdr_GifSend(sRdrDmaStream *pStream)
{
    *GIF_MODE = 0x4;                                       // pictures may be interrupted by the other ways to the graphics chip
    *D2_QWC = 0;
    *D2_TADR = (u32) pStream->pCurrBuff & 0x0FFFFFFF;
    *D_STAT = 0x2;                                         // BUG: channel 1's bit, and this one is channel 2
    FlushCache(WRITEBACK_DCACHE);
    *D2_CHCR = 0x105;                                      // start, from memory, as a chain
}

/*
================
Rdr_AddDmaCall

Adds a packet that has tags of its own and ends with a return
================
*/
void Rdr_AddDmaCall(sRdrDmaStream *pStream, void *pPacket)
{
    sDmaTag *pDmaTag = &pStream->pDmaTag[pStream->currDmaTag];

    pStream->currDmaTag++;

    pDmaTag->id = DMA_CALL;
    pDmaTag->mark = 0;
    pDmaTag->pNext = pPacket;
    pDmaTag->qwc = 0;
    pDmaTag->vif[0].cmd = VIF_NOP;
    pDmaTag->vif[1].cmd = VIF_NOP;
}

/*
================
Rdr_AddDmaFlushA

What follows waits until the vector unit and the graphics chip are done
================
*/
void Rdr_AddDmaFlushA(sRdrDmaStream *pStream)
{
    sDmaTag *pDmaTag = &pStream->pDmaTag[pStream->currDmaTag];

    pStream->currDmaTag++;

    pDmaTag->id = DMA_REF;
    pDmaTag->mark = 0;
    pDmaTag->pNext = NULL;
    pDmaTag->qwc = 0;
    pDmaTag->vif[0].cmd = VIF_FLUSHA;
    pDmaTag->vif[1].cmd = VIF_NOP;
}

/*
================
Rdr_AddDmaCallProg

Loads a program into vector unit 1, unless it is there already. base and offset say where in its memory it has its two buffers
================
*/
void Rdr_AddDmaCallProg(sRdrDmaStream *pStream, void *pPacket, u32 base, u32 offset)
{
    sDmaTag *pDmaTag;
    sRdr *pRdr = &gRdr;

    if (pRdr->pCurrVUProg != pPacket) {
        pDmaTag = &pStream->pDmaTag[pStream->currDmaTag];

        pRdr->pCurrVUProg = pPacket;

        pStream->currDmaTag++;

        pDmaTag->id = DMA_CALL;
        pDmaTag->mark = 0;
        pDmaTag->pNext = pPacket;
        pDmaTag->qwc = 0;
        pDmaTag->vif[0].cmd = VIF_BASE;
        pDmaTag->vif[0].immediate = base;
        pDmaTag->vif[1].cmd = VIF_OFFSET;
        pDmaTag->vif[1].immediate = offset;
    }
}

/*
================
Rdr_AddDmaRef

Adds qwc * 16 bytes that hold commands for vector unit 1
================
*/
void Rdr_AddDmaRef(sRdrDmaStream *pStream, void *pData, u32 qwc)
{
    sDmaTag *pDmaTag = &pStream->pDmaTag[pStream->currDmaTag];

    pStream->currDmaTag++;

    pDmaTag->id = DMA_REF;
    pDmaTag->mark = 0;
    pDmaTag->pNext = pData;
    pDmaTag->qwc = qwc;
    pDmaTag->vif[0].cmd = VIF_NOP;
    pDmaTag->vif[1].cmd = VIF_NOP;
}

/*
================
Rdr_AddDmaRefUnpack

Brings qwc * 16 bytes into the memory of vector unit 1, to the place unpackAddr
================
*/
void Rdr_AddDmaRefUnpack(sRdrDmaStream *pStream, void *pData, u32 qwc, u32 unpackAddr)
{
    sDmaTag *pDmaTag = &pStream->pDmaTag[pStream->currDmaTag];
    sVifCode *pVifCode;

    pStream->currDmaTag++;

    pDmaTag->id = DMA_REF;
    pDmaTag->mark = 0;
    pDmaTag->pNext = pData;
    pDmaTag->qwc = qwc;

    pVifCode = pDmaTag->vif;

    pVifCode->immediate = 0x404;                           // each vector follows the one before
    pVifCode->num = 0;
    pVifCode->cmd = VIF_STCYCL;

    pVifCode++;
    pVifCode->immediate = unpackAddr;
    pVifCode->num = qwc;
    pVifCode->cmd = VIF_UNPACK_V4_32;
}

/*
================
Rdr_AddDmaRefDirect

Sends qwc * 16 bytes on to the graphics chip: packets such as those of rdr_gifpack.c
================
*/
void Rdr_AddDmaRefDirect(sRdrDmaStream *pStream, void *pData, u32 qwc)
{
    sDmaTag *pDmaTag = &pStream->pDmaTag[pStream->currDmaTag];

    pStream->currDmaTag++;

    pDmaTag->id = DMA_REF;
    pDmaTag->mark = 0;
    pDmaTag->pNext = pData;
    pDmaTag->qwc = qwc;
    pDmaTag->vif[0].cmd = VIF_NOP;
    pDmaTag->vif[1].cmd = VIF_DIRECT;
    pDmaTag->vif[1].immediate = qwc;
}

/*
================
Rdr_AddDmaEnd

Ends the list. The program stops for good if there were too many tags
================
*/
void Rdr_AddDmaEnd(sRdrDmaStream *pStream)
{
    sDmaTag *pDmaTag = &pStream->pDmaTag[pStream->currDmaTag];

    pStream->currDmaTag++;

    pDmaTag->id = DMA_END;
    pDmaTag->mark = 0;
    pDmaTag->pNext = NULL;
    pDmaTag->qwc = 0;
    pDmaTag->vif[0].cmd = VIF_NOP;
    pDmaTag->vif[1].cmd = VIF_NOP;

    if (pDmaTag - (sDmaTag *) pStream->pCurrBuff > 8192) {
        while (1) {
            printf("Too many Dma Tags\n");
        }
    }
}

/*
================
Rdr_AddDmaRet

Ends a packet that Rdr_AddDmaCall can add
================
*/
void Rdr_AddDmaRet(sRdrDmaStream *pStream)
{
    sDmaTag *pDmaTag = &pStream->pDmaTag[pStream->currDmaTag];

    pStream->currDmaTag++;

    pDmaTag->id = DMA_RET;
    pDmaTag->mark = 0;
    pDmaTag->pNext = NULL;
    pDmaTag->qwc = 0;
    pDmaTag->vif[0].cmd = VIF_NOP;
    pDmaTag->vif[1].cmd = VIF_NOP;
}

/*
================
Rdr_UseCamera
================
*/
void Rdr_UseCamera(sRdrCamera *pCamera)
{
    sRdr *pRdr = &gRdr;

    pRdr->pCamera = pCamera;
}

/*
================
Rdr_SetupCamera

Sets a camera to its start: viewAngle is the whole angle of view from top to bottom, and the width gets a third more. It looks along z from the place
pos
================
*/
void Rdr_SetupCamera(sRdrCamera *pCamera, tAngle viewAngle, sVec3 *pos)
{
    sVec3 vec;
    sMat33 mat;

    pCamera->viewAngle = viewAngle;
    pCamera->normDVal = 1.0f / Math_Tan(viewAngle / 2);
    pCamera->dVal = pCamera->normDVal * gRdr.drawWd * 0.5f;
    pCamera->dValX = pCamera->normDVal * gRdr.drawWd * 0.5f;
    pCamera->dValY = pCamera->normDVal * gRdr.drawHt * 0.5f;

    pCamera->viewAngleX = (int) (viewAngle * 1.33f);
    pCamera->dValX = 1.0f / Math_Tan(pCamera->viewAngleX / 2) * gRdr.drawWd * 0.5f;
    pCamera->dValY = 1.0f / Math_Tan(viewAngle / 2) * gRdr.drawHt * 0.5f;

    if (gRdr.videoMode == SCE_GS_NTSC) {
        pCamera->dValY *= 0.85f;
    }

    pCamera->minZ = 0.01f;
    pCamera->maxZ = 1e+37f;

    Vec3_Set(&vec, 1.0f, 0.0f, 0.0f);
    Mat33_SetRotY(&mat, viewAngle / 2);
    Vec3_MulMat(&pCamera->normRight, &vec, &mat);
    Vec3_Set(&vec, -1.0f, 0.0f, 0.0f);
    Vec3_MulMatTransp(&pCamera->normLeft, &vec, &mat);

    Vec3_Set(&vec, 0.0f, -1.0f, 0.0f);
    Mat33_SetRotX(&mat, viewAngle / 2);
    Vec3_MulMat(&pCamera->normBottom, &vec, &mat);
    Vec3_Set(&vec, 0.0f, 1.0f, 0.0f);
    Vec3_MulMatTransp(&pCamera->normTop, &vec, &mat);

    Mat33_SetIdentity(&pCamera->mat);
    Qtn_FromMat(&pCamera->qtn, &pCamera->mat);
    Vec3_Copy(&pCamera->pos, pos);
}

/*
================
Rdr_SetupCameraAngle

Changes a camera's angle of view, and with it the distance of the picture and the sides of the view
================
*/
void Rdr_SetupCameraAngle(sRdrCamera *pCamera, tAngle viewAngle)
{
    sVec3 vec;
    sMat33 mat;

    pCamera->viewAngle = viewAngle;
    pCamera->normDVal = 1.0f / Math_Tan(viewAngle / 2);
    pCamera->dVal = pCamera->normDVal * gRdr.drawWd * 0.5f;
    pCamera->dValX = pCamera->normDVal * gRdr.drawWd * 0.5f;
    pCamera->dValY = pCamera->normDVal * gRdr.drawHt * 0.5f;

    pCamera->viewAngleX = (int) (viewAngle * 1.33f);
    pCamera->dValX = 1.0f / Math_Tan(pCamera->viewAngleX / 2) * gRdr.drawWd * 0.5f;
    pCamera->dValY = 1.0f / Math_Tan(viewAngle / 2) * gRdr.drawHt * 0.5f;

    if (gRdr.videoMode == SCE_GS_NTSC) {
        pCamera->dValY *= 0.85f;
    }

    Vec3_Set(&vec, 1.0f, 0.0f, 0.0f);
    Mat33_SetRotY(&mat, viewAngle / 2);
    Vec3_MulMat(&pCamera->normRight, &vec, &mat);
    Vec3_Set(&vec, -1.0f, 0.0f, 0.0f);
    Vec3_MulMatTransp(&pCamera->normLeft, &vec, &mat);

    Vec3_Set(&vec, 0.0f, -1.0f, 0.0f);
    Mat33_SetRotX(&mat, viewAngle / 2);
    Vec3_MulMat(&pCamera->normBottom, &vec, &mat);
    Vec3_Set(&vec, 0.0f, 1.0f, 0.0f);
    Vec3_MulMatTransp(&pCamera->normTop, &vec, &mat);
}
