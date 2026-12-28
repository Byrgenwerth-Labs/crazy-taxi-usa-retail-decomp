// rin_KyaCamera.c -- the camera when a passenger gets in or out of the taxi

#include "common.h"
#include "nlvect.h"

void SetVRMode(int vr_mode);

static void On(void);
static void OnCamInit(void);
static void OnCamClose(void);
static void OnCamNear(void);
static void OnCamFar(void);
static void OnCamGeton(void);
static void Off(void);
static void OffCamInit(void);
static void OffCamGJ(void);
static void OffCamJA(void);
static void OffCamA(void);
static void OffCamB(void);
static void OffCamC(void);

static DRIVER *pDrv;
static PASSENGER *pPsg;
static int OrgVRMode;
static NLvector OrgCamPos;
static NLvector OrgCamTgt;
static AngleR OrgCamAng;
static float OrgProAng;
static int KyaCamCnt;
static int KyaCamMode;
static int KyaCamSubMode;
static NLvector CamTgt;

/*
================
KyaCamera_Start

Saves the driving view and starts the passenger camera. Use Type 0 for a pickup and 1 for a drop-off
================
*/
void KyaCamera_Start(PASSENGER *pPassenger, int Type)
{
    BackupCamera();

    if (Type == 0) {
        VR_mode = 10;
    } else {
        VR_mode = 11;
    }

    pDrv = &TaxiDriver;
    pPsg = pPassenger;

    KyaCamCnt = 0;
    KyaCamMode = 0;
    KyaCamSubMode = 0;
}

/*
================
KyaCamera

Shows one frame of the pickup or drop-off. Pass the same Type as in KyaCamera_Start
================
*/
void KyaCamera(int Type)
{
    void *KyaCameraFunc[2] = {
        On,
        Off
    };
    void (*func)();

    func = KyaCameraFunc[Type];
    (*func)();
}

/*
================
BackupCamera

Keeps one view for RestoreCamera. A second call replaces the saved view
================
*/
void BackupCamera(void)
{
    OrgVRMode = VR_mode;
    OrgCamPos = Cam_Pos;
    OrgCamTgt = Cam_Target;
    OrgCamAng = Cam_Angle;
}

/*
================
RestoreCamera

Returns to the driving view saved by BackupCamera
================
*/
void RestoreCamera(void)
{
    SetVRMode(OrgVRMode);
    SetCameraPos(&OrgCamPos, 0);
    SetCameraTarget(&OrgCamTgt, 0);
    SetCameraAngle(OrgCamAng.x, OrgCamAng.y, OrgCamAng.z, 0);
}

/*
================
On

Follows the passenger from the start of the pickup until they get in
================
*/
static void On(void)
{
    void *OnCamTbl[5] = {
        OnCamInit,
        OnCamClose,
        OnCamNear,
        OnCamFar,
        OnCamGeton
    };
    void (*func)();

    func = OnCamTbl[KyaCamMode];
    (*func)();
    KyaCamCnt++;
}

/*
================
OnCamInit

Chooses the pickup view by how far the passenger is from the driver at the start
================
*/
static void OnCamInit(void)
{
    float dist;                                             // our name

    KyaCamSubMode = 0;
    dist = nlLength(&pDrv->pos, &pPsg->pos);

    if (dist < 40.0f) {
        KyaCamMode = 1;
    } else if (dist < 80.0f) {
        KyaCamMode = 2;
    } else {
        KyaCamMode = 3;
    }
}

/*
================
OnCamClose

Raises the camera from the driving view to follow a passenger already close to the taxi
================
*/
static void OnCamClose(void)
{
    NLvector pos;
    NLvector dir;
    NLvector tgt;

    SetCameraMode(1);

    nlGetAverageVector(&OrgCamPos, &rinAxCarZ, 1.0f, 20.0f, &pos);
    nlGetAverageVector(&pos, &rinAxCarY, 1.0f, 10.0f, &pos);

    nlSubVector3op(&dir, &pos, &Cam_Pos);
    nlGetAverageVector(&Cam_Pos, &dir, 1.0f, 0.1f, &pos);
    SetCameraPos(&pos, 1);

    nlGetAverageVector(&pPsg->pos, &rinAxCarY, 1.0f, 10.0f, &tgt);

    nlSubVector3op(&dir, &tgt, &Cam_Target);
    nlGetAverageVector(&Cam_Target, &dir, 1.0f, 0.3f, &tgt);
    SetCameraTarget(&tgt, 1);

    if (pPsg->ActType == PSG_GETON && pPsg->Mode == 2) {
        KyaCamMode = 4;
    }
    if (!(PsgFlag & 1)) {
        RestoreCamera();
    }
}

