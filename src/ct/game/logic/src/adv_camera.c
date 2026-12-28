// adv_camera.c -- views of the cab in the demo and at the start of a game

#include "common.h"

void SetVRMode(int vr_mode);

static void AdvCamera1(void);
static void AdvCamera2(void);
static void AdvCamera3(void);
static void AdvCamera4(void);

static int adv_mode = 0;
static NLpoint3 adv_cam_pos;
static int init_flag;
static int st_cam_num;
static int st_cam_count;
static NLpoint3 st_cam_pos;
static NLpoint3 st_cam_tgt;
static NLvector st_cam_vec;

/*
================
InitAdvCamera

Restarts the current demo shot on the next call to ExecAdvCamera
================
*/
void InitAdvCamera(void)
{
    SetVRMode(8);
    init_flag = 1;
}

/*
================
ExecAdvCamera

Advances the selected shot by one frame. Mode zero leaves the view alone
================
*/
void ExecAdvCamera(void)
{
    switch (adv_mode) {
    case 1:
        AdvCamera1();
        break;
    case 2:
        AdvCamera2();
        break;
    case 3:
        AdvCamera3();
        break;
    case 4:
        AdvCamera4();
        break;
    }
}

/*
================
AdvCamera1

Circles the cab as it moves. The ending on the second course starts the shot from a different angle
================
*/
static void AdvCamera1(void)
{
    NLpoint3 pos;

    pos = Car_Data[0].pd.pos;
    pos.y += 5.0f;
    if (init_flag) {
        SetCameraDistance(60.0f, 0);
        SetCameraTarget(&pos, 0);
        SetCameraTargetRatio(0.3f, 0.3f);
        if (EndingFlag == 1 && CourseMode == COURSE_ID_DC3) {
            SetCameraAngle(0, Car_Data[0].pd.ang.y - 0x6000, 0, 0);
            SetCameraAngle(-0x4000, Car_Data[0].pd.ang.y - 0x6000, -0x3000, 1);
        } else {
            SetCameraAngle(0, Car_Data[0].pd.ang.y, 0, 0);
            SetCameraAngle(-0x4000, Car_Data[0].pd.ang.y, -0x3000, 1);
        }
        SetCameraAngleRatio(0.00001f, 1.0f);
        SetCameraAngleVelocity(8, 0x90, 0x10);
        SetCameraMode(2);
        ResetSpark();
        init_flag = 0;
    }
    SetCameraTarget(&pos, 2);
}

/*
================
AdvCamera2

Turns with the cab and looks a little ahead of it from one side
================
*/
static void AdvCamera2(void)
{
    NL_ANGLE ang;
    NLpoint3 pos;

    pos.x = 0.0f;
    pos.z = 10.0f;
    pos.y = 5.0f;

    nlPushUnitMatrix();
    MultiRot4Vec(&Car_Data[0].RVec);
    nlCalcPoint(&pos, &pos);
    nlRotateAY(0x1800);
    nlRotateAX(0xFC00);
    GetAng4Mat(&ang);
    nlPopMatrix(1);
    nlAddVector(&pos, &Car_Data[0].pd.pos);

    if (init_flag) {
        SetCameraDistance(35.0f, 0);
        SetCameraTarget(&pos, 0);
        SetCameraTargetRatio(0.8f, 0.3f);
        SetCameraMode(2);
        ResetSpark();
        init_flag = 0;
    }
    SetCameraTarget(&pos, 2);
    SetCameraAngle(ang.x, ang.y, ang.z, 0);
}

