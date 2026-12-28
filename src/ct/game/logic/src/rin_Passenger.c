// rin_Passenger.c -- the passengers: how they wait, get in, sit, get out and run home

#include "common.h"
#include "nlvect.h"
#include "vecmat.h"

#define OBJ_PSG_SHADOW ((int *) 1453)                       // YH_psg_shadow
#define OBJ_RING_FAR ((int *) 2765)                         // SK_mabi_ling
#define OBJ_DOLLAR ((int *) 2766)                           // SK_mabi_doll
#define OBJ_RING ((int *) 2767)                             // SK_ling

static void StartAction(PASSENGER *pPsg, int ActType, Uint32 ParamA, Uint32 ParamB);
static void GetAddr(PASSENGER *pPsg, int ActType, int Mode);
static void addrStandWait(PASSENGER *pPsg, int Mode);
static void addrLookAtMe(PASSENGER *pPsg, int Mode);
static void addrGeton(PASSENGER *pPsg, int Mode);
static void addrSit(PASSENGER *pPsg, int Mode);
static void addrGetoff(PASSENGER *pPsg, int Mode);
static void addrIraJump(PASSENGER *pPsg, int Mode);
static void addrEscape(PASSENGER *pPsg, int Mode);
static void BackupPsgInfo(PASSENGER *psg);
static void Continue(PASSENGER *pPsg);
static void actStandWait(PASSENGER *pPsg);
static void actLookAtMe(PASSENGER *pPsg);
static void actGeton(PASSENGER *pPsg);
static void actSit(PASSENGER *pPsg);
static void actGetoff(PASSENGER *pPsg);
static void actIraJump(PASSENGER *pPsg);
static void actEscape(PASSENGER *pPsg);
static void actSit_Jolt(PASSENGER *pPsg, float milder, FCVIPBUFFER *pMotBuff);
static float GetCollisionForce(void);
static int IsMan(PASSENGER *pPsg);
static int IsWhite(PASSENGER *pPsg);
static int GetVoiceType(int ManType);
static int CanGetoffLeft(PASSENGER *pPsg);
static int RegisterFcvIpBuffer(PASSENGER *pPsg);
static void UnregisterFcvIpBuffer(PASSENGER *pPsg);
static void MultiPsgOutMatrix(PASSENGER *pPsg);
static void MultiPsgInMatrix(PASSENGER *pPsg);
static void HomeTaxi(PASSENGER *pPsg);
static void HomeBoyfriend(PASSENGER *pPsg);
static void InterpolateVSkl(PASSENGER *pPsg, int bTransOff);
static void InterpolateFcv(PASSENGER *pPsg);
static float RunHome(PASSENGER *pPsg, NLvector *pPosHome);
static void ExchangeParts(PASSENGER *pPsg);
static void StartIraTimer(PASSENGER *pPsg);
static void MoveIraTimer(PASSENGER *pPsg);
static int HitDetect(PASSENGER *pPsg);
static void PutDollarMarker(PASSENGER *pPsg, int Type);
static void lclEndPsg_EvFunc(NL_EVENT *pEvent);
static void lclEndPsg_Crush(ENDPSGEVENT *pEvPsg);

float PsgPeraDistance = 500.0f;
static float DISTANCE_STANDWAIT_FAR = 1000.0f;
static float DISTANCE_STANDWAIT_MID = 750.0f;
static float DISTANCE_STANDWAIT_CLOSE = 500.0f;
static float DISTANCE_STANDWAIT_VERYCLOSE = 150.0f;
Uint32 PsgFlag;
PASSENGER *PsgIpBuffOwner[9];
FCVIPBUFFER PsgIpBuff[9];
FCVIPBUFFER FcvJoltP[7];
JOLT JoltP[7];
static int GetonType;
static int ChoinGrade;
Uint16 PsgDirAng;
Uint32 PsgGetoffAddrs[2];
EXHAND *PsgGetoffLHnds[2];
EXHAND *PsgGetoffRHnds[2];
static PASSENGER *SendPsg;
static IRATIMER IraTimer;

/*
================
Set_StandWaitDist

How near the taxi has to be for somebody at the roadside to become a figure and to take notice of it. The second course (cs 1) has
shorter distances.
================
*/
void Set_StandWaitDist(int cs)
{
    if (cs == 1) {
        PsgPeraDistance = 300.0f;
        DISTANCE_STANDWAIT_FAR = 450.0f;
        DISTANCE_STANDWAIT_MID = 350.0f;
        DISTANCE_STANDWAIT_CLOSE = 250.0f;
        DISTANCE_STANDWAIT_VERYCLOSE = 150.0f;
    } else {
        PsgPeraDistance = 500.0f;
        DISTANCE_STANDWAIT_FAR = 1000.0f;
        DISTANCE_STANDWAIT_MID = 750.0f;
        DISTANCE_STANDWAIT_CLOSE = 500.0f;
        DISTANCE_STANDWAIT_VERYCLOSE = 150.0f;
    }
}

int GetoffCounter = 0;

static const NLvector PsgGetonPos[] = {
    { 13.5f, 0.0f, -9.636f },
    { 14.404f, 0.0f, -5.7086f },
    { 19.0f, 0.0f, -7.236f },
    { 12.496f, 0.0f, -7.17f },
    { 14.412f, 0.0f, -9.976f }
};

static const NLvector PsgSitPos[] = {
    { 0.0f, 0.0f, -9.976f },
    { 0.0f, 0.0f, -9.086f },
    { 0.0f, 0.0f, -10.636f },
    { 0.0f, 1.21f, -8.236f },
    { 0.0f, 0.0f, -15.976f },
    { 0.0f, 0.0f, -15.976f },
    { 0.0f, 0.0f, -15.976f },
    { 0.0f, 0.0f, -15.976f },
    { 0.0f, 0.0f, -15.976f },
    { 0.0f, 0.0f, -15.976f },
    { 0.0f, 0.0f, -15.976f },
    { 0.0f, 0.0f, -15.976f }
};

static const NLvector PsgOfsPos[] = {
    { 0.0f, 0.0f, 0.26f },
    { 0.0f, 0.0f, 1.15f },
    { 0.0f, 0.0f, -0.4f },
    { 0.0f, 1.21f, 2.0f },
    { 0.0f, 0.0f, -5.74f }
};

static const Uint32 RunTbl[] = {
    271, 262, 265, 262, 265, 269, 265, 266, 262, 263, 268, 271, 267, 264, 265, 262, 265, 271, 262, 262, 271, 262,
    265, 262, 271, 262, 262, 265, 262, 270, 265, 265, 262, 271, 262, 270
};

static NLvector LandmarkRunPosTbl[] = {
    { 4572.75f, 1372.0f, 3223.83f },
    { 3687.63f, 1352.0f, 4181.78f },
    { 6893.19f, 1352.0f, 4071.36f },
    { 5065.0f, -1048.0f, 11650.0f },
    { 8071.55f, -1178.0f, 12192.0f },
    { 9561.24f, -1166.3f, 12812.9f },
    { 13924.2f, -1203.32f, 12205.8f },
    { 15832.0f, -1192.0f, 10652.3f },
    { 16283.9f, -1196.0f, 9100.22f },
    { 14668.7f, -1198.0f, 8156.45f },
    { 13116.7f, -1183.0f, 7350.13f },
    { 14321.9f, -1196.0f, 6536.48f },
    { 15489.2f, -1197.99f, 4293.85f },
    { 15345.7f, -1146.1f, 1501.75f },
    { 14427.1f, -1147.99f, 1379.62f },
    { 11050.6f, -971.525f, 211.342f },
    { 8886.01f, -210.139f, -3494.95f },
    { 8500.0f, -518.0f, -7800.0f },
    { 3792.99f, -648.0f, -5798.62f },
    { -1483.07f, -647.875f, -7878.84f },
    { -3117.92f, -648.0f, -8837.36f },
    { -3105.6f, -648.0f, -11002.8f },
    { -5374.75f, -648.0f, -8856.41f },
    { -5268.18f, -648.0f, -11008.4f },
    { -7658.44f, -695.0f, -13380.4f },
    { -9300.0f, -678.0f, -12100.0f },
    { -11008.9f, -646.0f, -11808.9f },
    { -7834.3f, -648.0f, -8627.07f },
    { -13970.4f, -668.0f, -4579.23f },
    { -15607.3f, -680.724f, -705.791f },
    { -14406.4f, -668.163f, 2307.3f },
    { -7053.92f, 1215.22f, 2143.7f },
    { 1491.68f, 1518.06f, 2027.4f }
};

static NLvector LandmarkRunPosDCTbl[] = {
    { 706.0f, 2402.0f, 5200.0f },
    { 926.0f, 1704.0f, 8900.0f },
    { 5119.09f, 1177.0f, 8021.04f },
    { 7084.66f, 924.44f, 7878.55f },
    { 7501.09f, 574.57f, 5069.66f },
    { 9044.53f, 338.99f, 4002.86f },
    { 9769.25f, 901.72f, 9813.09f },
    { 11747.4f, 218.0f, 2512.26f },
    { 9381.38f, 49.87f, 1419.63f },
    { 5903.08f, 2.0f, 1332.45f },
    { 4200.0f, 12.0f, -3000.0f },
    { 4097.57f, 2.0f, -5138.05f },
    { 7121.04f, 2.0f, -5448.0f },
    { 2339.08f, 50.95f, -3597.49f },
    { -1035.99f, 103.02f, -6760.64f },
    { -2120.0f, 71.0f, -1761.5f },
    { -3980.0f, 44.5f, -5560.0f },
    { -5440.0f, 90.2f, -3910.0f },
    { -5300.0f, 130.6f, -1470.0f },
    { -4847.0f, 167.0f, 1257.2f },
    { -2946.5f, 170.0f, -404.0f },
    { -3770.0f, 182.0f, 2280.0f },
    { -1865.0f, 168.0f, 428.5f },
    { 1702.0f, 400.0f, -78.0f },
    { -140.0f, 510.0f, 1520.0f },
    { -5235.53f, 1310.0f, 5075.0f },
    { 863.0f, 1110.0f, 3725.0f },
    { 3110.0f, 495.0f, 10.0f },
    { 2807.0f, 698.0f, 1345.0f }
};

static NLvector LandmarkRunPosDCM15Tbl[] = { { 971.2f, 100.0f, 968.3f } };

static NLvector LandmarkRunPosDCM12Tbl[] = { { 3190.2f, 200.0f, 1605.0f } };

static NLvector LandmarkRunPosDCM6Tbl[] = {
    { 0.0f, 50.0f, -2400.0f },
    { -10.0f, 50.0f, -920.0f },
    { -1680.0f, 50.0f, -990.0f },
    { 397.0f, 50.0f, 308.7f },
    { -511.5f, 50.0f, 1389.0f },
    { 1085.1f, 50.0f, 1624.7f },
    { 780.0f, 50.0f, 2080.0f }
};

static NLvector LandmarkRunPosDCM8Tbl[] = {
    { 5806.5f, 2.0f, -1368.3f },
    { -4484.6f, 2.0f, -500.0f },
    { -4224.3f, 2.0f, 2526.9f }
};

static NLvector LandmarkRunPosDCM13Tbl[] = {
    { 1330.1f, 0.0f, 8734.4f },
    { 1330.1f, 0.0f, 8734.4f },
    { 1330.1f, 0.0f, 8734.4f },
    { 1330.1f, 0.0f, 8734.4f },
    { 1330.1f, 0.0f, 8734.4f },
    { 1330.1f, 0.0f, 8734.4f },
    { 1330.1f, 0.0f, 8734.4f },
    { 1330.1f, 0.0f, 8724.4f }
};

static NLvector LandmarkRunPosDCM22Tbl[] = { { 570.0f, 140.0f, -471.1f } };

static NLvector LandmarkRunPosDCM18Tbl[] = {
    { 0.0f, 0.0f, -1500.0f },
    { 1426.6f, 0.0f, -463.5f },
    { 881.7f, 0.0f, 1213.5f },
    { -881.7f, 0.0f, 1213.5f },
    { -1426.6f, 0.0f, -463.5f }
};

static NLvector LandmarkRunPosDCM20Tbl[] = {
    { 72.1f, 51.4f, 8817.6f },
    { 72.1f, 51.4f, 8817.6f },
    { 72.1f, 51.4f, 8817.6f },
    { -29.0f, 51.6f, 8812.4f },
    { -29.0f, 51.6f, 8812.4f },
    { -29.0f, 51.6f, 8812.4f },
    { -29.0f, 51.6f, 8812.4f }
};

static NLvector LandmarkRunPosDCMSPTbl[] = { { 769.6f, 1502.0f, 1850.7f } };

static NLvector *LandmarkRunPos_AC_Tbl[] = { LandmarkRunPosTbl };

static NLvector *LandmarkRunPos_DC_Tbl[] = { LandmarkRunPosDCTbl };

static NLvector *LandmarkRunPos_DCM_Tbl[] = {
    LandmarkRunPosTbl, LandmarkRunPosTbl, LandmarkRunPosTbl, LandmarkRunPosTbl, LandmarkRunPosTbl,
    LandmarkRunPosDCM15Tbl, LandmarkRunPosDCM12Tbl, LandmarkRunPosDCM6Tbl, LandmarkRunPosDCM18Tbl,
    LandmarkRunPosDCM8Tbl, LandmarkRunPosDCM13Tbl, LandmarkRunPosDCM6Tbl, LandmarkRunPosTbl,
    LandmarkRunPosDCM22Tbl, LandmarkRunPosDCM20Tbl, LandmarkRunPosDCMSPTbl
};

static NLvector **LandmarkRunPosALLTbl[] = { LandmarkRunPos_AC_Tbl, LandmarkRunPos_DC_Tbl, LandmarkRunPos_DCM_Tbl };

static NLpoint3 addSitPos[] = {
    { 0.0f, 0.0f, 0.0f },
    { 4.0f, 0.0f, 0.0f },
    { -4.0f, 0.0f, 0.0f },
    { 2.0f, 0.0f, 0.0f },
    { -2.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 9.0f },
    { -4.0f, 0.0f, 9.0f }
};

static const EXHAND LHND_P_default[] = { { 0, FLT_MAX } };

static const EXHAND RHND_P_default[] = { { 0, FLT_MAX } };

static const EXHAND LRHND_PI_go[] = {
    { 0, 25.0f },
    { 2, FLT_MAX }
};

static const EXHAND LRHND_PI_go_R[] = {
    { 2, 10.0f },
    { 0, FLT_MAX }
};

static const EXHAND RHND_PI_hey_front2[] = {
    { 0, 23.0f },
    { 2, FLT_MAX }
};

static const EXHAND RHND_PI_hey_back2[] = {
    { 0, 38.0f },
    { 2, FLT_MAX }
};

static const EXHAND RHND_PI_hey_left[] = {
    { 0, 31.0f },
    { 2, FLT_MAX }
};

static const EXHAND RHND_PI_hey_right2[] = {
    { 0, 30.0f },
    { 2, FLT_MAX }
};

static const EXHAND LHND_PI_hey_front_l[] = {
    { 0, 30.0f },
    { 2, FLT_MAX }
};

static const EXHAND RHND_PI_hey_front_r[] = {
    { 0, 30.0f },
    { 2, FLT_MAX }
};

static const EXHAND LHND_PI_hey_back_l[] = {
    { 0, 30.0f },
    { 2, FLT_MAX }
};

static const EXHAND RHND_PI_hey_back_r[] = {
    { 0, 35.0f },
    { 2, FLT_MAX }
};

static const EXHAND LRHND_PI_hey_R[] = {
    { 2, 10.0f },
    { 0, FLT_MAX }
};

static const EXHAND LHND_PI_jump_go_l[] = {
    { 0, 30.0f },
    { 2, 60.0f },
    { 0, FLT_MAX }
};

static const EXHAND RHND_PI_jump_go_r[] = {
    { 0, 30.0f },
    { 2, 60.0f },
    { 0, FLT_MAX }
};

static const EXHAND LHND_PI_jump_aori_D[] = {
    { 0, 9.0f },
    { 3, 60.0f },
    { 0, FLT_MAX }
};

static const EXHAND RHND_PI_jump_aori_D[] = {
    { 0, 9.0f },
    { 3, 60.0f },
    { 0, FLT_MAX }
};

static const EXHAND LHND_PI_yahoo[] = {
    { 0, 10.0f },
    { 0, FLT_MAX }
};

static const EXHAND RHND_PI_yahoo[] = {
    { 0, 10.0f },
    { 0, FLT_MAX }
};

static const EXHAND LHND_PI_yahoo2[] = {
    { 0, 10.0f },
    { 0, FLT_MAX }
};

static const EXHAND RHND_PI_yahoo2[] = {
    { 0, 10.0f },
    { 0, FLT_MAX }
};

static const EXHAND LHND_PI_yahoo3[] = {
    { 0, 10.0f },
    { 0, FLT_MAX }
};

static const EXHAND RHND_PI_yahoo3[] = {
    { 0, 10.0f },
    { 0, FLT_MAX }
};

static const EXHAND LHND_PI_yeahA[] = {
    { 0, 10.0f },
    { 0, FLT_MAX }
};

static const EXHAND RHND_PI_yeahA[] = {
    { 0, 10.0f },
    { 0, FLT_MAX }
};

static const EXHAND RHND_PI_outGJ4[] = {
    { 0, 24.0f },
    { 1, 55.0f },
    { 0, FLT_MAX }
};

static const EXHAND RHND_PO_yeah_l[] = {
    { 0, 20.0f },
    { 3, 70.0f },
    { 0, FLT_MAX }
};

static const EXHAND RHND_PO_yeah_r[] = {
    { 0, 20.0f },
    { 3, 70.0f },
    { 0, FLT_MAX }
};

static const EXHAND RHND_PO_clap_l[] = {
    { 0, 110.0f },
    { 3, 150.0f },
    { 0, FLT_MAX }
};

static const EXHAND LHND_PO_clap_r[] = {
    { 0, 110.0f },
    { 3, 150.0f },
    { 0, FLT_MAX }
};

static const EXHAND LHND_PO_good_JA_l[] = {
    { 0, 50.0f },
    { 1, 80.0f },
    { 0, FLT_MAX }
};

static const EXHAND RHND_PO_good_JA_r[] = {
    { 0, 50.0f },
    { 1, 80.0f },
    { 0, FLT_MAX }
};

static const EXHAND LHND_PO_good_JB_l[] = {
    { 0, 55.0f },
    { 1, 95.0f },
    { 0, FLT_MAX }
};

static const EXHAND LHND_PO_good_JB_r[] = {
    { 0, 55.0f },
    { 1, 95.0f },
    { 0, FLT_MAX }
};

static const EXHAND LRHND_PO_good_P[] = {
    { 3, 120.0f },
    { 0, FLT_MAX }
};

static const EXHAND LRHND_PO_good[] = {
    { 0, 30.0f },
    { 1, 60.0f },
    { 0, FLT_MAX }
};

static const EXHAND LRHND_PO_good4[] = {
    { 0, 55.0f },
    { 1, 85.0f },
    { 0, FLT_MAX }
};

static const EXHAND RHND_PO_angry4_l[] = {
    { 0, 20.0f },
    { 2, 90.0f },
    { 0, FLT_MAX }
};

static const EXHAND LHND_PO_angry4_r[] = {
    { 0, 20.0f },
    { 2, 90.0f },
    { 0, FLT_MAX }
};

static const EXHAND LHND_PO_bad_A[] = {
    { 0, 30.0f },
    { 3, 50.0f },
    { 0, FLT_MAX }
};

static const EXHAND RHND_PO_bad_A[] = {
    { 0, 30.0f },
    { 3, 50.0f },
    { 0, FLT_MAX }
};

static const EXHAND RHND_PO_bad_C_l[] = {
    { 0, 45.0f },
    { 3, 70.0f },
    { 0, FLT_MAX }
};

static const EXHAND LHND_PO_bad_C_r[] = {
    { 0, 45.0f },
    { 3, 70.0f },
    { 0, FLT_MAX }
};

static const EXHAND RHND_PO_bad_D_l[] = {
    { 0, 40.0f },
    { 3, 60.0f },
    { 0, FLT_MAX }
};

static const EXHAND LHND_PO_bad_D_r[] = {
    { 0, 40.0f },
    { 3, 60.0f },
    { 0, FLT_MAX }
};