/*
================
OnCamNear

Looks past the driver toward the approaching passenger, keeping both in view
================
*/
static void OnCamNear(void)
{
    NLvector dir;
    NLvector pos;
    NLvector tgt;
    float ip;

    SetCameraMode(1);

    nlSubVector3op(&dir, &pPsg->pos, &pDrv->pos);
    nlUnitVector(&dir);
    nlGetAverageVector(&pDrv->pos, &dir, 1.0f, -20.0f, &pos);

    ip = nlInnerProduct(&rinAxCarZ, &dir);
    if (ip > 0.0f) {
        ip = 0.0f;
    } else {
        ip = -ip;
    }

    nlGetAverageVector(&pos, &rinAxCarY, 1.0f, ip * 10.0f + 15.0f, &pos);

    nlSubVector3op(&dir, &pos, &Cam_Pos);
    nlGetAverageVector(&Cam_Pos, &dir, 1.0f, 0.3f, &pos);
    SetCameraPos(&pos, 1);

    nlGetAverageVector(&pDrv->pos, &pPsg->pos, 0.5f, 0.5f, &tgt);
    nlGetAverageVector(&tgt, &rinAxCarY, 1.0f, 10.0f, &tgt);

    nlSubVector3op(&dir, &tgt, &Cam_Target);
    nlGetAverageVector(&Cam_Target, &dir, 1.0f, 0.3f, &tgt);
    SetCameraTarget(&tgt, 1);

    if (pPsg->ActType == PSG_GETON && pPsg->Mode == 2) {
        KyaCamMode = 4;
    }
    if (!(PsgFlag & 1)) {
        RestoreCamera();
    }
}

/*
================
OnCamFar

Uses the same view as OnCamNear even for the longest run to the taxi
================
*/
static void OnCamFar(void)
{
    OnCamNear();
}

/*
================
OnCamGeton

Holds the view while the passenger turns at the door, then eases back to the driving view as they get in
================
*/
static void OnCamGeton(void)
{
    NLvector dir;
    NLvector pos;
    NLvector tgt;

    if (pPsg->isIp) {
        return;
    }

    SetCameraMode(1);

    nlSubVector3op(&dir, &OrgCamPos, &Cam_Pos);
    nlGetAverageVector(&Cam_Pos, &dir, 1.0f, 0.05f, &pos);
    SetCameraPos(&pos, 1);

    nlSubVector3op(&dir, &OrgCamTgt, &Cam_Target);
    nlGetAverageVector(&Cam_Target, &dir, 1.0f, 0.05f, &tgt);
    SetCameraTarget(&tgt, 1);

    if (!(PsgFlag & 1)) {
        RestoreCamera();
    }
}

/*
================
Off

Shows the passenger getting out. All shots count frames from the start of the drop-off
================
*/
static void Off(void)
{
    void *OffCamTbl[6] = {
        OffCamInit,
        OffCamGJ,
        OffCamJA,
        OffCamA,
        OffCamB,
        OffCamC
    };
    void (*func)();

    func = OffCamTbl[KyaCamMode];
    (*func)();
    KyaCamCnt++;
}

/*
================
OffCamInit

For the best rides, the way the passenger gets out selects one of three views. Both lower ratings use OffCamB
================
*/
static void OffCamInit(void)
{
    switch (pPsg->rankOff) {
    case 0:
        switch (pPsg->IpAddr) {
        case 179:                                           // FCV_PI_outGJ2, left and right
        case 180:
        case 181:                                           // FCV_PI_outGJ3
        case 182:
        case 183:                                           // FCV_PI_outGJ4
        case 184:
        case 185:                                           // FCV_PI_outGJ
        case 186:
            KyaCamMode = 1;
            break;
        case 187:                                           // FCV_PI_out_A
        case 188:
            KyaCamMode = 2;
            break;
        default:
            KyaCamMode = 3;
            break;
        }
        break;
    case 1:
        KyaCamMode = 4;
        break;
    case 2:
        KyaCamMode = 4;
        break;
    }
    KyaCamSubMode = 0;
}

