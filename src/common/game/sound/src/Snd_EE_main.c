// Snd_EE_main.c -- sound effects. The driver on the I/O processor does the work: this file loads the samples, sends them over and gives the
// driver its commands

#include "common.h"

#define SND_RPC_NUMBER 0x12345                              // our name: the number under which the driver can be found

// Commands that only this file sends, our names like those of names.h
#define SND_CMD_INIT 0x100                                  // 1: it has been started before
#define SND_CMD_SET_CORE_EFFECT 0x300
#define SND_CMD_GET_TRANSFER_BUFFER 0x700
#define SND_CMD_DOWNLOAD_SAMPLE 0x800
#define SND_CMD_MASK 0xFFFFFF00

// How SND_CMD_DOWNLOAD_SAMPLE has to take a piece of a sample. The rest of its number is the size, times 4
#define SND_DOWNLOAD_HEADER 1
#define SND_DOWNLOAD_MARKERS 2
#define SND_DOWNLOAD_DATA 3

#define SND_MAX_VOLUME 0x3FFF
#define SND_PAN_CENTRE 0x1FFF
#define SND_PITCH_NORMAL 0x100

#define SND_MAX_SOURCES 256
#define SND_NUM_GROUPS 8

u32 gInitOK = 0;
s32 gCurrentSample = -1;
static u8 gEETextBuffer[1024] = "RPC Message Init";
sSndGlobal gSndGlobal;
static u32 gEEBuffer[16];
static sceSifClientData gClientData;
static sceSifDmaData gTransferData;

/*
================
Snd_Init

Starts the driver, or resets it if it runs already. Each of the two cores of the sound chip gets its effect at the first start only
================
*/
void Snd_Init(s32 effect_type_0, s32 effect_type_1)
{
    Snd_SetupGlobals();

    if (gInitOK) {
        Snd_SendRPCMessage(SND_CMD_INIT, 1);
    } else {
        Snd_InitRPC();
        Snd_SendRPCMessage(SND_CMD_INIT, 0);
    }

    Snd_SendRPCMessage(SND_CMD_SET_MASTER_VOLUME | 0, SND_MAX_VOLUME);
    Snd_SendRPCMessage(SND_CMD_SET_MASTER_VOLUME | 1, SND_MAX_VOLUME);

    if (!gInitOK) {
        Snd_SendRPCMessage(SND_CMD_SET_CORE_EFFECT | 0, effect_type_0);
        Snd_SendRPCMessage(SND_CMD_SET_CORE_EFFECT | 1, effect_type_1);
    }

    gInitOK = 1;
}

/*
================
Snd_Term
================
*/
void Snd_Term(void)
{
}

/*
================
Snd_Update

Called once a frame
================
*/
void Snd_Update(void)
{
    if (!gInitOK) {
        return;
    }

    Snd_UpdateSources();
}

/*
================
Snd_AddSample

Loads a sample and sends it to the driver. Returns its number, or 0 if that failed, which is the number of the first one, too
================
*/
s32 Snd_AddSample(char *filename)
{
    s32 length;
    sSndSample *sample; // our name
    s32 sample_index;

    sample = Res_Load(filename, &length, "sSndSample");

    sample_index = Snd_DownloadSample(sample);
    if (sample_index < 0) {
        return 0;
    }

    gCurrentSample = sample_index;

    return sample_index;
}

/*
================
Snd_ShowInfo
================
*/
void Snd_ShowInfo(void)
{
    Snd_SendRPCMessage(SND_CMD_SHOW_INFO, 0);
}

/*
================
Snd_GetMessages

What the driver has to say, as a text
================
*/
char *Snd_GetMessages(u32 type)
{
    Snd_SendRPCMessage(SND_CMD_GET_MESSAGES, type);

    return (char *) gEETextBuffer;
}

/*
================
Snd_GetKeyEnd
================
*/
u32 Snd_GetKeyEnd(s32 ch)
{
    return Snd_SendRPCMessage(SND_CMD_GET_KEY_END | ch, 0);
}

/*
================
Snd_GetKeyOn
================
*/
u32 Snd_GetKeyOn(s32 ch)
{
    return Snd_SendRPCMessage(SND_CMD_GET_KEY_ON | ch, 0);
}

/*
================
Snd_GetKeyOff
================
*/
u32 Snd_GetKeyOff(s32 ch)
{
    return Snd_SendRPCMessage(SND_CMD_GET_KEY_OFF | ch, 0);
}

/*
================
Snd_InitRPC

Finds the driver. Returns 0, or -1 if that isn't possible
================
*/
s32 Snd_InitRPC(void)
{
    sceSifInitRpc(0);

    do {
        if (sceSifBindRpc(&gClientData, SND_RPC_NUMBER, 0) < 0) {
            return -1;
        }
    } while (!gClientData.serve);

    return 0;
}