static int *PeraTbl[] = {
    (int *) 0x5C1, (int *) 0x5C2, (int *) 0x5C3, (int *) 0x5C4, (int *) 0x5C5, (int *) 0x5C6, (int *) 0x5C7,
    (int *) 0x5C8, (int *) 0x5C9, (int *) 0x5CA, (int *) 0x5CB, (int *) 0x5CC, (int *) 0x5CD, (int *) 0x5CE,
    (int *) 0x5CF, (int *) 0x5D0, (int *) 0x5D1, (int *) 0x5D2, (int *) 0x5D3, (int *) 0x5D4, (int *) 0x5D5,
    (int *) 0x5D6, (int *) 0x5D7, (int *) 0x5D8, (int *) 0x5D9, (int *) 0x5DA, (int *) 0x5DB, (int *) 0x5DC,
    (int *) 0x5DD, (int *) 0x5DE, (int *) 0x5DF, (int *) 0x5C7, (int *) 0x5C9, (int *) 0x5D5, (int *) 0x5DB,
    (int *) 0x5DE
};

/*
================
Psg_Init

Makes a new customer who stands at the roadside. In the two small games 8 and 11, LandmarkID is the number of the passenger.
================
*/
void Psg_Init(PASSENGER *pPsg, int ManType, int LandmarkID)
{
    pPsg->ManType = ManType;
    pPsg->pos = vecZero;
    pPsg->ang = 0;
    pPsg->ShadowX = vecAxisX;

    pPsg->ActType = PSG_STAND_WAIT;
    pPsg->Mode = 0;
    pPsg->ParamA = pPsg->ParamB = 0;
    pPsg->Cntr = 0;

    pPsg->Addr = 302;
    pPsg->Frm = 0.0f;

    pPsg->IpCnt = 0.0f;
    pPsg->IpBase = 0.0f;
    pPsg->IpAddr = 0;
    pPsg->IpFrm = 0.0f;
    pPsg->pIpMotBuff = NULL;

    pPsg->Speed = 0.0f;
    pPsg->FrameRate = 0.5f;

    pPsg->pHndL = LHND_P_default;
    pPsg->pHndR = RHND_P_default;

    pPsg->ThrillGage = 0;

    pPsg->iTmp = 0;
    pPsg->vecTmp = vecZero;

    pPsg->LandmarkID = LandmarkID;
    pPsg->pEvent = NULL;

    pPsg->typeVoice = GetVoiceType(ManType);
    pPsg->isMan = IsMan(pPsg) != 0;
    if (pPsg->isMan) {
        FcvStoreBuffer(gAnimList[189].pHead, 0.0f, &pPsg->MotBuff);
    } else {
        FcvStoreBuffer(gAnimList[190].pHead, 0.0f, &pPsg->MotBuff);
    }
    pPsg->isWhite = IsWhite(pPsg) != 0;
    pPsg->isLeft = 0;
    pPsg->isAngry = 0;
    pPsg->isFirstSit = 0;
    pPsg->isDirHey = 0;
    pPsg->rankOff = 3;
    pPsg->isLeftOfCam = 0;
    pPsg->typeSitJolt = 0;
    pPsg->isResultSE = 0;
    pPsg->isInArea = 0;

    pPsg->isIp = 0;
    pPsg->canNext = 0;
    pPsg->canDelete = 0;
    pPsg->canJumpOut = 0;
    pPsg->isTimeOut = 0;
    pPsg->typeMot = 2;
    pPsg->isLandmarkOn = 0;
    pPsg->canLeave = 0;
    pPsg->didStart = 0;

    pPsg->dummy = 0;

    StartAction(pPsg, PSG_STAND_WAIT, 0, 0);

    ChoinGrade = 0;
    if (CourseMode == COURSE_ID_DCM) {
        if (MiniGame_No == BOX_RUSH || MiniGame_No == BOX_ZIGZAG_2) {
            pPsg->PassID = LandmarkID;
        } else {
            pPsg->PassID = 0;
        }
    } else {
        pPsg->PassID = 0;
    }

    RideonCamFlag &= ~(1 << pPsg->PassID);
}

/*
================
StartAction

Begins one of the passenger's actions (PSG_...) with its first motion. ParamA and ParamB are for the action.
================
*/
static void StartAction(PASSENGER *pPsg, int ActType, Uint32 ParamA, Uint32 ParamB)
{
    pPsg->ActType = ActType;
    pPsg->ParamA = ParamA;
    pPsg->ParamB = ParamB;
    pPsg->Mode = 0;
    pPsg->IpCnt = 0.0f;
    GetAddr(pPsg, ActType, 0);

    if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_PARTY && pPsg->ActType == PSG_GETON) {
        pPsg->PassID = GetNumRideon() - 1;
    }

    pPsg->isIp = pPsg->IpBase > 0.0f;
    pPsg->canNext = 0;
}

/*
================
GetAddr

Chooses the motion and the hands for a Mode of an action.
================
*/
static void GetAddr(PASSENGER *pPsg, int ActType, int Mode)
{
    void *addrFunc[7] = {
        addrStandWait,
        addrLookAtMe,
        addrGeton,
        addrSit,
        addrGetoff,
        addrIraJump,
        addrEscape
    };
    void (*func)();

    func = addrFunc[ActType];
    (*func)(pPsg, Mode);
}

/*
================
addrStandWait

The motions of somebody who waits. Mode is 0 to 2 for how near the taxi is, and at 2 they call for it. While the taxi is taken they only
stand about, and in the small game 8 the women wave to their friend.
================
*/
static void addrStandWait(PASSENGER *pPsg, int Mode)
{
    Uint32 MaleTbl_far[10] = { 302, 303, 304, 305, 306, 307, 308, 309, 310, 311 };
    Uint32 FemaleTbl_far[6] = { 312, 313, 315, 317, 314, 316 };
    Uint32 Tbl_mid[7] = { 320, 329, 323, 324, 325, 326, 330 };
    Uint32 Tbl_close[5] = { 321, 322, 327, 328, 331 };
    Uint32 Tbl_heyboy[3] = { 300, 301, 291 };
    Uint32 *pTbl;
    int numTbl = 0;

    if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_RUSH && !IsBoyFriend(pPsg->ManType, 0)) {
        pTbl = Tbl_heyboy;
        numTbl = 3;
    } else if (TaxiDriver.isPsgOn || pPsg->LandmarkID < 0) {
        if (pPsg->isMan) {
            pTbl = MaleTbl_far;
            numTbl = 10;
        } else {
            pTbl = FemaleTbl_far;
            numTbl = 6;
        }
    } else {
        switch (Mode) {
        case 0:
            if (pPsg->isMan) {
                pTbl = MaleTbl_far;
                numTbl = 10;
            } else {
                pTbl = FemaleTbl_far;
                numTbl = 6;
            }
            break;
        case 1:
            pTbl = Tbl_mid;
            numTbl = 7;
            break;
        case 2:
            pTbl = Tbl_close;
            numTbl = 5;
            if (pPsg->LandmarkID != -1 && TaxiDriver.ActType != DRV_START) {
                Chat_HeyTaxi(pPsg);
            }
            break;
        }
    }

    pPsg->Addr = pTbl[nlRand() % numTbl];
    pPsg->pHndL = LHND_P_default;
    pPsg->pHndR = RHND_P_default;
    pPsg->Frm = 0.0f;
    pPsg->IpBase = 0.0f;
    pPsg->typeMot = 2;
}

/*
================
addrLookAtMe

The motions of somebody who has noticed the taxi: waves or stands (Mode 0), runs back to the own place (1), jumps out of the way of the
taxi (2), stands again (3).
================
*/
static void addrLookAtMe(PASSENGER *pPsg, int Mode)
{
    Uint32 Tbl_hey[3] = { 300, 301, 291 };
    Uint32 Tbl_stand_m[5] = { 302, 303, 304, 306, 311 };
    Uint32 Tbl_stand_w[5] = { 313, 314, 315, 316, 317 };
    Uint32 Tbl_hit_l[4] = { 296, 292, 294, 332 };
    Uint32 Tbl_hit_r[4] = { 297, 293, 295, 333 };
    float Frm_hit[4] = { 20.0f, 20.0f, 20.0f, 20.0f };
    int index;

    index = nlRand();

    switch (Mode) {
    case 0:
        if (((CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_RUSH && IsBoyFriend(pPsg->ManType, 0))
                || !(CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_RUSH))
                && (TaxiDriver.isPsgOn || pPsg->LandmarkID < 0)) {
            index %= sizeof(Tbl_stand_m) / sizeof(Tbl_stand_m[0]);
            if (pPsg->isMan) {
                pPsg->IpAddr = Tbl_stand_m[index];
            } else {
                pPsg->IpAddr = Tbl_stand_w[index];
            }
        } else {
            index %= sizeof(Tbl_hey) / sizeof(Tbl_hey[0]);
            pPsg->IpAddr = Tbl_hey[index];
        }
        pPsg->IpFrm = 0.0f;
        pPsg->IpBase = 15.0f;
        pPsg->typeMot = 2;
        pPsg->pHndL = LHND_P_default;
        pPsg->pHndR = RHND_P_default;
        break;
    case 1:
        pPsg->Frm = 0.0f;
        pPsg->pHndL = LHND_P_default;
        pPsg->pHndR = RHND_P_default;
        if (pPsg->LandmarkID != -1) {
            Chat_DontPass(pPsg);
        }
        break;
    case 2:
        if (nlLength(&Car_Data[0].pd.pos, &pPsg->pos) < 50.0f) {
            if (pPsg->isLeft) {
                index = 0;
                pPsg->IpAddr = 289;
            } else {
                index = 0;
                pPsg->IpAddr = 290;
            }
        } else {
            index %= 4;
            if (pPsg->isLeft) {
                pPsg->IpAddr = Tbl_hit_l[index];
            } else {
                pPsg->IpAddr = Tbl_hit_r[index];
            }
        }
        pPsg->IpFrm = Frm_hit[index];
        pPsg->isIp = 1;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 10.0f;
        pPsg->typeMot = 2;
        pPsg->pHndL = LHND_P_default;
        pPsg->pHndR = RHND_P_default;
        Chat_DamnIt(pPsg);
        break;
    case 3:
        pPsg->IpAddr = 302;
        pPsg->IpFrm = 0.0f;
        pPsg->isIp = 1;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 5.0f;
        pPsg->typeMot = 2;
        pPsg->pHndL = LHND_P_default;
        pPsg->pHndR = RHND_P_default;
        break;
    }
}

/*
================
addrGeton

The motions for getting in: turns to the taxi (Mode 0), runs to the door (1), gets in (2). For the way there it looks at which side of the
taxi there is room.
================
*/
static void addrGeton(PASSENGER *pPsg, int Mode)
{
    Uint32 Tbl_geton_l[5] = { 260, 250, 252, 254, 256 };
    Uint32 Tbl_geton_r[5] = { 261, 251, 253, 255, 257 };

    switch (Mode) {
    case 0:
        if (pPsg->ManType == 35) {
            GetonType = 4;
        } else {
            GetonType = extRand() % 4;
        }
        RegisterFcvIpBuffer(pPsg);
        pPsg->Addr = 272;
        pPsg->Frm = 0.0f;
        FcvStoreBuffer(gAnimList[272].pHead, pPsg->Frm, &pPsg->MotBuff);
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 0.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = LHND_P_default;
        pPsg->pHndR = RHND_P_default;
        break;
    case 1:
        {
            ColliData *pColly;
            NLvector posGeton;
            NLvector dir;
            Uint32 flag;
            float colLenL;
            float colLenR;

            nlPushMatrix(&Car_Data[0].body_mat);
            flag = 0;
            colLenL = 0.0f;
            colLenR = 0.0f;

            nlTranslate(0.0f, 0.0f, PsgGetonPos[GetonType].z);
            nlGetTranslate(&posGeton);
            posGeton.y += 7.5f;

            nlScaleVector(&dir, &rinAxCarX, 20.0f);
            pColly = GetCollisionFirst(&posGeton, &dir, 0.0f);
            if (pColly->surface != COL_SFC_NONE) {
                colLenL = pColly->t;
                flag |= 1;
            }

            nlScaleVector(&dir, &rinAxCarX, -20.0f);
            pColly = GetCollisionFirst(&posGeton, &dir, 0.0f);
            if (pColly->surface != COL_SFC_NONE) {
                colLenR = pColly->t;
                flag |= 2;
            }

            posGeton.y -= 7.5f;

            switch (flag) {
            case 0:
                nlSubVector3op(&dir, &pPsg->pos, &posGeton);
                dir.y = 0.0f;
                nlUnitVector(&dir);
                if (nlInnerProduct(&rinAxCarX, &dir) > 0.0f) {
                    nlTranslate(PsgGetonPos[GetonType].x, 0.0f, 0.0f);
                    pPsg->isLeft = 1;
                } else {
                    nlTranslate(-PsgGetonPos[GetonType].x, 0.0f, 0.0f);
                    pPsg->isLeft = 0;
                }
                break;
            case 1:
                nlTranslate(-PsgGetonPos[GetonType].x, 0.0f, 0.0f);
                pPsg->isLeft = 0;
                break;
            case 2:
                nlTranslate(PsgGetonPos[GetonType].x, 0.0f, 0.0f);
                pPsg->isLeft = 1;
                break;
            case 3:
                if (colLenL >= colLenR) {
                    nlTranslate(PsgGetonPos[GetonType].x, 0.0f, 0.0f);
                    pPsg->isLeft = 1;
                } else {
                    nlTranslate(-PsgGetonPos[GetonType].x, 0.0f, 0.0f);
                    pPsg->isLeft = 0;
                }
                break;
            }
        }
        nlTranslateV(&PsgOfsPos[CarType]);
        nlGetTranslate(&pPsg->vecTmp);
        nlPopMatrix(1);

        pPsg->IpAddr = RunTbl[pPsg->ManType - 23];
        pPsg->IpFrm = 0.0f;
        FcvStoreBuffer(gAnimList[pPsg->IpAddr].pHead, pPsg->IpFrm, pPsg->pIpMotBuff);
        pPsg->isIp = 1;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 10.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = LHND_P_default;
        pPsg->pHndR = RHND_P_default;

        if (Game_No != GAME_CRAZY_BOX || GSystem.flag == 1) {
            Chat_Geton(pPsg);
        }
        break;
    case 2:
        if (pPsg->ManType == 35) {
            if (pPsg->isLeft) {
                pPsg->IpAddr = 258;
            } else {
                pPsg->IpAddr = 259;
            }
        } else if (GetonType == 3) {
            if (pPsg->isLeft) {
                pPsg->IpAddr = Tbl_geton_l[extRand() % 5 == 0 ? GetonType + 1 : GetonType];
            } else {
                pPsg->IpAddr = Tbl_geton_r[extRand() % 5 == 0 ? GetonType + 1 : GetonType];
            }
        } else {
            if (pPsg->isLeft) {
                pPsg->IpAddr = Tbl_geton_l[GetonType];
            } else {
                pPsg->IpAddr = Tbl_geton_r[GetonType];
            }
        }

        pPsg->IpFrm = 5.0f;
        FcvStoreBuffer(gAnimList[pPsg->IpAddr].pHead, pPsg->IpFrm, pPsg->pIpMotBuff);
        pPsg->isIp = 1;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 7.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = LHND_P_default;
        pPsg->pHndR = RHND_P_default;
        break;
    }
}

