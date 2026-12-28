// rin_Driver.c -- the driver's movements at the wheel and gestures to passengers

#include "common.h"

static void GetAddr(int ActType, int Mode);
static void addrDefault(int Mode);
static void addrBackDrive(int Mode);
static void addrGeton(int Mode);
static void addrDirection(int Mode);
static void addrGetoff(int Mode);
static void addrPickUp(int Mode);
static void addrStart(int Mode);
static void addrIrritating(int Mode);
static void addrChoin(int Mode);
static void addrKlaxon(int Mode);
static void addrOmakeDefault(int Mode);
static void addrOmakeBack(int Mode);
static void addrOmakeStop(int Mode);
static void addrOmakeStart(int Mode);
static void SetupIp(Uint32 addr, float frm);
static void actDefault(void);
static float GetSteer(void);
static void actBackDrive(void);
static float GetBackSteer(void);
static void actGeton(void);
static float GetGetonHomingFrame(PASSENGER *pPsg);
static void actDirection(void);
static void actGetoff(void);
static void actPickUp(void);
static void actStart(void);
static void actIrritating(void);
static void actChoin(void);
static void actKlaxon(void);
static void actOmakeDefault(void);
static float GetOmakeFramerate(void);
static void actOmakeBack(void);
static void actOmakeStop(void);
static void actOmakeStart(void);
static int CanGetonLeft(PASSENGER *pPsg, NLvector *pDir);
static void Interpolate(void);
static void PutDriver(void);
static void PutDriver_Jolt(void);
static void ExchangeParts(void);
static void CreateHitDetectBuffer(void);

