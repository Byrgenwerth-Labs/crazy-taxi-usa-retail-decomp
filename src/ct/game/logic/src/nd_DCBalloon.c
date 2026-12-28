// nd_DCBalloon.c -- the balloons in Crazy Box and the count of those left to burst

#include "common.h"
#include "nlvect.h"

void SetSpark(NLpoint3 *pos, NLvector *vec, int num);
static void Init_BreakBalloon_Marker(void);
static void Put_BreakBalloons_Marker(void);
static int Balloon_SetEvent(int no);
static void Balloon_Init(BALLOON *balloon, int no);
static void Balloon_Dead(BALLOON *bl);
static void Put_Balloon(BALLOON *bl);
static void Move_Balloon(BALLOON *bl);

int Num_Remain_Balloon = 20;
static const NLpoint3 Balloon_Pos_Tbl[] = {
    { -32.0f, 10.0f, 488.0f },
    { 427.0f, 10.0f, -455.0f },
    { 241.0f, 10.0f, -378.0f },
    { -448.0f, 10.0f, 159.0f },
    { 375.0f, 10.0f, -132.0f },
    { -269.7f, 10.0f, -273.5f },
    { 161.0f, 10.0f, -7.0f },
    { -309.0f, 10.0f, -435.0f },
    { -29.0f, 10.0f, -404.0f },
    { -288.0f, 10.0f, -256.0f },
    { 161.0f, 10.0f, 17.0f },
    { 143.0f, 10.0f, -150.0f },
    { -477.0f, 10.0f, 483.0f },
    { -334.0f, 10.0f, -21.0f },
    { -155.0f, 10.0f, 282.0f },
    { 415.0f, 10.0f, 492.0f },
    { 433.0f, 10.0f, 121.0f },
    { -496.0f, 10.0f, -227.0f },
    { -261.8f, 10.0f, -246.2f },
    { 183.9f, 10.0f, 8.7f }
};
BALLOON *balloon[20];
static NLsprarg spr_BAL;

/*
================
Init_Balloon

Puts the balloons on the course and starts the count at 20
================
*/
void Init_Balloon(void)
{
    int i;

    for (i = 0; i < 20; i++) {
        Balloon_SetEvent(i);
    }

    Num_Remain_Balloon = 20;
    Init_BreakBalloon_Marker();
}

/*
================
Init_BreakBalloon_Marker

Sets up the sprite for the digits and slash in the balloon count
================
*/
static void Init_BreakBalloon_Marker(void)
{
    spr_BAL.x = 320.0f;
    spr_BAL.y = 240.0f;
    spr_BAL.z = 0.2f;
    spr_BAL.zm_x = 1.0f;
    spr_BAL.zm_y = 1.0f;
    spr_BAL.u0 = 0.0f;
    spr_BAL.v0 = 0.0f;
    spr_BAL.u1 = 1.0f;
    spr_BAL.v1 = 1.0f;
    spr_BAL.ang = 0;
    spr_BAL.attr = 0x200A;
    spr_BAL.trnsl = 1.0f;
    spr_BAL.listType = 2;
}

/*
================
Const_Balloon

Checks for the last balloon and for time running out, then shows how many are left
================
*/
void Const_Balloon(void)
{
    if (Num_Remain_Balloon == 0) {
        Start_Excellent();
    }
    if (fault_flag == 0 && GSystem.GameTime <= 0) {
        Start_Fault(1);
        fault_flag = 1;
        Car_Data[0].action = 0;
    }

    Put_BreakBalloons_Marker();
}

/*
================
Put_BreakBalloons_Marker

Shows how many of the 20 balloons are left, without a leading zero
================
*/
static void Put_BreakBalloons_Marker(void)
{
    int t_tbl[2];

    nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
    nd_SprPut(&spr_MNG, txn_ST_box_remainbal1, 554.0f, 55.0f);
    ResetFadeColor();

    t_tbl[1] = Num_Remain_Balloon / 10;
    t_tbl[0] = Num_Remain_Balloon % 10;

    if (t_tbl[1] != 0) {
        nd_SprPut(&spr_BAL, txn_ST_R_TE_0 + t_tbl[1], 474.0f, 90.0f);
    }
    nd_SprPut(&spr_BAL, txn_ST_R_TE_0 + t_tbl[0], 498.0f, 90.0f);
    nd_SprPut(&spr_BAL, txn_ST_R_TE_slash, 523.0f, 90.0f);
    nd_SprPut(&spr_BAL, txn_ST_R_TE_2, 550.0f, 90.0f);
    nd_SprPut(&spr_BAL, txn_ST_R_TE_0, 574.0f, 90.0f);
}

/*
================
Balloon_SetEvent

Starts one balloon's event. Returns 0 if there is no room for it
================
*/
static int Balloon_SetEvent(int no)
{
    if ((balloon[no] = nlSetEvent(sizeof(BALLOON), Exec_Balloon))) {
        Balloon_Init(balloon[no], no);
        return 1;
    }
    return 0;
}