/*
================
addrSit

What the passenger does on the seat, by Mode: sits (0), shows the way or tells where to go (1 to 3), loses patience (4 to 8), points
once more (9), jumps out (10), leans while the taxi drives backwards (11, 12), is thrown about by a collision (13, 14), cheers after a
combo (15). ParamA is the address of the direction to the destination.
================
*/
static void addrSit(PASSENGER *pPsg, int Mode)
{
    Uint32 SitTbl[4] = { 189, 146, 192, 193 };
    EXHAND *SitHndTblL[4] = { LHND_P_default, LRHND_GU, LRHND_GU, LHND_P_default };
    EXHAND *SitHndTblR[4] = { LHND_P_default, LRHND_GU, LHND_P_default, LRHND_GU };
    Uint32 AoriTbl[2] = { 149, 150 };
    Uint32 AorixTbl[2] = { 151, 152 };
    const EXHAND *AorixHndTblL[2] = { LHND_P_default, LHND_PI_jump_aori_D };
    const EXHAND *AorixHndTblR[2] = { RHND_P_default, RHND_PI_jump_aori_D };
    EXHAND *Aori1HndTblL[1] = { LHND_P_default };           // our name
    EXHAND *Aori1HndTblR[1] = { RHND_P_default };           // our name
    Uint32 AoriOutTblL[4] = { 161, 163, 165, 167 };
    Uint32 AoriOutTblR[4] = { 162, 164, 166, 168 };
    Uint32 HitTbl_Enemy[5] = { 107, 108, 109, 110, 111 };
    Uint32 HitTbl_SmallObj[11] = {
        112, 113, 191, 194, 195, 196, 197, 198, 199, 200, 202
    };
    Uint32 ChoinTbl[4] = { 203, 205, 204, 106 };
    EXHAND *ChoinLHndTbl[4] = { LHND_PI_yahoo, LHND_PI_yahoo2, LHND_PI_yahoo3, LHND_P_default };
    EXHAND *ChoinRHndTbl[4] = { RHND_PI_yahoo, RHND_PI_yahoo2, RHND_PI_yahoo3, RHND_P_default };
    Uint16 DirAng;
    int index;

    switch (Mode) {
    case 0:
        if (pPsg->typeSitJolt == 0) {
            if (pPsg->isMan) {
                pPsg->Addr = 189;
            } else {
                pPsg->Addr = 190;
            }
        } else {
            pPsg->Addr = SitTbl[pPsg->typeSitJolt];
        }
        pPsg->pHndL = SitHndTblL[pPsg->typeSitJolt];
        // BUG: the table of the left hand again, SitHndTblR is never used
        pPsg->pHndR = SitHndTblL[pPsg->typeSitJolt];
        pPsg->Frm = 0.0f;
        pPsg->isIp = 0;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 0.0f;
        pPsg->typeMot = 0;
        break;
    case 1:
        DirAng = *(Uint16 *) pPsg->ParamA - Car_Data[0].pd.ang.y + 0x1000;
        if (pPsg->isDirHey) {
            if (Game_No == GAME_CRAZY_BOX && (MiniGame_No == BOX_DRIFT || MiniGame_No == BOX_THROUGH || MiniGame_No == BOX_ATTACK)) {
                pPsg->IpAddr = 136;
                pPsg->pHndL = LRHND_PA;
                pPsg->pHndR = RHND_PI_hey_front2;
            } else if (DirAng > 0xE000) {
                pPsg->IpAddr = 140;
                pPsg->pHndL = LRHND_PA;
                pPsg->pHndR = RHND_PI_hey_front_r;
            } else if (DirAng > 0xC000) {
                pPsg->IpAddr = 144;
                pPsg->pHndL = LRHND_PA;
                pPsg->pHndR = RHND_PI_hey_right2;
            } else if (DirAng > 0xA000) {
                pPsg->IpAddr = 134;
                pPsg->pHndL = LRHND_PA;
                pPsg->pHndR = RHND_PI_hey_back_r;
            } else if (DirAng > 0x8000) {
                pPsg->IpAddr = 130;
                pPsg->pHndL = LRHND_PA;
                pPsg->pHndR = RHND_PI_hey_back2;
            } else if (DirAng > 0x6000) {
                pPsg->IpAddr = 132;
                pPsg->pHndL = LHND_PI_hey_back_l;
                pPsg->pHndR = LRHND_PA;
            } else if (DirAng > 0x4000) {
                pPsg->IpAddr = 142;
                pPsg->pHndL = LRHND_PA;
                pPsg->pHndR = RHND_PI_hey_left;
            } else if (DirAng > 0x2000) {
                pPsg->IpAddr = 138;
                pPsg->pHndL = LHND_PI_hey_front_l;
                pPsg->pHndR = LRHND_PA;
            } else {
                pPsg->IpAddr = 136;
                pPsg->pHndL = LRHND_PA;
                pPsg->pHndR = RHND_PI_hey_front2;
            }
        } else {
            if (Game_No == GAME_CRAZY_BOX && (MiniGame_No == BOX_DRIFT || MiniGame_No == BOX_THROUGH || MiniGame_No == BOX_ATTACK)) {
                pPsg->IpAddr = 120;
                pPsg->pHndL = LRHND_PA;
                pPsg->pHndR = LRHND_PI_go;
            } else if (DirAng > 0xE000) {
                pPsg->IpAddr = 124;
                pPsg->pHndL = LRHND_PA;
                pPsg->pHndR = LRHND_PI_go;
            } else if (DirAng > 0xC000) {
                pPsg->IpAddr = 128;
                pPsg->pHndL = LRHND_PA;
                pPsg->pHndR = LRHND_PI_go;
            } else if (DirAng > 0xA000) {
                pPsg->IpAddr = 118;
                pPsg->pHndL = LRHND_PA;
                pPsg->pHndR = LRHND_PI_go;
            } else if (DirAng > 0x8000) {
                pPsg->IpAddr = 114;
                pPsg->pHndL = LRHND_PA;
                pPsg->pHndR = LRHND_PI_go;
            } else if (DirAng > 0x6000) {
                pPsg->IpAddr = 116;
                pPsg->pHndL = LRHND_PI_go;
                pPsg->pHndR = LRHND_PA;
            } else if (DirAng > 0x4000) {
                pPsg->IpAddr = 126;
                pPsg->pHndL = LRHND_PI_go;
                pPsg->pHndR = LRHND_PA;
            } else if (DirAng > 0x2000) {
                pPsg->IpAddr = 122;
                pPsg->pHndL = LRHND_PI_go;
                pPsg->pHndR = LRHND_PA;
            } else {
                pPsg->IpAddr = 120;
                pPsg->pHndL = LRHND_PA;
                pPsg->pHndR = LRHND_PI_go;
            }
        }
        pPsg->IpFrm = 10.0f;
        FcvStoreBuffer(gAnimList[pPsg->IpAddr].pHead, pPsg->IpFrm, pPsg->pIpMotBuff);
        pPsg->isIp = 1;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 10.0f;
        pPsg->typeMot = 0;

        if (pPsg->isFirstSit) {
            Chat_TellDestination(pPsg);
        } else {
            Chat_Direction(pPsg);
        }
        break;
    case 2:
        break;
    case 3:
        switch (pPsg->Addr) {
        case 124:
            pPsg->Addr = 125;
            pPsg->pHndL = LRHND_PA;
            pPsg->pHndR = LRHND_PI_go_R;
            break;
        case 128:
            pPsg->Addr = 129;
            pPsg->pHndL = LRHND_PA;
            pPsg->pHndR = LRHND_PI_go_R;
            break;
        case 118:
            pPsg->Addr = 119;
            pPsg->pHndL = LRHND_PA;
            pPsg->pHndR = LRHND_PI_go_R;
            break;
        case 114:
            pPsg->Addr = 115;
            pPsg->pHndL = LRHND_PA;
            pPsg->pHndR = LRHND_PI_go_R;
            break;
        case 116:
            pPsg->Addr = 117;
            pPsg->pHndL = LRHND_PI_go_R;
            pPsg->pHndR = LRHND_PA;
            break;
        case 126:
            pPsg->Addr = 127;
            pPsg->pHndL = LRHND_PI_go_R;
            pPsg->pHndR = LRHND_PA;
            break;
        case 122:
            pPsg->Addr = 123;
            pPsg->pHndL = LRHND_PI_go_R;
            pPsg->pHndR = LRHND_PA;
            break;
        case 120:
            pPsg->Addr = 121;
            pPsg->pHndL = LRHND_PA;
            pPsg->pHndR = LRHND_PI_go_R;
            break;
        case 140:
            pPsg->Addr = 141;
            break;
        case 144:
            pPsg->Addr = 145;
            pPsg->pHndL = LRHND_PA;
            pPsg->pHndR = LRHND_PI_hey_R;
            break;
        case 134:
            pPsg->Addr = 135;
            pPsg->pHndL = LRHND_PA;
            pPsg->pHndR = LRHND_PI_hey_R;
            break;
        case 130:
            pPsg->Addr = 131;
            pPsg->pHndL = LRHND_PA;
            pPsg->pHndR = LRHND_PI_hey_R;
            break;
        case 132:
            pPsg->Addr = 133;
            pPsg->pHndL = LRHND_PI_hey_R;
            pPsg->pHndR = LRHND_PA;
            break;
        case 142:
            pPsg->Addr = 143;
            pPsg->pHndL = LRHND_PA;
            pPsg->pHndR = LRHND_PI_hey_R;
            break;
        case 138:
            pPsg->Addr = 139;
            pPsg->pHndL = LRHND_PI_hey_R;
            pPsg->pHndR = LRHND_PA;
            break;
        case 136:
            pPsg->Addr = 137;
            pPsg->pHndL = LRHND_PA;
            pPsg->pHndR = LRHND_PI_hey_R;
            break;
        }
        pPsg->Frm = 0.0f;
        pPsg->isIp = 0;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 0.0f;
        pPsg->typeMot = 0;
        break;
    case 4:
        pPsg->Addr = 169;
        pPsg->Frm = 0.0f;
        pPsg->isIp = 0;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 0.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = LHND_P_default;
        pPsg->pHndR = RHND_P_default;
        Chat_Iraira(pPsg, 1, 0);
        break;
    case 5:
        pPsg->Addr = AoriTbl[extRand() & 1];
        pPsg->Frm = 0.0f;
        pPsg->isIp = 0;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 0.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = LHND_P_default;
        pPsg->pHndR = RHND_P_default;
        Chat_Iraira(pPsg, 1, 1);
        break;
    case 6:
        index = extRand() % (sizeof(AorixTbl) / sizeof(AorixTbl[0]));
        pPsg->Addr = AorixTbl[index];
        pPsg->Frm = 0.0f;
        pPsg->isIp = 0;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 0.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = AorixHndTblL[index];
        pPsg->pHndR = AorixHndTblR[index];
        Chat_Iraira(pPsg, 1, 1);
        break;
    case 7:
        index = extRand() % (sizeof(Aori1HndTblL) / sizeof(Aori1HndTblL[0]));
        pPsg->Addr = 148;
        pPsg->Frm = 0.0f;
        pPsg->isIp = 0;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 0.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = Aori1HndTblL[index];
        pPsg->pHndR = Aori1HndTblR[index];
        break;
    case 8:
        index = extRand() % (sizeof(Aori1HndTblL) / sizeof(Aori1HndTblL[0]));
        pPsg->Addr = 147;
        pPsg->Frm = 0.0f;
        pPsg->isIp = 0;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 0.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = Aori1HndTblL[index];
        pPsg->pHndR = Aori1HndTblR[index];
        break;
    case 9:
        DirAng = *(Uint16 *) pPsg->ParamA - Car_Data[0].pd.ang.y + 0x1000;
        if (DirAng > 0xE000) {
            pPsg->Addr = 158;
            pPsg->pHndL = LHND_P_default;
            pPsg->pHndR = RHND_PI_jump_go_r;
        } else if (DirAng > 0xC000) {
            pPsg->Addr = 160;
            pPsg->pHndL = LHND_P_default;
            pPsg->pHndR = RHND_PI_jump_go_r;
        } else if (DirAng > 0xA000) {
            pPsg->Addr = 155;
            pPsg->pHndL = LHND_P_default;
            pPsg->pHndR = RHND_PI_jump_go_r;
        } else if (DirAng > 0x8000) {
            pPsg->Addr = 153;
            pPsg->pHndL = LHND_P_default;
            pPsg->pHndR = RHND_PI_jump_go_r;
        } else if (DirAng > 0x6000) {
            pPsg->Addr = 154;
            pPsg->pHndL = LHND_PI_hey_front_l;
            pPsg->pHndR = RHND_P_default;
        } else if (DirAng > 0x4000) {
            pPsg->Addr = 159;
            pPsg->pHndL = LHND_PI_hey_front_l;
            pPsg->pHndR = RHND_P_default;
        } else if (DirAng > 0x2000) {
            pPsg->Addr = 157;
            pPsg->pHndL = LHND_PI_hey_front_l;
            pPsg->pHndR = RHND_P_default;
        } else {
            pPsg->Addr = 156;
            pPsg->pHndL = LHND_P_default;
            pPsg->pHndR = RHND_PI_jump_go_r;
        }
        pPsg->Frm = 0.0f;
        pPsg->isIp = 0;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 0.0f;
        pPsg->typeMot = 0;

        Drv_StartAction(DRV_IRRITATING, 0, 0);
        Chat_Iraira(pPsg, 0, 0);
        break;
    case 10:
        index = extRand() & 3;
        pPsg->Addr = AoriOutTblR[index];
        pPsg->Frm = 0.0f;
        pPsg->isIp = 0;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 0.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = LHND_P_default;
        pPsg->pHndR = RHND_P_default;
        Chat_Iraira(pPsg, 2, 2);
        break;
    case 11:
        pPsg->IpAddr = 201;
        pPsg->IpFrm = 0.0f;
        FcvStoreBuffer(gAnimList[pPsg->IpAddr].pHead, pPsg->IpFrm, pPsg->pIpMotBuff);
        pPsg->isIp = 1;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 15.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = LHND_P_default;
        pPsg->pHndR = RHND_P_default;
        break;
    case 12:
        pPsg->Addr = pPsg->IpAddr = 201;
        pPsg->Frm = pPsg->IpFrm = 73.0f;
        FcvStoreBuffer(gAnimList[pPsg->IpAddr].pHead, pPsg->IpFrm, pPsg->pIpMotBuff);
        pPsg->isIp = 0;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 0.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = LHND_P_default;
        pPsg->pHndR = RHND_P_default;
        break;
    case 13:
        pPsg->IpAddr = HitTbl_Enemy[PsgCntr % (sizeof(HitTbl_Enemy) / sizeof(HitTbl_Enemy[0]))];
        pPsg->IpFrm = 0.0f;
        FcvStoreBuffer(gAnimList[pPsg->IpAddr].pHead, pPsg->IpFrm, pPsg->pIpMotBuff);
        pPsg->isIp = 1;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 15.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = LHND_P_default;
        pPsg->pHndR = RHND_P_default;
        break;
    case 14:
        pPsg->IpAddr = HitTbl_SmallObj[PsgCntr % (sizeof(HitTbl_SmallObj) / sizeof(HitTbl_SmallObj[0]))];
        pPsg->IpFrm = 0.0f;
        FcvStoreBuffer(gAnimList[pPsg->IpAddr].pHead, pPsg->IpFrm, pPsg->pIpMotBuff);
        pPsg->isIp = 1;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 5.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = LHND_P_default;
        pPsg->pHndR = RHND_P_default;
        break;
    case 15:
        pPsg->IpAddr = ChoinTbl[ChoinGrade];
        if (ChoinGrade == 3) {
            Drv_StartAction(DRV_CHOIN, 0, 0);
        }
        pPsg->IpFrm = 0.0f;
        FcvStoreBuffer(gAnimList[pPsg->IpAddr].pHead, pPsg->IpFrm, pPsg->pIpMotBuff);
        pPsg->isIp = 1;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 5.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = ChoinLHndTbl[ChoinGrade];
        pPsg->pHndR = ChoinRHndTbl[ChoinGrade];
        break;
    }
}

/*
================
addrGetoff

The motions of getting out: chooses the side, the way out and what the passenger does outside, after how the ride was (rankOff 0 to 2)
and who they are (Mode 0), starts what was chosen (1), and turns them towards home (2). FrameRate is how fast it has to go to be over in
time.
================
*/
static void addrGetoff(PASSENGER *pPsg, int Mode)
{
    Uint32 OffTbl_AL[8] = { 185, 179, 181, 183, 172, 174, 176, 187 };
    Uint32 OffTbl_AR[8] = { 186, 180, 182, 184, 173, 175, 177, 188 };
    Uint32 OffTbl_AL_Mini[3] = { 185, 172, 187 };
    Uint32 OffTbl_AR_Mini[3] = { 186, 173, 188 };
    Uint32 OffTbl_L[3] = { 172, 174, 176 };
    Uint32 OffTbl_R[3] = { 173, 175, 177 };
    Uint32 ResTbl_AL[3] = { 276, 224, 248 };
    EXHAND *LHndTbl_AL[3] = { LRHND_PA, LRHND_PA, LRHND_PA };
    EXHAND *RHndTbl_AL[3] = { RHND_PO_yeah_l, LRHND_PA, LRHND_PA };
    Uint32 ResTbl_AR[3] = { 277, 225, 249 };
    EXHAND *LHndTbl_AR[3] = { LRHND_PA, LRHND_PA, LRHND_PA };
    EXHAND *RHndTbl_AR[3] = { RHND_PO_yeah_r, LRHND_PA, LRHND_PA };
    Uint32 ResTbl_JumpAL[2] = { 232, 234 };
    EXHAND *LHndTbl_JumpAL[2] = { LHND_PO_good_JA_l, LHND_PO_good_JB_l };
    EXHAND *RHndTbl_JumpAL[2] = { LRHND_PA, LRHND_PA };
    Uint32 ResTbl_JumpAR[2] = { 233, 235 };
    EXHAND *LHndTbl_JumpAR[2] = { LRHND_PA, LHND_PO_good_JB_r };
    EXHAND *RHndTbl_JumpAR[2] = { RHND_PO_good_JA_r, LRHND_PA };
    Uint32 ResTbl_BL[4] = { 222, 238, 228, 230 };
    EXHAND *LHndTbl_BL[4] = { LRHND_PA, LRHND_PO_good, LRHND_PO_good, LRHND_PO_good4 };
    EXHAND *RHndTbl_BL[4] = { LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA };
    Uint32 ResTbl_BR[4] = { 223, 239, 229, 231 };
    EXHAND *LHndTbl_BR[4] = { LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA };
    EXHAND *RHndTbl_BR[4] = { LRHND_PA, LRHND_PO_good, LRHND_PO_good, LRHND_PO_good4 };
    Uint32 ResTbl_CL[9] = {
        206, 208, 210, 212, 214, 216, 220, 244, 242
    };
    EXHAND *LHndTbl_CL[9] = {
        LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LHND_PO_bad_A, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA
    };
    EXHAND *RHndTbl_CL[9] = {
        RHND_PO_angry4_l, LRHND_PA, LRHND_PA, LRHND_PA, RHND_PO_bad_A, RHND_PO_bad_C_l, RHND_PO_bad_D_l, LRHND_PA, LRHND_PA
    };
    Uint32 ResTbl_CR[9] = {
        207, 209, 211, 213, 215, 217, 221, 245, 243
    };
    EXHAND *LHndTbl_CR[9] = {
        LHND_PO_angry4_r, LRHND_PA, LRHND_PA, LRHND_PA, LHND_PO_bad_A, LHND_PO_bad_C_r, LHND_PO_bad_D_r, LRHND_PA, LRHND_PA
    };
    EXHAND *RHndTbl_CR[9] = {
        LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, RHND_PO_bad_A, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA
    };
    float FrameLimits[3] = { 185.0f, 115.0f, 105.0f };
    NLvector dir;                                           // never used
    int index;

    switch (Mode) {
    case 0:
        GetoffCounter = 0;
        if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_PARTY) {
            if (pPsg->PassID == 0 || pPsg->PassID == 1 || pPsg->PassID == 3 || pPsg->PassID == 5) {
                pPsg->isLeft = 1;
            } else {
                pPsg->isLeft = 0;
            }
        } else {
            pPsg->isLeft = CanGetoffLeft(pPsg);
        }

        index = rinRand();
        if (pPsg->rankOff == 0) {
            if (Game_No == GAME_CRAZY_BOX && (MiniGame_No == BOX_PARTY || MiniGame_No == BOX_POLE || MiniGame_No == BOX_ZIGZAG_2)) {
                if (MiniGame_No == BOX_PARTY) {
                    if (pPsg->isLeft) {
                        pPsg->IpAddr = 174;
                    } else {
                        pPsg->IpAddr = 175;
                    }
                } else if (MiniGame_No == BOX_ZIGZAG_2) {
                    if (pPsg->isLeft) {
                        pPsg->IpAddr = 172;
                    } else {
                        pPsg->IpAddr = 173;
                    }
                } else {
                    if (pPsg->isLeft) {
                        switch (pPsg->ManType) {
                        case 25:
                        case 26:
                        case 28:
                        case 29:
                        case 31:
                        case 32:
                        case 33:
                        case 36:
                        case 37:
                        case 40:
                        case 41:
                        case 42:
                        case 45:
                        case 49:
                        case 50:
                        case 53:
                        case 54:
                        case 55:
                        case 57:
                            pPsg->IpAddr = OffTbl_AL_Mini[index % 2];
                            break;
                        default:
                            pPsg->IpAddr = OffTbl_AL_Mini[index % 3];
                            break;
                        }
                    } else {
                        switch (pPsg->ManType) {
                        case 25:
                        case 26:
                        case 28:
                        case 29:
                        case 31:
                        case 32:
                        case 33:
                        case 36:
                        case 37:
                        case 40:
                        case 41:
                        case 42:
                        case 45:
                        case 49:
                        case 50:
                        case 53:
                        case 54:
                        case 55:
                        case 57:
                            pPsg->IpAddr = OffTbl_AR_Mini[index % 2];
                            break;
                        default:
                            pPsg->IpAddr = OffTbl_AR_Mini[index % 3];
                            break;
                        }
                    }
                }
            } else {
                if (pPsg->isLeft) {
                    switch (pPsg->ManType) {
                    case 25:
                    case 26:
                    case 28:
                    case 29:
                    case 31:
                    case 32:
                    case 33:
                    case 36:
                    case 37:
                    case 40:
                    case 41:
                    case 42:
                    case 45:
                    case 49:
                    case 50:
                    case 53:
                    case 54:
                    case 55:
                    case 57:
                        pPsg->IpAddr = OffTbl_AL[index % 7];
                        break;
                    default:
                        pPsg->IpAddr = OffTbl_AL[index % 8];
                        break;
                    }
                } else {
                    switch (pPsg->ManType) {
                    case 25:
                    case 26:
                    case 28:
                    case 29:
                    case 31:
                    case 32:
                    case 33:
                    case 36:
                    case 37:
                    case 40:
                    case 41:
                    case 42:
                    case 45:
                    case 49:
                    case 50:
                    case 53:
                    case 54:
                    case 55:
                    case 57:
                        pPsg->IpAddr = OffTbl_AR[index % 7];
                        break;
                    default:
                        pPsg->IpAddr = OffTbl_AR[index % 8];
                        break;
                    }
                }
            }

            if (pPsg->IpAddr == 183 || pPsg->IpAddr == 184) {
                PsgGetoffLHnds[0] = LRHND_PA;
                PsgGetoffRHnds[0] = RHND_PI_outGJ4;
            } else {
                PsgGetoffLHnds[0] = LRHND_PA;
                PsgGetoffRHnds[0] = LRHND_PA;
            }
        } else {
            if (pPsg->isLeft) {
                pPsg->IpAddr = OffTbl_L[index % 3];
            } else {
                pPsg->IpAddr = OffTbl_R[index % 3];
            }
            PsgGetoffLHnds[0] = LRHND_PA;
            PsgGetoffRHnds[0] = LRHND_PA;
        }

        PsgGetoffAddrs[0] = pPsg->IpAddr;
        index = rinRand();
        switch (pPsg->rankOff) {
        case 0:
            if (Game_No == GAME_CRAZY_BOX && MiniGame_No == BOX_PARTY) {
                index = index % 2;
                PsgGetoffAddrs[1] = ResTbl_JumpAL[index];
                PsgGetoffLHnds[1] = LHndTbl_JumpAL[index];
                PsgGetoffRHnds[1] = RHndTbl_JumpAL[index];
            } else if (pPsg->isLeft) {
                if (PsgGetoffAddrs[0] == 187) {
                    if (pPsg->ManType == 52) {
                        PsgGetoffAddrs[1] = 236;
                        PsgGetoffLHnds[1] = LRHND_PO_good_P;
                        PsgGetoffRHnds[1] = LRHND_PO_good_P;
                    } else {
                        index = index % 2;
                        PsgGetoffAddrs[1] = ResTbl_JumpAL[index];
                        PsgGetoffLHnds[1] = LHndTbl_JumpAL[index];
                        PsgGetoffRHnds[1] = RHndTbl_JumpAL[index];
                    }
                } else if ((Game_No == GAME_CRAZY_BOX && MiniGame_No == BOX_POLE) || MiniGame_No == BOX_ZIGZAG_2) {
                    if (MiniGame_No == BOX_ZIGZAG_2 && CarType < 4) {
                        PsgGetoffAddrs[1] = ResTbl_AL[2];
                        PsgGetoffLHnds[1] = LHndTbl_AL[2];
                        PsgGetoffRHnds[1] = RHndTbl_AL[2];
                    } else {
                        index = index % 2;
                        PsgGetoffAddrs[1] = ResTbl_JumpAL[index];
                        PsgGetoffLHnds[1] = LHndTbl_JumpAL[index];
                        PsgGetoffRHnds[1] = RHndTbl_JumpAL[index];
                    }
                } else {
                    switch (pPsg->ManType) {
                    case 30:
                        index = 2;
                        break;
                    case 33:
                    case 35:
                    case 36:
                        index = 0;
                        break;
                    default:
                        index = index % 2;
                        break;
                    }
                    PsgGetoffAddrs[1] = ResTbl_AL[index];
                    PsgGetoffLHnds[1] = LHndTbl_AL[index];
                    PsgGetoffRHnds[1] = RHndTbl_AL[index];
                }
            } else {
                if (PsgGetoffAddrs[0] == 188) {
                    if (pPsg->ManType == 52) {
                        PsgGetoffAddrs[1] = 237;
                        PsgGetoffLHnds[1] = LRHND_PO_good_P;
                        PsgGetoffRHnds[1] = LRHND_PO_good_P;
                    } else {
                        index = index % 2;
                        PsgGetoffAddrs[1] = ResTbl_JumpAR[index];
                        PsgGetoffLHnds[1] = LHndTbl_JumpAR[index];
                        PsgGetoffRHnds[1] = RHndTbl_JumpAR[index];
                    }
                } else if ((Game_No == GAME_CRAZY_BOX && MiniGame_No == BOX_POLE) || MiniGame_No == BOX_PARTY || MiniGame_No == BOX_ZIGZAG_2) {
                    if (TaxiDriver.ManType != 3) {
                        switch (pPsg->ManType) {
                        case 23:
                        case 27:
                        case 29:
                        case 30:
                        case 34:
                        case 39:
                        case 40:
                        case 43:
                        case 50:
                        case 54:
                        case 56:
                            PsgGetoffAddrs[1] = ResTbl_AR[2];
                            PsgGetoffLHnds[1] = LHndTbl_AR[2];
                            PsgGetoffRHnds[1] = RHndTbl_AR[2];
                            break;
                        default:
                            index = index % 2;
                            PsgGetoffAddrs[1] = ResTbl_JumpAR[index];
                            PsgGetoffLHnds[1] = LHndTbl_JumpAR[index];
                            PsgGetoffRHnds[1] = RHndTbl_JumpAR[index];
                            break;
                        }
                    } else {
                        index = index % 2;
                        PsgGetoffAddrs[1] = ResTbl_JumpAR[index];
                        PsgGetoffLHnds[1] = LHndTbl_JumpAR[index];
                        PsgGetoffRHnds[1] = RHndTbl_JumpAR[index];
                    }
                } else {
                    if (TaxiDriver.ManType == 3) {
                        switch (pPsg->ManType) {
                        case 24:
                        case 42:
                        case 48:
                            index = index % 3;
                            break;
                        case 33:
                        case 35:
                        case 36:
                            index = 0;
                            break;
                        default:
                            index = index % 2;
                            break;
                        }
                    } else {
                        switch (pPsg->ManType) {
                        case 23:
                        case 27:
                        case 29:
                        case 34:
                        case 39:
                        case 40:
                        case 43:
                        case 50:
                        case 54:
                        case 56:
                            index = index % 3;
                            break;
                        case 33:
                        case 35:
                        case 36:
                            index = 0;
                            break;
                        default:
                            index = index % 2;
                            break;
                        }
                    }
                    PsgGetoffAddrs[1] = ResTbl_AR[index];
                    PsgGetoffLHnds[1] = LHndTbl_AR[index];
                    PsgGetoffRHnds[1] = RHndTbl_AR[index];
                }
            }
            break;
        case 1:
            index = index % 4;
            if (pPsg->isLeft) {
                PsgGetoffAddrs[1] = ResTbl_BL[index];
                PsgGetoffLHnds[1] = LHndTbl_BL[index];
                PsgGetoffRHnds[1] = RHndTbl_BL[index];
            } else {
                PsgGetoffAddrs[1] = ResTbl_BR[index];
                PsgGetoffLHnds[1] = LHndTbl_BR[index];
                PsgGetoffRHnds[1] = RHndTbl_BR[index];
            }
            break;
        case 2:
            switch (pPsg->ManType) {
            case 32:
                if (Game_No == GAME_CRAZY_BOX && MiniGame_No == BOX_PARTY) {
                    PsgGetoffAddrs[1] = 218;
                } else {
                    if (pPsg->isLeft) {
                        PsgGetoffAddrs[1] = 218;
                    } else {
                        PsgGetoffAddrs[1] = 219;
                    }
                }
                PsgGetoffLHnds[1] = LRHND_PA;
                PsgGetoffRHnds[1] = LRHND_PA;
                break;
            case 33:
            case 35:
            case 36:
                index = index % 8;
                if (index >= 3) {
                    index++;
                }
                if (pPsg->isLeft) {
                    PsgGetoffAddrs[1] = ResTbl_CL[index];
                    PsgGetoffLHnds[1] = LHndTbl_CL[index];
                    PsgGetoffRHnds[1] = RHndTbl_CL[index];
                } else {
                    PsgGetoffAddrs[1] = ResTbl_CR[index];
                    PsgGetoffLHnds[1] = LHndTbl_CR[index];
                    PsgGetoffRHnds[1] = RHndTbl_CR[index];
                }
                break;
            default:
                index = index % 9;
                if (pPsg->isLeft) {
                    PsgGetoffAddrs[1] = ResTbl_CL[index];
                    PsgGetoffLHnds[1] = LHndTbl_CL[index];
                    PsgGetoffRHnds[1] = RHndTbl_CL[index];
                } else {
                    PsgGetoffAddrs[1] = ResTbl_CR[index];
                    PsgGetoffLHnds[1] = LHndTbl_CR[index];
                    PsgGetoffRHnds[1] = RHndTbl_CR[index];
                }
                break;
            }
            break;
        }

        pPsg->IpFrm = 0.0f;
        FcvStoreBuffer(gAnimList[pPsg->IpAddr].pHead, pPsg->IpFrm, pPsg->pIpMotBuff);
        pPsg->isIp = 1;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 15.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = PsgGetoffLHnds[0];
        pPsg->pHndR = PsgGetoffRHnds[0];

        pPsg->FrameRate = (float) ((FCVHEAD *) gAnimList[PsgGetoffAddrs[0]].pHead)->numFrames;
        switch (PsgGetoffAddrs[0]) {
        case 179:
        case 180:
        case 181:
        case 182:
        case 183:
        case 184:
        case 185:
        case 186:
            break;
        default:
            if (PsgGetoffAddrs[1] == 242 || PsgGetoffAddrs[1] == 243) {
                pPsg->FrameRate += (float) ((FCVHEAD *) gAnimList[244].pHead)->numFrames;
            } else {
                pPsg->FrameRate += (float) ((FCVHEAD *) gAnimList[PsgGetoffAddrs[1]].pHead)->numFrames;
            }
            break;
        }
        pPsg->FrameRate /= FrameLimits[pPsg->rankOff];
        Chat_Getoff(pPsg);
        break;
    case 1:
        pPsg->Addr = PsgGetoffAddrs[1];
        pPsg->Frm = 0.0f;
        pPsg->isIp = 0;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 0.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = PsgGetoffLHnds[1];
        pPsg->pHndR = PsgGetoffRHnds[1];
        break;
    case 2:
        FcvStoreBuffer(gAnimList[272].pHead, 0.0f, &pPsg->MotBuff);
        pPsg->IpAddr = RunTbl[pPsg->ManType - 23];
        pPsg->IpFrm = 5.0f;
        FcvStoreBuffer(gAnimList[pPsg->IpAddr].pHead, pPsg->IpFrm, pPsg->pIpMotBuff);
        pPsg->isIp = 1;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 10.0f;
        pPsg->typeMot = 0;
        pPsg->canNext = 1;
        Psg_SetMoveSpeed(pPsg, 0.0f);
        break;
    }
}

