// rdr_prim.c -- single lines, and triangles that are worked out anew in each frame, such as those of the taxi's shadow

#include "common.h"
#include "vecmat.h"

#define NUM_LINE_QWC 6144                                  // our names: room for the lines of a frame, in units of 16 bytes
#define NUM_PACKETS 22                                     // for the triangles of a frame
#define TRIS_IN_PACKET 36

sRdrPrimSp gRdr_PrimSp;

#define CLIP_LEFT 1                                        // our names: at which edges a point lies outside of the GS's area
#define CLIP_RIGHT 2
#define CLIP_TOP 4
#define CLIP_BOTTOM 8

// our name: sets clip to the edges at which the point x, y lies outside
#define CLIP_CODE(clip, x, y) \
    clip = 0; \
    if ((x) < 0.0f) { \
        clip = CLIP_LEFT; \
    } else if ((x) > 4095.0f) { \
        clip = CLIP_RIGHT; \
    } \
    if ((y) < 0.0f) { \
        clip |= CLIP_TOP; \
    } else if ((y) > 4095.0f) { \
        clip |= CLIP_BOTTOM; \
    }

/*
================
Rdr_PrimInit

Gets the memory for the lines and triangles of two frames
================
*/
void Rdr_PrimInit(void)
{
    sRdr *pRdr = &gRdr;

    memset(pRdr->aPrimQwc, 0, sizeof(pRdr->aPrimQwc));

    // one piece for both frames: the pictures of the titles need it, too (Ps2_LoadTitles)
    pRdr->apPrimGifPack[0] = Mem_Malloc(2 * NUM_LINE_QWC * sizeof(u128), "Prim Gif Packets");
    pRdr->apPrimGifPack[1] = pRdr->apPrimGifPack[0] + NUM_LINE_QWC;

    Rdr_PrimSpInit();
}

/*
================
Rdr_PrimStartFrame

Begins the lists of a new frame
================
*/
void Rdr_PrimStartFrame(void)
{
    sRdr *pRdr = &gRdr;
    u128 *pDst;                                             // our name

    pRdr->aPrimQwc[pRdr->frameNumber & 1] = 0;

    pDst = &pRdr->apPrimGifPack[pRdr->frameNumber & 1][pRdr->aPrimQwc[pRdr->frameNumber & 1]];
    if (pRdr->linesOn) {
        pRdr->aPrimQwc[pRdr->frameNumber & 1] += Rdr_GifLineState((u64 *) pDst);
    }

    Rdr_PrimSpStartFrame();
}

/*
================
Rdr_PrimEndFrame

Hands this frame's lines over to the renderer. The program stops for good if there were too many
================
*/
void Rdr_PrimEndFrame(void)
{
    sRdr *pRdr = &gRdr;
    u32 qwc;

    qwc = pRdr->aPrimQwc[pRdr->frameNumber & 1];

    if (pRdr->linesOn && qwc) {
        Rdr_AddDmaRefDirect(&pRdr->vifStream, pRdr->apPrimGifPack[pRdr->frameNumber & 1], qwc);
    }

    if (qwc > NUM_LINE_QWC) {
        while (1) {
            printf("Out of Prim mem\n");
        }
    }
}

