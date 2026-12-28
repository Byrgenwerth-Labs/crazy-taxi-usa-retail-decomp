// global.c -- 

#include "common.h"

int GDERR_COUNT = 0;
int CourseMode = 0;
int Game_No = 0;
int MiniGame_No = 0;
int ShowMode = 0;
NLA_SYSTEM_FLAG SystemFlag = { 0 };
int CoinFlag = 0;
int MainMode = 0;
int SubMode = 0;
int AdvMode = 0;
int mode_timer = 0;
int LOCATION = 0;
Uint8 JV_IO_OUT = 0;
Taxi_Switch TaxiSW[3] = { { 0 } };
float STR_AD = 0.0f;
float ACC_AD = 0.0f;
float BRK_AD = 0.0f;
float STR_ADc = 0.0f;
float ACC_ADc = 0.0f;
float BRK_ADc = 0.0f;
float ACC_MIN = 0.0f;
float ACC_MAX = 0.0f;
float ACC_BND = 0.0f;
float BRK_MIN = 0.0f;
float BRK_MAX = 0.0f;
float BRK_BND = 0.0f;
float STR_MIN = 0.0f;
float STR_MID = 0.0f;
float STR_MAX = 0.0f;
float STR_BND = 0.0f;
float STR_LBND = 0.0f;
float STR_RBND = 0.0f;
int GlbCntr = 0;
int Coin_disp_mode = 0;
int FreePlay = 0;
int IntrCounter = 0;
int PlayerRank = 0;
NLvector Car_Pos = { 0.0f };
NLvector Car_Angle = { 0.0f };
Sint8 Stage = 0;
Float fog_tbl[257] = { 0.0f };