/*
================
addrIraJump

The motions of a passenger who loses patience: gets ready (Mode 0), nags (1), jumps out (2). Each has its words.
================
*/
static void addrIraJump(PASSENGER *pPsg, int Mode)
{
    Uint32 AoriTbl[3] = { 149, 150, 148 };
    const EXHAND *AoriHndTblL[3] = { LHND_P_default, LHND_P_default, LHND_P_default };
    const EXHAND *AoriHndTblR[3] = { RHND_P_default, RHND_P_default, RHND_P_default };
    Uint32 AoriOutTblL[3] = { 161, 163, 165 };
    Uint32 AoriOutTblR[3] = { 162, 164, 166 };

    switch (Mode) {
    case 0:
        pPsg->Addr = 169;
        pPsg->Frm = 0.0f;
        pPsg->isIp = 0;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 0.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = LHND_P_default;
        pPsg->pHndR = RHND_P_default;
        Chat_Iraira(pPsg, 1, 0);
        break;
    case 1:
        Mode = extRand() % (sizeof(AoriTbl) / sizeof(AoriTbl[0]));
        pPsg->Addr = AoriTbl[Mode];
        pPsg->Frm = 0.0f;
        pPsg->isIp = 0;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 0.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = AoriHndTblL[Mode];
        pPsg->pHndR = AoriHndTblR[Mode];
        Chat_Iraira(pPsg, 1, 1);
        break;
    case 2:
        Mode = extRand() % (sizeof(AoriOutTblR) / sizeof(AoriOutTblR[0]));
        pPsg->Addr = AoriOutTblR[Mode];
        pPsg->Frm = 0.0f;
        pPsg->isIp = 0;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 0.0f;
        pPsg->typeMot = 0;
        pPsg->pHndL = LHND_P_default;
        pPsg->pHndR = RHND_P_default;
        Chat_Iraira(pPsg, 2, 2);
        break;
    }
}

/*
================
addrEscape

Chooses a jump out of the way of the taxi, to the side that leads away from it, and a different one when the taxi is very near.
================
*/
static void addrEscape(PASSENGER *pPsg, int Mode)
{
    Uint32 EscTblL[4] = { 296, 292, 294, 332 };
    Uint32 EscTblR[4] = { 297, 293, 295, 333 };
    float FrmEsc[4] = { 20.0f, 20.0f, 20.0f, 20.0f };
    float FrmAvoid[1] = { 20.0f };
    NLvector vec0;
    NLvector vec1;
    int index;

    index = nlRand();

    switch (Mode) {
    case 0:
        nlSubVector3op(&vec0, &pPsg->pos, &Car_Data[0].pd.pos);
        vec0.y = 0.0f;
        nlUnitVector(&vec0);
        vec1 = rinAxCarX;
        vec1.y = 0.0f;
        nlUnitVector(&vec1);
        if (nlInnerProduct(&vec0, &vec1) > 0.0f) {
            pPsg->isLeft = 0;
        } else {
            pPsg->isLeft = 1;
        }

        if (nlLength(&Car_Data[0].pd.pos, &pPsg->pos) < 75.0f) {
            index = 0;
            if (pPsg->isLeft) {
                pPsg->IpAddr = 289;
            } else {
                pPsg->IpAddr = 290;
            }
            pPsg->IpFrm = FrmAvoid[index];
        } else {
            index &= 3;
            if (pPsg->isLeft) {
                pPsg->IpAddr = EscTblL[index];
            } else {
                pPsg->IpAddr = EscTblR[index];
            }
            pPsg->IpFrm = FrmEsc[index];
        }

        pPsg->isIp = 1;
        pPsg->IpCnt = 0.0f;
        pPsg->IpBase = 10.0f;
        pPsg->typeMot = 2;
        pPsg->pHndL = LHND_P_default;
        pPsg->pHndR = RHND_P_default;
        Chat_DamnIt(pPsg);
        break;
    }
}

/*
================
Psg_Execute

One frame of a customer, from the roadside to the way home. pEv is the event of kyaku_main.c, whose mode says how far they are: created (0),
waiting (1), in the taxi (2), out of time (3), arrived (4), leaving their buffer (6). distance is how far the taxi is from them, or from
their destination.
================
*/
void Psg_Execute(void *pEv, float distance)
{
    PASSENGER *pPsg;
    float ColForce;

    pPsg = &((KYAKU_event *) pEv)->pMan;

    switch (((KYAKU_event *) pEv)->mode) {
    case 0:
        if (!pPsg->pEvent) {
            pPsg->pEvent = pEv;
        }
        StartAction(pPsg, PSG_STAND_WAIT, 0, 0);
        Psg_SetPosPtr(pPsg, &((KYAKU_event *) pEv)->kt->posA);
        break;
    case 1:
        {
            NLpoint3 PrjPos;

            nlProjectScreen3D(&pPsg->pos, &PrjPos);
            if (PrjPos.x > 0.0f) {
                pPsg->isLeftOfCam = 0;
            } else {
                pPsg->isLeftOfCam = 1;
            }
        }

        switch (pPsg->ActType) {
        case PSG_STAND_WAIT:
            // a couple has found each other
            if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_RUSH && !IsBoyFriend(pPsg->ManType, 0)
                    && boyfriend[pPsg->PassID % 5]->pMan.ActType == PSG_GETOFF && boyfriend[pPsg->PassID % 5]->pMan.Mode == 2) {
                pPsg->canDelete = 1;
                Start_Proposal(pPsg->PassID, pPsg->pos, 1);
                return;
            }

            if ((((KYAKU_event *) pEv)->kt->flag != 4 && ((KYAKU_event *) pEv)->kt->flag != 5)
                    || (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_RUSH && !IsBoyFriend(pPsg->ManType, 0))) {
                if (distance < DISTANCE_STANDWAIT_VERYCLOSE) {
                    StartAction(pPsg, PSG_LOOK_AT_ME, (Uint32) &((KYAKU_event *) pEv)->kt->posA, 0);
                } else if (distance < DISTANCE_STANDWAIT_CLOSE) {
                    if (pPsg->Mode != 2) {
                        pPsg->Mode = 2;
                        GetAddr(pPsg, pPsg->ActType, pPsg->Mode);
                    }
                } else if (distance < DISTANCE_STANDWAIT_MID) {
                    if (pPsg->Mode != 1) {
                        pPsg->Mode = 1;
                        GetAddr(pPsg, pPsg->ActType, pPsg->Mode);
                    }
                } else if (distance < DISTANCE_STANDWAIT_FAR) {
                    if (pPsg->Mode != 0) {
                        pPsg->Mode = 0;
                        GetAddr(pPsg, pPsg->ActType, pPsg->Mode);
                    }
                }
            }
            break;
        case PSG_LOOK_AT_ME:
            if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_RUSH && !IsBoyFriend(pPsg->ManType, 0)
                    && boyfriend[pPsg->PassID % 5]->pMan.ActType == PSG_GETOFF) {
                pPsg->canDelete = 1;
                Start_Proposal(pPsg->PassID, pPsg->pos, 1);
            }
            break;
        }

        // the taxi has stopped for them
        if (((KYAKU_event *) pEv)->kt->flag == 5) {
            if (TaxiDriver.ActType != DRV_GETON) {
                if (MainMode == 1 && VR_mode != 10 && !EndingFlag) {
                    if (VR_mode == 11) {
                        RestoreCamera();
                    }
                    if (!RideonCamFlag
                            && !(CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_POLE) && !(CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_ZIGZAG_2)
                            && !(CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_RUSH && RideStuff[pPsg->PassID])) {
                        KyaCamera_Start(pPsg, 0);
                        RideonCamFlag |= 1 << pPsg->PassID;
                        if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_RUSH) {
                            RideStuff[pPsg->PassID] = 1;
                        }
                    }
                }
            }

            if (pPsg->ActType != PSG_GETON) {
                PsgFlag |= 1;
                if (pPsg->Mode != 2) {
                    StartAction(pPsg, PSG_GETON, 0, 0);
                    Drv_StartAction(DRV_GETON, (Uint32) pPsg, 0);
                    TaxiDriver.ppsg = pPsg;
                    if (MainMode == 1) {
                        pPsg->isLandmarkOn = 1;
                        LandmarkID = pPsg->LandmarkID;
                        SetLandmark(LANDMARK_NEW);
                    }
                }
            }
        }
        break;
    case 2:
        if (pPsg->ActType != PSG_SIT) {
            pPsg->iTmp = 0;
            pPsg->isFirstSit = 1;
            TaxiDriver.isFirstSit = 1;
            JoltP[pPsg->PassID].velRootTnsY = 0.0f;
            JoltP[pPsg->PassID].velRootRotZ = 0;
            JoltP[pPsg->PassID].velMuneRotX = JoltP[pPsg->PassID].velMuneRotY = JoltP[pPsg->PassID].velMuneRotZ = 0;
            JoltP[pPsg->PassID].velAtamaRotX = JoltP[pPsg->PassID].velAtamaRotZ = 0;
            StartAction(pPsg, PSG_SIT, (Uint32) &PsgDirAng, 0);
            SetLandmark(LANDMARK_RIDE);
            if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_PARTY) {
                Start_Party_Remain_Voice();
            }
            if (MainMode == 1) {
                StartIraTimer(pPsg);
            }
        } else {
            if (MainMode == 1) {
                MoveIraTimer(pPsg);
            }
            if (GSystem.KyakuTimer <= 0) {
                pPsg->isTimeOut = 1;
            }

            if (!pPsg->isTimeOut) {
                if (GSystem.KyakuTimer >= GSystem.KyakuIraRemain) {
                    if (pPsg->Mode != 13 && pPsg->Mode != 14) {
                        if (Car_Data[0].QColli.flag != 0) {
                            ColForce = GetCollisionForce();
                            if (Car_Data[0].QColli.flag & 0x80007FFE) {
                                if (ColForce < -6.0f) {
                                    pPsg->Mode = 13;
                                    addrSit(pPsg, pPsg->Mode);
                                    Chat_Crush(pPsg, 2);
                                } else if (ColForce < -4.0f) {
                                    pPsg->Mode = 13;
                                    addrSit(pPsg, pPsg->Mode);
                                    Chat_Crush(pPsg, 1);
                                } else if (ColForce < -2.0f) {
                                    Chat_Crush(pPsg, 0);
                                }
                            } else if (Car_Data[0].QColli.flag & 0x1F0000) {
                                pPsg->Mode = 14;
                                addrSit(pPsg, pPsg->Mode);
                                Chat_Crush(pPsg, 0);
                            } else if (Car_Data[0].QColli.flag & 0x20000) {
                                pPsg->Mode = 14;
                                addrSit(pPsg, pPsg->Mode);
                                Chat_Crush(pPsg, 1);
                            }
                        } else if (pPsg->Mode != 12) {
                            if (pPsg->Mode != 11 && TaxiDriver.ActType == DRV_BACK_DRIVE) {
                                pPsg->Mode = 11;
                                addrSit(pPsg, pPsg->Mode);
                            } else if (pPsg->Mode == 11 && TaxiDriver.ActType != DRV_BACK_DRIVE) {
                                pPsg->Mode = 12;
                                addrSit(pPsg, pPsg->Mode);
                            } else if (pPsg->Mode != 15) {
                                if (!pPsg->isInArea && pPsg->Mode != 11 && pPsg->Mode != 12
                                        && pPsg->Mode != 1 && pPsg->Mode != 2 && pPsg->Mode != 3
                                        && (pPsg->iTmp % 420 == 419 || pPsg->isFirstSit
                                                || (CourseMode != COURSE_ID_DCM && MainMode == 1 && TaxiSW[0].Land_On))) {
                                    if (pPsg->canNext) {
                                        pPsg->Mode = 1;
                                        RideonCamFlag &= ~(1 << pPsg->PassID);
                                        if (distance > 1500.0f) {
                                            pPsg->isDirHey = 0;
                                        } else {
                                            pPsg->isDirHey = 1;
                                        }
                                        addrSit(pPsg, pPsg->Mode);
                                        pPsg->iTmp = 0;
                                        pPsg->isFirstSit = 0;
                                    }
                                }
                            }
                        }
                        pPsg->iTmp++;
                    }
                } else if (GSystem.KyakuTimer <= GSystem.KyakuIraRemain - 1) {
                    if (pPsg->Mode < 4 || pPsg->Mode > 10) {
                        pPsg->iTmp = 0;
                        pPsg->Mode = 4;
                        addrSit(pPsg, pPsg->Mode);
                        pPsg->iTmp = 0;
                        pPsg->isFirstSit = 0;
                    }
                }
            } else {
                if (distance < ((KYAKU_event *) pEv)->B->pos_r + 120.0f || GSystem.GameTime <= 0) {
                    pPsg->canJumpOut = 0;
                } else {
                    pPsg->canJumpOut = 1;
                    TaxiDriver.ppsg = NULL;
                    if (GSystem.KyakuTimer < 2) {
                        pPsg->isLandmarkOn = 0;
                        SetLandmark(LANDMARK_OFF);
                    }
                }
            }
        }
        break;
    case 3:
        if (GSystem.KyakuTimer <= GSystem.KyakuIraRemain && pPsg->ActType != PSG_SIT && pPsg->ActType != PSG_IRA_JUMP) {
            if (MainMode == 1) {
                MoveIraTimer(pPsg);
            }
            StartAction(pPsg, PSG_IRA_JUMP, (Uint32) &PsgDirAng, 0);
        }

        if (distance < ((KYAKU_event *) pEv)->B->pos_r + 120.0f) {
            pPsg->canJumpOut = 0;
        } else {
            pPsg->canJumpOut = 1;
            TaxiDriver.ppsg = NULL;
            if (GSystem.KyakuTimer < 2) {
                pPsg->isLandmarkOn = 0;
                SetLandmark(LANDMARK_OFF);
            }
        }
        break;
    case 4:
        if (pPsg->ActType != PSG_GETOFF) {
            PsgFlag |= 2;
            StartAction(pPsg, PSG_GETOFF, (Uint32) &((KYAKU_event *) pEv)->B->pos, 0);
            Drv_StartAction(DRV_GETOFF, (Uint32) pPsg, 0);
            if (MainMode == 1) {
                Start_Remain_Icon_Flash();
                if (CourseMode != COURSE_ID_DCM || MiniGame_No != BOX_POLE) {
                    KyaCamera_Start(pPsg, 1);
                }
            }
            pPsg->isLandmarkOn = 0;
            SetLandmark(LANDMARK_ARRIVED);
            TaxiDriver.ppsg = NULL;
        }
        break;
    case 6:
        UnregisterFcvIpBuffer(pPsg);
        pPsg->isLandmarkOn = 0;
        break;
    }

    BackupPsgInfo(pPsg);
    Continue(pPsg);
}

