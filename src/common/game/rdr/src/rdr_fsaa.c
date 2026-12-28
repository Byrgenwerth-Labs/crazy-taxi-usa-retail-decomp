// rdr_fsaa.c -- the pictures in the graphics chip's memory (GS): one is drawn twice as high as it is shown, and made smaller at the end of a frame

#include "common.h"

sRdr_FsAA gRdr_FsAA;
int gRdr_FsNoClear;
sRdr_FsSprite gRdr_FsSprite;

/*
================
Rdr_AASetDrawEnv

Fills in a packet that makes the GS draw to the picture at drawFBP, with the depths at zFBP. zTest is the comparison of depths, 0 for none, and
zMask keeps the depths from being written. With clear the picture is filled with the colour r, g, b, a
================
*/
void Rdr_AASetDrawEnv(sRdr_FsAADrawEnv *pEnv, u32 drawFBP, u32 drawPSM, u32 drawWd, u32 drawHt, u32 zFBP, u32 zPSM,
        u32 zTest, u32 zMask, u32 clear, u8 r, u8 g, u8 b, u8 a)
{
    sceGsSetDefDrawEnv(&pEnv->drawEnv, drawPSM, drawWd, drawHt, zTest, zPSM);

    pEnv->drawEnv.frame1.FBP = drawFBP;
    *(u_long *) &pEnv->drawEnv.zbuf1 = (u_long) zFBP | ((u_long) (zPSM & 0xF) << 24) | ((u_long) zMask << 32);

    *(u_long128 *) &pEnv->gifTag = 0;
    pEnv->gifTag.NLOOP = clear ? 14 : 8;
    pEnv->gifTag.EOP = 1;
    pEnv->gifTag.NREG = 1;
    pEnv->gifTag.REGS0 = SCE_GIF_PACKED_AD;

    sceGsSetDefClear(&pEnv->clear, zTest, 2048 - (drawWd >> 1), 2048 - (drawHt >> 1), drawWd, drawHt, r, g, b, a, 0);
}

/*
================
Rdr_AAInit

Divides up the memory of the GS: the picture that is shown, the one that is drawn, the depths, and the buffer for shadows, and prepares the packets
for each of them
================
*/
void Rdr_AAInit(void)
{
    sRdr_FsAA *pFsAA = &gRdr_FsAA;

    // places count in pages of 8,192 bytes. The textures begin where the shadow buffer does, at 400
    pFsAA->dispWd = 640;
    pFsAA->dispHt = gRdr.scrHt;
    pFsAA->dispPSM = SCE_GS_PSMCT32;
    pFsAA->dispFBP = 0;

    pFsAA->drawWd = 640;
    pFsAA->drawHt = gRdr.scrHt * 2;
    pFsAA->drawPSM = SCE_GS_PSMCT32;
    pFsAA->drawFBP = 80;

    pFsAA->zPSM = SCE_GS_PSMZ32;
    pFsAA->zFBP = 240;
    pFsAA->zTest = 2;

    pFsAA->shadWd = 640;
    pFsAA->shadHt = gRdr.scrHt * 2;
    pFsAA->shadPSM = SCE_GS_PSMCT16S;
    pFsAA->shadFBP = 400;

    sceGsSetDefDispEnv(&pFsAA->dispEnv, pFsAA->dispPSM, pFsAA->dispWd, pFsAA->dispHt, 0, 0);
    pFsAA->dispEnv.dispfb.FBP = pFsAA->dispFBP;

    Rdr_AASetDrawEnv(&pFsAA->backClrEnv, pFsAA->drawFBP, pFsAA->drawPSM, pFsAA->drawWd, pFsAA->drawHt,
            pFsAA->zFBP, pFsAA->zPSM, pFsAA->zTest, 0, 1,
            gRdr.bkColour.r, gRdr.bkColour.g, gRdr.bkColour.b, gRdr.bkColour.a);

    *(u_long *) &pFsAA->backClrEnv.drawEnv.scissor1 = (u_long) 3 | ((u_long) (gRdr.drawWd - 3) << 16)
            | ((u_long) 3 << 32) | ((u_long) (gRdr.drawHt - 3) << 48);

    Rdr_AASetDrawEnv(&pFsAA->backEnv, pFsAA->drawFBP, pFsAA->drawPSM, pFsAA->drawWd, pFsAA->drawHt,
            pFsAA->zFBP, pFsAA->zPSM, pFsAA->zTest, 0, 0, 0, 0, 0, 0);

    Rdr_AASetDrawEnv(&pFsAA->frontEnv, pFsAA->dispFBP, pFsAA->dispPSM, pFsAA->dispWd, pFsAA->dispHt,
            pFsAA->zFBP, pFsAA->zPSM, 0, 1, 0, 0, 0, 0, 0);

    *(u_long *) &pFsAA->frontEnv.drawEnv.scissor1 = (u_long) 1 | ((u_long) (gRdr.drawWd - 1) << 16)
            | ((u_long) 1 << 32) | ((u_long) (gRdr.drawHt - 1) << 48);

    Rdr_AASetDrawEnv(&pFsAA->shadEnv, pFsAA->shadFBP, pFsAA->shadPSM, pFsAA->shadWd, pFsAA->shadHt,
            pFsAA->zFBP, pFsAA->zPSM, 0, 1, 0, 0, 0, 0, 0);

    Rdr_AASetDrawEnv(&pFsAA->backEnv, pFsAA->drawFBP, pFsAA->drawPSM, pFsAA->drawWd, pFsAA->drawHt,
            pFsAA->zFBP, pFsAA->zPSM, 0, 1, 0, 0, 0, 0, 0);

    Rdr_AASetupSprite(&gRdr_FsSprite);

    gRdr.zFBP = pFsAA->zFBP;
    gRdr_FsNoClear = 0;
}