/*
================
Rdr_PrimLine

Draws a line from p1 to p2, places in the world, with a colour for each end. What lies behind the camera or outside the GS's area of 4,096 by 4,096
points is cut off
================
*/
void Rdr_PrimLine(sVec3 *p1, sVec3 *p2, u8 r1, u8 g1, u8 b1, u8 a1, u8 r2, u8 g2, u8 b2, u8 a2)
{
    sRdr *pRdr = &gRdr;
    sRdrCamera *pCamera = pRdr->pCamera;
    float ooz;
    float sx1;
    float sy1;
    float sz1;
    float sx2;
    float sy2;
    float sz2;
    float x;
    float y;
    sVec3 vec;
    sVec3 pos1;
    sVec3 pos2;
    float ratio;
    u128 *pDst;
    u32 qwc;
    u32 clip;
    u32 clip1;
    u32 clip2;

    Vec3_Copy(&vec, p1);
    Vec3_SubEq(&vec, &pCamera->pos);
    Vec3_MulMatTransp(&pos1, &vec, &pCamera->mat);

    Vec3_Copy(&vec, p2);
    Vec3_SubEq(&vec, &pCamera->pos);
    Vec3_MulMatTransp(&pos2, &vec, &pCamera->mat);

    if (pos1.z < pCamera->minZ && pos2.z < pCamera->minZ) {
        return;
    }

    if (pos1.z < pCamera->minZ) {
        ratio = (pos2.z - pCamera->minZ) / (pos2.z - pos1.z);
        pos1.x = pos2.x + ratio * (pos1.x - pos2.x);
        pos1.y = pos2.y + ratio * (pos1.y - pos2.y);
        pos1.z = pCamera->minZ;
    } else if (pos2.z < pCamera->minZ) {
        ratio = (pos1.z - pCamera->minZ) / (pos1.z - pos2.z);
        pos2.x = pos1.x + ratio * (pos2.x - pos1.x);
        pos2.y = pos1.y + ratio * (pos2.y - pos1.y);
        pos2.z = pCamera->minZ;
    }

    ooz = 1.0f / pos1.z;
    sz1 = ooz * 42949672.96f;
    sx1 = pos1.x * ooz * pCamera->dValX + 2048.0f;
    sy1 = 2048.0f - pos1.y * ooz * pCamera->dValY;

    ooz = 1.0f / pos2.z;
    sz2 = ooz * 42949672.96f;
    sx2 = pos2.x * ooz * pCamera->dValX + 2048.0f;
    sy2 = 2048.0f - pos2.y * ooz * pCamera->dValY;

    CLIP_CODE(clip1, sx1, sy1);
    CLIP_CODE(clip2, sx2, sy2);

    // each round cuts off one end at one edge
    while (clip1 | clip2) {
        if (clip1 & clip2) {
            return;
        }

        clip = clip1 ? clip1 : clip2;

        if (clip & CLIP_LEFT) {
            y = sy1 + (sy2 - sy1) * (0.0f - sx1) / (sx2 - sx1);
            x = 0.0f;
        } else if (clip & CLIP_RIGHT) {
            y = sy1 + (sy2 - sy1) * (4095.0f - sx1) / (sx2 - sx1);
            x = 4095.0f;
        } else if (clip & CLIP_TOP) {
            x = sx1 + (sx2 - sx1) * (0.0f - sy1) / (sy2 - sy1);
            y = 0.0f;
        } else if (clip & CLIP_BOTTOM) {
            x = sx1 + (sx2 - sx1) * (4095.0f - sy1) / (sy2 - sy1);
            y = 4095.0f;
        }

        if (clip1) {
            sx1 = x;
            sy1 = y;
            CLIP_CODE(clip1, sx1, sy1);
        } else {
            sx2 = x;
            sy2 = y;
            CLIP_CODE(clip2, sx2, sy2);
        }
    }

    pDst = &pRdr->apPrimGifPack[pRdr->frameNumber & 1][pRdr->aPrimQwc[pRdr->frameNumber & 1]];

    qwc = Rdr_GifPrimNoTex((u64 *) pDst, 1);
    pRdr->aPrimQwc[pRdr->frameNumber & 1] += qwc;
    pDst += qwc;

    qwc = Rdr_GifVert((u64 *) pDst, 0, sx1, sy1, sz1, r1, g1, b1, a1);
    pRdr->aPrimQwc[pRdr->frameNumber & 1] += qwc;
    pDst += qwc;

    qwc = Rdr_GifVert((u64 *) pDst, 1, sx2, sy2, sz2, r2, g2, b2, a2);
    pRdr->aPrimQwc[pRdr->frameNumber & 1] += qwc;
}