/*
================
BackupPsgInfo

Remembers the passenger for GetPsgPos.
================
*/
static void BackupPsgInfo(PASSENGER *psg)
{
    SendPsg = psg;
}

/*
================
GetPsgPos

Where the passenger is who has got in last.
================
*/
NLpoint3 *GetPsgPos(void)
{
    return &SendPsg->pos;
}

/*
================
Psg_Continue

Continue for other files.
================
*/
void Psg_Continue(PASSENGER *pPsg)
{
    Continue(pPsg);
}

/*
================
Continue

One frame of the passenger's action. Those who wait look out for the taxi.
================
*/
static void Continue(PASSENGER *pPsg)
{
    void *actFunc[7] = {
        actStandWait,
        actLookAtMe,
        actGeton,
        actSit,
        actGetoff,
        actIraJump,
        actEscape
    };
    void (*func)();

    switch (pPsg->ActType) {
    case PSG_STAND_WAIT:
    case PSG_LOOK_AT_ME:
        HitDetect(pPsg);
        break;
    }

    func = actFunc[pPsg->ActType];
    (*func)(pPsg);
}

/*
================
actStandWait

Somebody who waits at the roadside. From far away it is only a flat picture that looks at the camera. The nearer figure turns to the taxi,
or to the friend. The dollar sign is above both.
================
*/
static void actStandWait(PASSENGER *pPsg)
{
    float dist;                                             // our name

    pPsg->canNext = 1;
    dist = nlLength(&Cam_Pos, &pPsg->pos);

    if (dist > PsgPeraDistance) {
        nlPushMatrix(NULL);
        pPsg->ang = Cam_Angle.y;
        nlTranslateV(&pPsg->pos);
        nlRotateAY(pPsg->ang + 0x8000);
        nlObjPutUseViewMatrix(PeraTbl[pPsg->ManType - 23]);
        nlPopMatrix(1);
    } else {
        if (CheckClipping(&pPsg->pos, 5.0f)) {
            nlPushMatrix(NULL);
            if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_RUSH && !IsBoyFriend(pPsg->ManType, 0)) {
                HomeBoyfriend(pPsg);
            } else {
                HomeTaxi(pPsg);
            }
            MultiPsgOutMatrix(pPsg);
            ExchangeParts(pPsg);
            VSklPlay(gAnimList[pPsg->Addr].pHead, pPsg->ManType, (int) pPsg->Frm, 0);
            nlPopMatrix(1);
        }
        pPsg->Frm += 1.0f;
    }

    if (dist > 1000.0f) {
        PutDollarMarker(pPsg, 0);
    } else {
        PutDollarMarker(pPsg, 1);
    }
}

/*
================
actLookAtMe

Somebody at the roadside has noticed the taxi: waves or stands (Mode 0), runs back to the own place in ParamA when the taxi has gone (1),
jumps out of its way (2), or stands again (3).
================
*/
static void actLookAtMe(PASSENGER *pPsg)
{
    NLvector vecTaxi;
    float ip;
    Angle ang;
    NLvector uvecCar;                                       // never used
    NLvector uvecP2C;                                       // never used
    NLvector uvecCarX;                                      // never used
    float t[2];                                             // never used
    NLvector vec0;
    NLvector vec1;
    NLvector vectmp;                                        // never used
    float dist;                                             // our name

    pPsg->canNext = 1;

    dist = nlLength(&pPsg->pos, &Car_Data[0].pd.pos);
    nlSubVector3op(&vecTaxi, &Car_Data[0].pd.pos, &pPsg->pos);
    if (dist > DISTANCE_STANDWAIT_VERYCLOSE && pPsg->Mode != 1) {
        pPsg->Mode = 1;
        addrLookAtMe(pPsg, 1);
    }

    switch (pPsg->Mode) {
    case 0:
        pPsg->canNext = 1;
        nlPushMatrix(NULL);
        if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_RUSH && !IsBoyFriend(pPsg->ManType, 0)) {
            HomeBoyfriend(pPsg);
        } else {
            HomeTaxi(pPsg);
        }
        MultiPsgOutMatrix(pPsg);
        if (pPsg->isIp) {
            InterpolateVSkl(pPsg, 0);
        } else {
            ExchangeParts(pPsg);
            VSklPlay(gAnimList[pPsg->Addr].pHead, pPsg->ManType, (int) pPsg->Frm, 0);
            pPsg->Frm += 1.0f;
        }
        nlPopMatrix(1);
        break;
    case 1:
        {
            float distance;

            pPsg->canNext = 0;
            nlPushMatrix(NULL);
            distance = RunHome(pPsg, (NLvector *) pPsg->ParamA);
            MultiPsgOutMatrix(pPsg);
            ExchangeParts(pPsg);
            FcvPlay(gAnimList[RunTbl[pPsg->ManType - 23]].pHead, pPsg->ManType, pPsg->Frm);
            pPsg->Frm += pPsg->FrameRate;
            if (distance < 3.0f) {
                pPsg->canNext = 1;
                StartAction(pPsg, PSG_STAND_WAIT, 0, 0);
            }
            nlPopMatrix(1);
        }
        break;
    case 2:
        pPsg->canNext = 0;
        pPsg->isAngry = 1;
        nlPushMatrix(NULL);

        vecTaxi.y = 0.0f;
        nlUnitVector(&vecTaxi);
        ip = nlInnerProduct(&vecTaxi, &vecAxisZ);
        if (vecTaxi.x > 0.0f) {
            ang = nlArcTan2(nlSqrt(1.0f - ip * ip), ip);
        } else {
            ang = nlArcTan2(-nlSqrt(1.0f - ip * ip), ip);
        }
        pPsg->ang = GetAverageAngle(pPsg->ang, ang, 0.8f);
        nlRotateAY(pPsg->ang + 0x8000);

        // the step that the motion makes in this frame, and half a step away from the taxi
        vec0 = ((VSKLHEAD *) gAnimList[pPsg->Addr].pHead)->pMotion[
                ((int) pPsg->Frm - 1) * ((((VSKLHEAD *) gAnimList[pPsg->Addr].pHead)->numParts + 1) * 2 + 1)];
        vec1 = ((VSKLHEAD *) gAnimList[pPsg->Addr].pHead)->pMotion[
                (int) pPsg->Frm * ((((VSKLHEAD *) gAnimList[pPsg->Addr].pHead)->numParts + 1) * 2 + 1)];
        vec0.y = vec1.y = 0.0f;
        nlSubVector(&vec1, &vec0);
        nlCalcVector(&vec1, &vec0);
        nlGetAverageVector(&vec0, &vecTaxi, 1.4f, -0.5f, &vec1);
        nlAddVector3op(&vec0, &pPsg->pos, &vec1);
        Psg_SetPosPtr(pPsg, &vec0);

        nlGetPushedMatrix(NULL);
        MultiPsgOutMatrix(pPsg);
        if (pPsg->isIp) {
            InterpolateVSkl(pPsg, 1);
        } else {
            ExchangeParts(pPsg);
            VSklPlay(gAnimList[pPsg->Addr].pHead, pPsg->ManType, (int) pPsg->Frm, 1);
            pPsg->Frm += 1.0f;
            if (pPsg->Frm >= ((VSKLHEAD *) gAnimList[pPsg->Addr].pHead)->numFrames - 2) {
                StartAction(pPsg, PSG_STAND_WAIT, 0, 0);
            }
        }
        nlPopMatrix(1);
        break;
    case 3:
        nlPushMatrix(NULL);
        MultiPsgOutMatrix(pPsg);
        if (pPsg->isIp) {
            InterpolateVSkl(pPsg, 1);
        } else {
            ExchangeParts(pPsg);
            VSklPlay(gAnimList[pPsg->Addr].pHead, pPsg->ManType, (int) pPsg->Frm, 1);
            StartAction(pPsg, PSG_STAND_WAIT, 0, 0);
        }
        nlPopMatrix(1);
        break;
    }

    PutDollarMarker(pPsg, 1);
}

/*
================
GetDangerLength

How far the taxi reaches to the side when it drives into the direction pUVecCar: the way that somebody has to jump.
================
*/
static float GetDangerLength(NLvector *pUVecCar)
{
    NLvector DiagonalVec[2] = {
        { 20.0f, 0.0f, 53.0f },
        { -20.0f, 0.0f, 53.0f }
    };
    NLvector vecD[2];
    NLvector vecV;
    float DangerLength[2];

    nlPushMatrix(&Car_Data[0].body_mat);
    nlCalcVector(&DiagonalVec[0], &vecD[0]);
    nlCalcVector(&DiagonalVec[1], &vecD[1]);
    nlPopMatrix(1);

    nlOuterProduct(pUVecCar, &vecAxisY, &vecV);

    // BUG: the diagonals as they are, not turned with the taxi as in vecD
    DangerLength[0] = nlInnerProduct(&vecV, &DiagonalVec[0]);
    DangerLength[1] = nlInnerProduct(&vecV, &DiagonalVec[1]);

    return MIN(DangerLength[1], DangerLength[0]);
}

/*
================
actGeton

The passenger turns to the taxi (Mode 0), runs to the door (1) and gets in (2). GetonType is the way of doing it. The heavy figure 32 makes
the taxi lean and the controller shake.
================
*/
static void actGeton(PASSENGER *pPsg)
{
    switch (pPsg->Mode) {
    case 0:
        nlPushMatrix(NULL);
        MultiPsgOutMatrix(pPsg);
        ExchangeParts(pPsg);
        FcvPlayBuffer(&pPsg->MotBuff, pPsg->ManType);
        pPsg->Frm += 1.0f;
        if (pPsg->Frm > 10.0f) {
            pPsg->Mode++;
            addrGeton(pPsg, pPsg->Mode);
            pPsg->dummy = 0;
        }
        nlPopMatrix(1);
        break;
    case 1:
        nlPushMatrix(NULL);
        if (pPsg->isIp) {
            MultiPsgOutMatrix(pPsg);
            InterpolateFcv(pPsg);
            FcvPlayBuffer(&pPsg->MotBuff, pPsg->ManType);
        } else {
            float distance;

            distance = RunHome(pPsg, &pPsg->vecTmp);
            MultiPsgOutMatrix(pPsg);
            ExchangeParts(pPsg);

            FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
            FcvPlayBuffer(&pPsg->MotBuff, pPsg->ManType);
            pPsg->Frm += pPsg->FrameRate;
            pPsg->dummy++;
            if (distance < 3.0f || pPsg->dummy > 600) {
                // there, or on the way for ten seconds
                pPsg->Mode++;
                pPsg->dummy = 0;
                addrGeton(pPsg, pPsg->Mode);
            }
        }
        nlPopMatrix(1);
        break;
    case 2:
        pPsg->canNext = 0;
        nlPushMatrix(NULL);
        if (pPsg->isIp) {
            NLvector pos;
            Angle ang;                                      // our name

            nlSubVector3op(&pos, &pPsg->vecTmp, &pPsg->pos);
            nlGetAverageVector(&pPsg->pos, &pos, 1.0f, 0.25f, &pos);

            ang = nlArcTan2(rinAxCarZ.x, rinAxCarZ.z);
            pPsg->ang = GetAverageAngle(pPsg->ang, ang, 0.2f);

            InterpolateFcv(pPsg);
            MultiPsgOutMatrix(pPsg);
            FcvPlayBuffer(&pPsg->MotBuff, pPsg->ManType);
        } else {
            FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
            nlMultiMatrix(&Car_Data[0].body_mat);
            nlRotateAY(0x8000);
            if (pPsg->isLeft) {
                nlTranslate(-PsgGetonPos[GetonType].x, -PsgGetonPos[GetonType].y, -PsgGetonPos[GetonType].z);
            } else {
                nlTranslate(PsgGetonPos[GetonType].x, -PsgGetonPos[GetonType].y, -PsgGetonPos[GetonType].z);
            }
            ExchangeParts(pPsg);
            FcvPlayBuffer(&pPsg->MotBuff, pPsg->ManType);
            pPsg->Frm += 1.0f;

            if (pPsg->ManType == 32) {
                switch (GetonType) {
                case 0:
                    if ((int) pPsg->Frm == 23) {
                        Car_SetWeight(pPsg->isLeft ? 0.0f : 1.0f, 0.75f, 30.0f);
                    } else if ((int) pPsg->Frm == 60) {
                        Car_SetWeight(pPsg->isLeft ? 0.0f : 1.0f, 0.75f, 90.0f);
                    }
                    break;
                case 1:
                    if ((int) pPsg->Frm == 17) {
                        Car_SetWeight(pPsg->isLeft ? 0.0f : 1.0f, 0.75f, 30.0f);
                    } else if ((int) pPsg->Frm == 45) {
                        Car_SetWeight(pPsg->isLeft ? 0.0f : 1.0f, 0.75f, 90.0f);
                    }
                    break;
                case 2:
                    if ((int) pPsg->Frm == 45) {
                        Car_SetWeight(pPsg->isLeft ? 0.0f : 1.0f, 0.75f, 90.0f);
                    }
                    break;
                case 3:
                    switch ((int) pPsg->Frm) {
                    case 40:
                        Car_SetWeight(pPsg->isLeft ? 0.0f : 1.0f, 0.75f, 30.0f);
                        break;
                    case 73:
                        Car_SetWeight(pPsg->isLeft ? 0.0f : 1.0f, 0.75f, 60.0f);
                        break;
                    case 95:
                        Car_SetWeight(pPsg->isLeft ? 0.0f : 1.0f, 0.75f, 90.0f);
                        break;
                    }
                    break;
                }
            }

            if (pPsg->Frm >= ((FCVHEAD *) gAnimList[pPsg->Addr].pHead)->numFrames - 1) {
#include "nd_DCperi.h"
                if (pPsg->ManType == 32) {
                    ndPuru2Start(TaxiSW[0].Puru2Port, 0x1000, 0);
                }

                pPsg->canNext = 1;
                GetonType = 0;
                pPsg->canLeave = 1;
                PsgFlag &= ~1;
                if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_RUSH) {
                    Car_Data[0].action = 1;
                }
            } else if (pPsg->Frm >= 48.0f) {
                pPsg->canLeave = 1;
                PsgFlag &= ~1;
                if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_RUSH) {
                    Car_Data[0].action = 1;
                }
            }
        }
        nlPopMatrix(1);
        break;
    }
}

/*
================
actSit

The passenger in the back seat. Mode 0: sits, 1 to 3: points the way, 4 to 9: grows impatient, 10: jumps out, 11 and 12: leans to one side and
back, 13 and 14: is thrown about by a collision, 15: cheers. milder says how much the movements of the taxi are added to the motion.
================
*/
static void actSit(PASSENGER *pPsg)
{
    float milder = 0.0f;

    canPutHandOpt = 0;
    canCalcIraHeadPos = 1;
    canCalcIraWaistPos = 1;

    nlPushMatrix(NULL);
    MultiPsgInMatrix(pPsg);

    if (pPsg->isIp) {
        InterpolateFcv(pPsg);
        actSit_Jolt(pPsg, 0.5f, pPsg->pIpMotBuff);
    } else {
        switch (pPsg->Mode) {
        case 0:
            pPsg->canNext = 1;
            FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
            milder = 1.0f;
            break;
        case 1:
            pPsg->canNext = 0;
            milder = 0.3f;
            FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
            pPsg->Frm += 1.0f;
            if (pPsg->Frm >= ((FCVHEAD *) gAnimList[pPsg->Addr].pHead)->numFrames - 1) {
                pPsg->Mode++;
                addrSit(pPsg, pPsg->Mode);
                Drv_StartAction(DRV_DIRECTION, (Uint32) pPsg, 0);
            }
            break;
        case 2:
            pPsg->canNext = 0;
            milder = 0.3f;
            FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, ((FCVHEAD *) gAnimList[pPsg->Addr].pHead)->numFrames - 2, &pPsg->MotBuff);
            pPsg->Frm += 1.0f;
            if (pPsg->Frm >= 5.0f) {
                pPsg->Mode++;
                addrSit(pPsg, pPsg->Mode);
            }
            break;
        case 3:
            pPsg->canNext = 0;
            milder = 0.3f;
            FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
            pPsg->Frm += 1.0f;
            if (pPsg->Frm >= ((FCVHEAD *) gAnimList[pPsg->Addr].pHead)->numFrames - 1) {
                pPsg->Mode = 0;
                addrSit(pPsg, pPsg->Mode);
            }
            break;
        case 4:
            nlPushMatrix(NULL);
            ExchangeParts(pPsg);
            if (pPsg->Frm >= 58.0f) {
                FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, 58.0f, &pPsg->MotBuff);
            } else {
                FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
            }
            pPsg->Frm += 1.0f;
            nlPopMatrix(1);
            if (pPsg->Frm >= 60.0f) {
                int rest = (GSystem.KyakuIraRemain - 150) % 90; // our name

                if (rest == 30) {
                    pPsg->Mode = 8;
                } else if (rest == 60) {
                    pPsg->Mode = 7;
                } else {
                    pPsg->Mode = 9;
                }
                addrSit(pPsg, pPsg->Mode);
            }
            break;
        case 8:
            nlPushMatrix(NULL);
            ExchangeParts(pPsg);
            FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
            pPsg->Frm += 1.0f;
            nlPopMatrix(1);
            if (pPsg->Frm >= 30.0f) {
                pPsg->Mode = 6;
                addrSit(pPsg, pPsg->Mode);
            }
            break;
        case 7:
            nlPushMatrix(NULL);
            ExchangeParts(pPsg);
            FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
            pPsg->Frm += 1.0f;
            nlPopMatrix(1);
            if (pPsg->Frm >= 60.0f) {
                pPsg->Mode = 9;
                addrSit(pPsg, pPsg->Mode);
            }
            break;
        case 5:
        case 6:
        case 9:
            nlPushMatrix(NULL);
            ExchangeParts(pPsg);
            FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
            pPsg->Frm += 1.0f;
            nlPopMatrix(1);
            if (pPsg->canJumpOut) {
                pPsg->Mode = 10;
                addrSit(pPsg, pPsg->Mode);
            } else if (pPsg->Frm >= 90.0f) {
                if (pPsg->isTimeOut) {
                    if (pPsg->Mode == 6) {
                        pPsg->Mode = 9;
                    } else {
                        pPsg->Mode = 6;
                    }
                } else {
                    if (GSystem.KyakuTimer < 106) {
                        pPsg->Mode = 6;
                    } else if (pPsg->Mode == 9) {
                        pPsg->Mode = 5;
                    } else {
                        pPsg->Mode = 9;
                    }
                }
                addrSit(pPsg, pPsg->Mode);
            }
            break;
        case 10:
            nlPushMatrix(NULL);
            ExchangeParts(pPsg);
            FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
            pPsg->Frm += 1.0f;
            nlPopMatrix(1);
            switch (pPsg->Addr) {
            case 161:
            case 162:
            case 163:
            case 164:
            case 165:
            case 166:
            case 167:
            case 168:
                if (pPsg->Frm == 5.0f && GSystem.GameTime > 0) {
                    Start_Pass_Judgement(-1);
                    Pass_Angry();
                }
                if (pPsg->Frm == 120.0f) {
                    Drv_StartAction(DRV_IRRITATING, 0, 1);
                }
                if (pPsg->Frm >= 150.0f) {
                    pPsg->canDelete = 1;
                }
                break;
            }
            break;
        case 11:
            milder = 0.3f;
            nlPushMatrix(NULL);
            ExchangeParts(pPsg);
            FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
            if (pPsg->Frm < ((FCVHEAD *) gAnimList[pPsg->Addr].pHead)->numFrames - 2) {
                pPsg->Frm += 1.0f;
            }
            nlPopMatrix(1);
            break;
        case 12:
            milder = 0.3f;
            nlPushMatrix(NULL);
            ExchangeParts(pPsg);
            FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
            pPsg->Frm -= 1.5f;
            if (pPsg->Frm <= 2.0f) {
                pPsg->Mode = 0;
                addrSit(pPsg, pPsg->Mode);
                FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &FcvJoltP[pPsg->PassID]);
            }
            nlPopMatrix(1);
            break;
        case 13:
        case 14:
            milder = 0.1f;
            nlPushMatrix(NULL);
            ExchangeParts(pPsg);
            FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
            pPsg->Frm += 1.0f;
            if (pPsg->Frm >= ((FCVHEAD *) gAnimList[pPsg->Addr].pHead)->numFrames - 2) {
                pPsg->Mode = 0;
                addrSit(pPsg, pPsg->Mode);
            }
            nlPopMatrix(1);
            break;
        case 15:
            milder = 0.1f;
            nlPushMatrix(NULL);
            ExchangeParts(pPsg);
            FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
            pPsg->Frm += 1.0f;
            if ((int) pPsg->Frm == 58) {
                Sound_Request(0x1000024, 2);
            }
            if (pPsg->Frm >= ((FCVHEAD *) gAnimList[pPsg->Addr].pHead)->numFrames - 2) {
                pPsg->Mode = 0;
                addrSit(pPsg, pPsg->Mode);
            }
            nlPopMatrix(1);
            break;
        }

        switch (pPsg->Mode) {
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            FcvPlayBuffer(&pPsg->MotBuff, pPsg->ManType);
            break;
        default:
            actSit_Jolt(pPsg, milder, &pPsg->MotBuff);
            break;
        }
    }

    nlPopMatrix(1);

    canPutHandOpt = 1;
    canCalcIraHeadPos = 0;
    canCalcIraWaistPos = 0;
}