/*
================
Rdr_AASetupSprite

Prepares the packet that brings the picture that was drawn into the one that is shown: a sprite over the whole screen, 16 lines higher than
its middle, that has the picture as its texture
================
*/
void Rdr_AASetupSprite(sRdr_FsSprite *pSprite)
{
    *(u_long128 *) &pSprite->giftag0 = 0;
    pSprite->giftag0.NLOOP = 10;
    pSprite->giftag0.EOP = 1;
    pSprite->giftag0.PRIM = 0;
    pSprite->giftag0.PRE = 0;
    pSprite->giftag0.NREG = 1;
    pSprite->giftag0.FLG = 0;
    pSprite->giftag0.REGS0 = SCE_GIF_PACKED_AD;

    pSprite->testaaddr = SCE_GS_TEST_1;
    pSprite->tex1addr = SCE_GS_TEX1_1;
    pSprite->tex0addr = SCE_GS_TEX0_1;
    pSprite->primaddr = SCE_GS_PRIM;
    pSprite->uv0addr = SCE_GS_UV;
    pSprite->rgbaq0addr = SCE_GS_RGBAQ;
    pSprite->xyz0addr = SCE_GS_XYZ2;
    pSprite->uv1addr = SCE_GS_UV;
    pSprite->xyz1addr = SCE_GS_XYZ2;
    pSprite->testbaddr = SCE_GS_TEST_1;

    pSprite->testa = SCE_GS_SET_TEST(0, 1, 0, 0, 0, 0, 0, 0);
    pSprite->testb = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3);

    *(u_long *) &pSprite->tex0 = SCE_GS_SET_TEX0(gRdr_FsAA.drawFBP * 32, (gRdr_FsAA.drawWd >> 6) & 0x3F,
            gRdr_FsAA.drawPSM, 10, 10, 1, 1, 0, 0, 0, 0, 0);

    *(u_long *) &pSprite->tex1 = SCE_GS_SET_TEX1(1, 0, 1, 1, 1, 0, 1);

    pSprite->prim = SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 0, 0);
    pSprite->rgbaq0 = SCE_GS_SET_RGBAQ(128, 128, 128, 128, 0x3F800000);

    pSprite->xyz0 = SCE_GS_SET_XYZ((2048 * 16) - (gRdr_FsAA.dispWd * 8), (2032 * 16) - (gRdr_FsAA.dispHt * 8), 10000);
    pSprite->xyz1 = SCE_GS_SET_XYZ((2048 * 16) + (gRdr_FsAA.dispWd * 8), (2032 * 16) + (gRdr_FsAA.dispHt * 8), 10000);
}

