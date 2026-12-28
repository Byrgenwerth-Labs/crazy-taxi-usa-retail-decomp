// Snd_EE_stream.c -- music and speech that play from the disc while they load. Each function sends a command to the sound driver on the I/O processor

#include "common.h"

sSndSample gSample;                                         // nothing uses it

/*
================
Snd_StreamInit

Opens a stream. Returns its number, or -1 if the driver has no free one
================
*/
s32 Snd_StreamInit(s32 data_stream, u32 num_channels, u32 flag)
{
    s32 stream;

    stream = Snd_SendRPCMessage(SND_CMD_STREAM_OPEN | data_stream, flag);

    if (stream < 0) {
        return -1;
    }

    Snd_SendRPCMessage(SND_CMD_STREAM_SET_CHANNELS, num_channels);

    return stream;
}

/*
================
Snd_StreamPlay

Returns 0, or -1 if it can't be played
================
*/
s32 Snd_StreamPlay(s32 stream_ID, char *filename, u32 repeat)
{
    sSndStreamInfo stream_info;

    if (stream_ID < 0) {
        return -1;
    }

    strcpy(stream_info.filename, filename);
    stream_info.repeat = repeat;

    if (Snd_SendRPCMessage(SND_CMD_STREAM_PLAY | stream_ID, (s32) &stream_info) < 0) {
        return -1;
    }

    return 0;
}

/*
================
Snd_StreamStop
================
*/
void Snd_StreamStop(s32 stream_ID)
{
    if (stream_ID < 0) {
        return;
    }

    Snd_SendRPCMessage(SND_CMD_STREAM_STOP | stream_ID, 0);
}

/*
================
Snd_StreamSetVolume
================
*/
void Snd_StreamSetVolume(s32 stream_ID, u32 volume)
{
    if (stream_ID < 0) {
        return;
    }

    Snd_SendRPCMessage(SND_CMD_STREAM_SET_VOLUME | stream_ID, volume);
}

/*
================
Snd_StreamSetPan
================
*/
void Snd_StreamSetPan(s32 stream_ID, u32 pan)
{
    if (stream_ID < 0) {
        return;
    }

    Snd_SendRPCMessage(SND_CMD_STREAM_SET_PAN | stream_ID, pan);
}

/*
================
Snd_StreamSetPitch
================
*/
void Snd_StreamSetPitch(s32 stream_ID, u32 pitch)
{
    if (stream_ID < 0) {
        return;
    }

    Snd_SendRPCMessage(SND_CMD_STREAM_SET_PITCH | stream_ID, pitch);
}

/*
================
Snd_StreamSetMute
================
*/
void Snd_StreamSetMute(s32 stream_ID, u32 mute)
{
    if (stream_ID < 0) {
        return;
    }

    Snd_SendRPCMessage(SND_CMD_STREAM_SET_MUTE | stream_ID, mute);
}

/*
================
Snd_StreamGetMode

What the stream is doing
================
*/
u32 Snd_StreamGetMode(s32 stream_ID)
{
    u32 mode; // our name

    if (stream_ID < 0) {
        return 0xC0000;
    }

    mode = Snd_SendRPCMessage(SND_CMD_STREAM_GET_MODE | stream_ID, 0);

    return mode;
}

/*
================
Snd_StreamGetTime
================
*/
u32 Snd_StreamGetTime(s32 stream_ID)
{
    u32 time; // our name

    if (stream_ID < 0) {
        return 0;
    }

    time = Snd_SendRPCMessage(SND_CMD_STREAM_GET_TIME | stream_ID, 0);

    return time;
}

/*
================
Snd_StreamGetTimeRemaining

For how many milliseconds the stream still plays; 0 without a stream
================
*/
u32 Snd_StreamGetTimeRemaining(s32 stream_ID)
{
    if (stream_ID < 0) {
        return 0;
    }

    return Snd_SendRPCMessage(SND_CMD_STREAM_GET_TIME_REMAINING | stream_ID, 0);
}