/*
================
Rdr_PrimLineThick

As Rdr_PrimLine, but two lines side by side, for the sparks. A spark's line goes from its last place to the new one, and each end is seen as the
camera stood at that time: pingpong says which is the new one, p2 when it isn't 0. In the credits both ends are seen from where the camera is now
================
*/
void Rdr_PrimLineThick(sVec3 *p1, sVec3 *p2, u8 r1, u8 g1, u8 b1, u8 a1, u8 r2, u8 g2, u8 b2, u8 a2)
{
    sRdr *pRdr = &gRdr;                                     // our name
    sRdrCamera *pCamera = pRdr->pCamera;                    // our name
    float ooz;                                              // our name
    float sx1;                                              // our name
    float sy1;                                              // our name
    float sz1;                                              // our name
    float sx2;                                              // our name
    float sy2;                                              // our name
    float sz2;                                              // our name
    float x;                                                // our name
    float y;                                                // our name
    sVec3 vec;                                              // our name
    sVec3 pos1;                                             // our name
    sVec3 pos2;                                             // our name
    float ratio;                                            // our name
    float nx;                                               // our name: what the second line is moved by
    float ny;                                               // our name
    float len;                                              // our name: of nx and ny
    float sx3;                                              // our name: an end of the second line
    float sy3;                                              // our name
    float sx4;                                              // our name
    float sy4;                                              // our name
    u128 *pDst;                                             // our name
    u32 qwc;                                                // our name
    u32 clip;                                               // our name
    u32 clip1;                                              // our name
    u32 clip2;                                              // our name

    if (MainMode == 1 && SubMode == 13) {
        gRdrPrevCamera = gCamera;
    }

    if (pingpong) {
        Vec3_Copy(&vec, p1);
        Vec3_SubEq(&vec, &gRdrPrevCamera.pos);
        Vec3_MulMatTransp(&pos1, &vec, &gRdrPrevCamera.mat);

        Vec3_Copy(&vec, p2);
        Vec3_SubEq(&vec, &pCamera->pos);
        Vec3_MulMatTransp(&pos2, &vec, &pCamera->mat);
    } else {
        Vec3_Copy(&vec, p1);
        Vec3_SubEq(&vec, &gCamera.pos);
        Vec3_MulMatTransp(&pos1, &vec, &gCamera.mat);

        Vec3_Copy(&vec, p2);
        Vec3_SubEq(&vec, &gRdrPrevCamera.pos);
        Vec3_MulMatTransp(&pos2, &vec, &gRdrPrevCamera.mat);
    }

    if (pos1.z < pCamera->minZ && pos2.z < pCamera->minZ) {
        return;
    }

    if (pos1.z < pCamera->minZ) {
        ratio = (pos2.z - pCamera->minZ) / (pos2.z - pos1.z);
        pos1.x = pos2.x + ratio * (pos1.x - pos2.x);
        pos1.y = pos2.y + ratio * (pos1.y - pos2.y);
        pos1.z = pCamera->minZ;
    } else if (pos2.z < pCamera->minZ) {
        ratio = (pos1.z - pCamera->minZ) / (pos1.z - pos2.z);
        pos2.x = pos1.x + ratio * (pos2.x - pos1.x);
        pos2.y = pos1.y + ratio * (pos2.y - pos1.y);
        pos2.z = pCamera->minZ;
    }

    ooz = 1.0f / pos1.z;
    sz1 = ooz * 42949672.96f;
    sx1 = pos1.x * ooz * pCamera->dValX + 2048.0f;
    sy1 = 2048.0f - pos1.y * ooz * pCamera->dValY;

    ooz = 1.0f / pos2.z;
    sz2 = ooz * 42949672.96f;
    sx2 = pos2.x * ooz * pCamera->dValX + 2048.0f;
    sy2 = 2048.0f - pos2.y * ooz * pCamera->dValY;

    CLIP_CODE(clip1, sx1, sy1);
    CLIP_CODE(clip2, sx2, sy2);

    // each round cuts off one end at one edge
    while (clip1 | clip2) {
        if (clip1 & clip2) {
            return;
        }

        clip = clip1 ? clip1 : clip2;

        if (clip & CLIP_LEFT) {
            y = sy1 + (sy2 - sy1) * (0.0f - sx1) / (sx2 - sx1);
            x = 0.0f;
        } else if (clip & CLIP_RIGHT) {
            y = sy1 + (sy2 - sy1) * (4095.0f - sx1) / (sx2 - sx1);
            x = 4095.0f;
        } else if (clip & CLIP_TOP) {
            x = sx1 + (sx2 - sx1) * (0.0f - sy1) / (sy2 - sy1);
            y = 0.0f;
        } else if (clip & CLIP_BOTTOM) {
            x = sx1 + (sx2 - sx1) * (4095.0f - sy1) / (sy2 - sy1);
            y = 4095.0f;
        }

        if (clip1) {
            sx1 = x;
            sy1 = y;
            CLIP_CODE(clip1, sx1, sy1);
        } else {
            sx2 = x;
            sy2 = y;
            CLIP_CODE(clip2, sx2, sy2);
        }
    }

    // the second line lies one point beside the first
    nx = sy2 - sy1;
    ny = sx1 - sx2;
    len = Math_Sqrt(nx * nx + ny * ny);
    len = len >= 0.001f ? 1.0f / len : 1000.0f;
    nx *= len;
    ny *= len;
    sx3 = sx1 + nx;
    sy3 = sy1 + ny;
    sx4 = sx2 + nx;
    sy4 = sy2 + ny;

    pDst = &pRdr->apPrimGifPack[pRdr->frameNumber & 1][pRdr->aPrimQwc[pRdr->frameNumber & 1]];

    qwc = Rdr_GifPrimNoTex((u64 *) pDst, 1);
    pRdr->aPrimQwc[pRdr->frameNumber & 1] += qwc;
    pDst += qwc;

    qwc = Rdr_GifVert((u64 *) pDst, 0, sx1, sy1, sz1, r1, g1, b1, a1);
    pRdr->aPrimQwc[pRdr->frameNumber & 1] += qwc;
    pDst += qwc;

    qwc = Rdr_GifVert((u64 *) pDst, 1, sx2, sy2, sz2, r2, g2, b2, a2);
    pRdr->aPrimQwc[pRdr->frameNumber & 1] += qwc;
    pDst += qwc;

    qwc = Rdr_GifVert((u64 *) pDst, 0, sx3, sy3, sz1, r1, g1, b1, a1);
    pRdr->aPrimQwc[pRdr->frameNumber & 1] += qwc;
    pDst += qwc;

    qwc = Rdr_GifVert((u64 *) pDst, 1, sx4, sy4, sz2, r2, g2, b2, a2);
    pRdr->aPrimQwc[pRdr->frameNumber & 1] += qwc;
}

