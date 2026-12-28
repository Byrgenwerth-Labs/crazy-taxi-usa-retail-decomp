// gsystem.c -- the rules of the game: the clocks, the passenger's time and what a fare earns
//
// All times are in frames, 60 to a second.

#include "common.h"

void SetVRMode(int vr_mode);

#define PICKUP_TIME 900                                     // our name: so long without a passenger brings the hint how to get one

int NoTime_Flag = 0;
GSYSTEM GSystem;
int GSMode;
int GStimer;
int PickUpTime;

/*
================
GS_StartWait

The game's first mode: the seconds before the start. In all small games but the first the clock runs as soon as the player may drive.
================
*/
void GS_StartWait(void)
{
    GStimer--;
    if (Game_No == GAME_CRAZY_BOX && MiniGame_No != BOX_JUMP && GSystem.flag == 1 && Timer_Stop_Flag == 0) {
        GSystem.GameTime--;
    }

    if (GStimer <= 0) {
        GSMode++;
    } else {
        if (Game_No != GAME_CRAZY_BOX) {
            Put_Here_We_Go(GStimer);
        } else {
            Put_ReadySetGo(GStimer);
        }

        if (Game_No != GAME_CRAZY_BOX) {
            ExecStartCamera();
        } else {
            SetVRMode(0);
        }

        if (GStimer == 60) {
            Car_Data[0].action = 1;
            gdc_PlayStreamSongDisk();
            GSystem.flag = 1;
        }
    }
}

/*
================
GS_GameMain

The second mode: the game itself. Lets the clocks run and ends the game when the time is up. The player's level rises with each 1200 units on the way.
================
*/
void GS_GameMain(void)
{
    if (GSystem.KyakuFlag == 1 && GSystem.KyakuTimer > 0) {
        if (Game_No != GAME_CRAZY_BOX) {
            GSystem.KyakuTimer--;
        } else {
            GSystem.KyakuIraRemain = 0;
        }
    }

    if (GSystem.CarTripLevelMetor > 1200.0f) {
        GSystem.CarTripLevelMetor -= 1200.0f;
        GSystem.CarTripLevel++;
        GSystem.CarTripLevelFlag = 1;
    }

    GSystem.PlayTime++;
    if (NoTime_Flag == 0) {
        if (GSMode == 1 && GSystem.flag == 1) {
            if (GSystem.GameTime > 0) {
                if (Game_No != GAME_CRAZY_BOX || (MiniGame_No != BOX_JUMP && Timer_Stop_Flag == 0)) {
                    GSystem.GameTime--;
                }
            }
        }
    }

    if (Game_No != GAME_CRAZY_BOX) {
        if (GSystem.GameTime == 0 && GSMode != 2) {
            GSMode = 2;
            GStimer = 150;
            Start_TimeUp();
            GSystem.flag = 3;
        } else if (GSystem.PickUpCount < 2 && GSystem.KyakuFlag != 1) {
            if (PickUpTime >= GSystem.PickUpTimer) {
                Start_GetPassenger(0);                      // BUG: it takes no argument
                GSystem.PickUpTimer = 600;
                PickUpTime = 0;
            }
            PickUpTime++;
        }
    }
}

/*
================
GS_GameOver

The third mode: the car stops, and the results come after a while.
================
*/
void GS_GameOver(void)
{
    Car_Data[0].action = 0;
    SetLandmark(3);
    NowGetScore = GSystem.TotalMoney;

    GStimer--;
    if (GStimer < 0) {
        if (Game_No != GAME_CRAZY_BOX) {
            SubMode = 8;
        }
        End_TimeUp();
    }
}

// by the player's level (CarTripLevel): the time that each passenger gets on top, and how much of his time has to be left for him to be content and
// very content
static const int Time_Plus[12] = { 1800, 1620, 1380, 1380, 1200, 1200, 1020, 1020, 900, 840, 840, 600 };
static const int Time_IraRem[12] = { 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300 };
static const int Time_GreatRem[12] = { 1500, 1200, 900, 900, 840, 780, 660, 660, 600, 540, 540, 300 };

// by the minutes that the game has lasted
static const float addTime_Ratio[12] =
        { 1.0f, 1.0f, 1.0f, 0.98f, 0.95f, 0.95f, 0.93f, 0.93f, 0.9f, 0.9f, 0.86f, 0.75f };

