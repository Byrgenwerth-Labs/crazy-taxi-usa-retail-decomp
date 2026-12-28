// mpeg.c -- plays films: the image processing unit decodes one picture after the other in the background, and an interrupt tells when it is done

#include "common.h"

#define MPEG_MAX_MOVIES 8

// What follows a tag of a DMA chain, its id. The names are ours
#define DMA_TAG_REFE 0                                      // data from another address, and the end
#define DMA_TAG_REF 3                                       // data from another address

// sIdec_Movie::status, and the status of Mpeg_SetMovieStatus. The names are ours
#define MOVIE_PLAY 1                                        // is to begin from the start
#define MOVIE_STOPPED 2
#define MOVIE_LOOP 4                                        // begins again at the end
#define MOVIE_NO_LOOP 8                                     // only for Mpeg_SetMovieStatus

static void SetToIPUtags(u32 *tag, u8 *p, int size);
static void SetDMAtoIPU(u32 *tag);
static void SetDMAfromIPU(sIdec_Movie *movie, sceIpuRGB32 *rgb32, int count);
static u32 GetFlags(void);

void *gpBuffer = NULL;
sMpegClass gMpegVar;

/*
================
scTag

Writes a tag of a DMA chain
================
*/
inline void scTag(u32 *p, void *addr, u32 id, u32 qwc)
{
    *(u_long *) p = ((u_long) (u32) addr << 32) | ((u_long) id << 28) | qwc;
}

/*
================
Mpeg_Init

Prepares the films, and the interrupt at the end of each picture
================
*/
void Mpeg_Init(void)
{
    sMpegClass *pMG = &gMpegVar;
    s32 i;

    for (i = 0; i < MPEG_MAX_MOVIES; i++) {
        pMG->files[i] = NULL;
        pMG->movies[i].dataFile = NULL;
        pMG->movies[i].pPath3tag2 = NULL;
    }

    pMG->repeatFrame = -1;
    pMG->curMovie = -1;
    pMG->numMovies = 0;

    pMG->handlerID = AddDmacHandler(DMAC_FROM_IPU, Mpeg_Handler, 0);
    EnableDmac(DMAC_FROM_IPU);
}

/*
================
Mpeg_Term

Frees all films
================
*/
void Mpeg_Term(void)
{
    sMpegClass *pMG = &gMpegVar;
    s32 i;

    for (i = 0; i < MPEG_MAX_MOVIES; i++) {
        if (pMG->movies[i].dataFile) {
            Mpeg_FreeMovie(i);
        }
    }

    DisableDmac(DMAC_FROM_IPU);
    RemoveDmacHandler(DMAC_FROM_IPU, pMG->handlerID);
}

/*
================
Mpeg_AddMovie

Adds a film that is in memory and lets it begin. It needs memory for its pictures: the one at `addr`, or some of its own if that is NULL. Returns
its number
================
*/
s32 Mpeg_AddMovie(u8 *data, s32 size, s32 xPos, s32 yPos, void *addr)
{
    sMpegClass *pMG = &gMpegVar;
    s32 i;

    gpBuffer = addr;

    if (pMG->numMovies > MPEG_MAX_MOVIES) {    // BUG: with 8 films there is no place left either
        return 0;
    }

    for (i = 0; i < MPEG_MAX_MOVIES; i++) {
        if (!pMG->movies[i].dataFile) {
            break;
        }
    }

    pMG->movies[i].dataSize = size;
    pMG->movies[i].dataFile = data;
    pMG->movies[i].origin_x = xPos;
    pMG->movies[i].origin_y = yPos;

    Mpeg_ReadIPUHeader(&pMG->movies[i], addr);

    sceIpuInit();
    pMG->movies[i].status = MOVIE_PLAY;
    pMG->numMovies++;

    return i;
}

/*
================
Mpeg_FreeMovie

Takes a film out. If the last one was added with memory of the caller's, nothing is freed
================
*/
void Mpeg_FreeMovie(s32 movieNum)
{
    sMpegClass *pMG = &gMpegVar;

    if (gpBuffer) {
        if (pMG->movies[movieNum].dataFile) {
            pMG->movies[movieNum].dataFile = NULL;
            pMG->movies[movieNum].pPath3tag2 = NULL;
            pMG->numMovies--;
        }
    } else {
        if (pMG->movies[movieNum].dataFile) {
            Mem_Free(pMG->movies[movieNum].pPath3tag);
            if (pMG->movies[movieNum].pPath3tag2) {
                Mem_Free(pMG->movies[movieNum].pPath3tag2);
            }
            Mem_Free(pMG->movies[movieNum].dataTags);
            Mem_Free(pMG->movies[movieNum].cscBuff);

            pMG->movies[movieNum].dataFile = NULL;
            pMG->movies[movieNum].pPath3tag2 = NULL;
            pMG->numMovies--;
        }
    }
}