/*
================
OffCamGJ

Circles the taxi for passengers who head straight home. The later shots depend on which side they get out on
================
*/
static void OffCamGJ(void)
{
    NLvector KnotPos[4] = {
        { -13.22f, 25.15f, 7.59f },
        { 17.07f, 8.37f, 34.6f },
        { 30.21f, 9.91f, 12.84f },
        { 0.0f, 9.31f, -30.98f }
    };
    NLvector KnotTgt[4] = {
        { 0.0f, 11.7f, -2.2f },
        { -8.47f, 9.28f, 8.54f },
        { 13.66f, 8.33f, -13.21f },
        { 14.11f, 6.8f, -0.7f }
    };
    NLvector pos;
    NLvector tgt;
    NLvector dir;
    NLvector vec0;
    NLvector vec1;

    SetCameraMode(1);

    switch (KyaCamSubMode) {
    case 0:
        nlPushMatrix(&Car_Data[0].body_mat);
        nlCalcPoint(&KnotPos[0], &pos);
        nlCalcPoint(&KnotTgt[0], &tgt);
        nlPopMatrix(1);
        SetCameraPos(&pos, 0);
        SetCameraTarget(&tgt, 0);
        KyaCamSubMode++;
        break;
    case 1:
        nlSubVector3op(&dir, &Cam_Pos, &Cam_Target);
        nlPushUnitMatrix();
        nlRotateAxe(&rinAxCarY, -0x330);
        nlCalcVector(&dir, &dir);
        nlPopMatrix(1);
        nlAddVector3op(&pos, &Cam_Target, &dir);
        pos.y -= 0.2f;
        SetCameraPos(&pos, 0);
        if (KyaCamCnt >= 80) {
            KyaCamSubMode++;
        }
        break;
    case 2:
        nlPushMatrix(&Car_Data[0].body_mat);

        pos.x = pPsg->isLeft ? KnotPos[1].x : -KnotPos[1].x;
        pos.y = KnotPos[1].y;
        pos.z = KnotPos[1].z;
        nlCalcPoint(&pos, &pos);
        SetCameraPos(&pos, 0);

        tgt.x = pPsg->isLeft ? KnotTgt[1].x : -KnotTgt[1].x;
        tgt.y = KnotTgt[1].y;
        tgt.z = KnotTgt[1].z;
        nlCalcPoint(&tgt, &tgt);
        SetCameraTarget(&tgt, 0);
        nlPopMatrix(1);
        KyaCamSubMode++;
        break;
    case 3:
        // Each frame covers a sixtieth of the distance between the two knots
        nlPushMatrix(&Car_Data[0].body_mat);

        pos.x = pPsg->isLeft ? KnotPos[1].x : -KnotPos[1].x;
        pos.y = KnotPos[1].y;
        pos.z = KnotPos[1].z;
        nlCalcPoint(&pos, &vec0);
        pos.x = pPsg->isLeft ? KnotPos[2].x : -KnotPos[2].x;
        pos.y = KnotPos[2].y;
        pos.z = KnotPos[2].z;
        nlCalcPoint(&pos, &vec1);
        nlSubVector(&vec1, &vec0);
        nlScaleVector(&dir, &vec1, 1.0f / 60.0f);
        nlAddVector3op(&pos, &Cam_Pos, &dir);
        SetCameraPos(&pos, 0);

        tgt.x = pPsg->isLeft ? KnotTgt[1].x : -KnotTgt[1].x;
        tgt.y = KnotTgt[1].y;
        tgt.z = KnotTgt[1].z;
        nlCalcPoint(&tgt, &vec0);
        tgt.x = pPsg->isLeft ? KnotTgt[2].x : -KnotTgt[2].x;
        tgt.y = KnotTgt[2].y;
        tgt.z = KnotTgt[2].z;
        nlCalcPoint(&tgt, &vec1);
        nlSubVector(&vec1, &vec0);
        nlScaleVector(&dir, &vec1, 1.0f / 60.0f);
        nlAddVector3op(&tgt, &Cam_Target, &dir);
        SetCameraTarget(&tgt, 0);
        if (KyaCamCnt >= 140) {
            KyaCamSubMode++;
        }
        nlPopMatrix(1);
        break;
    case 4:
        nlPushMatrix(&Car_Data[0].body_mat);

        vec0.x = pPsg->isLeft ? KnotPos[3].x : -KnotPos[3].x;
        vec0.y = KnotPos[3].y;
        vec0.z = KnotPos[3].z;
        nlCalcPoint(&vec0, &pos);
        SetCameraPos(&pos, 0);

        vec0.x = pPsg->isLeft ? KnotTgt[3].x : -KnotTgt[3].x;
        vec0.y = KnotTgt[3].y;
        vec0.z = KnotTgt[3].z;
        nlCalcPoint(&vec0, &tgt);
        SetCameraTarget(&tgt, 0);
        nlPopMatrix(1);
        KyaCamSubMode++;
        break;
    case 5:
        nlSubVector3op(&dir, &OrgCamPos, &Cam_Pos);
        nlGetAverageVector(&Cam_Pos, &dir, 1.0f, 0.08f, &pos);
        SetCameraPos(&pos, 0);

        nlSubVector3op(&dir, &OrgCamTgt, &Cam_Target);
        nlGetAverageVector(&Cam_Target, &dir, 1.0f, 0.08f, &tgt);
        SetCameraTarget(&tgt, 0);
        break;
    }

    if (!(PsgFlag & 2)) {
        RestoreCamera();
    }
}