/*
================
Rdr_PrimAdd

The lines that follow are added to the picture
================
*/
void Rdr_PrimAdd(void)
{
    sRdr *pRdr = &gRdr;                                     // our name

    pRdr->aPrimQwc[pRdr->frameNumber & 1] +=
            Rdr_GifLineStateAdd((u64 *) &pRdr->apPrimGifPack[pRdr->frameNumber & 1][pRdr->aPrimQwc[pRdr->frameNumber & 1]]);
}

/*
================
Rdr_PrimDefault

The lines that follow cover the picture again
================
*/
void Rdr_PrimDefault(void)
{
    sRdr *pRdr = &gRdr;                                     // our name

    pRdr->aPrimQwc[pRdr->frameNumber & 1] +=
            Rdr_GifLineState((u64 *) &pRdr->apPrimGifPack[pRdr->frameNumber & 1][pRdr->aPrimQwc[pRdr->frameNumber & 1]]);
}

/*
================
Rdr_PrimSpInit

Gets the memory for the triangles' packets of two frames
================
*/
void Rdr_PrimSpInit(void)
{
    sRdrPrimSp *pSp = &gRdr_PrimSp;

    pSp->apPrimDma[0] = Mem_Malloc(NUM_PACKETS * sizeof(sRdrPrimDmaPacket), "Prim Sp Dma Packets");
    pSp->apPrimDma[1] = Mem_Malloc(NUM_PACKETS * sizeof(sRdrPrimDmaPacket), "Prim Sp Dma Packets");

    memset(pSp->apPrimDma[0], 0, NUM_PACKETS * sizeof(sRdrPrimDmaPacket));
    memset(pSp->apPrimDma[1], 0, NUM_PACKETS * sizeof(sRdrPrimDmaPacket));
}

/*
================
Rdr_PrimSpDmaCont

Prepares a packet of triangles: it goes to the free buffer of the vector unit, whose program starts at progAddr then, and the next packet follows
================
*/
void Rdr_PrimSpDmaCont(sRdrPrimDmaPacket *pDmaPkt, u32 progAddr)
{
    sVifCode *pVifCode;

    pDmaPkt->dmaTag.id = DMA_CNT;
    pDmaPkt->dmaTag.qwc = 256 + 1;                         // the triangles, and the commands behind them

    pVifCode = pDmaPkt->dmaTag.vif;
    pVifCode->immediate = 0x404;                           // each vector follows the one before
    pVifCode->num = 0;
    pVifCode->cmd = VIF_STCYCL;

    pVifCode++;
    pVifCode->immediate = 0x8000;                          // from the start of the free buffer on
    pVifCode->num = 0;                                     // 256 of them
    pVifCode->cmd = VIF_UNPACK_V4_32;

    pVifCode = pDmaPkt->aVif;
    pVifCode->immediate = progAddr;
    pVifCode->num = 0;
    pVifCode->cmd = VIF_MSCAL;
}

/*
================
Rdr_PrimSpDmaRet

Makes a packet the last one of its list, which waits for the vector unit then
================
*/
void Rdr_PrimSpDmaRet(sRdrPrimDmaPacket *pDmaPkt)
{
    sVifCode *pVifCode;

    pDmaPkt->dmaTag.id = DMA_RET;

    pVifCode = &pDmaPkt->aVif[1];
    pVifCode->cmd = VIF_FLUSH;
    pVifCode->num = 0;
    pVifCode->immediate = 0;
}

