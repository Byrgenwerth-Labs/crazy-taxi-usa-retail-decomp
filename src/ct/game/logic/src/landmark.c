// landmark.c -- the picture of the place where the passenger wants to go, with its name and how far it is

#include "common.h"

#define LANDMARK_WAIT 4                                     // our name, beside those of names.h: LANDMARK_NEW, until the picture is loaded and shown

// what the picture does, in landmark_mode. The names are ours
#define MODE_LOAD -1
#define MODE_READY 0
#define MODE_IN 1                                           // comes in from the left
#define MODE_SHOW 2
#define MODE_OUT 3
#define MODE_NAME 4
#define MODE_NAME_OUT 5

static int landmark_num = -1;
static int landmark_flag = 3;
static int landmark_count = 180;
static Float landmark_x = -300.0f;
static Float landmark_y = 128.0f;
static char *landmark_name_ac_tbl[] = {
    "Cable car stop TOP", "Sail st.", "Freshtree st.", "Cable car stop BOTTOM", "Sea side market",
    "West side beach", "Yacht harbor", "Cafeteria  ", "Pizza Hut", "Square park", "Popcorn Mania", "FILA",
    "The Original Levi's~ store", "Tower Records", "Kentucky Fried Chicken", "Church", "Heliport", "R.B.station",
    "Baseball stadium", "Police station", "Clock Towers theater", "C.T. HOSPITAL", "SKY BANK", "BOARDERS PARADISE",
    "Mall W-gate", "Mall N-gate", "OSMOUS HOTEL", "Crown arena", "Bus terminal", "Look-out tower", "Fire station",
    "Tennis court", "University of S.C.G.P."
};
static char *landmark_name_dc_tbl[] = {
    "Big Hills Park", "Pizza Hut", "FILA", "The Original Levi's~ store", "Tower Records", "Kentucky Fried Chicken",
    "Marine Museum", "WAVE & BEACH", "Used Car Shop", "SMITH CLUB", "Marine Plaza", "Landing Pier", "Lighthouse",
    "Police station", "MILLENNIUM TOWER", "SQUARE BANK", "Cafeteria  ", "KINGS PARK", "Fire station",
    "Japanese Restaurant", "City Library", "Parthenon Museum", "GRAND MERCURY HOTEL", "CAMPSITE Subway",
    "WEST CENTRAL Station", "SOUTH PARKING Station", "EAST VILLAGE Station", "NORTH CAMP Station",
    "Camping Village"
};
static char **landmark_name_tbl[] = { landmark_name_ac_tbl, landmark_name_dc_tbl };
static int landmark_mode;
static Float landmark_dist;

/*
================
InitLandmark
================
*/
void InitLandmark(void)
{
    landmark_mode = MODE_LOAD;
    landmark_flag = LANDMARK_OFF;
    landmark_num = -1;
}

/*
================
SetLandmark

What the picture is for from now on, one of LANDMARK_. The games of the Crazy Box have none.
================
*/
void SetLandmark(int flag)
{
    if (Game_No == GAME_CRAZY_BOX) {
        return;
    }

    if (landmark_flag != LANDMARK_WAIT) {
        landmark_flag = flag;
    }

    if (flag == LANDMARK_NEW) {
        if (landmark_mode >= MODE_NAME_OUT) {
            landmark_mode = MODE_NAME_OUT;
        } else if (landmark_mode > MODE_READY) {
            landmark_mode = MODE_OUT;
        }
        landmark_flag = LANDMARK_WAIT;
    } else if ((flag == LANDMARK_ARRIVED || flag == LANDMARK_OFF) && (landmark_mode == MODE_IN || landmark_mode == MODE_SHOW)) {
        landmark_mode = MODE_OUT;
    }
}