/*
================
OffCamJA

Swings around as the passenger gets out. The camera pulls back and drops before the last shot
================
*/
static void OffCamJA(void)
{
    NLvector KnotPos[5] = {
        { -17.28f, 50.57f, -22.62f },
        { -26.6f, 7.39f, -19.73f },
        { -34.16f, 22.310001f, 4.89f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 9.31f, -30.98f }
    };
    NLvector KnotTgt[5] = {
        { -4.88f, 8.75f, -10.04f },
        { -13.69f, 12.93f, -9.45f },
        { 0.0f, 7.18f, -1.56f },
        { -10.2f, 10.18f, -1.56f },
        { 14.11f, 6.8f, -0.7f }
    };
    NLvector pos;
    NLvector tgt;
    NLvector dir;
    NLvector vec0;
    NLvector vec1;                                          // unused in the original as well
    float ratio;

    SetCameraMode(1);

    switch (KyaCamSubMode) {
    case 0:
        nlPushMatrix(&Car_Data[0].body_mat);
        nlCalcPoint(&KnotPos[0], &pos);
        nlCalcPoint(&KnotTgt[0], &tgt);
        nlPopMatrix(1);
        SetCameraPos(&pos, 0);
        SetCameraTarget(&tgt, 0);
        KyaCamSubMode++;
        break;
    case 1:
        ratio = KyaCamCnt * 0.0015f;
        nlPushMatrix(&Car_Data[0].body_mat);

        vec0.x = pPsg->isLeft ? -KnotPos[1].x : KnotPos[1].x;
        vec0.y = KnotPos[1].y;
        vec0.z = KnotPos[1].z;
        nlCalcPoint(&vec0, &pos);
        nlSubVector3op(&dir, &pos, &Cam_Pos);
        nlGetAverageVector(&Cam_Pos, &dir, 1.0f, ratio, &pos);
        SetCameraPos(&pos, 0);

        vec0.x = pPsg->isLeft ? -KnotTgt[1].x : KnotTgt[1].x;
        vec0.y = KnotTgt[1].y;
        vec0.z = KnotTgt[1].z;
        nlCalcPoint(&vec0, &tgt);
        nlSubVector3op(&dir, &tgt, &Cam_Target);
        nlGetAverageVector(&Cam_Target, &dir, 1.0f, ratio, &tgt);
        SetCameraTarget(&tgt, 0);
        nlPopMatrix(1);
        if (KyaCamCnt >= 100) {
            KyaCamSubMode++;
        }
        break;
    case 2:
        nlPushMatrix(&Car_Data[0].body_mat);

        vec0.x = pPsg->isLeft ? -KnotPos[2].x : KnotPos[2].x;
        vec0.y = KnotPos[2].y;
        vec0.z = KnotPos[2].z;
        nlCalcPoint(&vec0, &pos);

        vec0.x = pPsg->isLeft ? -KnotTgt[2].x : KnotTgt[2].x;
        vec0.y = KnotTgt[2].y;
        vec0.z = KnotTgt[2].z;
        nlCalcPoint(&vec0, &tgt);

        nlPopMatrix(1);
        SetCameraPos(&pos, 0);
        SetCameraTarget(&tgt, 0);
        KyaCamSubMode++;
        break;
    case 3:
        nlPushMatrix(&Car_Data[0].body_mat);

        vec0.x = pPsg->isLeft ? -KnotTgt[3].x : KnotTgt[3].x;
        vec0.y = KnotTgt[3].y;
        vec0.z = KnotTgt[3].z;
        nlCalcPoint(&vec0, &tgt);
        nlSubVector3op(&vec0, &tgt, &Cam_Target);
        nlScaleVector(&dir, &vec0, 0.035f);
        nlAddVector3op(&tgt, &Cam_Target, &dir);
        SetCameraTarget(&tgt, 0);
        nlPopMatrix(1);

        nlPushUnitMatrix();
        nlSubVector3op(&dir, &Cam_Pos, &tgt);
        nlRotateAxe(&rinAxCarY, pPsg->isLeft ? -0x178 : 0x178);
        nlCalcVector(&dir, &vec0);
        nlScaleVector(&dir, &vec0, nlUnitVector(&vec0) + 0.1f);
        nlAddVector3op(&pos, &Cam_Target, &dir);
        pos.y -= 10.0f / 45.0f;
        SetCameraPos(&pos, 0);
        nlPopMatrix(1);
        if (KyaCamCnt >= 145) {
            KyaCamSubMode++;
        }
        break;
    case 4:
        if (KyaCamCnt >= 150) {
            KyaCamSubMode++;
        }
        break;
    case 5:
        nlPushMatrix(&Car_Data[0].body_mat);

        vec0.x = pPsg->isLeft ? KnotPos[4].x : -KnotPos[4].x;
        vec0.y = KnotPos[4].y;
        vec0.z = KnotPos[4].z;
        nlCalcPoint(&vec0, &pos);
        SetCameraPos(&pos, 0);

        vec0.x = pPsg->isLeft ? KnotTgt[4].x : -KnotTgt[4].x;
        vec0.y = KnotTgt[4].y;
        vec0.z = KnotTgt[4].z;
        nlCalcPoint(&vec0, &tgt);
        SetCameraTarget(&tgt, 0);
        nlPopMatrix(1);
        KyaCamSubMode++;
        break;
    case 6:
        // The earlier hold already lasts until frame 150
        if (KyaCamCnt >= 147) {
            KyaCamSubMode++;
        }
        break;
    case 7:
        nlSubVector3op(&dir, &OrgCamPos, &Cam_Pos);
        nlGetAverageVector(&Cam_Pos, &dir, 1.0f, 0.08f, &pos);
        SetCameraPos(&pos, 0);

        nlSubVector3op(&dir, &OrgCamTgt, &Cam_Target);
        nlGetAverageVector(&Cam_Target, &dir, 1.0f, 0.08f, &tgt);
        SetCameraTarget(&tgt, 0);
        break;
    }

    if (!(PsgFlag & 2)) {
        RestoreCamera();
    }
}