/*
================
actSit_Jolt

Draws the passenger in the back seat with the movements that the taxi forces on the body: up and down, the hips, the chest and the head. Each
is a spring between the motion in pMotBuff and what is shown, with a velocity in JoltP. milder is between 0 and 1.
================
*/
static void actSit_Jolt(PASSENGER *pPsg, float milder, FCVIPBUFFER *pMotBuff)
{
    NLvector vecVel;
    float ElsCefP;
    float ElsCefM;
    float DmpCef;
    float fDelta;
    Sint32 iDelta;

    vecVel.x = nlInnerProduct(rinAccCar, &rinAxCarX);
    vecVel.y = nlInnerProduct(rinAccCar, &rinAxCarY);
    vecVel.z = nlInnerProduct(rinAccCar, &rinAxCarZ);
    vecVel.x *= milder * 0.25f;
    vecVel.y *= milder * 0.5f;
    vecVel.z *= milder * 0.5f;
    if (vecVel.x > 1.0f) {
        vecVel.x = 1.0f;
    } else if (vecVel.x < -1.0f) {
        vecVel.x = -1.0f;
    }
    if (vecVel.y > 1.0f) {
        vecVel.y = 1.0f;
    } else if (vecVel.y < 0.0f) {
        vecVel.y = 0.0f;
    }
    if (vecVel.z > 1.0f) {
        vecVel.z = 1.0f;
    } else if (vecVel.z < -1.0f) {
        vecVel.z = -1.0f;
    }

    // up and down
    ElsCefP = 0.85f;
    ElsCefM = 7.0f;
    DmpCef = 0.8f;
    fDelta = FcvJoltP[pPsg->PassID].tns[0].y - pMotBuff->tns[0].y;
    if (fDelta > -0.5f && fDelta < 0.5f) {
        JoltP[pPsg->PassID].velRootTnsY += vecVel.y * 0.5f;
    }
    if (fDelta >= 0.0f) {
        JoltP[pPsg->PassID].velRootTnsY -= fDelta * ElsCefP / 65.0f;
    } else {
        JoltP[pPsg->PassID].velRootTnsY -= fDelta * ElsCefM / 65.0f;
    }
    JoltP[pPsg->PassID].velRootTnsY *= DmpCef;
    if (JoltP[pPsg->PassID].velRootTnsY > 5.0f) {
        JoltP[pPsg->PassID].velRootTnsY = 5.0f;
    } else if (JoltP[pPsg->PassID].velRootTnsY < -1.0f) {
        JoltP[pPsg->PassID].velRootTnsY = -1.0f;
    }
    FcvJoltP[pPsg->PassID].tns[0].y += JoltP[pPsg->PassID].velRootTnsY;

    // the hips to the side, 20 degrees at the most
    ElsCefP = 0.5f;
    DmpCef = 0.85f;
    iDelta = FcvJoltP[pPsg->PassID].rot[0].z - pMotBuff->rot[0].z;
    JoltP[pPsg->PassID].velRootRotZ -= (int) (vecVel.x * 2730.0f);
    JoltP[pPsg->PassID].velRootRotZ -= (int) (iDelta * ElsCefP / 65.0f);
    JoltP[pPsg->PassID].velRootRotZ *= DmpCef;
    FcvJoltP[pPsg->PassID].rot[0].z += JoltP[pPsg->PassID].velRootRotZ;
    if (FcvJoltP[pPsg->PassID].rot[0].z > 3641) {
        FcvJoltP[pPsg->PassID].rot[0].z = 3641;
    } else if (FcvJoltP[pPsg->PassID].rot[0].z < -3641) {
        FcvJoltP[pPsg->PassID].rot[0].z = -3641;
    }

    // the chest to the side, 20 degrees at the most
    ElsCefP = 3.0f;
    DmpCef = 0.8f;
    iDelta = FcvJoltP[pPsg->PassID].rot[1].y - pMotBuff->rot[1].y;
    JoltP[pPsg->PassID].velMuneRotY -= (int) (vecVel.x * 2730.0f);
    JoltP[pPsg->PassID].velMuneRotY -= (int) (iDelta * ElsCefP / 15.0f);
    JoltP[pPsg->PassID].velMuneRotY *= DmpCef;
    FcvJoltP[pPsg->PassID].rot[1].y += JoltP[pPsg->PassID].velMuneRotY;
    if (FcvJoltP[pPsg->PassID].rot[1].y > 3641) {
        FcvJoltP[pPsg->PassID].rot[1].y = 3641;
    } else if (FcvJoltP[pPsg->PassID].rot[1].y < -3641) {
        FcvJoltP[pPsg->PassID].rot[1].y = -3641;
    }

    // the chest forward and back, 45 to 110 degrees
    ElsCefP = 0.6f;
    DmpCef = 0.95f;
    iDelta = FcvJoltP[pPsg->PassID].rot[1].z - pMotBuff->rot[1].z;
    JoltP[pPsg->PassID].velMuneRotZ += (int) (vecVel.z * 2730.0f) - (int) (vecVel.y * 2730.0f);
    JoltP[pPsg->PassID].velMuneRotZ -= (int) (iDelta * ElsCefP / 15.0f);
    JoltP[pPsg->PassID].velMuneRotZ *= DmpCef;
    FcvJoltP[pPsg->PassID].rot[1].z += JoltP[pPsg->PassID].velMuneRotZ;
    if (FcvJoltP[pPsg->PassID].rot[1].z > 20025) {
        FcvJoltP[pPsg->PassID].rot[1].z = 20025;
    } else if (FcvJoltP[pPsg->PassID].rot[1].z < 8192) {
        FcvJoltP[pPsg->PassID].rot[1].z = 8192;
    }

    // the head to the side, 30 degrees at the most
    ElsCefP = 1.0f;
    DmpCef = 0.8f;
    iDelta = FcvJoltP[pPsg->PassID].rot[2].x - pMotBuff->rot[2].x;
    JoltP[pPsg->PassID].velAtamaRotX -= (int) (vecVel.x * 2730.0f);
    JoltP[pPsg->PassID].velAtamaRotX -= (int) (iDelta * ElsCefP / 7.0f);
    JoltP[pPsg->PassID].velAtamaRotX *= DmpCef;
    FcvJoltP[pPsg->PassID].rot[2].x += JoltP[pPsg->PassID].velAtamaRotX;
    if (FcvJoltP[pPsg->PassID].rot[2].x > 5461) {
        FcvJoltP[pPsg->PassID].rot[2].x = 5461;
    } else if (FcvJoltP[pPsg->PassID].rot[2].x < -5461) {
        FcvJoltP[pPsg->PassID].rot[2].x = -5461;
    }

    // the head forward and back, 45 degrees at the most
    ElsCefP = 0.5f;
    DmpCef = 0.92f;
    iDelta = FcvJoltP[pPsg->PassID].rot[2].z - pMotBuff->rot[2].z;
    JoltP[pPsg->PassID].velAtamaRotZ += (int) (vecVel.z * 8192.0f);
    JoltP[pPsg->PassID].velAtamaRotZ -= (int) (iDelta * ElsCefP / 7.0f);
    JoltP[pPsg->PassID].velAtamaRotZ *= DmpCef;
    FcvJoltP[pPsg->PassID].rot[2].z += JoltP[pPsg->PassID].velAtamaRotZ;
    if (FcvJoltP[pPsg->PassID].rot[2].z > 8192) {
        FcvJoltP[pPsg->PassID].rot[2].z = 8192;
    } else if (FcvJoltP[pPsg->PassID].rot[2].z < -8192) {
        FcvJoltP[pPsg->PassID].rot[2].z = -8192;
    }

    // everything else as in the motion
    FcvJoltP[pPsg->PassID].tns[0].x = pMotBuff->tns[0].x;
    FcvJoltP[pPsg->PassID].tns[0].z = pMotBuff->tns[0].z;
    FcvJoltP[pPsg->PassID].tns[1].x = pMotBuff->tns[1].x;
    FcvJoltP[pPsg->PassID].tns[1].y = pMotBuff->tns[1].y;
    FcvJoltP[pPsg->PassID].tns[1].z = pMotBuff->tns[1].z;
    FcvJoltP[pPsg->PassID].tns[2].x = pMotBuff->tns[2].x;
    FcvJoltP[pPsg->PassID].tns[2].y = pMotBuff->tns[2].y;
    FcvJoltP[pPsg->PassID].tns[2].z = pMotBuff->tns[2].z;
    FcvJoltP[pPsg->PassID].tns[3].x = pMotBuff->tns[3].x;
    FcvJoltP[pPsg->PassID].tns[3].y = pMotBuff->tns[3].y;
    FcvJoltP[pPsg->PassID].tns[3].z = pMotBuff->tns[3].z;
    FcvJoltP[pPsg->PassID].tns[4].x = pMotBuff->tns[4].x;
    FcvJoltP[pPsg->PassID].tns[4].y = pMotBuff->tns[4].y;
    FcvJoltP[pPsg->PassID].tns[4].z = pMotBuff->tns[4].z;
    FcvJoltP[pPsg->PassID].rot[0].x = pMotBuff->rot[0].x;
    FcvJoltP[pPsg->PassID].rot[0].y = pMotBuff->rot[0].y;
    FcvJoltP[pPsg->PassID].rot[1].x = pMotBuff->rot[1].x;
    FcvJoltP[pPsg->PassID].rot[2].y = pMotBuff->rot[2].y;
    FcvJoltP[pPsg->PassID].rot[3].x = pMotBuff->rot[3].x;
    FcvJoltP[pPsg->PassID].rot[3].y = pMotBuff->rot[3].y;
    FcvJoltP[pPsg->PassID].rot[3].z = pMotBuff->rot[3].z;
    FcvJoltP[pPsg->PassID].rot[4].x = pMotBuff->rot[4].x;
    FcvJoltP[pPsg->PassID].rot[4].y = pMotBuff->rot[4].y;
    FcvJoltP[pPsg->PassID].rot[4].z = pMotBuff->rot[4].z;
    FcvJoltP[pPsg->PassID].rot[5].x = pMotBuff->rot[5].x;
    FcvJoltP[pPsg->PassID].rot[5].y = pMotBuff->rot[5].y;
    FcvJoltP[pPsg->PassID].rot[5].z = pMotBuff->rot[5].z;
    FcvJoltP[pPsg->PassID].rot[6].x = pMotBuff->rot[6].x;
    FcvJoltP[pPsg->PassID].rot[6].y = pMotBuff->rot[6].y;
    FcvJoltP[pPsg->PassID].rot[6].z = pMotBuff->rot[6].z;
    FcvJoltP[pPsg->PassID].rot[7].x = pMotBuff->rot[7].x;
    FcvJoltP[pPsg->PassID].rot[7].y = pMotBuff->rot[7].y;
    FcvJoltP[pPsg->PassID].rot[7].z = pMotBuff->rot[7].z;
    FcvJoltP[pPsg->PassID].rot[8].x = pMotBuff->rot[8].x;
    FcvJoltP[pPsg->PassID].rot[8].y = pMotBuff->rot[8].y;
    FcvJoltP[pPsg->PassID].rot[8].z = pMotBuff->rot[8].z;
    FcvJoltP[pPsg->PassID].rot[9].x = pMotBuff->rot[9].x;
    FcvJoltP[pPsg->PassID].rot[9].y = pMotBuff->rot[9].y;
    FcvJoltP[pPsg->PassID].rot[9].z = pMotBuff->rot[9].z;
    FcvJoltP[pPsg->PassID].rot[10].x = pMotBuff->rot[10].x;
    FcvJoltP[pPsg->PassID].rot[10].y = pMotBuff->rot[10].y;
    FcvJoltP[pPsg->PassID].rot[10].z = pMotBuff->rot[10].z;
    FcvJoltP[pPsg->PassID].rot[11].x = pMotBuff->rot[11].x;
    FcvJoltP[pPsg->PassID].rot[11].y = pMotBuff->rot[11].y;
    FcvJoltP[pPsg->PassID].rot[11].z = pMotBuff->rot[11].z;

    ExchangeParts(pPsg);
    FcvPlayBuffer(&FcvJoltP[pPsg->PassID], pPsg->ManType);
}

/*
================
IsChangeSitMode

1 when the passenger has to change the way of sitting, because the body has leant to one side for some frames. typeSitJolt is the new
one: 0 upright, 1 to 3 for the sides.
================
*/
static int IsChangeSitMode(PASSENGER *pPsg)
{
    static int CntP = 0;
    static int CntM = 0;
    int result = 0;

    if (FcvJoltP[pPsg->PassID].rot[1].y >= 910) {
        CntP++;
    } else {
        CntP = 0;
    }

    if (FcvJoltP[pPsg->PassID].rot[1].y <= -910) {
        CntM--;
    } else {
        CntM = 0;
    }

    if (CntP > 5 && CntM < -5) {
        pPsg->typeSitJolt = 1;
        result = 1;
    } else if (pPsg->typeSitJolt != 0 && PsgCntr % 60 == 0) {
        pPsg->typeSitJolt = 0;
        result = 1;
    } else if (CntP > 4) {
        pPsg->typeSitJolt = 3;
        result = 1;
    } else if (CntM < -4) {
        pPsg->typeSitJolt = 2;
        result = 1;
    }

    return result;
}

/*
================
GetCollisionForce

How hard the taxi is being slowed down or pushed on, along its own length. Below 0 it hits something in front.
================
*/
static float GetCollisionForce(void)
{
    return nlInnerProduct(rinAccCar, &rinAxCarZ);
}

/*
================
actGetoff

The passenger climbs out of the taxi (Mode 0), says goodbye or shows their anger (1), and goes home (2, 3). canLeave lets the taxi drive on
before all of this is over. Some of the angry motions shake the taxi.
================
*/
static void actGetoff(PASSENGER *pPsg)
{
    float QuitFrames[3] = { 170.0f, 115.0f, 115.0f };
    NLvector dir;
    NLvector pos;

    if (!pPsg->canLeave) {
        GetoffCounter++;
    }

    switch (pPsg->Mode) {
    case 0:
        nlPushMatrix(NULL);
        MultiPsgInMatrix(pPsg);
        if (pPsg->isIp) {
            InterpolateFcv(pPsg);
            FcvPlayBuffer(&pPsg->MotBuff, pPsg->ManType);
        } else {
            ExchangeParts(pPsg);
            FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
            FcvPlayBuffer(&pPsg->MotBuff, pPsg->ManType);
            pPsg->Frm += 1.0f;

            switch (pPsg->Addr) {
            // FCV_PI_outGJ...: these motions lead straight on to the way home
            case 179:
            case 180:
            case 181:
            case 182:
            case 183:
            case 184:
            case 185:
            case 186:
                if (pPsg->Frm >= ((FCVHEAD *) gAnimList[pPsg->Addr].pHead)->numFrames - 2) {
                    nlRotateAZ(pPsg->MotBuff.rot[0].z);
                    nlRotateAY(pPsg->MotBuff.rot[0].y);
                    nlRotateAX(pPsg->MotBuff.rot[0].x);
                    nlCalcVector(&vecAxisZ, &dir);
                    dir.y = 0.0f;
                    nlUnitVector(&dir);
                    pPsg->ang = nlArcTan2(dir.x, dir.z) - 0x8000;
                    pPsg->MotBuff.rot[0].x = 0;
                    pPsg->MotBuff.rot[0].y = 0;
                    pPsg->MotBuff.rot[0].z = 0;


                    nlPushMatrix(&Car_Data[0].body_mat);
                    if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_PARTY) {
                        nlTranslateV(&addSitPos[pPsg->PassID]);
                        if (!pPsg->isLeft) {
                            pPsg->ang += 0x8000;
                        }
                    }
                    if (pPsg->isLeft) {
                        nlTranslate(14.828f, 7.5f, -6.464f);
                    } else {
                        nlTranslate(-14.828f, 7.5f, -6.464f);
                    }
                    nlGetTranslate(&pos);
                    Psg_SetPosPtr(pPsg, &pos);
                    nlPopMatrix(1);

                    pPsg->Mode = 2;
                    addrGetoff(pPsg, pPsg->Mode);
                    if (!pPsg->canLeave) {
                        pPsg->canLeave = 1;
                        PsgFlag &= ~2;
                        SetLandmark(LANDMARK_OFF);
                    }
                } else if (!pPsg->canLeave && GetoffCounter >= 170) {
                    pPsg->canLeave = 1;
                    PsgFlag &= ~2;
                    SetLandmark(LANDMARK_OFF);
                }
                break;
            default:
                if (pPsg->Frm >= ((FCVHEAD *) gAnimList[pPsg->Addr].pHead)->numFrames - 2) {
                    pPsg->Mode++;
                    nlCalcVector(&vecAxisNZ, &dir);
                    dir.y = 0.0f;
                    nlUnitVector(&dir);
                    pPsg->ang = nlArcTan2(dir.x, dir.z);

                    nlPushMatrix(&Car_Data[0].body_mat);
                    if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_PARTY) {
                        if (!pPsg->isLeft) {
                            pPsg->ang += 0x8000;
                        }
                        nlTranslateV(&addSitPos[pPsg->PassID]);
                    }
                    if (pPsg->isLeft) {
                        nlTranslate(14.828f, 0.0f, -6.464f);
                    } else {
                        nlTranslate(-14.828f, 0.0f, -6.464f);
                    }
                    nlGetTranslate(&pos);
                    Psg_SetPosPtr(pPsg, &pos);
                    nlPopMatrix(1);

                    addrGetoff(pPsg, pPsg->Mode);
                }
                break;
            }
        }
        nlPopMatrix(1);
        break;
    case 1:
        nlPushMatrix(NULL);
        MultiPsgOutMatrix(pPsg);
        ExchangeParts(pPsg);
        FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
        FcvPlayBuffer(&pPsg->MotBuff, pPsg->ManType);
        pPsg->Frm += 1.0f;

        // what is heard
        switch (pPsg->Addr) {
        case 181:
        case 182:
            if (!pPsg->isResultSE && pPsg->Frm >= 57.0f) {
                Sound_Request(0x1000024, 2);
                pPsg->isResultSE = 1;
            }
            break;
        case 226:
        case 227:
            // BUG: both limits are the lower one, so this sound is never heard
            if ((pPsg->Frm >= 66.0f - pPsg->FrameRate * 0.5f && pPsg->Frm < 66.0f - pPsg->FrameRate * 0.5f)
                    || (pPsg->Frm >= 90.0f - pPsg->FrameRate * 0.5f && pPsg->Frm < 90.0f - pPsg->FrameRate * 0.5f)) {
                Sound_Request(0x1000024, 2);
                pPsg->isResultSE = 1;
            }
            break;
        case 246:
        case 247:
            if (!pPsg->isResultSE && pPsg->Frm >= 29.0f) {
                Sound_Request(0x100000F, 2);
                pPsg->isResultSE = 1;
            }
            break;
        case 242:
        case 243:
        case 244:
        case 245:
            if (!pPsg->isResultSE && pPsg->Frm >= 36.0f) {
                Sound_Request(0x100000F, 2);
                pPsg->isResultSE = 1;
            }
            break;
        }

        // what the taxi feels. guess: with FCV_PO_angry8_... something is thrown that leaves a cloud of dust
        if (pPsg->Addr == 212) {
            NLvector Throw[2] = {
                { -2.3563f, 16.9127f, -1.9241f },
                { 1.0056391f, -0.48699403f, -0.39963067f }
            };
            NLvector pos;
            NLvector dir;

            if ((int) pPsg->Frm == 69) {
                nlCalcPoint(&Throw[0], &pos);
                nlCalcVector(&Throw[1], &dir);
                SetEffect(&pos, &dir, 2);
            }
        } else if (pPsg->Addr == 213) {
            NLvector Throw[2] = {
                { 2.3563f, 16.9127f, -1.9241f },
                { -1.0044384f, -0.4884726f, -0.40084392f }
            };
            NLvector pos;
            NLvector dir;

            if ((int) pPsg->Frm == 69) {
                nlCalcPoint(&Throw[0], &pos);
                nlCalcVector(&Throw[1], &dir);
                SetEffect(&pos, &dir, 2);
            }
        } else if (pPsg->Addr == 214 || pPsg->Addr == 215 || pPsg->Addr == 216 || pPsg->Addr == 217
                || pPsg->Addr == 220 || pPsg->Addr == 221) {
            if ((int) pPsg->Frm == 48) {
                Car_SetWeight(pPsg->isLeft ? 0.0f : 1.0f, 0.75f, 10.0f);
            }
        } else if (pPsg->Addr == 218 || pPsg->Addr == 219) {
            switch ((int) pPsg->Frm) {
            case 10:
            case 20:
            case 30:
            case 40:
                Car_SetWeight(pPsg->isLeft ? 0.0f : 1.0f, 0.75f, 10.0f);
                break;
            case 56:
                Car_SetWeight(pPsg->isLeft ? 0.0f : 1.0f, 0.75f, 30.0f);
                break;
            }
        } else if (pPsg->Addr == 244 || pPsg->Addr == 245 || pPsg->Addr == 242 || pPsg->Addr == 243) {
            if ((int) pPsg->Frm == 36) {
                Car_SetWeight(pPsg->isLeft ? 0.0f : 1.0f, 0.75f, 30.0f);
            }
        }

        if (pPsg->Frm >= ((FCVHEAD *) gAnimList[pPsg->Addr].pHead)->numFrames - 2) {
            nlRotateAZ(pPsg->MotBuff.rot[0].z);
            nlRotateAY(pPsg->MotBuff.rot[0].y);
            nlRotateAX(pPsg->MotBuff.rot[0].x);
            nlCalcVector(&vecAxisZ, &dir);
            dir.y = 0.0f;
            nlUnitVector(&dir);
            pPsg->ang = nlArcTan2(dir.x, dir.z) - 0x8000;
            pPsg->MotBuff.rot[0].x = 0;
            pPsg->MotBuff.rot[0].y = 0;
            pPsg->MotBuff.rot[0].z = 0;


            pPsg->Speed = 0.0f;
            pPsg->FrameRate = 0.5f;
            pPsg->Mode++;
            addrGetoff(pPsg, pPsg->Mode);
            if (!pPsg->canLeave) {
                pPsg->canLeave = 1;
                PsgFlag &= ~2;
                SetLandmark(LANDMARK_OFF);
            }
        } else if (!pPsg->canLeave && GetoffCounter >= QuitFrames[pPsg->rankOff]) {
            pPsg->canLeave = 1;
            PsgFlag &= ~2;
            SetLandmark(LANDMARK_OFF);
        }
        nlPopMatrix(1);
        break;
    case 2:
        nlPushMatrix(NULL);
        if (pPsg->isIp) {
            MultiPsgOutMatrix(pPsg);
            InterpolateFcv(pPsg);
            FcvPlayBuffer(&pPsg->MotBuff, pPsg->ManType);
        } else {
            float distance;

            if (pPsg->pIpMotBuff) {
                UnregisterFcvIpBuffer(pPsg);
            }

            distance = RunHome(pPsg, &LandmarkRunPosALLTbl[Game_No][MiniGame_No][pPsg->LandmarkID]);
            MultiPsgOutMatrix(pPsg);
            ExchangeParts(pPsg);
            FcvPlay(gAnimList[pPsg->Addr].pHead, pPsg->ManType, pPsg->Frm);
            pPsg->Frm += pPsg->FrameRate;

            if (distance < 3.0f) {
                pPsg->Mode++;
                if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_POLE && pPsg->ManType == 33) {
                    Start_PoleMarriageKiss();
                }
                if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_RUSH && IsBoyFriend(pPsg->ManType, 0)) {
                    Start_Proposal(pPsg->PassID, pPsg->pos, 0);
                }
            }
        }
        nlPopMatrix(1);
        break;
    case 3:
        pPsg->canNext = 1;
        break;
    }
}

