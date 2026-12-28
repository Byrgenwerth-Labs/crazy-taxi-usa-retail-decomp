// rin_shachi.c -- the killer whale of the aquarium

#include "common.h"
#include "timer.h"
#include "vecmat.h"

void *Res_Load(char *fileName, s32 *pLen, char *typeStr);   // functions.h says why it isn't there

static void Grampus_Move(float yWaterFace);
static void Grampus_Motion(void);

static GRAMPUS gps;
struct sAnimCtrl grAnimCtrl;
struct sAnimOutput grAnimOutput;
struct sRdrVUSkin *grpTestSkin;
struct sAnimSkel *grpTestSkel;
struct sAnim *grpTestAnim;

/*
================
Grampus_Init

Puts the whale to its place in the sea.
================
*/
static void Grampus_Init(void)
{
    gps.pos.x = 10430.0f;
    gps.pos.y = -1251.0f;
    gps.pos.z = 13740.0f;
    gps.ang.x = gps.ang.y = gps.ang.z = 0;

    gps.mode = 0;

    gps.posRoot.x = gps.posRoot.y = gps.posRoot.z = 0.0f;
    gps.angRoot.x = gps.angRoot.y = gps.angRoot.z = 0;

    gps.frm = 0.0f;
    gps.frate = 0.4f;

    gps.angHead.x = gps.angHead.y = gps.angHead.z = 0;
    gps.angTailB.x = gps.angTailB.y = gps.angTailB.z = 0;
    gps.angTailC.x = gps.angTailC.y = gps.angTailC.z = 0;
}

/*
================
Grampus_Execute

One frame of the whale: moves it and draws it. The first call loads its skeleton, skin and animation
================
*/
static void Grampus_Execute(float yWaterFace)
{
    sVec3 pos;                                              // our name
    sMat33 mat;                                             // our name
    s32 time;                                               // our name

    if (!grpTestSkin) {
        grpTestSkel = Res_Load("shachi4.skl", NULL, "Skeleton");
        grpTestSkin = Res_Load("shachi4.skn", NULL, "Skin");
        grpTestAnim = Res_Load("shachi4.anm", NULL, "Anim");
        Rdr_SkinConstruct(grpTestSkin, "shachi4.skn");
        Anim_Construct(&grAnimCtrl, grpTestAnim, grpTestSkel);
        Anim_SetRate(&grAnimCtrl, 10.0f);
        grAnimCtrl.startTime = Timer_GetTime();
    }

    nlPushUnitMatrix();

    Grampus_Move(yWaterFace);
    Grampus_Motion();

    nlTranslateV(&gps.pos);
    nlRotateAY(gps.ang.y);

    nlTranslateV(&gps.posRoot);
    nlRotateAZ(gps.angRoot.z);
    nlRotateAY(gps.angRoot.y);
    nlRotateAX(gps.angRoot.x);

    time = Timer_GetTime();

    MAT33_FROM_NL_FLIP_Z(mat, XMTRX);
    pos.x = XMTRX->f[12];
    pos.y = XMTRX->f[13];
    pos.z = -XMTRX->f[14];

    Anim_OutputFrame(&grAnimOutput, &grAnimCtrl, time, &pos, &mat);
    Rdr_VUSkin(grpTestSkin, &grAnimOutput, &gCamera);

    nlPopMatrix(1);
}

/*
================
Grampus_Move

While the taxi is more than 30 units below the surface of the water, the whale swims after a place in front of it, slower where it has to
turn. Otherwise it comes to rest.
================
*/
static void Grampus_Move(float yWaterFace)
{
    NLvector pos;                                           // never used
    NLvector tgt;
    NLvector vec0;
    NLvector vec1;
    Sint32 ang;
    float speedlimit;

    if (yWaterFace - Car_Data[0].pd.pos.y > 30.0) {
        nlScaleVector(&vec0, &rinAxCarZ, 100.0f);
        nlAddVector3op(&tgt, &Car_Data[0].pd.pos, &vec0);

        nlSubVector3op(&vec0, &tgt, &gps.pos);
        vec0.y = 0.0f;
        nlUnitVector(&vec0);
        ang = nlArcTan2(vec0.x, vec0.z);
        HomingAngle1(0.01f, ang, &gps.ang.y);

        if ((gps.ang.y < ang ? ang - gps.ang.y : gps.ang.y - ang) > 0x2000) {
            speedlimit = 0.4f;
        } else {
            speedlimit = 1.0f;
        }

        if (gps.speed < speedlimit) {
            gps.speed += 0.02;
        } else if (gps.speed > speedlimit) {
            gps.speed -= 0.02;
        }
    } else {
        if (gps.speed > 0.0) {
            gps.speed -= 0.02;
        } else {
            gps.speed = 0.0f;
            if ((int) gps.frm != 10) {
                gps.frm += 0.1;
            }
        }
    }

    nlPushUnitMatrix();
    nlRotateAY(gps.ang.y);
    nlCalcVector(&vecAxisZ, &vec0);
    nlScaleVector(&vec1, &vec0, gps.speed);
    nlAddVector(&gps.pos, &vec1);

    CheckColliWall(&gps.pos, 21.0f);
    nlPopMatrix(1);

    gps.frate = gps.speed;
}

/*
================
Grampus_Motion
================
*/
static void Grampus_Motion(void)
{
}

/*
================
LoadBigOne
================
*/
void LoadBigOne(NLthd *pThd)
{
}

/*
================
BigOneWakesup

Starts the whale.
================
*/
void BigOneWakesup(void)
{
    Grampus_Init();
}

/*
================
BigOneSwims

One frame of the whale, in the first course while the taxi is under water.
================
*/
void BigOneSwims(void)
{
    if (Game_No == 0) {
        if (Car_Data[0].pd.pos.y <= -1237.0) {
            Grampus_Execute(-1237.0f);
        }
    }
}