/*
================
Mpeg_PlayFirstMovie

Decodes a picture of the first film in every second frame and loads it into both frame buffers, one after the other
================
*/
void Mpeg_PlayFirstMovie(void)
{
    sMpegClass *pMG = &gMpegVar;
    s32 i;
    sIdec_Movie *movie;

    if (!(gRdr.frameNumber & 1)) {
        for (i = 0; i < MPEG_MAX_MOVIES; i++) {
            movie = &pMG->movies[i];

            if (movie->dataFile) {
                if (!(movie->status & MOVIE_STOPPED)) {
                    pMG->curMovie = i;
                    pMG->repeatFrame = i;
                    sceIpuInit();
                    Mpeg_DecodeMovieToMem(movie);
                    break;
                }
            }
        }

        if (pMG->repeatFrame != -1) {
            movie = &pMG->movies[pMG->repeatFrame];

            if (movie->dataFile) {
                sceGsSyncPath(0, 0);
                Ldi_LoadImage(movie->pPath3tag);
            }
        }
    } else {
        if (pMG->repeatFrame != -1) {
            movie = &pMG->movies[pMG->repeatFrame];

            if (movie->dataFile) {
                sceGsSyncPath(0, 0);
                Ldi_LoadImage(movie->pPath3tag2);
            }
        }
    }
}

/*
================
Mpeg_GetMovieStatus

MOVIE_PLAY before the first picture, MOVIE_STOPPED behind the last one, and 0 in between or if there is no such film
================
*/
s32 Mpeg_GetMovieStatus(s32 movieNum)
{
    sMpegClass *pMG = &gMpegVar;
    sIdec_Movie *movie;

    movie = &pMG->movies[movieNum];

    if (movie->dataFile) {
        if (movie->status & MOVIE_PLAY) {
            return MOVIE_PLAY;
        }
        if (movie->status & MOVIE_STOPPED) {
            return MOVIE_STOPPED;
        }
    }

    return 0;
}

/*
================
Mpeg_SetMovieStatus

Changes what a film does. The bits are MOVIE_PLAY to go on with it, MOVIE_STOPPED to stop it, MOVIE_LOOP to begin again at the end and MOVIE_NO_LOOP
not to
================
*/
void Mpeg_SetMovieStatus(s32 movieNum, s32 status)
{
    sMpegClass *pMG = &gMpegVar;
    sIdec_Movie *movie;

    movie = &pMG->movies[movieNum];

    if (movie->dataFile) {
        if ((status & MOVIE_PLAY) && (movie->status & MOVIE_STOPPED)) {
            movie->status ^= MOVIE_STOPPED;
        }
        if ((status & MOVIE_STOPPED) && !(movie->status & MOVIE_STOPPED)) {
            movie->status |= MOVIE_STOPPED;
        }
        if ((status & MOVIE_LOOP) && !(movie->status & MOVIE_LOOP)) {
            movie->status |= MOVIE_LOOP;
        }
        if ((status & MOVIE_NO_LOOP) && (movie->status & MOVIE_LOOP)) {
            movie->status ^= MOVIE_LOOP;
        }
    }
}

/*
================
Mpeg_Handler

The interrupt at the end of a picture. Behind a film with only one packet for its pictures it goes on with the next film
================
*/
int Mpeg_Handler(s32 ch)
{
    sMpegClass *pMG = &gMpegVar;
    s32 i;

    *IPU_CMD = 0x40000020;    // over the 32 bits behind the picture
    sceIpuSync(0, 0);
    sceIpuStopDMA(&pMG->movies[pMG->curMovie].env);

    pMG->movies[pMG->curMovie].frame_cnt++;

    if (!pMG->movies[pMG->curMovie].pPath3tag2) {
        for (i = pMG->curMovie + 1; i < MPEG_MAX_MOVIES; i++) {
            if (pMG->movies[i].dataFile && !(pMG->movies[i].status & MOVIE_STOPPED)) {
                pMG->curMovie = i;
                Mpeg_DecodeMovieToMem(&pMG->movies[i]);
                break;
            }
        }
    }

    ExitHandler();
    return 0;
}

