// disc.c -- reading files and playing music from the disc while the game goes on. A driver on the I/O processor does the work, and works on
// several channels

#include "common.h"

#define DISC_RPC_ID 0x80015688                              // our names: the driver's number and its commands
#define DISC_RPC_PLAY_ADS 0
#define DISC_RPC_READ_FILE 1
#define DISC_RPC_GET_STATE 3

#define DISC_CHANNEL_FILE 1                                 // reads files

int gDiscOp = 0;
int gDiscFh = -1;
static int gDiscInit = 0;
void *gDiscAddr;
static sDiscState disc_rpc_channel_state[6];
static unsigned char disc_rpc_buf[256];                     // the command's number, a file's name from the fifth byte on
static sceSifClientData disc_rpc_cd;

/*
================
Disc_Init

Waits until the driver answers. Returns 0, or 1 after an error
================
*/
int Disc_Init(void)
{
    if (!gDiscInit) {
        sceSifInitRpc(0);

        do {
            if (sceSifBindRpc(&disc_rpc_cd, DISC_RPC_ID, 0) < 0) {
                printf("error: sceSifBindRpc \n");
                return 1;
            }
        } while (!disc_rpc_cd.serve);

        gDiscInit = 1;
    }

    return 0;
}

/*
================
Disc_FrameUpdate

Asks the driver for the state of its channels, which Disc_ChannelState then returns
================
*/
void Disc_FrameUpdate(u32 usec)
{
    if (gDiscInit) {
        sceSifCallRpc(&disc_rpc_cd, DISC_RPC_GET_STATE, 0, NULL, 0, disc_rpc_channel_state, sizeof(disc_rpc_channel_state), NULL, 0);
    }
}

/*
================
Disc_Term
================
*/
void Disc_Term(void)
{
}

/*
================
Disc_FileSizeBackground

Waits for the file that is being read, and then gets the length of another one. In spite of its name it returns when the length is known
================
*/
void Disc_FileSizeBackground(char *pName, u32 *pSize)
{
    int len;

    if (gDiscInit) {
        while (Disc_ChannelState(DISC_CHANNEL_FILE, NULL, NULL, NULL) > 0) {
            Disc_FrameUpdate(100);
        }

        gDiscOp = 1;
        gDiscAddr = pSize;

        gDiscFh = sceOpen(pName, SCE_RDONLY);
        len = sceLseek(gDiscFh, 0, SCE_SEEK_END);
        if (gDiscAddr) {
            *(u32 *) gDiscAddr = len;
        }

        sceClose(gDiscFh);
        gDiscFh = -1;
        gDiscOp = 0;
    }
}

/*
================
Disc_FileReadBackground
================
*/
void Disc_FileReadBackground(char *fname, void *pAddr, u32 size)
{
    Disc_FileReadPartBackground(fname, pAddr, size, 0);
}

/*
================
Disc_FileReadPartBackground

Waits for the file that is being read, and then has the driver read another one.
BUG: the driver gets the file's name only, not where to read it to, nor how much of it
================
*/
void Disc_FileReadPartBackground(char *fname, void *pAddr, u32 size, u32 from)
{
    if (gDiscInit) {
        while (Disc_ChannelState(DISC_CHANNEL_FILE, NULL, NULL, NULL) > 0) {
            Disc_FrameUpdate(100);
        }

        *(int *) disc_rpc_buf = DISC_CHANNEL_FILE;
        strcpy((char *) &disc_rpc_buf[4], fname);

        sceSifCallRpc(&disc_rpc_cd, DISC_RPC_READ_FILE, 1, disc_rpc_buf, sizeof(disc_rpc_buf), NULL, 0, NULL, 0);
    }
}

/*
================
Disc_MusicPlayADS
================
*/
void Disc_MusicPlayADS(char *fname)
{
    if (gDiscInit) {
        *(int *) disc_rpc_buf = 0;
        strcpy((char *) &disc_rpc_buf[4], fname);

        sceSifCallRpc(&disc_rpc_cd, DISC_RPC_PLAY_ADS, 1, disc_rpc_buf, sizeof(disc_rpc_buf), NULL, 0, NULL, 0);
    }
}

/*
================
Disc_ChannelState

Returns -1 for an unknown channel, 0 when it has nothing to do. The pointers may be NULL, and channel 1 doesn't set them
================
*/
int Disc_ChannelState(int Channel, int *pSize, int *pLoaded, int *pPlayed)
{
    if (!gDiscInit) {
        return -1;
    }

    if (Channel >= sizeof(disc_rpc_channel_state) / sizeof(disc_rpc_channel_state[0])) {
        return -1;
    }

    if (Channel == DISC_CHANNEL_FILE) {
        int not_ready = 1;

        if (gDiscOp <= 0) {
            return gDiscOp;
        }

        sceIoctl(gDiscFh, 1, &not_ready);
        if (not_ready) {
            return 2;
        }

        sceClose(gDiscFh);
        gDiscFh = -1;
        gDiscOp = 0;

        return 0;
    }

    if (pSize) {
        *pSize = disc_rpc_channel_state[Channel].size;
    }
    if (pLoaded) {
        *pLoaded = disc_rpc_channel_state[Channel].loaded;
    }
    if (pPlayed) {
        *pPlayed = disc_rpc_channel_state[Channel].played;
    }

    return disc_rpc_channel_state[Channel].state;
}