/*
================
AdvCamera3

Starts ahead of the cab and coasts along with it. Picks a new view when the cab gets too far away
or there is no ground under the camera
================
*/
static void AdvCamera3(void)
{
    static NLpoint3 cam;
    static NLvector v;
    static Angle az;
    static Angle adz;
    static int zoom_flag;
    ColliData *collidata;
    NLpoint3 pos;
    Float dist;

    nlPushUnitMatrix();
    nlTranslateV(&Car_Data[0].pd.pos);
    MultiRot4Vec(&Car_Data[0].RVec);
    dist = GetCameraDistance();
    if (dist > 500.0f) {
        init_flag = 1;
    }
    if (init_flag) {
        cam.x = cam.z = 0.0f;
        cam.y = 5.0f;
        nlCalcPoint(&cam, &cam);

        v.x = (nlRandom() - 0.5f) * 68.0f;
        v.y = (nlRandom() - 0.5f) * 16.0f;
        v.z = nlRandom() * 27.0f + 27.0f;
        nlCalcVector(&v, &v);
        GetCollision(&cam, &v, 1.0f, 5.0f);

        nlScaleVector(&v, &Car_Data[0].posd, nlRandom() + 2.0f);
        SetCameraPos(&cam, 0);
        SetCameraPosVelocity(&v);
        SetCameraPosRatio(0.9f, 0.2f);

        // nlRand has 15 bits, so shifted up by one it is any angle
        az = (Sint16) (nlRand() << 1) >> 3;
        adz = (Sint16) (nlRand() << 1) >> 9;
        zoom_flag = nlRand() & 3;
        SetCameraMode(1);
        ResetSpark();
        init_flag = 0;
    }
    nlScaleVector(&v, &v, 0.98f);

    GetCollision(&cam, &v, 0.0f, 5.0f);
    CheckColliWall(&cam, 5.0f);
    collidata = GetCollision2D(&cam, 5.0f);
    if (collidata->surface != COL_SFC_NONE) {
        if (cam.y - 5.0f < collidata->t) {
            cam.y = collidata->t + 5.0f;
        }
        if (cam.y - 100.0f > collidata->t) {
            cam.y = collidata->t + 100.0f;
        }
    } else {
        init_flag = 1;
    }
    SetCameraPos(&cam, 2);

    pos = ZERO_POINT;
    pos.y += 5.0f;
    if (zoom_flag & 2) {
        pos.z += 50.0f;
    }
    nlCalcPoint(&pos, &pos);
    SetCameraTarget(&pos, 2);
    nlPopMatrix(1);

    az += adz;
    if (az < -0x1800 || az > 0x1800) {
        if (adz < 0) {
            adz++;
        } else if (adz > 0) {
            adz--;
        }
    }
    SetCameraAngle(0, 0, az, 0);

    if (zoom_flag & 1) {
        dist = (400.0f - dist) / 800.0f;
        if (dist < 0.0f) {
            dist = 0.0f;
        }
        pro_ang = dist * 28.0f + 27.0f;
    } else {
        pro_ang = 43.0f;
    }
}

/*
================
AdvCamera4

Watches the cab from the fixed point given to SetAdvCamera and widens the view as the cab approaches
================
*/
static void AdvCamera4(void)
{
    NLpoint3 pos;
    Float dist;

    pos = Car_Data[0].pd.pos;
    pos.y += 5.0f;
    if (init_flag) {
        SetCameraPos(&adv_cam_pos, 0);
        SetCameraTargetRatio(0.3f, 0.3f);
        SetCameraMode(1);
        ResetSpark();
        init_flag = 0;
    }
    SetCameraTarget(&pos, 2);
    dist = (400.0f - GetCameraDistance()) / 800.0f;
    if (dist < 0.0f) {
        dist = 0.0f;
    }
    pro_ang = dist * 30.0f + 30.0f;
}

/*
================
SetAdvCamera

Selects the next demo shot, falling back to mode three for an out-of-range number.
The caller must supply a position even when the shot uses its own
================
*/
void SetAdvCamera(NLpoint3 *pos, int num)
{
    if (num < 0 || num > 4) {
        num = 3;
    }
    adv_mode = num;
    adv_cam_pos = *pos;
    SetCameraAngle(0, 0, 0, 0);
    SetVRMode(8);
    init_flag = 1;
}