/*
================
Rdr_AAEndFrame

Shows the picture that is done: makes it smaller into the one on the screen, and clears it for the next frame unless Rdr_AANoClearEnable has said that
it stays. Without fsAA two pictures of the screen's size take turns
================
*/
void Rdr_AAEndFrame(void)
{
    sRdr *pRdr = &gRdr;
    int oddFrame;

    if (pRdr->fsAA) {
        oddFrame = sceGsSyncV(0);
        oddFrame &= 1;

        sceGsSyncPath(0, 0);
        sceGsPutDrawEnv(&gRdr_FsAA.frontEnv.gifTag);
        sceGsSyncPath(0, 0);

        Rdr_AADrawSprite(&gRdr_FsSprite, oddFrame);
        sceGsSyncPath(0, 0);

        if (!gRdr_FsNoClear) {
            sceGsPutDrawEnv(&gRdr_FsAA.backClrEnv.gifTag);
            sceGsSyncPath(0, 0);

            sceGsPutDispEnv(&gRdr_FsAA.dispEnv);
            sceGsSyncPath(0, 0);
        } else {
            sceGsPutDrawEnv(&gRdr_FsAA.backEnv.gifTag);
            sceGsSyncPath(0, 0);

            sceGsPutDispEnv(&gRdr_FsAA.dispEnv);
            sceGsSyncPath(0, 0);
        }
    } else {
        if (pRdr->frameNumber & 1) {
            sceGsSetHalfOffset(&pRdr->gsDBuff.draw1, 2048, 2048, sceGsSyncV(0) ^ 1);
        } else {
            sceGsSetHalfOffset(&pRdr->gsDBuff.draw0, 2048, 2048, sceGsSyncV(0) ^ 1);
        }

        sceGsSwapDBuff(&pRdr->gsDBuff, pRdr->frameNumber);
    }
}

/*
================
Rdr_AANoClearEnable

Whether the picture stays instead of being cleared after each frame. Shadows aren't drawn then. In the middle of a frame that frame ends, and a new
one begins
================
*/
void Rdr_AANoClearEnable(int enable)
{
    gRdr_FsNoClear = enable;

    if (gRdr.inFrame) {
        Rdr_EndFrame();
        Rdr_StartFrame();
    }
}

/*
================
Rdr_AADrawSprite

Sends that packet, and doesn't wait. The screen shows every other line at a time, so for an odd frame the picture is taken from one line further
down
================
*/
void Rdr_AADrawSprite(sRdr_FsSprite *pSprite, int oddFrame)
{
    u32 offset;

    offset = oddFrame ? 16 : 0;

    pSprite->uv0 = SCE_GS_SET_UV(0, offset);
    pSprite->uv1 = SCE_GS_SET_UV(gRdr_FsAA.drawWd * 16, gRdr_FsAA.drawHt * 16 + offset);

    FlushCache(WRITEBACK_DCACHE);
    sceGsSyncPath(0, 0);

    *D2_QWC = (u32) pSprite->giftag0.NLOOP + 1;

    if (((u32) pSprite & 0x70000000) == 0x70000000) {
        *D2_MADR = ((u32) pSprite & 0x0FFFFFFF) | 0x80000000;    // it lies in the fast memory of the processor
    } else {
        *D2_MADR = (u32) pSprite & 0x0FFFFFFF;
    }

    *D2_CHCR = 0x101;                                      // start, from memory
}