/*
================
Rdr_PrimSpStartFrame

Begins a new frame's triangles
================
*/
void Rdr_PrimSpStartFrame(void)
{
    u32 lp;
    sRdrPrimDmaPacket *pDma;
    sRdrPrimSp *pSp = &gRdr_PrimSp;

    pSp->numTri = 0;
    pSp->numDma = 0;
    pSp->full = 0;

    Rdr_PrimSpStartChain();

    pDma = pSp->pStartDma;
    for (lp = 0; lp < NUM_PACKETS; lp++) {
        Rdr_PrimSpDmaCont(pDma, 0);
        pDma++;
    }
}

/*
================
Rdr_PrimSpStartChain

Begins a new list of triangles, in the next free packet. Rdr_PrimSpRender draws it
================
*/
void Rdr_PrimSpStartChain(void)
{
    sRdrPrimSp *pSp = &gRdr_PrimSp;

    if (pSp->numDma == 0) {
        pSp->numDma = 1;
        pSp->numTriInCurrDma = 0;
        pSp->numTri = 0;
        pSp->pStartDma = pSp->apPrimDma[gRdr.frameNumber & 1];
        pSp->pCurrDma = pSp->pStartDma;
    } else if (pSp->numTriInCurrDma == 0) {
        pSp->pStartDma = pSp->pCurrDma;
    } else if (pSp->numDma < NUM_PACKETS) {
        pSp->numDma++;
        pSp->pCurrDma++;
        pSp->pStartDma = pSp->pCurrDma;
        pSp->numTriInCurrDma = 0;
        pSp->numTri = 0;
    } else {
        pSp->full = 1;
    }
}

/*
================
Rdr_PrimSpWriteStrip

Writes a triangle as a strip of its own, in the form that the vector unit's program takes: a head, three points, and an empty point as the end. The
place in the texture and two whole numbers hide in unused parts of the normals: the colour's number in x, the number of points in w
================
*/
void Rdr_PrimSpWriteStrip(sRdrVUStrip *pVUStrip, sRdrPrimTri *pTri)
{
    sRdrVUStripVert *pVUVert;
    u32 lp;

    pVUStrip->tex0 = 0;
    pVUStrip->tex1 = 1;

    pVUVert = (sRdrVUStripVert *) (pVUStrip + 1);

    for (lp = 0; lp < 3; lp++, pVUVert++) {
        pVUVert->norm = pTri->vertNorm[lp];
        pVUVert->norm.w = pTri->uv[lp].x;

        pVUVert->xyzw = pTri->xyzw[lp];
        pVUVert->xyzw.w = 1.0f - pTri->uv[lp].y;

        *(u32 *) &pVUVert->norm.x = (*(u32 *) &pVUVert->norm.x & 0xFFFFFF00) | (pTri->rgba[lp] & 0xFF);
        *(u32 *) &pVUVert->norm.w = (*(u32 *) &pVUVert->norm.w & 0xFFFFFF00) | 3;
    }

    memset(pVUVert, 0, sizeof(sRdrVUStripVert));
}

/*
================
Rdr_PrimSpAddTri

Adds a triangle to the list. When all packets are full it is left out. vuEntryPoint is the place in the vector unit's program that its packet starts
at
================
*/
void Rdr_PrimSpAddTri(sRdrPrimTri *pTri, u32 vuEntryPoint)
{
    sRdrPrimSp *pSp = &gRdr_PrimSp;

    if (pSp->full) {
        return;
    }

    if (pSp->numTriInCurrDma >= TRIS_IN_PACKET) {
        if (pSp->numDma < NUM_PACKETS) {
            pSp->numDma++;
            pSp->pCurrDma++;
            pSp->numTriInCurrDma = 0;
        } else {
            pSp->full = 1;
            return;
        }
    }

    // a triangle takes 7 vectors
    Rdr_PrimSpWriteStrip((sRdrVUStrip *) &pSp->pCurrDma->aQw[pSp->numTriInCurrDma * 7], pTri);

    pSp->pCurrDma->aVif[0].immediate = vuEntryPoint;

    pSp->numTri++;
    pSp->numTriInCurrDma++;
}

/*
================
Rdr_PrimSpRender

Draws the list that Rdr_PrimSpStartChain has begun
================
*/
void Rdr_PrimSpRender(sRdrDmaStream *pDmaStream)
{
    sRdrPrimSp *pSp = &gRdr_PrimSp;

    if (pSp->numTri) {
        Rdr_PrimSpDmaRet(pSp->pCurrDma);
        Rdr_AddDmaCall(pDmaStream, pSp->pStartDma);
    }
}