/*
================
OffCamA

Tracks along the taxi on the passenger's way out, then swings closer and lower
================
*/
static void OffCamA(void)
{
    NLvector KnotPos[5] = {
        { 17.07f, 8.37f, 34.6f },
        { 30.21f, 9.91f, 12.84f },
        { 0.0f, 0.0f, 0.0f },
        { 4.67f, 24.49f, -25.87f },
        { 0.0f, 9.31f, -30.98f }
    };
    NLvector KnotTgt[5] = {
        { -8.47f, 9.28f, 8.54f },
        { 13.66f, 8.33f, -13.21f },
        { 0.0f, 12.0f, 0.0f },
        { 9.88f, 10.95f, -1.12f },
        { 14.11f, 6.8f, -0.7f }
    };
    NLvector pos;
    NLvector tgt;
    NLvector dir;
    NLvector vec0;
    NLvector vec1;

    SetCameraMode(1);

    switch (KyaCamSubMode) {
    case 0:
        nlPushMatrix(&Car_Data[0].body_mat);

        vec0.x = pPsg->isLeft ? KnotPos[0].x : -KnotPos[0].x;
        vec0.y = KnotPos[0].y;
        vec0.z = KnotPos[0].z;
        nlCalcPoint(&vec0, &pos);
        SetCameraPos(&pos, 0);

        vec0.x = pPsg->isLeft ? KnotTgt[0].x : -KnotTgt[0].x;
        vec0.y = KnotTgt[0].y;
        vec0.z = KnotTgt[0].z;
        nlCalcPoint(&vec0, &tgt);
        SetCameraTarget(&tgt, 0);
        nlPopMatrix(1);
        KyaCamSubMode++;
        break;
    case 1:
        nlPushMatrix(&Car_Data[0].body_mat);

        pos.x = pPsg->isLeft ? KnotPos[0].x : -KnotPos[0].x;
        pos.y = KnotPos[0].y;
        pos.z = KnotPos[0].z;
        nlCalcPoint(&pos, &vec0);
        pos.x = pPsg->isLeft ? KnotPos[1].x : -KnotPos[1].x;
        pos.y = KnotPos[1].y;
        pos.z = KnotPos[1].z;
        nlCalcPoint(&pos, &vec1);
        nlSubVector(&vec1, &vec0);
        nlScaleVector(&dir, &vec1, 1.0f / 60.0f);
        nlAddVector3op(&pos, &Cam_Pos, &dir);
        SetCameraPos(&pos, 0);

        tgt.x = pPsg->isLeft ? KnotTgt[0].x : -KnotTgt[0].x;
        tgt.y = KnotTgt[0].y;
        tgt.z = KnotTgt[0].z;
        nlCalcPoint(&tgt, &vec0);
        tgt.x = pPsg->isLeft ? KnotTgt[1].x : -KnotTgt[1].x;
        tgt.y = KnotTgt[1].y;
        tgt.z = KnotTgt[1].z;
        nlCalcPoint(&tgt, &vec1);
        nlSubVector(&vec1, &vec0);
        nlScaleVector(&dir, &vec1, 1.0f / 60.0f);
        nlAddVector3op(&tgt, &Cam_Target, &dir);
        SetCameraTarget(&tgt, 0);
        nlPopMatrix(1);
        if (KyaCamCnt >= 60) {
            KyaCamSubMode++;
        }
        break;
    case 2:
        nlPushMatrix(&Car_Data[0].body_mat);

        vec0.x = pPsg->isLeft ? KnotPos[3].x : -KnotPos[3].x;
        vec0.y = KnotPos[3].y;
        vec0.z = KnotPos[3].z;
        nlCalcPoint(&vec0, &pos);
        SetCameraPos(&pos, 0);

        vec0.x = pPsg->isLeft ? KnotTgt[3].x : -KnotTgt[3].x;
        vec0.y = KnotTgt[3].y;
        vec0.z = KnotTgt[3].z;
        nlCalcPoint(&vec0, &tgt);
        SetCameraTarget(&tgt, 0);
        nlPopMatrix(1);
        KyaCamSubMode++;
        break;
    case 3:
        // Both sides use the same target for the turn
        nlPushMatrix(&Car_Data[0].body_mat);
        nlCalcPoint(&KnotTgt[2], &tgt);
        nlSubVector3op(&dir, &tgt, &Cam_Target);
        nlScaleVector(&dir, &dir, 0.01f);
        nlAddVector3op(&tgt, &Cam_Target, &dir);
        SetCameraTarget(&tgt, 0);
        nlPopMatrix(1);

        nlSubVector3op(&dir, &Cam_Pos, &Cam_Target);
        nlPushUnitMatrix();
        nlRotateAxe(&rinAxCarY, pPsg->isLeft ? 0x200 : -0x200);
        nlCalcVector(&dir, &dir);
        nlPopMatrix(1);
        nlScaleVector(&dir, &dir, nlUnitVector(&dir) - 0.05f);
        nlAddVector3op(&pos, &Cam_Target, &dir);
        pos.y -= 0.2f;
        SetCameraPos(&pos, 0);
        if (KyaCamCnt >= 120) {
            KyaCamSubMode++;
        }
        break;
    case 4:
        if (KyaCamCnt >= 123) {
            KyaCamSubMode++;
        }
        break;
    case 5:
        nlPushMatrix(&Car_Data[0].body_mat);

        vec0.x = pPsg->isLeft ? KnotPos[4].x : -KnotPos[4].x;
        vec0.y = KnotPos[4].y;
        vec0.z = KnotPos[4].z;
        nlCalcPoint(&vec0, &pos);
        SetCameraPos(&pos, 0);

        vec0.x = pPsg->isLeft ? KnotTgt[4].x : -KnotTgt[4].x;
        vec0.y = KnotTgt[4].y;
        vec0.z = KnotTgt[4].z;
        nlCalcPoint(&vec0, &tgt);
        SetCameraTarget(&tgt, 0);
        nlPopMatrix(1);
        KyaCamSubMode++;
        break;
    case 6:
        nlSubVector3op(&dir, &OrgCamPos, &Cam_Pos);
        nlGetAverageVector(&Cam_Pos, &dir, 1.0f, 0.08f, &pos);
        SetCameraPos(&pos, 0);

        nlSubVector3op(&dir, &OrgCamTgt, &Cam_Target);
        nlGetAverageVector(&Cam_Target, &dir, 1.0f, 0.08f, &tgt);
        SetCameraTarget(&tgt, 0);
        break;
    }

    if (!(PsgFlag & 2)) {
        RestoreCamera();
    }
}