/*
================
SetStartCamera

Sets up the low view of the cab at the start of the countdown. ExecStartCamera moves the camera from there
================
*/
void SetStartCamera(void)
{
    NLpoint3 pos;
    NLvector vec;

    st_cam_num = -1;
    st_cam_count = 0;

    st_cam_pos.x = -16.0f;
    st_cam_pos.y = 1.0f;
    st_cam_pos.z = 30.0f;
    st_cam_vec.x = 0.2f;
    st_cam_vec.y = -0.01f;
    st_cam_vec.z = 0.0f;

    nlPushUnitMatrix();
    nlTranslateV(&Car_Data[0].pd.pos);
    MultiRot4Vec(&Car_Data[0].RVec);
    nlCalcPoint(&st_cam_pos, &pos);
    nlCalcVector(&st_cam_vec, &vec);
    SetCameraPos(&pos, 0);
    SetCameraPosRatio(0.0f, 1.0f);
    SetCameraPosVelocity(&vec);

    st_cam_tgt.x = 0.0f;
    st_cam_tgt.y = 5.0f;
    st_cam_tgt.z = 0.0f;
    nlCalcPoint(&st_cam_tgt, &st_cam_tgt);
    SetCameraTarget(&st_cam_tgt, 0);
    SetCameraMode(1);
    SetVRMode(8);
    pro_ang = 60.0f;
    nlPopMatrix(1);
}

/*
================
ExecStartCamera

Advances the countdown shots one frame at a time. The last shot puts the camera behind the cab for driving
================
*/
void ExecStartCamera(void)
{
    NLpoint3 pos;
    NLvector vec;

    memset(&pos, 0, sizeof(pos));
    memset(&vec, 0, sizeof(vec));

    if (st_cam_num == 4) {
        return;
    }

    nlPushUnitMatrix();
    nlTranslateV(&Car_Data[0].pd.pos);
    MultiRot4Vec(&Car_Data[0].RVec);

    if (st_cam_num == 0) {
        nlAddVector(&st_cam_pos, &st_cam_vec);
        nlCalcPoint(&st_cam_pos, &pos);
        SetCameraPos(&pos, 0);
        SetCameraTarget(&st_cam_tgt, 0);
    }

    if (--st_cam_count < 0) {
        st_cam_num++;

        switch (st_cam_num) {
        case 0:
            st_cam_count = 120;
            break;
        case 1:
            pos.x = 0.0f;
            pos.y = 15.0f;
            pos.z = 10.0f;
            vec.x = 0.5f;
            vec.y = 0.3f;
            vec.z = 0.3f;
            st_cam_count = 40;
            break;
        case 2:
            pos.x = -20.0f;
            pos.y = 10.0f;
            pos.z = 10.0f;
            vec.x = 0.0f;
            vec.y = 0.0f;
            vec.z = -0.4f;
            SetCameraAngle(0xF800, Car_Data[0].pd.ang.y + 0xC000, 0, 0);
            SetCameraAngleVelocity(0, -21, 0);
            SetCameraAngleRatio(0.0f, 1.05f);
            SetCameraMode(0);
            pro_ang = 70.0f;
            st_cam_count = 70;
            break;
        case 3:
            pos.x = 0.0f;
            pos.y = 2.0f;
            pos.z = -20.0f;
            vec = ZERO_POINT;
            SetVRMode(0);
            nlCalcPoint(&pos, &pos);
            SetCameraPos(&pos, 0);
            st_cam_count = 10000;
            nlPopMatrix(1);
            st_cam_num++;
            return;
        }

        nlCalcPoint(&pos, &pos);
        nlCalcVector(&vec, &vec);
        SetCameraPos(&pos, 0);
        SetCameraPosRatio(0.0f, 1.0f);
        SetCameraPosVelocity(&vec);
    }

    pos.x = 0.0f;
    pos.y = 5.0f;
    pos.z = 0.0f;
    nlCalcPoint(&pos, &pos);
    SetCameraTarget(&pos, 0);

    nlPopMatrix(1);
}
