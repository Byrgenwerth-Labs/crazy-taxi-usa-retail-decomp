// strm.c -- streams from the disc. The driver on the I/O processor does the work; each function here sends it one command and waits for the answer.
// The driver answers in the memory that the command came in. A stream number below zero in it is an error: then the functions return -1

#include "common.h"

#define STRM_RPC_NUMBER 0x80015689                          // our name: the number under which the driver can be found

// the driver's commands, our names: each is named after the function that sends it
#define STRM_CMD_INIT 0
#define STRM_CMD_CREATE_STREAM 1
#define STRM_CMD_DESTROY_STREAM 2
#define STRM_CMD_GET_STATE 5
#define STRM_CMD_OPEN_SOURCE 10
#define STRM_CMD_CLOSE_SOURCE 11
#define STRM_CMD_READ_SOURCE 12
#define STRM_CMD_GET_SIZE 13                                // guess: the number that is free between the others
#define STRM_CMD_GET_TOC 14
#define STRM_CMD_OPEN_FILE 15
#define STRM_CMD_CLOSE_FILE 16
#define STRM_CMD_READ_FILE 17
#define STRM_CMD_GET_FILE_SIZE 18
#define STRM_CMD_OPEN_FROM_BANK 22
#define STRM_CMD_PLAY 28
#define STRM_CMD_STOP 29
#define STRM_CMD_GOBBLE_AUDIO 100

static sceSifClientData gStrm_sifData;

/*
================
Strm_Init

Finds the driver and tells it how many streams and sources there will be. Returns the number of streams, or -1
================
*/
s32 Strm_Init(int numStreams, int numSources, eStrm_Source source)
{
    sStrmIOP_InitDesc id;


    do {
        if (sceSifBindRpc(&gStrm_sifData, STRM_RPC_NUMBER, 0) < 0) {
            printf("Could not bind the RPC interface for streaming\n");

            return -1;
        }
    } while (!gStrm_sifData.serve);


    id.streams = numStreams;
    id.sources = numSources;
    id.source = source;

    sceSifCallRpc(&gStrm_sifData, STRM_CMD_INIT, 0, &id, sizeof(id), &id, sizeof(id), NULL, 0);

    if (id.streams != numStreams) {
        return -1;
    }

    return numStreams;
}

/*
================
Strm_CreateStream

Sets a stream up for one kind of data, with a buffer of this size
================
*/
s32 Strm_CreateStream(int stream, int source, int size, eStrm_Type type)
{
    sStrmIOP_StreamDesc sd;

    sd.stream = stream;
    sd.source = source;
    sd.type = type;
    sd.size = size;

    sceSifCallRpc(&gStrm_sifData, STRM_CMD_CREATE_STREAM, 0, &sd, sizeof(sd), &sd, sizeof(sd), NULL, 0);

    if (sd.stream < 0) {
        return -1;
    }

    return sd.stream;
}

/*
================
Strm_DestroyStream
================
*/
s32 Strm_DestroyStream(int stream)
{
    sStrmIOP_StreamNoDesc snd;

    snd.stream = stream;

    sceSifCallRpc(&gStrm_sifData, STRM_CMD_DESTROY_STREAM, 0, &snd, sizeof(snd), &snd, sizeof(snd), NULL, 0);

    if (snd.stream < 0) {
        return -1;
    }

    return snd.stream;
}

/*
================
Strm_OpenSource
================
*/
s32 Strm_OpenSource(int stream, char *pFilename)
{
    sStrmIOP_OpenSource os;

    os.stream = stream;
    strcpy(os.filename, pFilename);

    sceSifCallRpc(&gStrm_sifData, STRM_CMD_OPEN_SOURCE, 0, &os, sizeof(os), &os, sizeof(os), NULL, 0);

    if (os.stream < 0) {
        return -1;
    }

    return os.stream;
}

/*
================
Strm_CloseSource
================
*/
s32 Strm_CloseSource(int stream)
{
    sStrmIOP_StreamNoDesc snd;

    snd.stream = stream;

    sceSifCallRpc(&gStrm_sifData, STRM_CMD_CLOSE_SOURCE, 0, &snd, sizeof(snd), &snd, sizeof(snd), NULL, 0);

    if (snd.stream < 0) {
        return -1;
    }

    return snd.stream;
}

/*
================
Strm_GetState

What the stream does at the moment. With `block` the driver answers only when it is done (guess, from the name). `percentage` may be NULL
================
*/
eStrm_State Strm_GetState(int stream, int block, int *percentage)
{
    sStrmIOP_StreamState ss;

    ss.stream = stream;
    ss.block = block;

    sceSifCallRpc(&gStrm_sifData, STRM_CMD_GET_STATE, 0, &ss, sizeof(ss), &ss, sizeof(ss), NULL, 0);

    if (ss.stream < 0) {
        return -1;
    }

    if (percentage) {
        *percentage = ss.percentage;
    }

    return ss.state;
}

/*
================
Strm_GetSize

Not finished: it always gives the same size
================
*/
s32 Strm_GetSize(int stream, char *filename)
{
    sStrmIOP_GetSize gs;

    return 260000;

    // never reached. guess: it was to ask the driver, as the other functions here do
    sceSifCallRpc(&gStrm_sifData, STRM_CMD_GET_SIZE, 0, &gs, sizeof(gs), &gs, sizeof(gs), NULL, 0);
}