/*
================
actIraJump

The passenger loses patience: gets ready (Mode 0), waits until the taxi is slow enough (1), and jumps out (2).
================
*/
static void actIraJump(PASSENGER *pPsg)
{
    switch (pPsg->Mode) {
    case 0:
        nlPushMatrix(NULL);
        MultiPsgInMatrix(pPsg);
        ExchangeParts(pPsg);
        if (pPsg->Frm >= 58.0f) {
            FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, 58.0f, &pPsg->MotBuff);
        } else {
            FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
        }
        FcvPlayBuffer(&pPsg->MotBuff, pPsg->ManType);
        pPsg->Frm += 1.0f;
        if (pPsg->Frm >= ((FCVHEAD *) gAnimList[pPsg->Addr].pHead)->numFrames - 2) {
            pPsg->Mode++;
            addrIraJump(pPsg, pPsg->Mode);
        }
        nlPopMatrix(1);
        break;
    case 1:
        nlPushMatrix(NULL);
        MultiPsgInMatrix(pPsg);
        ExchangeParts(pPsg);
        FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
        FcvPlayBuffer(&pPsg->MotBuff, pPsg->ManType);
        pPsg->Frm += 1.0f;
        if (pPsg->canJumpOut) {
            pPsg->Mode++;
            addrIraJump(pPsg, pPsg->Mode);
        } else if (pPsg->Frm >= ((FCVHEAD *) gAnimList[pPsg->Addr].pHead)->numFrames - 2) {
            addrIraJump(pPsg, pPsg->Mode);
        }
        nlPopMatrix(1);
        break;
    case 2:
        nlPushMatrix(NULL);
        MultiPsgInMatrix(pPsg);
        ExchangeParts(pPsg);
        FcvStoreBuffer(gAnimList[pPsg->Addr].pHead, pPsg->Frm, &pPsg->MotBuff);
        FcvPlayBuffer(&pPsg->MotBuff, pPsg->ManType);
        pPsg->Frm += 1.0f;
        if ((int) pPsg->Frm == 5 && GSystem.GameTime > 0) {
            Start_Pass_Judgement(-1);
        }
        if (pPsg->Frm == 120.0f) {
            Drv_StartAction(DRV_IRRITATING, 0, 1);
        }
        if (pPsg->Frm >= 150.0f) {
            pPsg->canDelete = 1;
        }
        nlPopMatrix(1);
        break;
    }
}

/*
================
actEscape

Somebody jumps out of the way of the taxi and then waits on.
================
*/
static void actEscape(PASSENGER *pPsg)
{
    NLvector vec0;
    NLvector vec1;
    NLvector vec2;

    switch (pPsg->Mode) {
    case 0:
        {
            float length;
            Angle ang;                                      // our name

            pPsg->canNext = 0;
            pPsg->isAngry = 1;

            nlPushMatrix(NULL);

            nlSubVector3op(&vec2, &pPsg->pos, &Car_Data[0].pd.pos);
            nlUnitVector(&vec2);

            ang = nlArcTan2(-vec2.x, -vec2.z);
            pPsg->ang = GetAverageAngle(pPsg->ang, ang, 0.85f);
            nlRotateAY(pPsg->ang + 0x8000);

            vec0 = ((VSKLHEAD *) gAnimList[pPsg->Addr].pHead)->pMotion[
                    ((int) pPsg->Frm - 1) * ((((VSKLHEAD *) gAnimList[pPsg->Addr].pHead)->numParts + 1) * 2 + 1)];
            vec1 = ((VSKLHEAD *) gAnimList[pPsg->Addr].pHead)->pMotion[
                    (int) pPsg->Frm * ((((VSKLHEAD *) gAnimList[pPsg->Addr].pHead)->numParts + 1) * 2 + 1)];
            vec0.y = vec1.y = 0.0f;
            nlSubVector(&vec1, &vec0);
            nlCalcVector(&vec1, &vec0);
            nlGetAverageVector(&vec0, &vec2, 1.35f, 0.75f, &vec1);

            length = nlUnitVector(&vec1);
            if (length > 2.75f) {
                length = 2.75f;
            }
            nlScaleVector(&vec1, &vec1, length);

            nlAddVector(&vec1, &pPsg->pos);
            Psg_SetPosPtr(pPsg, &vec1);

            nlGetPushedMatrix(NULL);
            MultiPsgOutMatrix(pPsg);
            if (pPsg->isIp) {
                InterpolateVSkl(pPsg, 1);
            } else {
                ExchangeParts(pPsg);
                VSklPlay(gAnimList[pPsg->Addr].pHead, pPsg->ManType, (int) pPsg->Frm, 1);
                pPsg->Frm += 1.0f;
                if (pPsg->Frm >= ((VSKLHEAD *) gAnimList[pPsg->Addr].pHead)->numFrames - 2) {
                    StartAction(pPsg, PSG_STAND_WAIT, 0, 0);
                }
            }
            nlPopMatrix(1);
        }
        break;
    }

    PutDollarMarker(pPsg, 1);
}

/*
================
Psg_SetPosVal

Psg_SetPosPtr with three numbers.
================
*/
void Psg_SetPosVal(PASSENGER *pPsg, float x, float y, float z)
{
    NLvector vec;

    vec.x = x;
    vec.y = y;
    vec.z = z;
    Psg_SetPosPtr(pPsg, &vec);
}

/*
================
Psg_SetPosPtr

Moves somebody to pPos, onto the ground there. If the ground is much higher or lower, those who get in or out keep their height, and
all others stay where they are.
================
*/
void Psg_SetPosPtr(PASSENGER *pPsg, NLvector *pPos)
{
    ColliData *pColly;

    pColly = GetCollision2D(pPos, 5.0f);
    if (pColly->surface != COL_SFC_NONE) {
        if (pPsg->ActType == PSG_GETON || (pPsg->ActType == PSG_GETOFF && pPsg->Mode == 2)) {
            if (nlAbs(pPos->y - pColly->pos.y) < 65.0f) {
                pPsg->pos = pColly->pos;
                CalcShadow4Normal(&pPsg->ShadowX, &pColly->normal);
            } else {
                pPsg->pos.x = pPos->x;
                pPsg->pos.z = pPos->z;
            }
        } else {
            if (nlAbs(pPos->y - pColly->pos.y) < 20.0f) {
                pPsg->pos = pColly->pos;
                CalcShadow4Normal(&pPsg->ShadowX, &pColly->normal);
            }
        }
    } else if (pPsg->ActType == PSG_GETON || (pPsg->ActType == PSG_GETOFF && pPsg->Mode == 2)) {
        pPsg->pos.x = pPos->x;
        pPsg->pos.z = pPos->z;
    }
}

/*
================
Psg_SetPosPtrSet

The same without a limit for the height.
================
*/
void Psg_SetPosPtrSet(PASSENGER *pPsg, NLvector *pPos)
{
    ColliData *pColly;

    pColly = GetCollision2D(pPos, 5.0f);
    if (pColly->surface != COL_SFC_NONE) {
        pPsg->pos = pColly->pos;
        CalcShadow4Normal(&pPsg->ShadowX, &pColly->normal);
    } else if (pPsg->ActType == PSG_GETON || (pPsg->ActType == PSG_GETOFF && pPsg->Mode == 2)) {
        pPsg->pos.x = pPos->x;
        pPsg->pos.z = pPos->z;
    }
}

/*
================
Psg_SetMoveSpeed

speed is the way in one frame. The legs move twice as fast.
================
*/
void Psg_SetMoveSpeed(PASSENGER *pPsg, float speed)
{
    pPsg->Speed = speed;
    pPsg->FrameRate = speed * 2.0f;
}

/*
================
IsMan
================
*/
static int IsMan(PASSENGER *pPsg)
{
    switch (pPsg->ManType) {
    case 1:
    case 2:
    case 3:
    case 24:
    case 26:
    case 31:
    case 32:
    case 33:
    case 35:
    case 36:
    case 38:
    case 41:
    case 42:
    case 44:
    case 46:
    case 48:
    case 49:
    case 51:
    case 52:
    case 55:
    case 57:
        return 1;
    }
    return 0;
}

/*
================
IsWhite
================
*/
static int IsWhite(PASSENGER *pPsg)
{
    switch (pPsg->ManType) {
    case 1:
    case 3:
    case 4:
    case 23:
    case 24:
    case 30:
    case 32:
    case 33:
    case 35:
    case 37:
    case 39:
    case 40:
    case 42:
    case 43:
    case 44:
    case 45:
    case 48:
    case 49:
    case 50:
    case 52:
    case 53:
    case 56:
    case 57:
        return 1;
    }
    return 0;
}

/*
================
GetVoiceType

Which of the five voices a figure has: 0 and 1 are men, 2 and 3 women, the first of each pair black, the second white. 4 is the fifth voice.
================
*/
static int GetVoiceType(int ManType)
{
    int VoiceTypeTbl[36] = {
        3, 1, 2, 0, 2, 2, 2, 4, 0, 1, 1, 2,
        1, 1, 3, 0, 2, 3, 1, 1, 3, 1, 3, 0,
        3, 1, 1, 3, 0, 1, 3, 2, 0, 3, 1, 1
    };

    return VoiceTypeTbl[ManType - 23];
}

/*
================
CanGetoffLeft

On which side to get out: 1 for the left, 0 for the right. It is the side of the destination, unless there is no ground or something in
the way.
================
*/
static int CanGetoffLeft(PASSENGER *pPsg)
{
    NLvector posOffL = { 14.828f, 7.5f, -6.464f };
    NLvector posOffR = { -14.828f, 7.5f, -6.464f };
    NLvector dir;
    int result = 0;

    nlPushMatrix(&Car_Data[0].body_mat);
    nlCalcPoint(&posOffL, &posOffL);
    nlCalcPoint(&posOffR, &posOffR);

    nlSubVector3op(&dir, &LandmarkRunPosTbl[pPsg->LandmarkID], rinPosCar);
    nlSubVector3op(&dir, &LandmarkRunPosALLTbl[Game_No][MiniGame_No][pPsg->LandmarkID], rinPosCar);
    if (nlInnerProduct(&dir, &rinAxCarX) >= 0.0f) {
        result = 1;
    }

    if (result == 1) {
        if (GetCollision2D(&posOffL, 0.0f)->surface == COL_SFC_NONE) {
            result = !result;
        } else {
            nlScaleVector(&dir, &rinAxCarX, 20.0f);
            if (GetCollisionFirst(&posOffL, &dir, 0.0f)->surface != COL_SFC_NONE) {
                result = !result;
            }
        }
    } else {
        if (GetCollision2D(&posOffR, 0.0f)->surface == COL_SFC_NONE) {
            result = !result;
        } else {
            nlScaleVector(&dir, &rinAxCarX, -20.0f);
            if (GetCollisionFirst(&posOffR, &dir, 0.0f)->surface != COL_SFC_NONE) {
                result = !result;
            }
        }
    }

    nlPopMatrix(1);
    return result;
}

/*
================
RegisterFcvIpBuffer

Gives the passenger one of the nine buffers for the blend from one motion into the next, the one it has already if there is one.
The buffer's number, or -1 if all are taken.
================
*/
static int RegisterFcvIpBuffer(PASSENGER *pPsg)
{
    int i;

    for (i = 0; i < 9; i++) {
        if (PsgIpBuffOwner[i] == pPsg) {
            PsgIpBuffOwner[i] = pPsg;
            pPsg->pIpMotBuff = &PsgIpBuff[i];
            return i;
        }
    }

    for (i = 0; i < 9; i++) {
        if (!PsgIpBuffOwner[i]) {
            PsgIpBuffOwner[i] = pPsg;
            pPsg->pIpMotBuff = &PsgIpBuff[i];
            return i;
        }
    }

    return -1;
}

/*
================
UnregisterFcvIpBuffer

Gives back the passenger's buffer for the blend between motions.
================
*/
static void UnregisterFcvIpBuffer(PASSENGER *pPsg)
{
    int i;

    for (i = 0; i < 9; i++) {
        if (PsgIpBuffOwner[i] == pPsg) {
            PsgIpBuffOwner[i] = NULL;
            pPsg->pIpMotBuff = NULL;
            break;
        }
    }
}

/*
================
MultiPsgOutMatrix

Puts the current matrix to the place of somebody outside of the taxi, and draws the shadow there.
================
*/
static void MultiPsgOutMatrix(PASSENGER *pPsg)
{
    nlTranslateV(&pPsg->pos);
    nlRotateAY(pPsg->ang + 0x8000);

    nlPushMatrix(NULL);
    CalcShadow2Matrix(&pPsg->ShadowX);
    nlObjPutUseViewMatrix(OBJ_PSG_SHADOW);
    nlPopMatrix(1);
}

/*
================
MultiPsgInMatrix

Puts the current matrix onto the passenger's seat in the taxi, and the passenger's place with it. In the two small games with
several passengers each has a seat of its own.
================
*/
static void MultiPsgInMatrix(PASSENGER *pPsg)
{
    NLpoint3 pos;

    nlMultiMatrix(&Car_Data[0].body_mat);
    if ((CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_ZIGZAG_2) || MiniGame_No == BOX_PARTY) {
        if (MiniGame_No == BOX_ZIGZAG_2) {
            nlAddVector3op(&pos, &PsgSitPos[CarType], &addSitPos[pPsg->PassID - (7 - Remain_Customers)]);
        } else {
            nlAddVector3op(&pos, &PsgSitPos[CarType], &addSitPos[pPsg->PassID]);
        }
        nlTranslateV(&pos);
    } else {
        nlTranslateV(&PsgSitPos[CarType]);
    }
    nlRotateAY(0x8000);
    nlGetTranslate(&pPsg->pos);
}

/*
================
HomeTaxi

Turns the passenger a little further towards the taxi.
================
*/
static void HomeTaxi(PASSENGER *pPsg)
{
    NLvector vecTaxi;
    float ip;
    Angle ang;

    nlSubVector3op(&vecTaxi, &Car_Data[0].pd.pos, &pPsg->pos);
    vecTaxi.y = 0.0f;
    nlUnitVector(&vecTaxi);
    ip = nlInnerProduct(&vecTaxi, &vecAxisZ);
    if (vecTaxi.x > 0.0f) {
        ang = nlArcTan2(nlSqrt(1.0f - ip * ip), ip);
    } else {
        ang = nlArcTan2(-nlSqrt(1.0f - ip * ip), ip);
    }
    pPsg->ang = GetAverageAngle(pPsg->ang, ang, 0.95f);
}

/*
================
HomeBoyfriend

Turns the passenger a little further towards the friend who waits for her.
================
*/
static void HomeBoyfriend(PASSENGER *pPsg)
{
    NLvector vecBoy;
    float ip;
    Angle ang;
    NLpoint3 pos;

    pos = boyfriend[pPsg->PassID % 5]->pMan.pos;
    nlSubVector3op(&vecBoy, &pos, &pPsg->pos);
    vecBoy.y = 0.0f;
    nlUnitVector(&vecBoy);
    ip = nlInnerProduct(&vecBoy, &vecAxisZ);
    if (vecBoy.x > 0.0f) {
        ang = nlArcTan2(nlSqrt(1.0f - ip * ip), ip);
    } else {
        ang = nlArcTan2(-nlSqrt(1.0f - ip * ip), ip);
    }
    pPsg->ang = GetAverageAngle(pPsg->ang, ang, 0.95f);
}

/*
================
InterpolateVSkl

One frame of the blend from one motion into the next, for motions that are given as the places of the parts. At its end the next motion
takes the place of the first.
================
*/
static void InterpolateVSkl(PASSENGER *pPsg, int bTransOff)
{
    float ratio;                                            // our name

    if (pPsg->IpBase == 0.0f) {
        pPsg->isIp = 0;
        return;
    }

    ratio = pPsg->IpCnt / pPsg->IpBase;
    VSklIpPlay(gAnimList[pPsg->Addr].pHead, (int) pPsg->Frm, gAnimList[pPsg->IpAddr].pHead, (int) pPsg->IpFrm,
            ratio, pPsg->ManType, bTransOff);

    pPsg->IpCnt += 1.0f;
    if (pPsg->IpCnt == pPsg->IpBase) {
        pPsg->isIp = 0;
        pPsg->Addr = pPsg->IpAddr;
        pPsg->Frm = pPsg->IpFrm;
    }
}

