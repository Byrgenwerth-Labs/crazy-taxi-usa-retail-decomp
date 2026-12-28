// timer.h -- the game's clock
//
// The debug info has the lines and the variables of these functions, not their names: no copy of one stands in the program. 

#ifndef TIMER_H
#define TIMER_H

/*
================
Timer_GetTime

The time in thousandths of a second
================
*/
static inline u32 Timer_GetTime(void) // our name
{
    return gTimer.time;
}

/*
================
Timer_Stop

Lets the clock stand still
================
*/
static inline void Timer_Stop(void) // our name
{
    gTimer.running = 0;
}

/*
================
Timer_Update

Adds what the hardware's counter has counted since the last call
================
*/
static inline void Timer_Update(void) // our name
{
    u16 count;
    u16 diff;

    if (gTimer.running) {
        count = *T1_COUNT;
        diff = count - gTimer.lastCount;
        gTimer.counter += diff;
        gTimer.lastCount = count;
        gTimer.time = gTimer.multiplier * gTimer.counter;
    }
}

#endif