/*
================
Balloon_Init

Places the balloon at its starting point and lets the taxi collide with it
================
*/
static void Balloon_Init(BALLOON *balloon, int no)
{
    balloon->no = no;
    balloon->col.pos = Balloon_Pos_Tbl[no];

    balloon->col.vec.x = 0.0f;
    balloon->col.vec.y = 0.0f;
    balloon->col.vec.z = 0.0f;
    balloon->old_vec.x = 0.0f;
    balloon->old_vec.y = 0.0f;
    balloon->old_vec.z = 0.0f;

    balloon->rotvec.vz.x = 0.0f;
    balloon->rotvec.vz.y = 0.0f;
    balloon->rotvec.vz.z = 1.0f;
    balloon->rotvec.vy.x = 0.0f;
    balloon->rotvec.vy.y = 1.0f;
    balloon->rotvec.vy.z = 0.0f;
    balloon->rotvec.moment = ZERO_POINT;
    balloon->col.etc = &balloon->rotvec;
    balloon->flag = 0;
    balloon->break_timer = 0;

    SetColliObj(&balloon->col, COLLI_OBJ_ID_ETC2);
}

/*
================
Exec_Balloon

Draws the balloon before checking whether to remove it this frame
================
*/
void Exec_Balloon(BALLOON *bl)
{
    Put_Balloon(bl);
    Balloon_Dead(bl);
}

/*
================
Balloon_Dead

Keeps a burst balloon in the game for 20 frames before removing it from collisions and freeing it
================
*/
static void Balloon_Dead(BALLOON *bl)
{
    if (bl->flag == 1) {
        if (++bl->break_timer >= 20) {
            KillColliObj(&bl->col);
            nlCloseEvent(bl);
        }
    }
}

static const NLpoint3 BalloonColor[] = {
    { 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.0f, 0.0f },
    { 1.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f },
    { 1.0f, 1.0f, 0.0f },
    { 0.0f, 0.7f, 0.0f },
    { 1.0f, 0.7f, 0.0f },
    { 1.0f, 0.7f, 0.7f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 1.0f, 1.0f }
};

/*
================
Put_Balloon

Draws the balloon before moving it. A hit shows up on the next frame
================
*/
static void Put_Balloon(BALLOON *bl)
{
    Float f;

    nlPushMatrix(NULL);
    nlTranslateV(&bl->col.pos);

    f = nlScalor(&bl->rotvec.moment);
    if (f > 0.001f) {
        nlRotate(&bl->rotvec.moment, (Angle) (f * (65536.0f / (2.0f * PI)) + 0.5f) & 0xFFFF);
    }
    MultiRot4Vec(&bl->rotvec);
    GetRotVec(&bl->rotvec);

    nlObjPutSetFadeColorBase(BalloonColor[bl->no % 10].x, BalloonColor[bl->no % 10].y, BalloonColor[bl->no % 10].z);
    if (bl->flag == 1) {
        nlScale(4.8f, 4.8f, 4.8f);
        nlSetScaleFactor(4.8f);
        nlObjPutUseViewMatrixTrnsl((int *) 2760, 0.8f);     // ET_breakbal1.shp
    } else {
        nlScale(2.4f, 2.4f, 2.4f);
        nlSetScaleFactor(2.4f);
        nlObjPutUseViewMatrixTrnsl((int *) 2763, 0.8f);     // WhiteSphere.shp
    }

    Move_Balloon(bl);
    nlScaleVector(&bl->rotvec.moment, &bl->rotvec.moment, 0.995f);

    nlPopMatrix(1);
    ResetFadeColor();
}

/*
================
Move_Balloon

Lets the balloon bounce and roll. The taxi's first hit bursts it, but a hit after time runs out leaves the count alone
================
*/
static void Move_Balloon(BALLOON *bl)
{
    NLpoint3 vec;

    bl->col.vec.y -= 0.1666;
    nlScaleVector(&bl->col.vec, &bl->col.vec, 0.995f);
    nlScaleVector(&vec, &bl->col.vec, 1.0f);
    nlAddVector(&bl->col.pos, &vec);

    if (bl->col.pos.y < 12.0) {
        NLpoint3 blp = { 0.0f, -12.0f, 0.0f };              // guess: from the center to the point on the ground

        vec = bl->col.vec;
        nlOuterProduct(&vec, &blp, &vec);

        // guess: the balloon rolls when the rebound is too small to lift it
        if (bl->col.vec.y * 0.9 > -0.1666) {
            nlScaleVector(&bl->rotvec.moment, &vec, 1.0f / (12.0f * 12.0f));
        } else {
            nlScaleVector(&vec, &vec, 1.0f / (12.0f * 12.0f * 12.0f));
            nlAddVector(&bl->rotvec.moment, &vec);
        }
        nlScaleVector(&bl->col.vec, &bl->col.vec, 0.98f);
        bl->col.pos.y = 12.0f;
        bl->col.vec.y *= -0.9;
    }

    if ((bl->col.flag & (1 << COLLI_OBJ_ID_PLAYER)) && bl->flag == 0) {
        NLvector vec = { 0.0f, 5.0f, 0.0f };                // guess: the sparks fly up from below the balloon
        NLvector vec1;

        bl->flag = 1;
        if (Num_Remain_Balloon > 0) {
            vec1 = bl->col.pos;
            vec1.y -= 20.0f;
            SetSpark(&vec1, &vec, 50);
            if (fault_flag == 0) {
                Num_Remain_Balloon--;
            }
            Sound_Request(0x100003B, 0);
        }
        bl->col.vec.y += nlLength(&bl->col.vec, &bl->old_vec) * 0.4;
    }

    bl->old_vec = bl->col.vec;
}