/*
================
OffCamB

Curves around to the side where the passenger gets out. After frame 110 the camera eases back to the driving view
================
*/
static void OffCamB(void)
{
    NLvector pos;
    NLvector tgt;
    NLvector vec0;
    NLvector vec1;

    SetCameraMode(1);

    nlPushMatrix(&Car_Data[0].body_mat);
    if (KyaCamCnt >= 8 && KyaCamCnt < 80) {
        NLvector Dir[2] = {
            { 0.0f, 50.0f, 5.0f },
            { 50.0f, 50.0f, -5.0f }
        };
        NLvector EndPos = { 17.0f, 2.0f, 32.0f };
        NLvector EndTgt = { 10.0f, 5.0f, -15.0f };
        NLvector Knot[4];

        if (!pPsg->isLeft) {
            Dir[0].x = -Dir[0].x;
            Dir[1].x = -Dir[1].x;
            EndPos.x = -EndPos.x;
            EndTgt.x = -EndTgt.x;
        }

        Knot[0] = OrgCamPos;
        nlCalcPoint(&EndPos, &Knot[3]);

        // Each inner knot is an offset from its own end of the curve, in the taxi's axes
        nlCalcVector(&Dir[0], &vec0);
        nlAddVector3op(&Knot[1], &Knot[0], &vec0);
        nlCalcVector(&Dir[1], &vec0);
        nlAddVector3op(&Knot[2], &Knot[3], &vec0);

        Bezier(Knot, (KyaCamCnt - 7) / 72.0f, &vec0);
        nlSubVector3op(&vec1, &vec0, &Cam_Pos);
        nlGetAverageVector(&Cam_Pos, &vec1, 1.0f, 0.3f, &pos);
        SetCameraPos(&pos, 1);

        nlCalcPoint(&EndTgt, &vec0);
        nlSubVector3op(&vec1, &vec0, &Cam_Target);
        nlGetAverageVector(&Cam_Target, &vec1, 1.0f, 0.05f, &tgt);
        SetCameraTarget(&tgt, 1);
    } else if (KyaCamCnt > 110) {
        nlSubVector3op(&vec0, &OrgCamPos, &Cam_Pos);
        nlGetAverageVector(&Cam_Pos, &vec0, 1.0f, 0.05f, &pos);
        SetCameraPos(&pos, 1);

        nlSubVector3op(&vec0, &OrgCamTgt, &Cam_Target);
        nlGetAverageVector(&Cam_Target, &vec0, 1.0f, 0.05f, &tgt);
        SetCameraTarget(&tgt, 1);
    }
    nlPopMatrix(1);

    if (!(PsgFlag & 2)) {
        RestoreCamera();
    }
}

/*
================
OffCamC

Holds the view until the taxi can leave, then restores the driving view. OffCamInit never selects this shot
================
*/
static void OffCamC(void)
{
    if (!(PsgFlag & 2)) {
        RestoreCamera();
    }
}
