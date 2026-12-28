// player.c -- the start prompt and start button check during the demonstration

#include "common.h"

static int CoinDispCounter = 0;

/*
================
DispCredit

Flashes "Press START button" while Disp_flag isn't 1, on for 50 frames of every 60, and resets the blink counter when bit 0 of Coin_disp_mode
is set. Always returns 1
================
*/
int DispCredit(int Disp_flag)
{
    if (Coin_disp_mode & 0x1) {
        CoinDispCounter = 0;
        Coin_disp_mode &= ~0x1;
    }

    if (Disp_flag != 1) {
        if (CoinFlag == 1) {
            if (CoinDispCounter % 60 < 50) {
                Put_Press_Start();
            }
        } else {
            if (CoinDispCounter % 60 < 50) {
                Put_Press_Start();
            }
        }
    }

    CoinDispCounter++;
    return 1;
}

/*
================
Chk_DispCredit

Runs the start prompt during the demonstration and reacts to START: from a title screen (SubMode 7 or 9, after 5 frames) it opens the menu, and
from anywhere else it switches to the title screen. Returns 1 when it acted
================
*/
int Chk_DispCredit(int Disp_flag)
{
    if (FreePlay) {
        DispCredit(Disp_flag);
        if (Start_chk(0) == 1) {
            if (SubMode == 7 || SubMode == 9) {
                if (mode_timer >= 5) {
                    GotoMenu();
                } else {
                    return 0;
                }
            } else {
                SubMode = 8;
                TitleWaitSet(1);
            }
            return 1;
        }
    } else {
        if (DispCredit(Disp_flag)) {
            if (SubMode == 7 || SubMode == 9) {
                if (mode_timer >= 5) {
                    GotoMenu();
                } else {
                    return 0;
                }
            } else {
                SubMode = 8;
                TitleWaitSet(1);
            }
            return 1;
        }
    }
    return 0;
}

/*
================
Start_chk

1 if START was pressed on the first controller in this frame
================
*/
int Start_chk(int mode)
{
    int ret = 0;                                            // our name

    if (TaxiSW[0].On & PDD_DGT_ST) {
        ret = 1;
    }
    return ret;
}

/*
================
initPlayer

Resets Coin_disp_mode for a new game
================
*/
void initPlayer(int noPlayer)
{
    Coin_disp_mode = 0x81;
}

/*
================
execPlayer

Called in each frame of the game; does nothing
================
*/
void execPlayer(int noPlayer)
{
}

/*
================
initPlayerADV

Called at the start of the demonstration; does nothing
================
*/
void initPlayerADV(int noPlayer)
{
}

/*
================
execPlayerADV

Called in each frame of the demonstration; does nothing
================
*/
void execPlayerADV(int noPlayer)
{
}