/*
================
Strm_ReadSource

Loads a whole file. The cache is written back first, so that nothing of it can overwrite the data that arrives
================
*/
s32 Strm_ReadSource(int stream, char *filename, void *pDst)
{
    sStrmIOP_ReadSource r;

    FlushCache(WRITEBACK_DCACHE);

    r.stream = stream;
    strcpy(r.filename, filename);
    r.eeMemLocation = (u32) pDst;

    sceSifCallRpc(&gStrm_sifData, STRM_CMD_READ_SOURCE, 0, &r, sizeof(r), &r, sizeof(r), NULL, 0);

    if (r.stream < 0) {
        return -1;
    }

    return r.stream;
}

/*
================
Strm_OpenFile
================
*/
s32 Strm_OpenFile(int stream, char *filename)
{
    sStrmIOP_OpenSource os;

    os.stream = stream;
    strcpy(os.filename, filename);

    sceSifCallRpc(&gStrm_sifData, STRM_CMD_OPEN_FILE, 0, &os, sizeof(os), &os, sizeof(os), NULL, 0);

    if (os.stream < 0) {
        return -1;
    }

    return os.stream;
}

/*
================
Strm_CloseFile
================
*/
s32 Strm_CloseFile(int stream)
{
    sStrmIOP_StreamNoDesc snd;

    snd.stream = stream;

    sceSifCallRpc(&gStrm_sifData, STRM_CMD_CLOSE_FILE, 0, &snd, sizeof(snd), &snd, sizeof(snd), NULL, 0);

    if (snd.stream < 0) {
        return -1;
    }

    return snd.stream;
}

/*
================
Strm_ReadFile

Loads `count` bytes of the open file, from `start` on. Strm_GetState tells when they are there
================
*/
s32 Strm_ReadFile(int stream, u32 start, u32 count, void *pDst)
{
    sStrmIOP_ReadFile rf;

    FlushCache(WRITEBACK_DCACHE);

    rf.stream = stream;
    rf.start = start;
    rf.count = count;
    rf.eeMemLocation = (u32) pDst;

    sceSifCallRpc(&gStrm_sifData, STRM_CMD_READ_FILE, 0, &rf, sizeof(rf), &rf, sizeof(rf), NULL, 0);

    if (rf.stream < 0) {
        return -1;
    }

    return rf.stream;
}

/*
================
Strm_GetFileSize

The size of the open file
================
*/
s32 Strm_GetFileSize(int stream)
{
    sStrmIOP_GetFileSize gfs;

    gfs.stream = stream;

    sceSifCallRpc(&gStrm_sifData, STRM_CMD_GET_FILE_SIZE, 0, &gfs, sizeof(gfs), &gfs, sizeof(gfs), NULL, 0);

    if (gfs.stream < 0) {
        return -1;
    }

    return gfs.size;
}

/*
================
Strm_GobbleAudio
================
*/
s32 Strm_GobbleAudio(int stream, int bytes)
{
    sStrmIOP_GobbleAudio ga;

    ga.stream = stream;
    ga.bytes = bytes;

    sceSifCallRpc(&gStrm_sifData, STRM_CMD_GOBBLE_AUDIO, 0, &ga, sizeof(ga), &ga, sizeof(ga), NULL, 0);

    if (ga.stream < 0) {
        return -1;
    }

    return ga.stream;
}

/*
================
Strm_OpenFromBank

Opens one sound of a bank. What the driver says about it goes to those of the three pointers that aren't NULL
================
*/
s32 Strm_OpenFromBank(int stream, char *filename, u32 *samples, u16 *channels, u16 *rate)
{
    sStrmIOP_OpenSource os;

    os.stream = stream;
    strcpy(os.filename, filename);

    sceSifCallRpc(&gStrm_sifData, STRM_CMD_OPEN_FROM_BANK, 0, &os, sizeof(os), &os, sizeof(os), NULL, 0);

    if (os.stream < 0) {
        printf("STRM: Gobble failed\n");
        BREAKPOINT();

        return -1;
    }

    if (samples) {
        *samples = os.samples;
    }
    if (channels) {
        *channels = os.channels;
    }
    if (rate) {
        *rate = os.rate;
    }

    return os.stream;
}

/*
================
Strm_Play
================
*/
s32 Strm_Play(int stream, int loop)
{
    sStrmIOP_Play p;

    p.stream = stream;
    p.loop = loop;

    sceSifCallRpc(&gStrm_sifData, STRM_CMD_PLAY, 0, &p, sizeof(p), &p, sizeof(p), NULL, 0);

    if (p.stream < 0) {
        return -1;
    }

    return p.stream;
}

/*
================
Strm_Stop
================
*/
s32 Strm_Stop(int stream)
{
    sStrmIOP_StreamNoDesc snd;

    snd.stream = stream;

    sceSifCallRpc(&gStrm_sifData, STRM_CMD_STOP, 0, &snd, sizeof(snd), &snd, sizeof(snd), NULL, 0);

    if (snd.stream < 0) {
        return -1;
    }

    return snd.stream;
}

/*
================
Strm_GetToc

Loads the list of what the open bank has
================
*/
s32 Strm_GetToc(int stream, sStrmEntry *pEntries)
{
    sStrmIOP_ReadSource r;

    FlushCache(WRITEBACK_DCACHE);

    r.stream = stream;
    r.eeMemLocation = (u32) pEntries;

    sceSifCallRpc(&gStrm_sifData, STRM_CMD_GET_TOC, 0, &r, sizeof(r), &r, sizeof(r), NULL, 0);

    if (r.stream < 0) {
        return -1;
    }

    return r.stream;
}
