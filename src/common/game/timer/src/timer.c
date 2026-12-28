// timer.c -- the game's clock: timer 1 counts the picture's lines, and Timer_Update in timer.h turns them into thousandths of a second

#include "common.h"
#include "timer.h"

sTimer gTimer;

/*
================
Timer_Init

vidMode is the kind of television that sceGsResetGraph gets: how long a line of the picture is depends on it
================
*/
void Timer_Init(u32 vidMode)
{
    *T1_MODE = 3;                                           // count the lines, but wait
    *T1_COUNT = 0;
    *T1_MODE = 0x83;                                        // go

    gTimer.lastCount = 0;
    gTimer.running = 1;
    gTimer.counter = 0;
    gTimer.time = 0;

    if (vidMode == SCE_GS_NTSC) {
        gTimer.multiplier = 1000.0f / 15734.25f;
    } else {
        gTimer.multiplier = 1000.0f / 15625.0f;
    }
}

/*
================
Timer_Term
================
*/
void Timer_Term(void)
{
    Timer_Stop();
}