/*
================
Snd_SendRPCMessage

Sends a command to the driver, waits, and returns the answer. `data` is a number, or for two of the commands the address of what they need
================
*/
s32 Snd_SendRPCMessage(s32 command, s32 data)
{
    switch (command & SND_CMD_MASK) {
    case SND_CMD_SOURCE_PLAY:
        memcpy(gEEBuffer, (void *) data, sizeof(sSndInfo));
        sceSifCallRpc(&gClientData, command, 0, gEEBuffer, 32, gEEBuffer, 4, NULL, 0);
        break;

    case SND_CMD_STREAM_PLAY:
        memcpy(gEEBuffer, (void *) data, sizeof(sSndStreamInfo));
        sceSifCallRpc(&gClientData, command, 0, gEEBuffer, 64, gEEBuffer, 4, NULL, 0);
        break;

    case SND_CMD_GET_MESSAGES:
        gEEBuffer[0] = data;
        sceSifCallRpc(&gClientData, command, 0, gEEBuffer, 16, gEETextBuffer, sizeof(gEETextBuffer), NULL, 0);
        break;

    default:
        gEEBuffer[0] = data;
        sceSifCallRpc(&gClientData, command, 0, gEEBuffer, 16, gEEBuffer, 4, NULL, 0);
        break;
    }

    return gEEBuffer[0];
}

/*
================
Snd_DownloadSample

Sends a sample to the driver in small pieces: first its header, then the markers and the sound itself. Returns its number, or -1
================
*/
s32 Snd_DownloadSample(sSndSample *sample)
{
    u32 iop_transfer_buf;
    s32 size_remaining;
    u8 *data_ptr;
    s32 sample_ID;

    iop_transfer_buf = Snd_SendRPCMessage(SND_CMD_GET_TRANSFER_BUFFER, 0);
    size_remaining = sample->data_size + sizeof(sSndSample) + sample->num_markers * sizeof(sSndSampleMark);
    data_ptr = (u8 *) sample;
    sample_ID = -1;

    while (size_remaining > 0) {
        u32 send_buffer_size;
        u32 bytes_transferred;

        send_buffer_size = MIN(size_remaining, sizeof(gEEBuffer));

        memcpy(gEEBuffer, data_ptr, send_buffer_size);

        if (!Snd_TransferToIOP(iop_transfer_buf, gEEBuffer, send_buffer_size)) {
            continue;
        }

        if (data_ptr == (u8 *) sample) {
            sample_ID = Snd_SendRPCMessage(SND_CMD_DOWNLOAD_SAMPLE, (send_buffer_size << 2) | SND_DOWNLOAD_HEADER);
            bytes_transferred = sizeof(sSndSample);
            if (sample_ID < 0) {
                break;
            }
        } else if (data_ptr >= (u8 *) sample + sample->data_offset) {
            bytes_transferred = Snd_SendRPCMessage(SND_CMD_DOWNLOAD_SAMPLE, (send_buffer_size << 2) | SND_DOWNLOAD_DATA);
        } else {
            bytes_transferred = Snd_SendRPCMessage(SND_CMD_DOWNLOAD_SAMPLE, (send_buffer_size << 2) | SND_DOWNLOAD_MARKERS);
        }

        size_remaining -= bytes_transferred;
        data_ptr += bytes_transferred;
    }

    return sample_ID;
}

/*
================
Snd_TransferToIOP

Copies data into the memory of the I/O processor, and lets the renderer show pictures meanwhile. Returns 0 if the transfer couldn't be started
================
*/
u32 Snd_TransferToIOP(u32 IOP_address, void *EE_address, s32 size)
{
    u32 queue_ID;

    gTransferData.data = (u32) EE_address;
    gTransferData.addr = IOP_address;
    gTransferData.size = size;
    gTransferData.mode = 0;

    FlushCache(WRITEBACK_DCACHE);

    queue_ID = sceSifSetDma(&gTransferData, 1);
    if (queue_ID == 0) {
        return 0;
    }

    while (sceSifDmaStat(queue_ID) >= 0) {
        Rdr_EndFrame();
        Rdr_StartFrame();
    }

    return 1;
}

/*
================
Snd_SetupGlobals

Sets all volumes to their maximum, says how a new source sounds, and forgets all sources
================
*/
void Snd_SetupGlobals(void)
{
    u32 i;

    gSndGlobal.mode = 1;
    gSndGlobal.master_volume = SND_MAX_VOLUME;

    for (i = 0; i < SND_NUM_GROUPS; i++) {
        gSndGlobal.group_volume[i] = SND_MAX_VOLUME;
    }

    gSndGlobal.effects.type = 0;
    gSndGlobal.effects.volume = SND_MAX_VOLUME;
    gSndGlobal.effects.pan = SND_PAN_CENTRE;

    gSndGlobal.default_src.update = SND_FLAG_VOLUME | SND_FLAG_PAN | SND_FLAG_PITCH;

    gSndGlobal.default_src.info.mode = 2;
    gSndGlobal.default_src.info.proc = 0;
    gSndGlobal.default_src.info.volume = SND_MAX_VOLUME;
    gSndGlobal.default_src.info.pan = SND_PAN_CENTRE;
    gSndGlobal.default_src.info.pitch = SND_PITCH_NORMAL;
    gSndGlobal.default_src.info.group = 0;
    gSndGlobal.default_src.info.sample = -1;

    gSndGlobal.default_src.priority = 0.0f;
    gSndGlobal.default_src.object = NULL;
    gSndGlobal.default_src.min_distance = 1.0f;
    gSndGlobal.default_src.max_distance = 1000.0f;
    gSndGlobal.default_src.playing = -1;
    gSndGlobal.default_src.active = -1;

    for (i = 0; i < SND_MAX_SOURCES; i++) {
        gSource[i].active = -1;
    }
}
