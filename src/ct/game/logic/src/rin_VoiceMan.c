// rin_VoiceMan.c -- the voices: four channels that play lists of recordings from the disc

#include "common.h"

static void Execute(int Port);

static VOICEPORTDATA VPortData[4];
static VOICEBUFF VBuff[4];

/*
================
Voice_Init

Empties the four channels and stops what the disc is still playing.
================
*/
void Voice_Init(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        VPortData[i].Vol = 75;
        VPortData[i].Pan = 0;

        VBuff[i].pVe = NULL;
        VBuff[i].Vol = 75;
        VBuff[i].Pan = 0;
        VBuff[i].Cntr = 0;

        gdc_StreamVoiceVol(i, 75);
        gdc_StreamVoicePan(i, 0);
    }

    gdc_StopStreamVoiceAll();
}

/*
================
Voice_Clear

Does nothing in this version
================
*/
void Voice_Clear(void)
{
}

/*
================
Voice_Execute

One frame of the voices. Outside of the game itself only the first channel speaks.
================
*/
Sint32 Voice_Execute(void)
{
    int Port;

    for (Port = 0; Port < 4; Port++) {
        if (Port != 0 && MainMode != 1) {
            continue;
        }

        if (VBuff[Port].pVe) {
            Execute(Port);
        }
    }

    return 0;
}

/*
================
Execute

Waits for the entry's time and starts its recording. When that has ended, or has played for as long as the entry says, the next
entry of the list follows.
================
*/
static void Execute(int Port)
{
    VOICEBUFF *pVBuff = &VBuff[Port];

    if (pVBuff->pVe->Wait == pVBuff->Cntr) {
        gdc_PlayStreamVoice(Port, pVBuff->pVe->Addr);
        gdc_StreamVoiceVol(Port, pVBuff->Vol);
        gdc_StreamVoicePan(Port, pVBuff->Pan);
        pVBuff->Cntr++;
        return;
    }
    if (pVBuff->Cntr < pVBuff->pVe->Wait) {
        pVBuff->Cntr++;
        return;
    }

    if (gdc_GetStreamVoiceStat2(Port)) {
        if (gdc_GetStreamVoicePlayTime(Port) >= pVBuff->pVe->Duration) {
            gdc_StopStreamVoice(Port);
        }
    } else {
        pVBuff->pVe++;
        pVBuff->Cntr = 0;

        if (pVBuff->pVe->Addr == 0) {
            pVBuff->pVe = NULL;
        }
    }

    pVBuff->Cntr++;
}

/*
================
Voice_Request

Lets a channel play a list of recordings, which ends with the address 0. A channel that is still speaking isn't interrupted: the
request is lost then. In the demonstration nobody speaks when its sound is off, and in the ending only the first channel does.
================
*/
void Voice_Request(VOICEENTRY *pVe, int Who, int Vol, int Pan)
{
    VOICEBUFF *pVBuff = &VBuff[Who];

    if (MainMode != 1) {
        if (SystemFlag.SoundFlag == NLA_ADVSND_OFF) {
            return;
        }
        if (Who != 0) {
            return;
        }
    } else if (EndingFlag && Who != 0) {
        return;
    }

    if (!pVBuff->pVe) {
        pVBuff->pVe = pVe;
        pVBuff->Vol = Vol;
        pVBuff->Pan = Pan;
        pVBuff->Cntr = 0;
    }
}

/*
================
Voice_ShutUp

Stops a channel and drops what it still had to say.
================
*/
void Voice_ShutUp(int Who)
{
    VOICEBUFF *pVBuff = &VBuff[Who];

    if (pVBuff->pVe) {
        gdc_StopStreamVoice(Who);
        pVBuff->pVe = NULL;
        pVBuff->Cntr = 0;
    }
}

/*
================
Voice_CancelToNext

Stops what a channel is saying and goes on with the next entry of its list.
================
*/
void Voice_CancelToNext(int Who)
{
    VOICEBUFF *pVBuff = &VBuff[Who];

    if (pVBuff->pVe) {
        gdc_StopStreamVoice(Who);
        pVBuff->pVe++;
        pVBuff->Cntr = 0;

        if (pVBuff->pVe->Addr == 0) {
            pVBuff->pVe = NULL;
        }
    }
}