static NLvector PrevPos = { 0.0f };
static NLvector PrevVel = { 0.0f };
static NLvector PrevAcc = { 0.0f };
static NLvector PrevAcc2 = { 0.0f };
static const EXHAND LHND_D_default[] = { { 0, 3.4028235e+38f } };
static const EXHAND RHND_D_default[] = { { 3, 3.4028235e+38f } };
static const EXHAND LHND_D_back_steer_r[] = { { 3, 3.4028235e+38f } };
static const EXHAND RHND_D_back_steer_r[] = { { 0, 3.4028235e+38f } };
static const EXHAND RHND_D_comeA_f[] = {
    { 3, 4.0f },
    { 1, 59.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND LHND_D_comeA_b[] = {
    { 0, 15.0f },
    { 3, 59.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_comeA_b[] = {
    { 3, 4.0f },
    { 0, 38.0f },
    { 1, 59.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND LHND_D_comeA_l[] = {
    { 0, 3.0f },
    { 1, 58.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_comeA_r[] = {
    { 3, 26.0f },
    { 0, 32.0f },
    { 1, 58.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_D_comeA_fl[] = {
    { 0, 10.0f },
    { 1, 58.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_comeA_fr[] = {
    { 3, 10.0f },
    { 0, 58.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_D_comeA_br[] = {
    { 0, 14.0f },
    { 3, 58.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_comeA_br[] = {
    { 3, 3.0f },
    { 0, 30.0f },
    { 1, 58.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_D_comeB_f[] = {
    { 3, 5.0f },
    { 0, 119.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_D_comeB_b[] = {
    { 0, 36.0f },
    { 3, 75.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_comeB_b[] = {
    { 3, 5.0f },
    { 0, 119.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_D_comeB_r[] = {
    { 0, 35.0f },
    { 3, 69.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_comeB_r[] = {
    { 3, 7.0f },
    { 0, 119.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_D_comeB_fr[] = {
    { 3, 5.0f },
    { 0, 119.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_D_comeB_br[] = {
    { 0, 30.0f },
    { 3, 78.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_comeB_br[] = {
    { 3, 8.0f },
    { 0, 119.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_D_comeC_r[] = {
    { 0, 32.0f },
    { 3, 122.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_comeC_r[] = {
    { 3, 5.0f },
    { 0, 138.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_D_comeC_fr[] = {
    { 0, 15.0f },
    { 3, 126.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_comeC_fr[] = {
    { 3, 5.0f },
    { 0, 135.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_D_comeC_br[] = {
    { 0, 13.0f },
    { 3, 124.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_comeC_br[] = {
    { 3, 5.0f },
    { 0, 135.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_D_comeD_f[] = {
    { 3, 8.0f },
    { 1, 62.0f },
    { 0, 95.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_D_comeD_b[] = {
    { 0, 20.0f },
    { 3, 79.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_comeD_b[] = {
    { 3, 3.0f },
    { 0, 25.0f },
    { 1, 85.0f },
    { 0, 99.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_D_comeD_l[] = {
    { 0, 37.0f },
    { 1, 91.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_comeD_r[] = {
    { 3, 5.0f },
    { 0, 42.0f },
    { 1, 85.0f },
    { 0, 97.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_D_comeD_fl[] = {
    { 0, 34.0f },
    { 1, 80.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_comeD_fr[] = {
    { 3, 5.0f },
    { 0, 25.0f },
    { 2, 53.0f },
    { 1, 86.0f },
    { 0, 98.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_D_comeD_bl[] = {
    { 0, 38.0f },
    { 1, 81.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND LHND_D_comeD_br[] = {
    { 0, 38.0f },
    { 3, 77.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_comeD_br[] = {
    { 3, 10.0f },
    { 0, 43.0f },
    { 1, 82.0f },
    { 0, 98.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_DC_comeA_b[] = {
    { 3, 3.0f },
    { 0, 73.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_DC_comeA_r[] = {
    { 3, 5.0f },
    { 0, 73.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_DC_comeA_fr[] = {
    { 3, 5.0f },
    { 0, 74.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_DC_comeA_br[] = {
    { 0, 13.0f },
    { 3, 65.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_DC_comeA_br[] = {
    { 3, 3.0f },
    { 0, 73.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_DC_comeB_b[] = {
    { 3, 5.0f },
    { 0, 119.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_DC_comeB_r[] = {
    { 0, 50.0f },
    { 3, 60.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_DC_comeB_r[] = {
    { 3, 9.0f },
    { 0, 119.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_DC_comeB_fr[] = {
    { 3, 5.0f },
    { 0, 119.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_DC_comeB_br[] = {
    { 0, 36.0f },
    { 3, 64.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_DC_comeB_br[] = {
    { 3, 5.0f },
    { 0, 119.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_DC_comeC_r[] = {
    { 0, 30.0f },
    { 3, 115.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_DC_comeC_r[] = {
    { 3, 5.0f },
    { 0, 139.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_DC_comeC_fr[] = {
    { 0, 27.0f },
    { 3, 120.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_DC_comeC_fr[] = {
    { 3, 5.0f },
    { 0, 136.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_DC_comeC_br[] = {
    { 0, 17.0f },
    { 3, 109.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_DC_comeC_br[] = {
    { 3, 5.0f },
    { 0, 139.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_D_ask_l[] = {
    { 3, 5.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_ask_r[] = {
    { 3, 5.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_turn_drive[] = {
    { 0, 28.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_D_hi[] = {
    { 3, 10.0f },
    { 0, 35.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_D_outGJ2[] = {
    { 3, 3.0f },
    { 0, 115.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_D_outGJ3[] = {
    { 3, 5.0f },
    { 0, 110.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_D_proud_r[] = {
    { 0, 30.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_D_proud_r[] = {
    { 3, 7.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_N_turn_r[] = {
    { 3, 10.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_fault_r[] = {
    { 3, 72.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_yeah_l[] = {
    { 3, 6.0f },
    { 0, 22.0f },
    { 3, 60.0f },
    { 0, 98.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_D_yeah_r[] = {
    { 0, 33.0f },
    { 3, 53.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_yeah_r[] = {
    { 3, 11.0f },
    { 0, 26.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_D_clap_l[] = {
    { 3, 5.0f },
    { 0, 110.0f },
    { 3, 150.0f },
    { 0, 183.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_D_clap_r[] = {
    { 0, 110.0f },
    { 3, 150.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_clap_r[] = {
    { 3, 6.0f },
    { 0, 176.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_D_ok_l[] = {
    { 0, 33.0f },
    { 1, 65.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_ok_r[] = {
    { 3, 15.0f },
    { 0, 27.0f },
    { 1, 45.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_D_by2_r[] = {
    { 3, 3.0f },
    { 0, 57.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_D_touch_go_l[] = {
    { 3, 50.0f },
    { 0, 130.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_D_touch_go_r[] = {
    { 3, 44.0f },
    { 0, 112.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_D_surprise_A_r[] = {
    { 3, 2.0f },
    { 0, 45.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_D_relax[] = {
    { 3, 5.0f },
    { 0, 154.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_D_warmup[] = {
    { 0, 22.0f },
    { 3, 114.0f },
    { 0, 3.4028235e+38f }
};
static const EXHAND RHND_D_warmup[] = {
    { 3, 5.0f },
    { 0, 154.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND LHND_BYD_start[] = {
    { 0, 130.0f },
    { 3, 3.4028235e+38f }
};
static const EXHAND RHND_BYD_start[] = {
    { 0, 200.0f },
    { 3, 3.4028235e+38f }
};
DRIVER TaxiDriver;
NLvector rinAxCarX;
NLvector rinAxCarY;
NLvector rinAxCarZ;
NLvector rinPosCar[6];
NLvector rinVecCar[5];
NLvector rinAccCar[4];
float rinSpeedCar;
NLvector HitDetectCurve[35];
FCVIPBUFFER FcvJoltD;
JOLT JoltD;

/*
================
Drv_Init

Seats the selected driver and starts the prediction of the taxi's path from its present motion
================
*/
void Drv_Init(void)
{
    int ManTypeTbl[12] = {
        1, 2, 3, 4,
        1, 2, 3, 4,
        52, 48, 30, 32
    };
    int i;                                                  // our name

    TaxiDriver.ManType = ManTypeTbl[CarType];
    TaxiDriver.pos = vecZero;

    TaxiDriver.ActType = DRV_DEFAULT;
    TaxiDriver.Mode = 0;
    TaxiDriver.ParamA = TaxiDriver.ParamB = 0;

    TaxiDriver.Addr = 89;
    TaxiDriver.Frm = 0.0f;
    FcvStoreBuffer(gAnimList[TaxiDriver.Addr].pHead, TaxiDriver.Frm, &TaxiDriver.MotBuff);

    TaxiDriver.IpCnt = 0.0f;
    TaxiDriver.IpBase = 0.0f;
    TaxiDriver.IpAddr = TaxiDriver.Addr;
    TaxiDriver.IpFrm = TaxiDriver.Frm;
    FcvStoreBuffer(gAnimList[TaxiDriver.IpAddr].pHead, TaxiDriver.IpFrm, &TaxiDriver.IpMotBuff);

    TaxiDriver.pHndL = LHND_D_default;
    TaxiDriver.pHndR = RHND_D_default;
    TaxiDriver.ppsg = NULL;

    TaxiDriver.isIp = 0;
    TaxiDriver.canNext = 1;
    TaxiDriver.isLeft = 0;
    TaxiDriver.rank = 0;
    TaxiDriver.isFirstSit = 0;
    TaxiDriver.isPsgOn = 0;
    TaxiDriver.dummy = 0;

    if (CarType >= 4) {
        TaxiDriver.isOmakeMode = 1;
    } else {
        TaxiDriver.isOmakeMode = 0;
    }

    Drv_StartAction(DRV_DEFAULT, 0, 0);

    PrevPos = Car_Data[0].pd.pos;
    PrevVel = Car_Data[0].posd;
    nlSubVector3op(&PrevAcc, &Car_Data[0].posd, &Car_Data[0].old_posd);
    PrevAcc2 = PrevAcc;
    for (i = 0; i < 35; i++) {
        HitDetectCurve[i] = vecZero;
    }

    JoltD.velRootTnsY = 0.0f;
    JoltD.velRootRotZ = 0;
    JoltD.velMuneRotX = 0;
    JoltD.velMuneRotY = 0;
    JoltD.velMuneRotZ = 0;
    JoltD.velAtamaRotX = 0;
    JoltD.velAtamaRotZ = 0;
}

/*
================
Drv_StartAction

Starts an action and blends the driver into its first pose.
For DRV_GETON, DRV_DIRECTION and DRV_GETOFF, ParamA points to the passenger.
Use DRV_KLAXON only for taxis
================
*/
void Drv_StartAction(int ActType, Uint32 ParamA, Uint32 ParamB)
{
    TaxiDriver.ActType = ActType;
    TaxiDriver.ParamA = ParamA;
    TaxiDriver.ParamB = ParamB;
    TaxiDriver.Mode = 0;
    TaxiDriver.IpCnt = 0.0f;
    GetAddr(ActType, 0);

    TaxiDriver.isIp = TaxiDriver.IpBase > 0.0f;
    TaxiDriver.canNext = 0;
}

/*
================
GetAddr

Chooses the motion for one stage of an action. The bicycle has its own set of motions
================
*/
static void GetAddr(int ActType, int Mode)
{
    void *addrFunc[19] = {
        addrDefault,
        addrBackDrive,
        addrGeton,
        addrDirection,
        addrGetoff,
        addrPickUp,
        addrStart,
        addrIrritating,
        addrChoin,
        addrKlaxon,

        addrOmakeDefault,
        addrOmakeBack,
        addrOmakeStop,
        addrOmakeDefault,
        addrOmakeStop,
        addrOmakeDefault,
        addrOmakeStart,
        addrOmakeDefault,
        addrOmakeDefault
    };
    void (*func)();

    if (!TaxiDriver.isOmakeMode) {
        func = addrFunc[ActType];
    } else {
        func = addrFunc[ActType + 10];
    }
    (*func)(Mode);
}

/*
================
addrDefault

Returns the driver's hands to the wheel at its current angle
================
*/
static void addrDefault(int Mode)
{
    TaxiDriver.pHndL = LHND_D_default;
    TaxiDriver.pHndR = RHND_D_default;
    SetupIp(93, GetSteer());
    TaxiDriver.IpBase = 15.0f;
}

/*
================
addrBackDrive

Turns the driver to look back while steering in reverse
================
*/
static void addrBackDrive(int Mode)
{
    TaxiDriver.pHndL = LHND_D_back_steer_r;
    TaxiDriver.pHndR = RHND_D_back_steer_r;
    SetupIp(35, GetBackSteer());
    TaxiDriver.IpBase = 15.0f;
}

/*
================
addrGeton

Chooses how the driver beckons, watches the passenger approach, asks where to go and turns back to the wheel.
ParamB holds the frame at which the driver stops beckoning
================
*/
static void addrGeton(int Mode)
{
    // Columns run left, front left, front, front right, right, back right, back, back left
    // A, B and C are for increasing distances and D is for an angry passenger
    Uint32 MotTbl_MA[8] = { 47, 45, 44, 46, 48, 43, 41, 42 };
    EXHAND *LHndTbl_MA[8] = {
        LHND_D_comeA_l, LHND_D_comeA_fl, LRHND_PA, LRHND_PA,
        LRHND_PA, LHND_D_comeA_br, LHND_D_comeA_b, LRHND_PA
    };
    EXHAND *RHndTbl_MA[8] = {
        LRHND_GU, LRHND_GU, RHND_D_comeA_f, RHND_D_comeA_fr,
        RHND_D_comeA_r, RHND_D_comeA_br, RHND_D_comeA_b, LRHND_GU
    };
    Uint32 MotTbl_MB[8] = { 55, 53, 52, 54, 56, 51, 49, 50 };
    EXHAND *LHndTbl_MB[8] = {
        LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA,
        LHND_D_comeB_r, LHND_D_comeB_br, LHND_D_comeB_b, LRHND_PA
    };
    EXHAND *RHndTbl_MB[8] = {
        LRHND_GU, LRHND_GU, RHND_D_comeB_f, RHND_D_comeB_fr,
        RHND_D_comeB_r, RHND_D_comeB_br, RHND_D_comeB_b, LRHND_GU
    };
    Uint32 MotTbl_MC[8] = { 63, 61, 60, 62, 64, 59, 57, 58 };
    EXHAND *LHndTbl_MC[8] = {
        LRHND_PA, LRHND_PA, LRHND_PA, LHND_D_comeC_fr,
        LHND_D_comeC_r, LHND_D_comeC_br, LRHND_PA, LRHND_PA
    };
    EXHAND *RHndTbl_MC[8] = {
        LRHND_GU, LRHND_GU, LRHND_GU, RHND_D_comeC_fr,
        RHND_D_comeC_r, RHND_D_comeC_br, LRHND_GU, LRHND_GU
    };
    Uint32 MotTbl_MD[8] = { 71, 69, 68, 70, 72, 67, 65, 66 };
    EXHAND *LHndTbl_MD[8] = {
        LHND_D_comeD_l, LHND_D_comeD_fl, LRHND_PA, LRHND_PA,
        LRHND_PA, LHND_D_comeD_br, LHND_D_comeD_b, LHND_D_comeD_bl
    };
    EXHAND *RHndTbl_MD[8] = {
        LRHND_GU, LRHND_GU, RHND_D_comeD_f, RHND_D_comeD_fr,
        RHND_D_comeD_r, RHND_D_comeD_br, RHND_D_comeD_b, LRHND_GU
    };
    Uint32 FrmTbl_MA[8] = { 56, 56, 59, 58, 58, 57, 57, 57 };
    Uint32 FrmTbl_MB[8] = { 89, 96, 93, 80, 92, 101, 99, 101 };
    Uint32 FrmTbl_MC[8] = { 95, 93, 62, 97, 99, 97, 49, 94 };
    Uint32 FrmTbl_MD[8] = { 81, 77, 85, 72, 82, 80, 80, 82 };

    Uint32 MotTbl_WA[8] = { 8, 6, 5, 7, 9, 4, 2, 3 };
    EXHAND *LHndTbl_WA[8] = {
        LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA
    };
    EXHAND *RHndTbl_WA[8] = {
        LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA
    };
    Uint32 MotTbl_WB[8] = { 16, 14, 13, 15, 17, 12, 10, 11 };
    EXHAND *LHndTbl_WB[8] = {
        LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA
    };
    EXHAND *RHndTbl_WB[8] = {
        LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA
    };
    Uint32 MotTbl_WC[8] = { 24, 22, 21, 23, 25, 20, 18, 19 };
    EXHAND *LHndTbl_WC[8] = {
        LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA
    };
    EXHAND *RHndTbl_WC[8] = {
        LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA
    };
    Uint32 MotTbl_WD[8] = { 16, 14, 13, 15, 17, 12, 10, 11 };
    EXHAND *LHndTbl_WD[8] = {
        LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA
    };
    EXHAND *RHndTbl_WD[8] = {
        LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA
    };
    Uint32 FrmTbl_WA[8] = { 59, 53, 61, 54, 54, 55, 57, 56 };
    Uint32 FrmTbl_WB[8] = { 59, 53, 61, 54, 54, 55, 57, 56 };
    Uint32 FrmTbl_WC[8] = { 95, 93, 62, 97, 99, 97, 49, 94 };
    Uint32 FrmTbl_WD[8] = { 59, 53, 61, 54, 54, 55, 57, 56 };
    PASSENGER *pPsg = (PASSENGER *) TaxiDriver.ParamA;
    Uint32 addr;

    switch (Mode) {
    case 0:
        {
            NLvector dir;
            float ipF;
            float ipL;
            float distance;
            Uint32 *pTbl;
            Uint32 *pFrmTbl;
            EXHAND **pLHndTbl;
            EXHAND **pRHndTbl;

            nlSubVector3op(&dir, &pPsg->pos, &TaxiDriver.pos);
            dir.y = 0.0f;
            distance = nlUnitVector(&dir);

            ipF = nlInnerProduct(&rinAxCarZ, &dir);
            ipL = nlInnerProduct(&rinAxCarX, &dir);
            TaxiDriver.isLeft = CanGetonLeft(pPsg, &dir);

            // Gena has her own gestures. The rank also chooses what the driver says
            if (TaxiDriver.ManType == 3) {
                if (pPsg->isAngry) {
                    pTbl = MotTbl_WD;
                    pLHndTbl = LHndTbl_WD;
                    pRHndTbl = RHndTbl_WD;
                    pFrmTbl = FrmTbl_WD;
                    TaxiDriver.rank = 3;
                } else if (distance > 80.0f) {
                    pTbl = MotTbl_WC;
                    pLHndTbl = LHndTbl_WC;
                    pRHndTbl = RHndTbl_WC;
                    pFrmTbl = FrmTbl_WC;
                    TaxiDriver.rank = 2;
                } else if (distance > 40.0f) {
                    pTbl = MotTbl_WB;
                    pLHndTbl = LHndTbl_WB;
                    pRHndTbl = RHndTbl_WB;
                    pFrmTbl = FrmTbl_WB;
                    TaxiDriver.rank = 1;
                } else {
                    pTbl = MotTbl_WA;
                    pLHndTbl = LHndTbl_WA;
                    pRHndTbl = RHndTbl_WA;
                    pFrmTbl = FrmTbl_WA;
                    TaxiDriver.rank = 0;
                }
            } else {
                if (pPsg->isAngry) {
                    pTbl = MotTbl_MD;
                    pLHndTbl = LHndTbl_MD;
                    pRHndTbl = RHndTbl_MD;
                    pFrmTbl = FrmTbl_MD;
                    TaxiDriver.rank = 3;
                } else if (distance > 80.0f) {
                    pTbl = MotTbl_MC;
                    pLHndTbl = LHndTbl_MC;
                    pRHndTbl = RHndTbl_MC;
                    pFrmTbl = FrmTbl_MC;
                    TaxiDriver.rank = 2;
                } else if (distance > 40.0f) {
                    pTbl = MotTbl_MB;
                    pLHndTbl = LHndTbl_MB;
                    pRHndTbl = RHndTbl_MB;
                    pFrmTbl = FrmTbl_MB;
                    TaxiDriver.rank = 1;
                } else {
                    pTbl = MotTbl_MA;
                    pLHndTbl = LHndTbl_MA;
                    pRHndTbl = RHndTbl_MA;
                    pFrmTbl = FrmTbl_MA;
                    TaxiDriver.rank = 0;
                }
            }

            // The boundaries lie halfway between directions, at 22.5 and 67.5 degrees from either side
            if (ipF > 0.0f) {
                if (ipL > 0.923879504f) {
                    addr = pTbl[0];
                    TaxiDriver.pHndL = pLHndTbl[0];
                    TaxiDriver.pHndR = pRHndTbl[4];         // Ahead on the left, the right hand uses the opposite side's gesture
                    TaxiDriver.ParamB = pFrmTbl[0];
                } else if (ipL > 0.382683426f) {
                    addr = pTbl[1];
                    TaxiDriver.pHndL = pLHndTbl[1];
                    TaxiDriver.pHndR = pRHndTbl[1];
                    TaxiDriver.ParamB = pFrmTbl[1];
                } else if (ipL > -0.382683426f) {
                    addr = pTbl[2];
                    TaxiDriver.pHndL = pLHndTbl[2];
                    TaxiDriver.pHndR = pRHndTbl[2];
                    TaxiDriver.ParamB = pFrmTbl[2];
                } else if (ipL > -0.923879504f) {
                    addr = pTbl[3];
                    TaxiDriver.pHndL = pLHndTbl[3];
                    TaxiDriver.pHndR = pRHndTbl[3];
                    TaxiDriver.ParamB = pFrmTbl[3];
                } else {
                    addr = pTbl[4];
                    TaxiDriver.pHndL = pLHndTbl[4];
                    TaxiDriver.pHndR = pRHndTbl[4];
                    TaxiDriver.ParamB = pFrmTbl[4];
                }
            } else {
                if (ipL > 0.923879504f) {
                    addr = pTbl[0];
                    TaxiDriver.pHndL = pLHndTbl[0];
                    TaxiDriver.pHndR = pRHndTbl[0];
                    TaxiDriver.ParamB = pFrmTbl[0];
                } else if (ipL > 0.382683426f) {
                    addr = pTbl[7];
                    TaxiDriver.pHndL = pLHndTbl[7];
                    TaxiDriver.pHndR = pRHndTbl[7];
                    TaxiDriver.ParamB = pFrmTbl[7];
                } else if (ipL > -0.382683426f) {
                    addr = pTbl[6];
                    TaxiDriver.pHndL = pLHndTbl[6];
                    TaxiDriver.pHndR = pRHndTbl[6];
                    TaxiDriver.ParamB = pFrmTbl[6];
                } else if (ipL > -0.923879504f) {
                    addr = pTbl[5];
                    TaxiDriver.pHndL = pLHndTbl[5];
                    TaxiDriver.pHndR = pRHndTbl[5];
                    TaxiDriver.ParamB = pFrmTbl[5];
                } else {
                    addr = pTbl[4];
                    TaxiDriver.pHndL = pLHndTbl[4];
                    TaxiDriver.pHndR = pRHndTbl[4];
                    TaxiDriver.ParamB = pFrmTbl[4];
                }
            }
        }
        SetupIp(addr, 0.0f);
        TaxiDriver.isIp = 1;
        TaxiDriver.IpCnt = 0.0f;
        TaxiDriver.IpBase = 15.0f;
        TaxiDriver.isPsgOn = 1;
        break;
    case 1:
        if (TaxiDriver.isLeft) {
            addr = 95;
        } else {
            addr = 96;
        }
        TaxiDriver.pHndL = LRHND_PA;
        TaxiDriver.pHndR = LRHND_GU;

        SetupIp(addr, GetGetonHomingFrame(pPsg));
        TaxiDriver.isIp = 1;
        TaxiDriver.IpCnt = 0.0f;
        TaxiDriver.IpBase = 30.0f;
        break;
    case 2:
        if (TaxiDriver.isLeft) {
            addr = 33;
            TaxiDriver.pHndL = LRHND_PA;
            TaxiDriver.pHndR = RHND_D_ask_l;
        } else {
            addr = 34;
            TaxiDriver.pHndL = LRHND_PA;
            TaxiDriver.pHndR = RHND_D_ask_l;
        }
        SetupIp(addr, 0.0f);
        TaxiDriver.isIp = 1;
        TaxiDriver.IpCnt = 0.0f;
        TaxiDriver.IpBase = 10.0f;
        break;
    case 3:
        TaxiDriver.Addr = 99;
        TaxiDriver.pHndL = LRHND_PA;
        TaxiDriver.pHndR = RHND_D_turn_drive;
        TaxiDriver.Frm = 0.0f;
        TaxiDriver.isIp = 0;
        TaxiDriver.IpCnt = 0.0f;
        TaxiDriver.IpBase = 0.0f;
        break;
    }
}

/*
================
addrDirection

Chooses the driver's reply to the passenger's directions
================
*/
static void addrDirection(int Mode)
{
    PASSENGER *pPsg = (PASSENGER *) TaxiDriver.ParamA;
    Uint32 addr;

    if (pPsg->isDirHey) {
        addr = 102;
        TaxiDriver.pHndL = LRHND_PA;
        TaxiDriver.pHndR = LRHND_GU;
    } else {
        addr = 75;
        TaxiDriver.pHndL = LRHND_PA;
        TaxiDriver.pHndR = LRHND_PA;
    }

    SetupIp(addr, 20.0f);
    TaxiDriver.isIp = 1;
    TaxiDriver.IpCnt = 0.0f;
    TaxiDriver.IpBase = 20.0f;
}

/*
================
addrGetoff

Chooses the driver's response to the passenger getting out and saying goodbye.
TaxiDriver.Mode selects which of the passenger's two motions to answer
================
*/
static void addrGetoff(int Mode)
{
    Uint32 GoodTblL[2] = { 80, 36 };
    EXHAND *GoodL_HndTblL[2] = { LHND_D_ok_l, LRHND_PA };
    EXHAND *GoodL_HndTblR[2] = { LRHND_GU, LRHND_GU };
    Uint32 GoodTblR[2] = { 81, 37 };
    EXHAND *GoodR_HndTblL[2] = { LRHND_PA, LRHND_PA };
    EXHAND *GoodR_HndTblR[2] = { RHND_D_ok_r, RHND_D_by2_r };
    PASSENGER *pPsg = (PASSENGER *) TaxiDriver.ParamA;
    Uint32 addr = 0;
    int index;

    index = rinRand();

    switch (TaxiDriver.Mode) {
    case 0:
        switch (PsgGetoffAddrs[0]) {
        // Each FCV_PI_outGJ motion has a matching gesture from the driver
        case 185:
            addr = 87;
            TaxiDriver.pHndL = LRHND_PA;
            TaxiDriver.pHndR = LRHND_GU;
            break;
        case 186:
            addr = 88;
            TaxiDriver.pHndL = LRHND_PA;
            TaxiDriver.pHndR = LRHND_GU;
            break;
        case 179:
            addr = 82;
            TaxiDriver.pHndL = LRHND_PA;
            TaxiDriver.pHndR = RHND_D_outGJ2;
            break;
        case 180:
            addr = 82;
            TaxiDriver.pHndL = LRHND_PA;
            TaxiDriver.pHndR = RHND_D_outGJ2;
            break;
        case 181:
            addr = 83;
            TaxiDriver.pHndL = LRHND_PA;
            TaxiDriver.pHndR = RHND_D_outGJ3;
            break;
        case 182:
            addr = 84;
            TaxiDriver.pHndL = LRHND_PA;
            TaxiDriver.pHndR = RHND_D_outGJ3;
            break;
        case 183:
            addr = 85;
            TaxiDriver.pHndL = LRHND_PA;
            TaxiDriver.pHndR = LRHND_GU;
            break;
        case 184:
            addr = 86;
            TaxiDriver.pHndL = LRHND_PA;
            TaxiDriver.pHndR = LRHND_GU;
            break;

        // Left side
        case 172:
        case 174:
        case 176:
        case 103:
        case 178:
        case 187:
            switch (pPsg->rankOff) {
            case 0:
                addr = 90;
                TaxiDriver.pHndL = LRHND_PA;
                TaxiDriver.pHndR = LRHND_GU;
                break;
            case 1:
                addr = 29;
                TaxiDriver.pHndL = LRHND_PA;
                TaxiDriver.pHndR = LRHND_GU;
                break;
            case 2:
                addr = 73;
                TaxiDriver.pHndL = LRHND_PA;
                TaxiDriver.pHndR = LRHND_GU;
                break;
            }
            break;

        // Right side
        case 173:
        case 175:
        case 177:
        case 104:
        case 105:
        case 188:
            switch (pPsg->rankOff) {
            case 0:
                addr = 91;
                TaxiDriver.pHndL = LHND_D_proud_r;
                TaxiDriver.pHndR = RHND_D_proud_r;
                break;
            case 1:
                addr = 30;
                TaxiDriver.pHndL = LRHND_PA;
                TaxiDriver.pHndR = RHND_D_N_turn_r;
                break;
            case 2:
                addr = 74;
                TaxiDriver.pHndL = LRHND_PA;
                TaxiDriver.pHndR = RHND_D_fault_r;
                break;
            }
            break;
        }

        SetupIp(addr, 0.0f);
        TaxiDriver.isIp = 1;
        TaxiDriver.IpCnt = 0.0f;
        TaxiDriver.IpBase = 15.0f;
        TaxiDriver.isPsgOn = 0;
        break;
    case 1:
        // The passenger can cheer, clap, jump or blow a kiss after a good ride
        if (pPsg->isLeft) {
            switch (pPsg->rankOff) {
            case 0:
                switch (PsgGetoffAddrs[1]) {
                case 276:
                    addr = 100;
                    TaxiDriver.pHndL = LRHND_PA;
                    TaxiDriver.pHndR = RHND_D_yeah_l;
                    break;
                case 224:
                    addr = 39;
                    TaxiDriver.pHndL = LRHND_PA;
                    TaxiDriver.pHndR = LRHND_PA;
                    break;
                case 232:
                case 234:
                case 236:
                    addr = 80;
                    TaxiDriver.pHndL = LHND_D_ok_l;
                    TaxiDriver.pHndR = LRHND_GU;
                    break;
                case 248:
                    addr = 76;
                    TaxiDriver.pHndL = LRHND_PA;
                    TaxiDriver.pHndR = LRHND_PA;
                    break;
                default:
                    addr = 100;
                    TaxiDriver.pHndL = LRHND_PA;
                    TaxiDriver.pHndR = RHND_D_yeah_l;
                    break;
                }
                break;
            case 1:
                index &= 1;
                addr = GoodTblL[index];
                TaxiDriver.pHndL = GoodL_HndTblL[index];
                TaxiDriver.pHndR = GoodL_HndTblR[index];
                break;
            case 2:
                switch (PsgGetoffAddrs[1]) {
                case 212:
                    addr = 31;
                    TaxiDriver.pHndL = LRHND_PA;
                    TaxiDriver.pHndR = LRHND_PA;
                    break;
                default:
                    addr = 97;
                    TaxiDriver.pHndL = LRHND_PA;
                    TaxiDriver.pHndR = RHND_D_touch_go_l;
                    break;
                }
                break;
            }
        } else {
            switch (pPsg->rankOff) {
            case 0:
                switch (PsgGetoffAddrs[1]) {
                case 277:
                    addr = 101;
                    TaxiDriver.pHndL = LHND_D_yeah_r;
                    TaxiDriver.pHndR = RHND_D_yeah_r;
                    break;
                case 225:
                    addr = 40;
                    TaxiDriver.pHndL = LRHND_PA;
                    TaxiDriver.pHndR = LRHND_PA;
                    break;
                case 233:
                case 235:
                case 237:
                    addr = 81;
                    TaxiDriver.pHndL = LRHND_PA;
                    TaxiDriver.pHndR = RHND_D_ok_r;
                    break;
                case 249:
                    addr = 38;
                    TaxiDriver.pHndL = LRHND_PA;
                    TaxiDriver.pHndR = LRHND_PA;
                    break;
                default:
                    addr = 101;
                    TaxiDriver.pHndL = LHND_D_yeah_r;
                    TaxiDriver.pHndR = RHND_D_yeah_r;
                    break;
                }
                break;
            case 1:
                index &= 1;
                addr = GoodTblR[index];
                TaxiDriver.pHndL = GoodR_HndTblL[index];
                TaxiDriver.pHndR = GoodR_HndTblR[index];
                break;
            case 2:
                switch (PsgGetoffAddrs[1]) {
                case 213:
                    addr = 32;
                    TaxiDriver.pHndL = LRHND_PA;
                    TaxiDriver.pHndR = LRHND_PA;
                    break;
                default:
                    addr = 98;
                    TaxiDriver.pHndL = LRHND_PA;
                    TaxiDriver.pHndR = RHND_D_touch_go_r;
                    break;
                }
                break;
            }
        }

        TaxiDriver.Addr = addr;
        TaxiDriver.Frm = 0.0f;
        TaxiDriver.IpCnt = 0.0f;
        TaxiDriver.IpBase = 0.0f;
        break;
    }
}

/*
================
addrPickUp

The driver looks around and calls for a passenger. ParamA is 1 for the calls with ten or five seconds left
================
*/
static void addrPickUp(int Mode)
{
    switch (TaxiDriver.ParamA) {
    case 0:
        SetupIp(79, 0.0f);
        break;
    case 1:
        SetupIp(92, 0.0f);
        break;
    }
    TaxiDriver.IpBase = 10.0f;
    TaxiDriver.pHndL = LHND_D_default;
    TaxiDriver.pHndR = RHND_D_default;
    Chat_PickSomeoneUp(NULL);
}

/*
================
addrStart

Chooses the driver's opening gesture. The driver holds the first pose until the countdown in ParamB
leaves time for the gesture and two more seconds. A zero countdown skips the wait
================
*/
static void addrStart(int Mode)
{
    Uint32 MotTbl[4] = { 0, 1, 26, 27 };
    const EXHAND *LHndTbl[4] = { LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA };
    const EXHAND *RHndTbl[4] = { LRHND_PA, LRHND_PA, LRHND_PA, LRHND_PA };
    int index = TaxiDriver.ManType - 1;

    if (TaxiDriver.ParamB == 0 && Mode == 0) {
        TaxiDriver.Mode = Mode = 1;
    }

    switch (Mode) {
    case 0:
        TaxiDriver.pHndL = LHND_D_default;
        TaxiDriver.pHndR = RHND_D_default;
        SetupIp(MotTbl[index], 0.0f);
        TaxiDriver.IpBase = 15.0f;

        TaxiDriver.dummy = ((FCVHEAD *) gAnimList[MotTbl[index]].pHead)->numFrames + 120;
        break;
    case 1:
        TaxiDriver.pHndL = LHndTbl[index];
        TaxiDriver.pHndR = RHndTbl[index];
        SetupIp(MotTbl[index], 0.0f);
        TaxiDriver.IpBase = 15.0f;
        break;
    }
}

/*
================
addrIrritating

The driver answers an impatient passenger. ParamB is 1 when the passenger gives up and jumps out
================
*/
static void addrIrritating(int Mode)
{
    Uint32 AoriTbl[2] = { 75, 102 };
    EXHAND *AoriLHndTbl[2] = { LRHND_PA, LRHND_PA };
    EXHAND *AoriRHndTbl[2] = { LRHND_PA, LRHND_GU };

    EXHAND *AoriOutLHndTbl[1] = { LRHND_PA };              // our name
    EXHAND *AoriOutRHndTbl[1] = { RHND_D_surprise_A_r };   // our name
    int index = extRand();

    TaxiDriver.Mode = TaxiDriver.ParamB;

    switch (TaxiDriver.Mode) {
    case 0:
        index %= sizeof(AoriTbl) / sizeof(AoriTbl[0]);

        TaxiDriver.pHndL = AoriLHndTbl[index];
        TaxiDriver.pHndR = AoriRHndTbl[index];
        SetupIp(AoriTbl[index], 0.0f);
        TaxiDriver.IpBase = 15.0f;
        break;
    case 1:
        index %= sizeof(AoriOutLHndTbl) / sizeof(AoriOutLHndTbl[0]);

        TaxiDriver.pHndL = AoriOutLHndTbl[index];
        TaxiDriver.pHndR = AoriOutRHndTbl[index];
        SetupIp(94, 0.0f);
        TaxiDriver.IpBase = 15.0f;
        break;
    }
}

/*
================
addrChoin

The driver joins in when the passenger cheers a grade 3 stunt
================
*/
static void addrChoin(int Mode)
{
    TaxiDriver.pHndL = LHND_D_default;
    TaxiDriver.pHndR = RHND_D_default;
    SetupIp(28, 0.0f);
    TaxiDriver.IpBase = 15.0f;
}

/*
================
addrKlaxon

The driver reaches for the horn. The motion starts at frame 14
================
*/
static void addrKlaxon(int Mode)
{
    TaxiDriver.pHndL = LHND_D_default;
    TaxiDriver.pHndR = RHND_D_default;
    SetupIp(78, 14.0f);
    TaxiDriver.IpBase = 2.0f;
}

/*
================
addrOmakeDefault

Chooses the rider's pedaling motion for the speed of the bicycle
================
*/
static void addrOmakeDefault(int Mode)
{
    Uint32 *AddrTbl[3] = { FCV_BYD_slow, FCV_BYD_fast, FCV_BYD_vfast };

    TaxiDriver.pHndL = LRHND_GU;
    TaxiDriver.pHndR = LRHND_GU;
    SetupIp((Uint32) AddrTbl[Mode], 0.0f);
    TaxiDriver.IpBase = 15.0f;
}

/*
================
addrOmakeBack

Sets the rider's pose for backing up on the bicycle
================
*/
static void addrOmakeBack(int Mode)
{
    TaxiDriver.pHndL = LRHND_GU;
    TaxiDriver.pHndR = LRHND_GU;
    SetupIp((Uint32) FCV_BYD_back, 0.0f);
    TaxiDriver.IpBase = 15.0f;
}

/*
================
addrOmakeStop

The rider rests on the bicycle while a passenger gets on or off
================
*/
static void addrOmakeStop(int Mode)
{
    TaxiDriver.pHndL = LRHND_GU;
    TaxiDriver.pHndR = LRHND_GU;
    SetupIp((Uint32) FCV_BYD_tired, 0.0f);
    TaxiDriver.IpBase = 15.0f;
}

/*
================
addrOmakeStart

Starts the rider's opening motion on the bicycle
================
*/
static void addrOmakeStart(int Mode)
{
    TaxiDriver.pHndL = LHND_BYD_start;
    TaxiDriver.pHndR = RHND_BYD_start;
    SetupIp((Uint32) FCV_BYD_start, 0.0f);
    TaxiDriver.IpBase = 15.0f;
}

/*
================
SetupIp

Saves the pose to blend into and reuses it when the motion and frame are unchanged.
For the bicycle, addr points directly to the motion. For the taxi it indexes gAnimList
================
*/
static void SetupIp(Uint32 addr, float frm)
{
    if (TaxiDriver.IpAddr != addr || TaxiDriver.IpFrm != frm) {
        TaxiDriver.IpAddr = addr;
        TaxiDriver.IpFrm = frm;

        if (TaxiDriver.isOmakeMode) {
            FcvStoreBuffer(addr, frm, &TaxiDriver.IpMotBuff);
        } else {
            FcvStoreBuffer(gAnimList[addr].pHead, frm, &TaxiDriver.IpMotBuff);
        }
    }
}

/*
================
Drv_Execute

Advances the driver's action by one frame and draws the driver.
Traces the taxi's path so people in its way can jump clear
================
*/
void Drv_Execute(void)
{
    void *actFunc[19] = {
        actDefault,
        actBackDrive,
        actGeton,
        actDirection,
        actGetoff,
        actPickUp,
        actStart,
        actIrritating,
        actChoin,
        actKlaxon,

        actOmakeDefault,
        actOmakeBack,
        actOmakeStop,
        actOmakeDefault,
        actOmakeStop,
        actOmakeDefault,
        actOmakeStart,
        actOmakeDefault,
        actOmakeDefault
    };
    void (*func)();

    if (!TaxiDriver.isOmakeMode) {
        func = actFunc[TaxiDriver.ActType];
    } else {
        func = actFunc[TaxiDriver.ActType + 10];
    }
    (*func)();

    PutDriver();
    CreateHitDetectBuffer();
}

/*
================
actDefault

The driver's hands follow the wheel. Reaching for the horn takes priority over turning to look back in reverse
================
*/
static void actDefault(void)
{
    TaxiDriver.canNext = 1;

    if (TaxiDriver.isIp) {
        Interpolate();
    } else {
        TaxiDriver.Frm = GetSteer();
        FcvStoreBuffer(gAnimList[TaxiDriver.Addr].pHead, TaxiDriver.Frm, &TaxiDriver.MotBuff);
    }

    if (Car_Data[0].gear == 0 && Car_Data[0].speed < 0.1f) {
        Drv_StartAction(DRV_BACK_DRIVE, 0, 0);
    }

    if (TaxiSW[0].View_On) {
        Drv_StartAction(DRV_KLAXON, 0, 0);
        TaxiDriver.Frm = 14.0f;
    }
}

/*
================
GetSteer

Returns the frame that puts the driver's hands at the wheel's angle. Frame 20 is straight ahead
================
*/
static float GetSteer(void)
{
    float frm;

    frm = 20.0f - Car_Data[0].steer * 0.005824112f;
    if (frm > 38.9f) {
        frm = 38.9f;
    } else if (frm < 0.1f) {
        frm = 0.1f;
    }

    return frm;
}

/*
================
actBackDrive

The driver looks back while steering. After a shift out of reverse, the driver faces forward once the taxi has nearly stopped backing up
================
*/
static void actBackDrive(void)
{
    TaxiDriver.canNext = 1;

    if (TaxiDriver.isIp) {
        Interpolate();
    } else {
        TaxiDriver.Frm = GetBackSteer();
        FcvStoreBuffer(gAnimList[TaxiDriver.Addr].pHead, TaxiDriver.Frm, &TaxiDriver.MotBuff);
    }

    if (Car_Data[0].gear != 0 && Car_Data[0].speed > -0.1f) {
        Drv_StartAction(DRV_DEFAULT, 0, 0);
    }
}

/*
================
GetBackSteer

Returns the steering frame for reverse. The wheel is straight at frame zero, so negative frames wrap to the end of the motion
================
*/
static float GetBackSteer(void)
{
    float frm;

    frm = Car_Data[0].steer * -0.005824112f;
    if (frm < -20.0f) {
        frm = -20.0f;
    } else if (frm > 20.0f) {
        frm = 20.0f;
    }
    if (frm < 0.0f) {
        frm += 60.0f;
    }

    return frm;
}

/*
================
actGeton

The driver beckons to the passenger in ParamA, watches them approach and asks where to go.
Once the passenger sits down, the driver turns back to the wheel
================
*/
static void actGeton(void)
{
    PASSENGER *pPsg = (PASSENGER *) TaxiDriver.ParamA;
    NLvector dir;                                           // never used

    if (TaxiDriver.isIp) {
        Interpolate();
    } else {
        switch (TaxiDriver.Mode) {
        case 0:
            ExchangeParts();
            FcvStoreBuffer(gAnimList[TaxiDriver.Addr].pHead, TaxiDriver.Frm, &TaxiDriver.MotBuff);
            TaxiDriver.Frm += 1.0f;

            if (TaxiDriver.Frm >= TaxiDriver.ParamB) {
                TaxiDriver.Mode++;
                addrGeton(TaxiDriver.Mode);
            }
            break;
        case 1:
            TaxiDriver.Frm = GetGetonHomingFrame(pPsg);
            ExchangeParts();
            FcvStoreBuffer(gAnimList[TaxiDriver.Addr].pHead, TaxiDriver.Frm, &TaxiDriver.MotBuff);

            if (pPsg->Mode == 2) {
                TaxiDriver.Mode++;
                addrGeton(TaxiDriver.Mode);
            }
            break;
        case 2:
            ExchangeParts();
            FcvStoreBuffer(gAnimList[TaxiDriver.Addr].pHead, TaxiDriver.Frm, &TaxiDriver.MotBuff);
            TaxiDriver.Frm += 1.5f;

            if (TaxiDriver.Frm >= ((FCVHEAD *) gAnimList[TaxiDriver.Addr].pHead)->numFrames - 1) {
                TaxiDriver.Frm = ((FCVHEAD *) gAnimList[TaxiDriver.Addr].pHead)->numFrames - 2;
            }
            if (pPsg->ActType == PSG_SIT) {
                TaxiDriver.Mode++;
                addrGeton(TaxiDriver.Mode);
            }
            break;
        case 3:
            ExchangeParts();
            FcvStoreBuffer(gAnimList[TaxiDriver.Addr].pHead, TaxiDriver.Frm, &TaxiDriver.MotBuff);
            TaxiDriver.Frm += 1.0f;
            if (TaxiDriver.Frm >= ((FCVHEAD *) gAnimList[TaxiDriver.Addr].pHead)->numFrames - 1) {
                Drv_StartAction(DRV_DEFAULT, 0, 0);
            }
            break;
        }
    }
}

/*
================
GetGetonHomingFrame

Returns the frame that turns the driver towards the approaching passenger.
The left and right motions cover different angles
================
*/
static float GetGetonHomingFrame(PASSENGER *pPsg)
{
    NLvector dir;
    Sint32 ang;
    float ipX;
    float ipZ;
    float Frm;

    nlSubVector3op(&dir, &pPsg->pos, &TaxiDriver.pos);
    dir.y = 0.0f;
    nlUnitVector(&dir);
    ipX = nlInnerProduct(&rinAxCarX, &dir);
    ipZ = nlInnerProduct(&rinAxCarZ, &dir);
    ang = nlArcTan2(nlAbs(ipX), ipZ);

    if (TaxiDriver.isLeft) {
        Frm = (float) (((FCVHEAD *) gAnimList[TaxiDriver.Addr].pHead)->numFrames - 1) * ang / 15045.0f;
    } else {
        Frm = (float) (((FCVHEAD *) gAnimList[TaxiDriver.Addr].pHead)->numFrames - 1) * ang / 11686.0f;
    }

    if (Frm < 0.0f) {
        Frm = 0.0f;
    } else if (Frm >= ((FCVHEAD *) gAnimList[TaxiDriver.Addr].pHead)->numFrames - 1.0f) {
        Frm = ((FCVHEAD *) gAnimList[TaxiDriver.Addr].pHead)->numFrames - 2.0f;
    }

    return Frm;
}

/*
================
actDirection

The driver acknowledges the passenger's directions and turns back to the wheel
================
*/
static void actDirection(void)
{
    if (TaxiDriver.isIp) {
        Interpolate();
    } else {
        ExchangeParts();
        FcvStoreBuffer(gAnimList[TaxiDriver.Addr].pHead, TaxiDriver.Frm, &TaxiDriver.MotBuff);
        TaxiDriver.Frm += 1.0f;
        if (TaxiDriver.Frm >= ((FCVHEAD *) gAnimList[TaxiDriver.Addr].pHead)->numFrames - 1) {
            Drv_StartAction(DRV_DEFAULT, 0, 0);
        }
    }
}

/*
================
actGetoff

The driver watches the passenger get out and waits to answer their parting gesture.
Passengers who head straight home need no reply
================
*/
static void actGetoff(void)
{
    PASSENGER *pPsg = (PASSENGER *) TaxiDriver.ParamA;

    switch (TaxiDriver.Mode) {
    case 0:
        if (TaxiDriver.isIp) {
            Interpolate();
        } else {
            ExchangeParts();
            FcvStoreBuffer(gAnimList[TaxiDriver.Addr].pHead, TaxiDriver.Frm, &TaxiDriver.MotBuff);
            TaxiDriver.Frm += 1.0f;

            // The driver can cut either FCV_D_fault motion short at frame 60
            if (TaxiDriver.Frm >= ((FCVHEAD *) gAnimList[TaxiDriver.Addr].pHead)->numFrames - 1
                    || ((TaxiDriver.Addr == 73 || TaxiDriver.Addr == 74) && TaxiDriver.Frm >= 60.0f)) {
                switch (pPsg->Addr) {
                // FCV_PI_outGJ motions skip the roadside gesture
                case 179:
                case 180:
                case 181:
                case 182:
                case 183:
                case 184:
                case 185:
                case 186:
                    Drv_StartAction(DRV_DEFAULT, 0, 0);
                    TaxiDriver.canNext = 1;
                    break;
                default:
                    TaxiDriver.Frm = ((FCVHEAD *) gAnimList[TaxiDriver.Addr].pHead)->numFrames - 2;
                    if (pPsg->Mode == 1) {
                        TaxiDriver.Mode++;
                        addrGetoff(TaxiDriver.Mode);
                    }
                    break;
                }
            }
        }
        break;
    case 1:
        ExchangeParts();
        FcvStoreBuffer(gAnimList[TaxiDriver.Addr].pHead, TaxiDriver.Frm, &TaxiDriver.MotBuff);
        TaxiDriver.Frm += 1.0f;

        if (TaxiDriver.Frm >= ((FCVHEAD *) gAnimList[TaxiDriver.Addr].pHead)->numFrames - 1) {
            Drv_StartAction(DRV_DEFAULT, 0, 0);
        }
        break;
    }
}

/*
================
actPickUp

The driver looks around for a fare, then returns to the wheel
================
*/
static void actPickUp(void)
{
    if (TaxiDriver.isIp) {
        Interpolate();
    } else {
        ExchangeParts();
        FcvStoreBuffer(gAnimList[TaxiDriver.Addr].pHead, TaxiDriver.Frm, &TaxiDriver.MotBuff);
        TaxiDriver.Frm += 1.0f;
        if (TaxiDriver.Frm >= ((FCVHEAD *) gAnimList[TaxiDriver.Addr].pHead)->numFrames - 1) {
            Drv_StartAction(DRV_DEFAULT, 0, 0);
        }
    }
}

/*
================
actStart

Times the driver's opening gesture to the countdown in ParamB.
The countdown runs even while the driver moves into position
================
*/
static void actStart(void)
{
    if (TaxiDriver.isIp) {
        Interpolate();
    } else {
        ExchangeParts();
        FcvStoreBuffer(gAnimList[TaxiDriver.Addr].pHead, TaxiDriver.Frm, &TaxiDriver.MotBuff);
        switch (TaxiDriver.Mode) {
        case 0:
            if (TaxiDriver.ParamB <= TaxiDriver.dummy) {
                TaxiDriver.dummy = 0;
                TaxiDriver.Mode++;
                addrStart(TaxiDriver.Mode);
                TaxiDriver.isIp = 1;
                TaxiDriver.IpCnt = 0.0f;
                TaxiDriver.IpBase = 15.0f;
            }
            break;
        case 1:
            TaxiDriver.Frm += 1.0f;
            if (TaxiDriver.Frm >= ((FCVHEAD *) gAnimList[TaxiDriver.Addr].pHead)->numFrames - 1) {
                Drv_StartAction(DRV_DEFAULT, 0, 0);
            }
            break;
        }
    }

    TaxiDriver.ParamB--;
}

/*
================
actIrritating

The driver reacts when a passenger complains or jumps out, then resumes steering
================
*/
static void actIrritating(void)
{
    if (TaxiDriver.isIp) {
        Interpolate();
    } else {
        ExchangeParts();
        FcvStoreBuffer(gAnimList[TaxiDriver.Addr].pHead, TaxiDriver.Frm, &TaxiDriver.MotBuff);
        TaxiDriver.Frm += 1.0f;
        if (TaxiDriver.Frm >= ((FCVHEAD *) gAnimList[TaxiDriver.Addr].pHead)->numFrames - 1) {
            Drv_StartAction(DRV_DEFAULT, 0, 0);
        }
    }
}

/*
================
actChoin

The driver celebrates a grade 3 stunt with the passenger before returning to the wheel
================
*/
static void actChoin(void)
{
    if (TaxiDriver.isIp) {
        Interpolate();
    } else {
        ExchangeParts();
        FcvStoreBuffer(gAnimList[TaxiDriver.Addr].pHead, TaxiDriver.Frm, &TaxiDriver.MotBuff);
        TaxiDriver.Frm += 1.0f;
        if (TaxiDriver.Frm >= ((FCVHEAD *) gAnimList[TaxiDriver.Addr].pHead)->numFrames - 1) {
            Drv_StartAction(DRV_DEFAULT, 0, 0);
        }
    }
}

/*
================
actKlaxon

The driver sounds the horn at frame 22. Another press restarts the motion at frame 14
================
*/
static void actKlaxon(void)
{
    if (TaxiDriver.isIp) {
        Interpolate();
    } else {
        ExchangeParts();
        FcvStoreBuffer(gAnimList[TaxiDriver.Addr].pHead, TaxiDriver.Frm, &TaxiDriver.MotBuff);
        TaxiDriver.Frm += 1.0f;
        if (TaxiDriver.Frm >= ((FCVHEAD *) gAnimList[TaxiDriver.Addr].pHead)->numFrames - 1) {
            if (Car_Data[0].gear != 0) {
                Drv_StartAction(DRV_DEFAULT, 0, 0);
            } else {
                Drv_StartAction(DRV_BACK_DRIVE, 0, 0);
            }
        }
    }

    if (TaxiSW[0].View_On) {
        Drv_StartAction(DRV_KLAXON, 0, 0);
        TaxiDriver.Frm = 14.0f;
    }

    if (TaxiDriver.Frm == 22.0f) {
        if (TaxiDriver.ManType == 1 || TaxiDriver.ManType == 3) {
            Sound_Request(0x100000C, 0);
        } else {
            Sound_Request(0x100000B, 0);
        }
    }
}

/*
================
actOmakeDefault

Advances the pedals with the bicycle's speed and saves the point in the stroke for the next motion.
The horn button rings the bicycle bell
================
*/
static void actOmakeDefault(void)
{
    float frm;

    TaxiDriver.canNext = 1;

    if (TaxiDriver.isIp) {
        Interpolate();
    } else {
        FcvStoreBuffer(TaxiDriver.Addr, TaxiDriver.Frm, &TaxiDriver.MotBuff);
        TaxiDriver.Frm += GetOmakeFramerate();
        if (TaxiDriver.Frm >= ((FCVHEAD *) TaxiDriver.Addr)->numFrames - 1) {
            TaxiDriver.Frm = 0.0f;
        }

        switch (TaxiDriver.Mode) {
        case 0:
            if (rinSpeedCar > 0.1f && rinSpeedCar < 1.5f) {
                frm = TaxiDriver.Frm;
                TaxiDriver.Mode = 1;
                addrOmakeDefault(TaxiDriver.Mode);
                TaxiDriver.IpFrm = frm;
            }

            if (rinSpeedCar > 6.0f) {
                frm = TaxiDriver.Frm;
                TaxiDriver.Mode = 2;
                addrOmakeDefault(TaxiDriver.Mode);
                TaxiDriver.IpFrm = frm;
            }
            break;
        case 1:
            if (rinSpeedCar > 2.0f) {
                frm = TaxiDriver.Frm;
                TaxiDriver.Mode = 0;
                addrOmakeDefault(TaxiDriver.Mode);
                TaxiDriver.IpFrm = frm;
            }
            break;
        case 2:
            if (rinSpeedCar < 7.0f) {
                frm = TaxiDriver.Frm;
                TaxiDriver.Mode = 0;
                addrOmakeDefault(TaxiDriver.Mode);
                TaxiDriver.IpFrm = frm;
            }
            break;
        }
    }

    if (Car_Data[0].gear == 0 && Car_Data[0].speed < 0.1f) {
        Drv_StartAction(DRV_BACK_DRIVE, 0, 0);
    }

    if (TaxiSW[0].View_On) {
        Sound_Request(0x1000035, 0);
    }
}

/*
================
GetOmakeFramerate

Returns one frame of pedaling motion for every four units the bicycle travels, up to 2.5 frames per update
================
*/
static float GetOmakeFramerate(void)
{
    float Speed;

    if (rinSpeedCar > 10.0f) {
        Speed = 10.0f;
    } else if (rinSpeedCar < 0.0f) {
        Speed = 0.0f;
    } else {
        Speed = rinSpeedCar;
    }

    return Speed * 0.25f;
}

/*
================
actOmakeBack

The rider pedals backwards until the player shifts out of reverse and the bicycle has almost stopped backing up
================
*/
static void actOmakeBack(void)
{
    TaxiDriver.canNext = 1;

    if (TaxiDriver.isIp) {
        Interpolate();
    } else {
        FcvStoreBuffer(TaxiDriver.Addr, TaxiDriver.Frm, &TaxiDriver.MotBuff);
        TaxiDriver.Frm += GetOmakeFramerate();
        if (TaxiDriver.Frm >= ((FCVHEAD *) TaxiDriver.Addr)->numFrames - 1) {
            TaxiDriver.Frm = 0.0f;
        }
    }

    if (Car_Data[0].gear != 0 && Car_Data[0].speed > -0.1f) {
        Drv_StartAction(DRV_DEFAULT, 0, 0);
    }
}

/*
================
actOmakeStop

The rider rests until the passenger signals that the bicycle can move again
================
*/
static void actOmakeStop(void)
{
    TaxiDriver.canNext = 1;

    if (TaxiDriver.isIp) {
        Interpolate();
    } else {
        FcvStoreBuffer(TaxiDriver.Addr, TaxiDriver.Frm, &TaxiDriver.MotBuff);
        TaxiDriver.Frm += 1.0f;
        if (TaxiDriver.Frm >= ((FCVHEAD *) TaxiDriver.Addr)->numFrames - 1) {
            TaxiDriver.Frm = 0.0f;
        }

        if ((TaxiDriver.ActType == DRV_GETON && !(PsgFlag & 1))
                || (TaxiDriver.ActType == DRV_GETOFF && !(PsgFlag & 2))) {
            Drv_StartAction(DRV_DEFAULT, 0, 0);
        }
    }
}

/*
================
actOmakeStart

The rider finishes the opening gesture before starting to pedal
================
*/
static void actOmakeStart(void)
{
    if (TaxiDriver.isIp) {
        Interpolate();
    } else {
        ExchangeParts();
        FcvStoreBuffer(TaxiDriver.Addr, TaxiDriver.Frm, &TaxiDriver.MotBuff);
        TaxiDriver.Frm += 1.0f;
        if (TaxiDriver.Frm >= ((FCVHEAD *) TaxiDriver.Addr)->numFrames - 1) {
            Drv_StartAction(DRV_DEFAULT, 0, 0);
        }
    }
}

/*
================
CanGetonLeft

Returns 1 if the driver should look left and 0 for right. pDir points from the driver to the passenger.
The driver looks to the other side if there is no ground or if the left approach is blocked
================
*/
static int CanGetonLeft(PASSENGER *pPsg, NLvector *pDir)
{
    NLvector posOnL = { 15.0f, 7.5f, -7.5f };
    NLvector posOnR = { -15.0f, 7.5f, -7.5f };
    NLvector dir;
    int result = 0;

    nlPushMatrix(&Car_Data[0].body_mat);
    nlCalcPoint(&posOnL, &posOnL);
    nlCalcPoint(&posOnR, &posOnR);
    if (nlInnerProduct(pDir, &rinAxCarX) >= 0.0f) {
        result = 1;
    }

    if (result == 1) {
        if (GetCollision2D(&posOnL, 0.0f)->surface == COL_SFC_NONE) {
            result = !result;
        } else {
            nlScaleVector(&dir, &rinAxCarX, 20.0f);
            if (GetCollisionFirst(&posOnL, &dir, 0.0f)->surface != COL_SFC_NONE) {
                result = !result;
            }
        }
    } else {
        if (GetCollision2D(&posOnR, 0.0f)->surface == COL_SFC_NONE) {
            result = !result;
        } else {
            nlScaleVector(&dir, &rinAxCarX, -20.0f);
            // An obstacle on the right does not change the driver's choice
            GetCollisionFirst(&posOnR, &dir, 0.0f);
        }
    }

    nlPopMatrix(1);
    return result;
}

/*
================
Interpolate

Blends the driver's pose towards the next motion for one frame.
The driver takes up the new motion at IpFrm when the blend ends
================
*/
static void Interpolate(void)
{
    float ratio;                                            // our name

    if (TaxiDriver.IpBase == 0.0f) {
        TaxiDriver.isIp = 0;
        return;
    }

    ratio = TaxiDriver.IpCnt / TaxiDriver.IpBase;
    FcvInterpolateBuffer(&TaxiDriver.MotBuff, &TaxiDriver.IpMotBuff, ratio);

    TaxiDriver.IpCnt += 1.0f;
    if (TaxiDriver.IpCnt == TaxiDriver.IpBase) {
        TaxiDriver.isIp = 0;
        TaxiDriver.Addr = TaxiDriver.IpAddr;
        TaxiDriver.Frm = TaxiDriver.IpFrm;
    }
}

/*
================
PutDriver

Keeps the taxi's recent motion for the jolts that the driver and passengers feel.
Draws the driver in the seat and, on the bicycle, turns the pedals with the rider's feet
================
*/
static void PutDriver(void)
{
    // The seats in the four cars: the passengers' places (PsgOfsPos in rin_Passenger.c) with 1.272 taken off z
    NLvector posDrv[12] = {
        { 4.36f, 0.0f, 0.26f - 1.272f },
        { 4.36f, 0.0f, 1.15f - 1.272f },
        { 4.36f, 0.0f, -0.4f - 1.272f },
        { 4.36f, 1.21f, 2.0f - 1.272f }
    };
    NLvector vec;                                           // never used

    rinPosCar[5] = rinPosCar[4];
    rinPosCar[4] = rinPosCar[3];
    rinPosCar[3] = rinPosCar[2];
    rinPosCar[2] = rinPosCar[1];
    rinPosCar[1] = rinPosCar[0];
    rinPosCar[0] = Car_Data[0].pd.pos;

    rinVecCar[4] = rinVecCar[3];
    rinVecCar[3] = rinVecCar[2];
    rinVecCar[2] = rinVecCar[1];
    rinVecCar[1] = rinVecCar[0];
    nlSubVector3op(&rinVecCar[0], &rinPosCar[0], &rinPosCar[1]);
    rinSpeedCar = nlScalor(&rinVecCar[0]);

    rinAccCar[3] = rinAccCar[2];
    rinAccCar[2] = rinAccCar[1];
    rinAccCar[1] = rinAccCar[0];
    nlSubVector3op(&rinAccCar[0], &rinVecCar[0], &rinVecCar[1]);

    nlPushMatrix(&Car_Data[0].body_mat);
    nlCalcVector(&vecAxisX, &rinAxCarX);
    nlCalcVector(&vecAxisY, &rinAxCarY);
    nlCalcVector(&vecAxisZ, &rinAxCarZ);

    nlTranslateV(&posDrv[CarType]);
    nlRotateAY(0x8000);
    switch (TaxiDriver.ActType) {
    case DRV_GETON:
    case DRV_GETOFF:
        FcvPlayBuffer(&TaxiDriver.MotBuff, TaxiDriver.ManType);
        break;
    default:
        if (TaxiDriver.isIp) {
            FcvPlayBuffer(&TaxiDriver.MotBuff, TaxiDriver.ManType);
        } else {
            PutDriver_Jolt();
        }
        break;
    }

    nlGetTranslate(&TaxiDriver.pos);

    if (TaxiDriver.isOmakeMode) {
        Sint32 angCrank;

        nlTranslate(0.0f, 3.5f, -3.26f);

        // One turn of the crank takes 60 frames of the pedaling motion
        if (TaxiDriver.Addr == (Uint32) FCV_BYD_slow
                || TaxiDriver.Addr == (Uint32) FCV_BYD_fast
                || TaxiDriver.Addr == (Uint32) FCV_BYD_vfast) {
            angCrank = 0x8000 - (Sint32) (TaxiDriver.Frm * (65535.0f / 60.0f));
        } else if (TaxiDriver.Addr == (Uint32) FCV_BYD_back) {
            angCrank = (Sint32) (TaxiDriver.Frm * (65535.0f / 60.0f)) - 0x8000;
        } else if (TaxiDriver.Addr == (Uint32) FCV_BYD_tired) {
            angCrank = 0x8000;
        } else {
            angCrank = 0;
        }

        nlRotateAX(angCrank);
        nlObjPutUseViewMatrix((int *) 19);                  // CZ_CHARI_clunk.shp

        nlPushMatrix(NULL);
        nlTranslate(-2.3f, -2.3f, 0.0f);
        if (TaxiDriver.Addr != (Uint32) FCV_BYD_start) {
            nlRotateAX(TaxiDriver.MotBuff.rot[9].x - angCrank);
        }
        nlObjPutUseViewMatrix((int *) 20);                  // CZ_CHARI_pedalL.shp

        nlGetPushedMatrix(NULL);
        nlTranslate(2.3f, 2.3f, 0.0f);
        if (TaxiDriver.Addr != (Uint32) FCV_BYD_start) {
            nlRotateAX(TaxiDriver.MotBuff.rot[11].x - angCrank);
        }
        nlObjPutUseViewMatrix((int *) 21);                  // CZ_CHARI_pedalR.shp
        nlPopMatrix(1);
    }
    nlPopMatrix(1);
}

/*
================
PutDriver_Jolt

Draws the driver bouncing in the seat and leaning as the taxi turns, speeds up or brakes.
JoltD carries the motion from one frame to the next
================
*/
static void PutDriver_Jolt(void)
{
    NLvector vecVel;
    float ElsCef;
    float ElsCefM;
    float DmpCef;
    float fDelta;
    Sint32 delta;

    vecVel.x = nlInnerProduct(&rinAccCar[0], &rinAxCarX);
    vecVel.y = nlInnerProduct(&rinAccCar[0], &rinAxCarY);
    vecVel.z = nlInnerProduct(&rinAccCar[0], &rinAxCarZ);

    vecVel.x *= 0.25f;
    vecVel.y *= 0.5f;
    vecVel.z *= 0.5f;

    if (vecVel.x > 1.0f) {
        vecVel.x = 1.0f;
    } else if (vecVel.x < -1.0f) {
        vecVel.x = -1.0f;
    }
    if (vecVel.y > 1.0f) {
        vecVel.y = 1.0f;
    } else if (vecVel.y < -1.0f) {
        vecVel.y = -1.0f;
    }
    if (vecVel.z > 1.0f) {
        vecVel.z = 1.0f;
    } else if (vecVel.z < -1.0f) {
        vecVel.z = -1.0f;
    }

    if (TaxiDriver.isOmakeMode) {
        FcvStoreBuffer(TaxiDriver.Addr, TaxiDriver.Frm, &FcvJoltD);
    } else {
        FcvStoreBuffer(gAnimList[TaxiDriver.Addr].pHead, TaxiDriver.Frm, &FcvJoltD);
    }

    // The seat pushes back harder when the driver sinks into it
    ElsCef = 0.85f;
    ElsCefM = 7.0f;
    DmpCef = 0.8f;
    fDelta = FcvJoltD.tns[0].y - TaxiDriver.MotBuff.tns[0].y;

    if (fDelta > -0.5f && fDelta < 0.5f) {
        JoltD.velRootTnsY += vecVel.y * 0.5f;
    }
    if (fDelta >= 0.0f) {
        JoltD.velRootTnsY -= fDelta * ElsCef / 65.0f;
    } else {
        JoltD.velRootTnsY -= fDelta * ElsCefM / 65.0f;
    }
    JoltD.velRootTnsY *= DmpCef;

    if (JoltD.velRootTnsY > 5.0f) {
        JoltD.velRootTnsY = 5.0f;
    } else if (JoltD.velRootTnsY < -1.0f) {
        JoltD.velRootTnsY = -1.0f;
    }
    FcvJoltD.tns[0].y += JoltD.velRootTnsY;

    // The hips can tilt 20 degrees either way
    ElsCef = 0.5f;
    DmpCef = 0.85f;
    delta = FcvJoltD.rot[0].z - TaxiDriver.MotBuff.rot[0].z;

    JoltD.velRootRotZ -= (Sint32) (vecVel.x * 2730.0f);
    JoltD.velRootRotZ -= (Sint32) (delta * ElsCef / 65.0f);
    JoltD.velRootRotZ *= DmpCef;

    FcvJoltD.rot[0].z += JoltD.velRootRotZ;
    if (FcvJoltD.rot[0].z > 3641) {
        FcvJoltD.rot[0].z = 3641;
    } else if (FcvJoltD.rot[0].z < -3641) {
        FcvJoltD.rot[0].z = -3641;
    }

    // The chest leans to the side independently of the hips
    ElsCef = 3.0f;
    DmpCef = 0.8f;
    delta = FcvJoltD.rot[1].y - TaxiDriver.MotBuff.rot[1].y;

    JoltD.velMuneRotY -= (Sint32) (vecVel.x * 2730.0f);
    JoltD.velMuneRotY -= (Sint32) (delta * ElsCef / 15.0f);
    JoltD.velMuneRotY *= DmpCef;

    FcvJoltD.rot[1].y += JoltD.velMuneRotY;
    if (FcvJoltD.rot[1].y > 3641) {
        FcvJoltD.rot[1].y = 3641;
    } else if (FcvJoltD.rot[1].y < -3641) {
        FcvJoltD.rot[1].y = -3641;
    }

    // The chest tips forward and back between 45 and 110 degrees
    ElsCef = 0.6f;
    DmpCef = 0.95f;
    delta = FcvJoltD.rot[1].z - TaxiDriver.MotBuff.rot[1].z;

    JoltD.velMuneRotZ += (Sint32) (vecVel.z * 2730.0f);
    JoltD.velMuneRotZ -= (Sint32) (delta * ElsCef / 15.0f);
    JoltD.velMuneRotZ *= DmpCef;

    FcvJoltD.rot[1].z += JoltD.velMuneRotZ;
    if (FcvJoltD.rot[1].z > 20025) {
        FcvJoltD.rot[1].z = 20025;
    } else if (FcvJoltD.rot[1].z < 8192) {
        FcvJoltD.rot[1].z = 8192;
    }

    FcvPlayBuffer(&FcvJoltD, TaxiDriver.ManType);
}

/*
================
ExchangeParts

Chooses the driver's left and right hands for the current gesture.
Each hand keeps its shape through the last frame of its entry
================
*/
static void ExchangeParts(void)
{
    float frm;
    float numfrm;

    frm = TaxiDriver.Frm;

    if (TaxiDriver.isOmakeMode) {
        numfrm = (float) ((FCVHEAD *) TaxiDriver.Addr)->numFrames;
    } else {
        numfrm = (float) ((FCVHEAD *) gAnimList[TaxiDriver.Addr].pHead)->numFrames;
    }

    frm -= nlFloor(frm / numfrm) * numfrm;

    if (frm > TaxiDriver.pHndL->EndFrm) {
        TaxiDriver.pHndL++;
    }
    if (frm > TaxiDriver.pHndR->EndFrm) {
        TaxiDriver.pHndR++;
    }

    mptbl_All[TaxiDriver.ManType][2] = HandTbl_All[TaxiDriver.ManType][TaxiDriver.pHndL->Type * 2];
    mptbl_All[TaxiDriver.ManType][5] = HandTbl_All[TaxiDriver.ManType][TaxiDriver.pHndR->Type * 2 + 1];
}

/*
================
CreateHitDetectBuffer

Traces the taxi's likely path for the next 34 frames so people at the roadside can jump clear.
The prediction holds the smoothed acceleration constant
================
*/
static void CreateHitDetectBuffer(void)
{
    NLvector pos;
    NLvector vel;
    NLvector acc;
    NLvector vec;                                           // never used
    int i;                                                  // our name

    nlSubVector3op(&acc, &Car_Data[0].posd, &Car_Data[0].old_posd);
    nlGetAverageVector(&acc, &PrevAcc2, 0.5f, 0.5f, &acc);
    PrevAcc2 = acc;
    nlGetAverageVector(&acc, &PrevAcc, 0.5f, 0.5f, &acc);
    PrevAcc = acc;

    nlGetAverageVector(&Car_Data[0].posd, &Car_Data[0].old_posd, 0.5f, 0.5f, &vel);
    nlGetAverageVector(&vel, &PrevVel, 0.5f, 0.5f, &vel);
    PrevVel = vel;

    nlGetAverageVector(&Car_Data[0].pd.pos, &Car_Data[0].old_pd.pos, 0.5f, 0.5f, &pos);
    nlGetAverageVector(&pos, &PrevPos, 0.5f, 0.5f, &pos);
    PrevPos = pos;

    HitDetectCurve[0] = pos;
    for (i = 1; i < 35; i++) {
        nlAddVector3op(&HitDetectCurve[i], &HitDetectCurve[i - 1], &vel);
        nlAddVector(&vel, &acc);
    }
}

/*
================
Drv_PickSomeoneUp

The driver answers the pickup prompt only if more than ten seconds remain
================
*/
void Drv_PickSomeoneUp(void)
{
    if (GSystem.GameTime > 600) {
        Drv_StartAction(DRV_PICK_UP, 0, 0);
        Chat_PickSomeoneUp(NULL);
    }
}