// by the difficulty that is set in the menu
static const int addTime_Diff[8] = { 210, 180, 90, 0, -90, -180, -270, -360 };

/*
================
GS_GuestIn

A passenger has got in. Works out his time, the time that the game gets for him and the fare, all from the distance. The longer the game lasts, the
less time there is.
================
*/
void GS_GuestIn(KYAKU_event *kev)
{
    float add_time;
    float dist;
    NLpoint3 sp_pos;                                        // unused in the original as well: the debug info lists it
    int minutes;                                            // our name

    GSystem.KyakuFlag = 1;

    dist = kev->kt->dist[kev->knum];
    GSystem.DistAB = dist;
    add_time = dist * 0.11f;
    if (MainMode == 1) {
        add_time += addTime_Diff[Taxi_BACKUP.setup.time_difficulty] + 240.0f;
    } else {
        add_time += addTime_Diff[3] + 240.0f;
    }
    minutes = GSystem.PlayTime / 3600;
    if (minutes < 10) {
        add_time *= addTime_Ratio[minutes];
    } else {
        add_time *= addTime_Ratio[10];
    }
    if (add_time < 300.0f) {
        add_time = 300.0f;
    }

    if (GSystem.CarTripLevel < 10) {
        GSystem.KyakuTimePlus = Time_Plus[GSystem.CarTripLevel];
        GSystem.KyakuIraRemain = Time_IraRem[GSystem.CarTripLevel];
        GSystem.KyakuGreatRemain = Time_GreatRem[GSystem.CarTripLevel];
    } else {
        GSystem.KyakuTimePlus = Time_Plus[10];
        GSystem.KyakuIraRemain = Time_IraRem[10];
        GSystem.KyakuGreatRemain = Time_GreatRem[10];
    }
    if (GSystem.GameTime + GSystem.addGameTime < GSystem.KyakuTimePlus) {
        GSystem.KyakuTimePlus = GSystem.GameTime + GSystem.addGameTime;
    }

    GSystem.KyakuTimer = (int) add_time + GSystem.KyakuTimePlus;
    GSystem.addGameTime += add_time;

    // a game with a fixed time gets no more
    if (Game_No == GAME_CRAZY_BOX || GetMenuMode(1) != 0) {
        if (Game_No == GAME_CRAZY_BOX) {
            GSystem.KyakuTimer = GSystem.GameTime;
        }
        GSystem.addGameTime = 0;
    }

    GSystem.addDistMoney += (int) (GSystem.DistAB * 2.5f);
    if (Game_No != GAME_CRAZY_BOX) {
        End_GetPassenger();
    }
    GSystem.PickUpCount++;
}

/*
================
GS_GuestResult

How content the passenger would be now: 0 not at all, 1 or 2.
================
*/
int GS_GuestResult(void)
{
    if (GSystem.KyakuTimer <= GSystem.KyakuIraRemain) {
        return 0;
    }
    if (GSystem.KyakuTimer < GSystem.KyakuGreatRemain) {
        return 1;
    }
    return 2;
}

/*
================
GS_GuestOut

A passenger has arrived. Returns the same as GS_GuestResult. If the game has no fixed time, it gets 2 seconds more for a 1 and 5 for a 2.
================
*/
int GS_GuestOut(KYAKU_event *kev)
{
    int result = 0;

    if (Game_No != GAME_CRAZY_BOX) {
        if (GSystem.KyakuTimer > GSystem.KyakuIraRemain) {
            result = 1;
            if (GSystem.KyakuTimer < GSystem.KyakuGreatRemain) {
                if (GetMenuMode(1) == 0) {
                    GSystem.addGameTime += 120;
                }
            } else {
                result = 2;
                if (GetMenuMode(1) == 0) {
                    GSystem.addGameTime += 300;
                }
            }
        }
    }

    GSystem.KyakuFlag = 0;
    GSystem.GuestNum++;
    GSystem.KyakuLevelFlag = 1;
    GSystem.KyakuLevel++;
    GSystem.addTimeMoney = GSystem.KyakuTimer * 10;
    GSystem.PassCount = 0;
    GSystem.KyakuTimer = 0;

    Pass_Rideoff();
    Start_Pass_Judgement(result);
    GSystem.PickUpTimer = PICKUP_TIME;
    PickUpTime = 0;

    return result;
}