/*
================
PutLandmark

Moves and draws the picture of place num, once in each frame. It stays for three seconds, or as long as the button is held. The distance is
in metres, in English in yards
================
*/
void PutLandmark(int num)
{
    NLsprarg sp;

    if (MainMode != 1 || SubMode != 1) {
        return;
    }

    switch (landmark_mode) {
    case MODE_LOAD:
        if (landmark_num != num) {
            if (gdc_LandmarkReq(num) != -1) {
                landmark_num = num;
            }
            return;
        }
        if (gdc_LnadmarkNum != num) {
            return;
        }
        // fall through
    case MODE_READY:
        if (landmark_flag == LANDMARK_ARRIVED) {
            landmark_mode = MODE_NAME;
        } else if (landmark_flag == LANDMARK_RIDE && TaxiSW[0].Land_On) {
            landmark_mode = MODE_IN;
        } else if (landmark_flag == LANDMARK_WAIT) {
            landmark_mode = MODE_IN;
            landmark_flag = LANDMARK_NEW;
        } else {
            return;
        }
        landmark_x = -300.0f;
        landmark_y = 128.0f;
        return;
    case MODE_IN:
        landmark_x += 48.0f;
        if (landmark_x >= 16.0f) {
            landmark_x = 16.0f;
            landmark_count = 180;
            landmark_mode++;
        }
        break;
    case MODE_SHOW:
        if (landmark_flag == LANDMARK_NEW) {
            landmark_count = 180;
        }
        if (--landmark_count <= 0) {
            if (TaxiSW[0].Land_New) {
                landmark_count++;
            } else {
                landmark_mode++;
            }
        } else {
            if (landmark_count < 160) {
                if (TaxiSW[0].Land_On || TaxiSW[0].Land_Off) {
                    landmark_mode = MODE_OUT;
                }
            } else if (TaxiSW[0].Land_On) {
                landmark_count = 180;
            }
        }
        break;
    case MODE_OUT:
        if (landmark_flag == LANDMARK_RIDE && TaxiSW[0].Land_On) {
            landmark_mode = MODE_IN;
            break;
        }
        landmark_x -= 48.0f;
        if (landmark_x <= -300.0f) {
            landmark_x = -300.0f;
            if (landmark_flag == LANDMARK_ARRIVED) {
                landmark_mode = MODE_NAME;
            } else {
                landmark_mode = MODE_LOAD;
            }
        }
        break;
    case MODE_NAME:
        if (landmark_flag == LANDMARK_OFF) {
            landmark_mode = MODE_NAME_OUT;
            break;
        }
        landmark_x += 48.0f;
        if (landmark_x >= 320.0f) {
            landmark_x = 320.0f;
        }
        break;
    case MODE_NAME_OUT:
        landmark_x -= 48.0f;
        if (landmark_x <= -300.0f) {
            landmark_x = -300.0f;
            landmark_mode = MODE_LOAD;
        }
        break;
    }

    if (landmark_mode < MODE_NAME) {
        sp.sprno = (NLsint32) gpLandmark | 0x80000000;
        sp.x = landmark_x;
        sp.y = landmark_y;
        sp.z = 0.3f;
        sp.zm_x = sp.zm_y = 1.0f;
        sp.u0 = sp.v0 = 0.0f;
        sp.u1 = sp.v1 = 1.0f;
        sp.ang = 0;
        sp.trnsl = 1.0f;
        sp.attr = 0x725;
        sp.listType = 0;
        if (Game_No != GAME_CRAZY_BOX) {
            nlSprPut(&sp);
        }

        {
            Float dist;
            int num;

            pfSetFont(0);
            pfLocate(landmark_x, landmark_y + 130.0f);
            pfSize(1.0f, 1.0f);
            pfColor(0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00);
            pfPuts(landmark_name_tbl[Game_No][landmark_num]);

            dist = landmark_dist;
            pfCleanString();
            if (NowLanguage == _LANG_ENGLISH) {
                pfAddNumber((int) (dist * 0.10936f), 0);
                pfAddString("yd");
            } else {
                if (dist < 0.0f) {
                    dist = 0.0f;
                }
                if (dist >= 10000.0f) {
                    pfAddNumber((int) (dist / 10000.0f), 0);
                    pfAddChar('.');
                    num = (int) (dist / 100.0f);
                    pfAddNumber(num % 100, 2);
                    pfAddString("km");
                } else {
                    num = dist / 10.0f;
                    pfAddNumber(num, 0);
                    pfAddChar('m');
                }
            }
        }

        pfLocate(landmark_x + 64.0f - pfLength(PF_STRING), landmark_y + 146.0f);
        pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
        pfPuts(PF_STRING);
    } else {
        pfSetFont(2);
        pfSize(1.0f, 2.0f);
        pfSetZ(0.1f);
        pfLocate(landmark_x - pfLength(landmark_name_tbl[Game_No][landmark_num]) * 0.5f, 400.0f);
        pfColor(0xFFFFFF7F, 0xFF7F7F00, 0xFFFFFF00, 0xFF7F7F00);
        pfPuts(landmark_name_tbl[Game_No][landmark_num]);
        pfSize(1.0f, 1.0f);
    }
}

/*
================
SetLandmarkDist

How far the place is, in tenths of a metre.
================
*/
void SetLandmarkDist(Float dist)
{
    landmark_dist = dist;
}