/*
================
InterpolateFcv

The same for motions that are given as curves. The passenger's own buffers hold both.
================
*/
static void InterpolateFcv(PASSENGER *pPsg)
{
    if (pPsg->IpBase == 0.0f) {
        pPsg->isIp = 0;
        return;
    }

    FcvInterpolateBuffer(&pPsg->MotBuff, pPsg->pIpMotBuff, pPsg->IpCnt / pPsg->IpBase);

    pPsg->IpCnt += 1.0f;
    if (pPsg->IpCnt == pPsg->IpBase) {
        pPsg->isIp = 0;
        pPsg->Addr = pPsg->IpAddr;
        pPsg->Frm = pPsg->IpFrm;
    }
}

/*
================
RunHome

One step towards pPosHome. The nearer it is, the faster the turn towards it. The distance that is left.
================
*/
static float RunHome(PASSENGER *pPsg, NLvector *pPosHome)
{
    NLvector dir;
    NLvector pos;
    float distance;
    float ratio;
    Angle ang;                                              // our name

    nlSubVector3op(&dir, pPosHome, &pPsg->pos);
    dir.y = 0.0f;
    distance = nlUnitVector(&dir);

    if (distance < 50.0f) {
        ratio = 0.0f;
    } else if (distance < 70.5f) {
        ratio = 0.85f;
    } else if (distance < 100.0f) {
        ratio = 0.875f;
    } else if (distance < 125.0f) {
        ratio = 0.925f;
    } else {
        ratio = 0.95f;
    }

    ang = nlArcTan2(dir.x, dir.z);
    pPsg->ang = GetAverageAngle(pPsg->ang, ang, ratio);
    if (pPsg->Speed < 0.625f) {
        Psg_SetMoveSpeed(pPsg, pPsg->Speed + 0.02f);
    }

    nlPushUnitMatrix();
    nlRotateAY(pPsg->ang + 0x8000);
    nlCalcVector(&vecAxisNZ, &dir);
    nlGetAverageVector(&pPsg->pos, &dir, 1.0f, pPsg->Speed, &pos);
    Psg_SetPosPtr(pPsg, &pos);
    nlPopMatrix(1);

    return distance;
}

/*
================
ExchangeParts

Changes the figure's hands when the motion has reached the end of an entry in the lists of the hands.
================
*/
static void ExchangeParts(PASSENGER *pPsg)
{
    float frm;
    float numfrm;

    numfrm = 0.0f;
    frm = pPsg->Frm;

    switch (pPsg->typeMot) {
    case 0:
        numfrm = (float) ((FCVHEAD *) gAnimList[pPsg->Addr].pHead)->numFrames;
        break;
    case 1:
        numfrm = (float) ((SKLHEAD *) pPsg->Addr)->numFrames;
        break;
    case 2:
        numfrm = (float) ((VSKLHEAD *) gAnimList[pPsg->Addr].pHead)->numFrames;
        break;
    }

    frm -= nlFloor(frm / numfrm) * numfrm;

    if (frm > pPsg->pHndL->EndFrm) {
        pPsg->pHndL++;
    }
    if (frm > pPsg->pHndR->EndFrm) {
        pPsg->pHndR++;
    }

    mptbl_All[pPsg->ManType][2] = HandTbl_All[pPsg->ManType][pPsg->pHndL->Type * 2];
    mptbl_All[pPsg->ManType][5] = HandTbl_All[pPsg->ManType][pPsg->pHndR->Type * 2 + 1];
}

/*
================
StartIraTimer

Puts the passenger's clock to its place for a new ride.
================
*/
static void StartIraTimer(PASSENGER *pPsg)
{
    IraTimer.Cntr = IraTimer.Mode = 0;
    IraTimer.x = 420.0f;
    IraTimer.y = 250.0f;
    IraTimer.vx = -1.0f;
    IraTimer.vy = -30.0f;
    IraTimer.sx = IraTimer.sy = 0.5f;
    IraTimer.velocity = 15.0f;

    // BUG: this file has no prototype of the three functions, so doubles are passed where they expect floats
    PTime_Pos_Set(IraTimer.x, IraTimer.y);
    PTime_Scale_Set(0.5f, 0.5f);
    PTime_Color_Set(0.9f, 0.9f, 0.6f);
}

// declared only here, behind StartIraTimer. PTime_Color_Set has no declaration at all
void PTime_Pos_Set(float _x, float _y);
void PTime_Scale_Set(float zm_x, float zm_y);

/*
================
PS2_3DTo2D

Where a point of the world is in the picture. d->z is its distance from the camera.
================
*/
void PS2_3DTo2D(NLvector *s, NLvector *d)
{
    sMat33 mat;
    NLvector tmp;
    f32 ooz;
    sVec3 src;

    src.x = s->x;
    src.y = s->y;
    src.z = -s->z;
    memcpy(&mat, &gCamera.mat, sizeof(sMat33));
    Vec3_Sub((sVec3 *) &tmp, &gCamera.pos, &src);
    Vec3_MulMatTransp((sVec3 *) d, (sVec3 *) &tmp, &mat);
    ooz = 1.0f / d->z;
    d->x = d->x * ooz * gCamera.dVal + 320.0f;
    d->y = d->y * ooz * gCamera.dVal + 240.0f;
}

/*
================
MoveIraTimer

One frame of the passenger's clock: it appears at the waist (Mode 1), flies up beside the head (2) and stays there (3). When the time
grows short it turns red and throbs (4), faster in the last three seconds.
================
*/
static void MoveIraTimer(PASSENGER *pPsg)
{
    NLvector posPrj;
    int iTmp;

    switch (IraTimer.Mode) {
    case 0:
        IraTimer.Mode++;
        break;
    case 1:
        nlPushUnitMatrix();
        nlMakeFastModelProjectMatrixVM();
        nlFastScreenPoint(&posIraWaist, &posPrj);
        PS2_3DTo2D(&posIraWaist, &posPrj);
        nlPopMatrix(1);

        IraTimer.x = posPrj.x;
        IraTimer.y = posPrj.y;
        PTime_Pos_Set(IraTimer.x, IraTimer.y);

        if (Game_No != GAME_CRAZY_BOX) {
            Start_Pass_Default_Sprite(&GSystem.KyakuTimer);
        }
        IraTimer.Mode++;
        break;
    case 2:
        {
            float radius;
            float dx;
            float dy;

            nlPushUnitMatrix();
            nlMakeFastModelProjectMatrixVM();
            nlFastScreenPoint(&posIraHead, &posPrj);
            PS2_3DTo2D(&posIraHead, &posPrj);
            nlPopMatrix(1);

            posPrj.x += 37.2f;
            posPrj.y += -23.4f;

            dx = posPrj.x - IraTimer.x;
            dy = posPrj.y - IraTimer.y;
            radius = nlSqrt(dx * dx + dy * dy);
            if (radius < 5.0f) {
                IraTimer.vx = IraTimer.vy = 1.0f;
                IraTimer.Mode++;
            } else {
                dx /= radius;
                dy /= radius;
                IraTimer.x += dx * 0.9f + IraTimer.velocity * dy;
                IraTimer.y += dy * 0.9f + IraTimer.velocity * (-dx);
                IraTimer.velocity *= 0.94f;
            }
        }
        // fall through
    case 3:
        nlPushUnitMatrix();
        nlMakeFastModelProjectMatrixVM();
        nlFastScreenPoint(&posIraHead, &posPrj);
        PS2_3DTo2D(&posIraHead, &posPrj);
        nlPopMatrix(1);

        posPrj.x += 37.2f;
        posPrj.y += -23.4f;

        IraTimer.vx += (posPrj.x - IraTimer.x - IraTimer.vx) * 0.18f;
        IraTimer.x += IraTimer.vx;
        IraTimer.y += (posPrj.y - IraTimer.y) * 0.25f;
        PTime_Pos_Set(IraTimer.x, IraTimer.y);

        if (GSystem.KyakuTimer <= GSystem.KyakuIraRemain) {
            // BUG: no prototype, so doubles are passed: see StartIraTimer
            PTime_Color_Set(1.0f, 0.33f, 0.0f);
            IraTimer.Mode++;
        }
        break;
    case 4:
        nlPushUnitMatrix();
        nlMakeFastModelProjectMatrixVM();
        nlFastScreenPoint(&posIraHead, &posPrj);
        PS2_3DTo2D(&posIraHead, &posPrj);
        nlPopMatrix(1);

        posPrj.x += 37.2f;
        posPrj.y += -23.4f;

        IraTimer.vx += (posPrj.x - IraTimer.x - IraTimer.vx) * 0.18f;
        IraTimer.x += IraTimer.vx;
        IraTimer.y += (posPrj.y - IraTimer.y) * 0.25f;
        PTime_Pos_Set(IraTimer.x, IraTimer.y);

        if (GSystem.KyakuTimer <= 0) {
            IraTimer.Mode++;
        }
        if (GSystem.KyakuTimer < 180) {
            float SclTbl[5] = { 0.0f, 0.08f, 0.14f, 0.08f, 0.0f };

            iTmp = GSystem.KyakuTimer % 30;
            IraTimer.sx = SclTbl[iTmp % 5] + 0.5f;
            IraTimer.sy = SclTbl[iTmp % 5] + 0.5f;
            PTime_Scale_Set(IraTimer.sx, IraTimer.sy);
        } else {
            iTmp = GSystem.KyakuTimer % 60;
            if (iTmp < 30) {
                IraTimer.sx += 0.01f;
                IraTimer.sy += 0.01f;
            } else if (iTmp < 45) {
                IraTimer.sx -= (IraTimer.sx - 0.5f) * 0.01f;
                IraTimer.sy -= (IraTimer.sy - 0.5f) * 0.01f;
            } else {
                float SclTbl[5] = { 0.0f, 0.06f, 0.12f, 0.06f, 0.0f };

                IraTimer.sx = SclTbl[iTmp % 5] + 0.5f;
                IraTimer.sy = SclTbl[iTmp % 5] + 0.5f;
            }
            PTime_Scale_Set(IraTimer.sx, IraTimer.sy);
        }
        break;
    case 5:
        break;
    }
}

/*
================
HitDetect

Is somebody at the roadside in the way of the taxi? The nearer the taxi is on the way that it is about to take (HitDetectCurve), the
faster ThrillGage grows. When it is full they jump out of the way, and the result is 1.
================
*/
static int HitDetect(PASSENGER *pPsg)
{
    NLvector vec0;
    NLvector vec1;
    NLvector vec2;                                          // never used
    float flt0;
    float flt1;
    int i;
    int result = 0;

    if (pPsg->ThrillGage > 0) {
        pPsg->ThrillGage -= 2;
    }

    for (i = 0; i < 34; i++) {
        nlSubVector3op(&vec0, &HitDetectCurve[i + 1], &HitDetectCurve[i]);
        vec0.y = 0.0f;
        flt0 = nlUnitVector(&vec0);
        nlSubVector3op(&vec1, &pPsg->pos, &HitDetectCurve[i]);
        vec1.y = 0.0f;
        flt1 = nlInnerProduct(&vec0, &vec1);
        if (flt1 >= 0.0f && flt1 <= flt0) {
            flt1 = nlScalor2(&vec1);
            if (flt1 < 225.0f) {
                pPsg->ThrillGage += 35 - i;
                break;
            }
        }
    }

    if (pPsg->ThrillGage >= 16) {
        result = 1;
        StartAction(pPsg, PSG_ESCAPE, pPsg->ParamA, pPsg->ParamB);
        pPsg->ThrillGage = 0;
    }

    return result;
}

/*
================
PutDollarMarker

The dollar sign over somebody who wants a ride, with a ring in the color of the distance: red for near, green for far. It hops and turns.
Type 0 is the simple ring for customers who are far away.
================
*/
static void PutDollarMarker(PASSENGER *pPsg, int Type)
{
    NLvector ColorTbl[5] = {
        { 1.0f, 0.0f, 0.0f },
        { 1.0f, 0.4f, 0.0f },
        { 1.0f, 1.0f, 0.0f },
        { 0.7f, 1.0f, 0.1f },
        { 0.0f, 1.0f, 0.35f }
    };
    NLvector *pTbl;
    NLvector pos;

    if ((VR_mode == 0 || VR_mode == 1 || VR_mode == 2 || VR_mode == 10 || VR_mode == 11)
            && !(CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_RUSH && !IsBoyFriend(((KYAKU_event *) pPsg->pEvent)->kt->ID, 1))
            && ((KYAKU_event *) pPsg->pEvent)->B->pos_num != -1) {
        nlPushUnitMatrix();
        nlTranslateV(&pPsg->pos);
        nlTranslate(0.0f, ((KYAKU_event *) pPsg->pEvent)->mark_y, 0.0f);
        nlRotateAY(((KYAKU_event *) pPsg->pEvent)->mark_ang);

        pTbl = &ColorTbl[(int) (((KYAKU_event *) pPsg->pEvent)->dist_ratio * 4.0f)];
        nlObjPutSetFadeColor(pTbl->x, pTbl->y, pTbl->z);
        if (Car_Data[0].CKflag) {
            nlScale(0.5f, 0.5f, 0.5f);
            nlSetScaleFactor(0.5f);
        }
        if (Type == 0) {
            nlObjPutUseViewMatrix(OBJ_RING_FAR);
        } else {
            nlObjPutUseViewMatrix(OBJ_RING);
        }

        nlMultiViewMatrix();
        nlGetTranslate(&pos);

        nlUnitMatrix();
        nlTranslateV(&pos);
        if (Car_Data[0].CKflag) {
            nlScale(0.5f, 0.5f, 0.5f);
            nlSetScaleFactor(0.5f);
        }
        nlObjPut(OBJ_DOLLAR);

        ((KYAKU_event *) pPsg->pEvent)->mark_y += ((KYAKU_event *) pPsg->pEvent)->mark_dy;
        if (((KYAKU_event *) pPsg->pEvent)->mark_y < 35.0f) {
            ((KYAKU_event *) pPsg->pEvent)->mark_y = 35.0f;
            ((KYAKU_event *) pPsg->pEvent)->mark_dy = 0.7f;
        }
        ((KYAKU_event *) pPsg->pEvent)->mark_dy -= 0.025f;
        ((KYAKU_event *) pPsg->pEvent)->mark_ang += 256;

        ResetFadeColor();
        nlPopMatrix(1);
    }
}

/*
================
Psg_ChoinIt

The passenger enjoys a crazy stunt (Grade 0 to 3), if nothing else is going on in the back seat.
================
*/
void Psg_ChoinIt(int Grade)
{
    if (TaxiDriver.isPsgOn == 1 && TaxiDriver.ppsg && ((PASSENGER *) TaxiDriver.ppsg)->ActType == PSG_SIT) {
        if (((PASSENGER *) TaxiDriver.ppsg)->Mode == 0) {
            ChoinGrade = Grade;
            ((PASSENGER *) TaxiDriver.ppsg)->Mode = 15;
            addrSit(TaxiDriver.ppsg, 15);
            Chat_Choin(TaxiDriver.ppsg, Grade);
        }
    }
}

/*
================
EndPsg_Start

Puts a passenger into the taxi for a replay that begins in the middle of a ride. GetoffRank says how pleased they will be at its end.
================
*/
NL_EVENT *EndPsg_Start(int ManType, int LandmarkID, int GetoffRank, Uint32 RndSeed)
{
    ENDPSGEVENT *pEvPsg;

    pEvPsg = nlSetEvent(sizeof(ENDPSGEVENT), lclEndPsg_EvFunc);
    if (!pEvPsg) {
        return NULL;
    }

    pEvPsg->GetoffRank = GetoffRank;
    pEvPsg->RndSeed = RndSeed;
    Psg_Init(&pEvPsg->Psg, ManType, LandmarkID);
    StartAction(&pEvPsg->Psg, PSG_SIT, 0, 0);
    RegisterFcvIpBuffer(&pEvPsg->Psg);
    pEvPsg->Mode = 0;
    pEvPsg->Cntr = 0;

    return &pEvPsg->event;
}

/*
================
EndPsg_Kill

Takes the passenger of a replay away.
================
*/
void EndPsg_Kill(NL_EVENT *pEvPsg)
{
    if (pEvPsg) {
        UnregisterFcvIpBuffer(&((ENDPSGEVENT *) pEvPsg)->Psg);
        nlCloseEvent(pEvPsg);
    }
}

/*
================
EndPsg_ClearIpBuff

Frees the buffers for the blend between motions, all nine.
================
*/
void EndPsg_ClearIpBuff(void)
{
    int i;

    for (i = 0; i < 9; i++) {
        PsgIpBuffOwner[i] = NULL;
        FcvStoreBuffer(gAnimList[189].pHead, 0.0f, &PsgIpBuff[i]);
    }
}

/*
================
lclEndPsg_EvFunc

One frame of the passenger of a replay. At the destination, as soon as the taxi stands, they get out. Ten seconds later at the most, or
when they are home, the event ends.
================
*/
static void lclEndPsg_EvFunc(NL_EVENT *pEvent)
{
    ENDPSGEVENT *pEvPsg;

    pEvPsg = (ENDPSGEVENT *) pEvent;
    if (!pEvPsg) {
        return;
    }

    switch (pEvPsg->Mode) {
    case 0:
        if (pEvPsg->Psg.Mode != 13 && pEvPsg->Psg.Mode != 14) {
            lclEndPsg_Crush(pEvPsg);
        }
        if (MainMode != 0) {
            if (CheckKyakuArea(&Car_Data[0].pd.pos, pEvPsg->Psg.LandmarkID)) {
                if (nlAbs(Car_Data[0].speed) < 0.15f && nlAbs(Car_Data[0].yo_a) < 16.0f) {
                    Car_Data[0].action = 0;
                    rinRandomSeed(pEvPsg->RndSeed);
                    pEvPsg->Psg.rankOff = pEvPsg->GetoffRank;
                    StartAction(&pEvPsg->Psg, PSG_GETOFF,
                            (Uint32) &LandmarkRunPosALLTbl[Game_No][MiniGame_No][pEvPsg->Psg.LandmarkID], 0);
                    Drv_StartAction(DRV_GETOFF, (Uint32) &pEvPsg->Psg, 0);
                    pEvPsg->Mode++;
                }
            }
        }
        break;
    case 1:
        if (pEvPsg->Psg.ActType == PSG_GETOFF) {
            if (pEvPsg->Psg.canLeave && !pEvPsg->Psg.didStart) {
                Car_Data[0].action = 1;
            }
            if (pEvPsg->Psg.Mode == 3) {
                EndPsg_Kill((NL_EVENT *) pEvPsg);
                pEvPsg = NULL;
            }
        }
        break;
    }

    if (pEvPsg) {
        Continue(&pEvPsg->Psg);
        if (MainMode != 0) {
            pEvPsg->Cntr++;
            if (pEvPsg->Cntr > 600) {
                EndPsg_Kill((NL_EVENT *) pEvPsg);
            }
        }
    }
}

/*
================
lclEndPsg_Crush

The passenger of a replay is thrown about by collisions, and leans while the taxi drives backwards.
================
*/
static void lclEndPsg_Crush(ENDPSGEVENT *pEvPsg)
{
    float ColForce;

    if (Car_Data[0].QColli.flag != 0) {
        ColForce = GetCollisionForce();
        if (Car_Data[0].QColli.flag & 0x80007FFE) {
            if (ColForce < -6.0f) {
                pEvPsg->Psg.Mode = 13;
                addrSit(&pEvPsg->Psg, 13);
            } else if (ColForce < -4.0f) {
                pEvPsg->Psg.Mode = 13;
                addrSit(&pEvPsg->Psg, 13);
            }
        } else if (Car_Data[0].QColli.flag & 0x1F0000) {
            pEvPsg->Psg.Mode = 14;
            addrSit(&pEvPsg->Psg, 14);
        } else if (Car_Data[0].QColli.flag & 0x20000) {
            pEvPsg->Psg.Mode = 14;
            addrSit(&pEvPsg->Psg, 14);
        }
    } else if (pEvPsg->Psg.Mode != 12) {
        if (pEvPsg->Psg.Mode != 11) {
            if (TaxiDriver.ActType == DRV_BACK_DRIVE) {
                pEvPsg->Psg.Mode = 11;
                addrSit(&pEvPsg->Psg, 11);
            }
        } else if (TaxiDriver.ActType != DRV_BACK_DRIVE) {
            pEvPsg->Psg.Mode = 12;
            addrSit(&pEvPsg->Psg, 12);
        }
    }
}