/*
================
GS_GuestEject

A passenger has jumped out on the way. The levels go back by one, but each only once until it has risen again.
================
*/
void GS_GuestEject(KYAKU_event *kev)
{
    GSystem.PassCount = 0;
    GSystem.KyakuTimer = 0;
    GSystem.KyakuFlag = 0;

    if (GSystem.KyakuLevelFlag != 0 && GSystem.KyakuLevel > 0) {
        GSystem.KyakuLevel--;
        GSystem.KyakuLevelFlag = 0;
    }
    if (GSystem.CarTripLevelFlag != 0 && GSystem.CarTripLevel > 0) {
        GSystem.CarTripLevel--;
        GSystem.CarTripLevelFlag = 0;
    }
}

/*
================
GS_TripMetor

The car has gone dist units further.
================
*/
void GS_TripMetor(float dist)
{
    dist *= 0.1f;
    GSystem.CarTripMetor += dist;
    GSystem.CarTripLevelMetor += dist;
}

/*
================
init_GameSystem

Sets everything back for a new game. How long it lasts depends on the menu, or on the small game. p_num isn't used.
================
*/
void init_GameSystem(int p_num)
{
    GSMode = 0;
    if (Game_No != GAME_CRAZY_BOX) {
        GStimer = 366;
    } else {
        GStimer = 190;
    }
    Sound_Request(0x100002E, 0);

    GSystem.flag = 0;
    GSystem.KyakuFlag = 0;
    GSystem.PlayTime = 0;

    if (MainMode == 1) {
        GSystem.GameTime = StartTimeTbl[Taxi_BACKUP.setup.time_setting] * 60;
        switch (GetMenuMode(1)) {
        case 0:
            GSystem.GameTime = StartTimeTbl[Taxi_BACKUP.setup.time_setting] * 60;
            break;
        case 1:
            GSystem.GameTime = 3 * 3600;
            break;
        case 2:
            GSystem.GameTime = 5 * 3600;
            break;
        case 3:
            GSystem.GameTime = 10 * 3600;
            break;
        default:
            GSystem.GameTime = StartTimeTbl[Taxi_BACKUP.setup.time_setting] * 60;
            break;
        }
    } else {
        GSystem.GameTime = StartTimeTbl[3] * 60;
    }
    if (Game_No == GAME_CRAZY_BOX) {
        GSystem.GameTime = MiniGame_TimeTbl[MiniGame_No] * 60;
    }

    GSystem.addGameTime = 0;
    GSystem.GuestNum = 0;
    GSystem.PassCount = 0;
    GSystem.DistAB = 0.0f;

    GSystem.TotalMoney = GSystem.addTotalMoney = 0;
    GSystem.addTipMoney = GSystem.addTimeMoney = GSystem.addDistMoney = 0;

    GSystem.CarTripMetor = 0.0f;
    GSystem.CarTripLevelMetor = 0.0f;
    GSystem.CarTripLevel = 0;
    GSystem.CarTripLevelFlag = 1;

    GSystem.KyakuTimer = 0;
    GSystem.KyakuTimePlus = Time_Plus[0];
    GSystem.KyakuIraRemain = Time_IraRem[0];

    GSystem.KyakuLevelFlag = 1;
    GSystem.KyakuLevel = 0;

    GSystem.PickUpCount = 0;
    GSystem.PickUpTimer = PICKUP_TIME;
    PickUpTime = 0;

    Start_Default_Sprite(&GSystem.GameTime, &GSystem.addGameTime, &GSystem.TotalMoney, &GSystem.addTotalMoney, &Car_Data[0].gear);

    BcsTbl = CourseTable[StageBaseCourseTable[Game_No + MiniGame_No]].csTbl;
    BcsTblPtEnd = *CourseTable[StageBaseCourseTable[Game_No + MiniGame_No]].num;
}

static void *const GS_funcTable[] = { GS_StartWait, GS_GameMain, GS_GameOver, NULL };

/*
================
exec_GameSystem

Runs the mode that the game is in, once in each frame.
================
*/
void exec_GameSystem(int p_num)
{
    void (*func)();

    func = GS_funcTable[GSMode % 3];
    if (func) {
        (*func)();
    }
}
