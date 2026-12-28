// rin_SoundMan.c -- the queues of the sound effects

#include "common.h"

int SndInitResult = 0;
int SndLoadResult[3] = { 0 };
Uint32 SndQueue[3][72];
static Uint32 *pQueue[3];
static Uint32 *pQueueHead[3];
static int numRegistry[3];

/*
================
LoadSound
================
*/
void LoadSound(void)
{
}

/*
================
Sound_Init

Empties the three queues and sets the sound processor's volumes and stereo to what the player has chosen.
================
*/
void Sound_Init(void)
{
    int i;

    for (i = 72 * 3 - 1; i >= 0; i--) {
        SndQueue[0][i] = 0;
    }

    for (i = 0; i < 3; i++) {
        pQueueHead[i] = pQueue[i] = SndQueue[i];
        numRegistry[i] = 0;
    }

    nlsndIcsControl(0, 0xA6, 0);
    nlsndIcsControl(1, 0xA6, 0);
    nlsndIcsControl(2, 0xA6, 0);
    nlsndIcsControl(3, 0xA6, 0);
    nlsndSystemControl(0, 0x1100A0, 0);
    nlsndSystemControl(1, 0x1100A0, 0);
    nlsndSystemControl(2, 0x1100A0, 0);
    nlsndSystemControl(3, 0x1100A0, 0);
    nlsndSystemControl(4, 0x1100A0, 0);
    nlsndSystemControl(5, 0x1100A0, 0);
    nlsndSystemControl(6, 0x1100A0, 0);
    nlsndSystemControl(7, 0x1100A0, 0);
    nlsndSystemControl(8, 0x1100A0, 0);
    nlsndSystemControl(0, 0x1A0, 117);

    SetAudio();
    SetSEvolume();
}

/*
================
Sound_Request

Puts a sound into the queue Priority; the queue 0 is served first. SndReq is a number for nlsndSeqRequest. 0 when the queue is full.
Outside of the game itself, in its ending and in a pause, nothing is queued and the answer is 1.
================
*/
int Sound_Request(Uint32 SndReq, int Priority)
{
    if (MainMode != 1) {
        return 1;
    }
    if (EndingFlag || PauseDC == 1) {
        return 1;
    }

    if (*pQueue[Priority] == 0) {
        *pQueue[Priority] = SndReq;
        numRegistry[Priority]++;
        pQueue[Priority]++;

        if (pQueue[Priority] - SndQueue[Priority] >= 72) {
            pQueue[Priority] = SndQueue[Priority];
        }
    } else {
        return 0;
    }

    return 1;
}