/*
================
Mpeg_ReadIPUHeader

Takes the size and the number of pictures from the head of a film, and shares out the memory at `addr`, or gets some if that is NULL. There is one
packet for each of the two frame buffers
================
*/
void Mpeg_ReadIPUHeader(sIdec_Movie *movie, void *addr)
{
    u8 *allocAddr;

    movie->width = ((u16 *) movie->dataFile)[4];
    movie->height = ((u16 *) movie->dataFile)[5];
    movie->nframes = ((u32 *) movie->dataFile)[3] - 1;

    movie->frame_cnt = movie->nframes;
    movie->mbx = movie->width >> 4;
    movie->mby = movie->height >> 4;
    movie->format = 0;

    if (addr) {
        movie->cscBuff = addr;
        allocAddr = (u8 *) addr + movie->width * movie->height * 4;

        movie->texbp = 0;
        movie->pPath3tag = (u32 *) allocAddr;
        movie->texbw = 10;
        allocAddr += (movie->mbx * movie->mby * 6 + 10) * 16;
        Ldi_SetLoadImageTags(movie->pPath3tag, movie->cscBuff, movie);

        movie->texbp = 0xA00;
        movie->pPath3tag2 = (u32 *) allocAddr;
        allocAddr += (movie->mbx * movie->mby * 6 + 10) * 16;
        Ldi_SetLoadImageTags(movie->pPath3tag2, movie->cscBuff, movie);

        movie->dataTags = (u32 *) allocAddr;
    } else {
        movie->cscBuff = Mem_Malloc(movie->width * movie->height * 4, "MPEG");

        movie->texbp = 0;
        movie->pPath3tag = Mem_Malloc((movie->mbx * movie->mby * 6 + 10) * 16, "MPEG");
        movie->texbw = 10;
        Ldi_SetLoadImageTags(movie->pPath3tag, movie->cscBuff, movie);

        movie->texbp = 0xA00;
        movie->pPath3tag2 = Mem_Malloc((movie->mbx * movie->mby * 6 + 10) * 16, "MPEG");
        Ldi_SetLoadImageTags(movie->pPath3tag2, movie->cscBuff, movie);

        movie->dataTags = Mem_Malloc((movie->dataSize / 0xFFFF0 + 1) * 4 + 64, "MPEG");
    }
}

/*
================
Mpeg_DecodeMovieToMem

Starts the decoding of a film's next picture. Mpeg_Handler hears of its end. A film that isn't to begin again is stopped behind its last picture
================
*/
void Mpeg_DecodeMovieToMem(sIdec_Movie *movie)
{
    u32 flag;

    if (movie->frame_cnt == movie->nframes) {
        if (!(movie->status & (MOVIE_PLAY | MOVIE_LOOP))) {
            movie->status |= MOVIE_STOPPED;
            return;
        }

        SetToIPUtags(movie->dataTags, movie->dataFile + 16, movie->dataSize);

        *IPU_CTRL = 0x40000000;    // reset
        sceIpuSync(0, 0);

        *IPU_CMD = 0;
        sceIpuSync(0, 0);

        SetDMAtoIPU(movie->dataTags);

        *IPU_CTRL = 0;

        sceIpuStopDMA(&movie->env);

        movie->frame_cnt = 0;
        if (movie->status & MOVIE_PLAY) {
            movie->status ^= MOVIE_PLAY;
        }
    }

    sceIpuRestartDMA(&movie->env);

    SetDMAfromIPU(movie, movie->cscBuff, movie->mbx * movie->mby);

    // the byte in front of each picture says how it is packed
    flag = GetFlags();

    *IPU_CTRL = (flag & ~4) << 16;

    if (movie->format == 0) {
        *IPU_CMD = 0x14010000 | (((flag >> 2) & 1) << 24);
    } else {
        *IPU_CMD = 0x1C010000 | (((flag >> 2) & 1) << 24);
    }
    sceIpuSync(0, 0);
}

/*
================
SetToIPUtags

Writes the DMA chain that sends a film to the image processing unit, in pieces of less than a megabyte
================
*/
static void SetToIPUtags(u32 *tag, u8 *p, int size)
{
    s32 chunksize;
    u32 *unctag = (u32 *) (((u32) tag & 0x0FFFFFFF) | 0x20000000);    // past the cache
    u8 *dmap = (u8 *) ((u32) p & 0x0FFFFFFF);

    while (size > 0) {
        chunksize = size > 0xFFFF0 ? 0xFFFF0 : size;
        size -= chunksize;
        scTag(unctag, dmap, size ? DMA_TAG_REF : DMA_TAG_REFE, (chunksize + 15) / 16);
        dmap += chunksize;
        unctag += 4;
    }
}

/*
================
SetDMAtoIPU

Starts to send the film to the image processing unit
================
*/
static void SetDMAtoIPU(u32 *tag)
{
    *D4_TADR = (u32) tag & 0x0FFFFFFF;
    *D4_QWC = 0;
    *D4_CHCR = 0x105;    // start, from memory, as a chain
}

/*
================
SetDMAfromIPU

Starts to fetch a picture from it. `count` is the number of its blocks of 16 by 16 pixels
================
*/
static void SetDMAfromIPU(sIdec_Movie *movie, sceIpuRGB32 *rgb32, int count)
{
    *D3_MADR = (u32) rgb32 & 0x0FFFFFFF;

    if (movie->format == 0) {
        *D3_QWC = count * (16 * 16 * 4 / 16);
    } else {
        *D3_QWC = count * (16 * 16 * 2 / 16);
    }
    *D3_CHCR = 0x100;    // start
}

/*
================
GetFlags

Reads the byte in front of a picture
================
*/
static u32 GetFlags(void)
{
    u32 ret;

    *IPU_CMD = 0x40000000;
    sceIpuSync(0, 0);
    ret = *IPU_CMD;
    ret >>= 24;
    sceIpuSync(0, 0);
    *IPU_CMD = 0x40000008;
    sceIpuSync(0, 0);

    return ret;
}
