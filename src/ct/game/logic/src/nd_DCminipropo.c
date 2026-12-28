// nd_DCminipropo.c -- the five couples who meet at the stops in Crazy Rush

#include "common.h"
#include "nlvect.h"

static int Proposal_SetEvent(int no);
static void Init_Proposal(PROPOSAL *propo, int no);
static void Exec_Proposal(PROPOSAL *propo);
static void Put_Proposal(PROPOSAL *propo);
static void Run_Proposal(PROPOSAL *propo);

static NLpoint3 Center_of_Circle[] = {
    { 0.0f, 0.0f, -1500.0f },
    { 1426.6f, 0.0f, -463.5f },
    { 881.7f, 0.0f, 1213.5f },
    { -881.7f, 0.0f, 1213.5f },
    { -1426.6f, 0.0f, -463.5f }
};
static Uint32 Boy0_Motion_Table[] = { 262, 311 };
static Uint32 *Boy_Motion_Table[] =
        { Boy0_Motion_Table, Boy0_Motion_Table, Boy0_Motion_Table, Boy0_Motion_Table, Boy0_Motion_Table };
static Uint32 Girl0_Motion_Table[] = { 271, 310 };
static Uint32 Girl1_Motion_Table[] = { 271, 316 };
static Uint32 Girl2_Motion_Table[] = { 271, 310 };
static Uint32 Girl3_Motion_Table[] = { 271, 316 };
static Uint32 Girl4_Motion_Table[] = { 271, 310 };
static Uint32 *Girl_Motion_Table[] =
        { Girl0_Motion_Table, Girl1_Motion_Table, Girl2_Motion_Table, Girl3_Motion_Table, Girl4_Motion_Table };
static Uint32 **Propo_Motion_Table[] = { Boy_Motion_Table, Girl_Motion_Table };
static MINIGAME girls[5] = {
    { { 0.0f, 0.0f, -1600.0f }, 32768 },
    { { 1521.7f, 0.0f, -494.4f }, 19456 },
    { { 940.5f, 0.0f, 1294.4f }, 7680 },
    { { -940.5f, 0.0f, 1294.4f }, 59904 },
    { { -1521.7f, 0.0f, -494.4f }, 47104 }
};
static Uint32 propo_char[10] = { 26, 33, 32, 52, 38, 34, 40, 23, 43, 39 };
static PROPOSAL *propo[10];
static Uint32 start_boy;
static Uint32 start_girl;

/*
================
Proposal_Initialize

Sets up a separate event for each of the ten people before the first drop-off
================
*/
void Proposal_Initialize(void)
{
    int i;

    start_boy = 0;
    start_girl = 0;
    for (i = 0; i < 10; i++) {
        Proposal_SetEvent(i);
    }
}

static int check_man_flag = 0;

/*
================
Start_Proposal

Both partners use the same stop number, from 0 to 4. The boy (sex 0) waits where he is
and the girl (sex 1) runs towards the center of the circle
================
*/
void Start_Proposal(int no, NLpoint3 pos, int sex)
{
    Uint32 bit = 1;
    NLvector vec;
    int tbl;

    tbl = sex * 5;
    if (sex) {
        start_girl |= bit << (no * 4);
        propo[tbl + no]->mode = 1;
    } else {
        start_boy |= bit << (no * 4);
        propo[no]->mode = 2;
    }

    propo[tbl + no]->pos = pos;
    nlSubVector3op(&vec, &Center_of_Circle[no % 5], &propo[tbl + no]->pos);
    nlUnitVector(&vec);
    propo[tbl + no]->vec = vec;
}

/*
================
Const_Proposal

The game calls this each frame. The events do all the work
================
*/
void Const_Proposal(void)
{
}

/*
================
Proposal_SetEvent

Reserves an event for one partner and returns 0 if there is no room
================
*/
static int Proposal_SetEvent(int no)
{
    if ((propo[no] = nlSetEvent(sizeof(PROPOSAL), Exec_Proposal))) {
        Init_Proposal(propo[no], no);
        return 1;
    }
    return 0;
}

/*
================
Init_Proposal

The first five events are for the boys and the next five for the girls.
The two at each stop face each other
================
*/
static void Init_Proposal(PROPOSAL *propo, int no)
{
    propo->no = no % 5;
    propo->mode = 0;
    propo->pos.x = 0.0f;
    propo->pos.y = 0.0f;
    propo->pos.z = 0.0f;
    propo->vec = propo->pos;
    propo->ang.x = 0;
    propo->ang.y = girls[no % 5].ang_y + (1 - no / 5) * 0x8000;
    propo->ang.z = 0;
    propo->frame = 0;
    propo->sex = no / 5;
}

/*
================
Exec_Proposal

The two partners can start separately. The girl keeps running even when only her flat picture is visible
================
*/
static void Exec_Proposal(PROPOSAL *propo)
{
    Uint32 bit = 1;

    if (!propo->mode) {
        return;
    }

    bit <<= propo->no * 4;
    if (((bit & start_boy) && propo->sex == 0) || ((bit & start_girl) && propo->sex == 1)) {
        Put_Proposal(propo);

        if (propo->mode == 1) {
            Run_Proposal(propo);
        }
    }
}

static int *propo_pera[10] = {
    ((int *) 1476),                                         // YH_psgAD_p.shp
    ((int *) 1483),                                         // YH_psgAM_p.shp
    ((int *) 1482),                                         // YH_psgAL_p.shp
    ((int *) 1502),                                         // YH_psgBJ_p.shp
    ((int *) 1488),                                         // YH_psgAS_p.shp
    ((int *) 1473),                                         // YH_psgAA_p.shp
    ((int *) 1493),                                         // YH_psgBA_p.shp
    ((int *) 1489),                                         // YH_psgAT_p.shp
    ((int *) 1484),                                         // YH_psgAN_p.shp
    ((int *) 1497)                                          // YH_psgBE_p.shp
};

/*
================
Put_Proposal

Draws one partner and the shadow on the ground. Far from the taxi a flat picture faces the camera
and the animation waits until the taxi comes close again
================
*/
static void Put_Proposal(PROPOSAL *propo)
{
    ColliData *col;

    if (nlLength(&Car_Data[0].pd.pos, &propo->pos) > 500.0f) {
        nlPushMatrix(NULL);
        nlTranslateV(&propo->pos);
        nlRotateAY(Cam_Angle.y + 0x8000);
        nlObjPutUseViewMatrix(propo_pera[propo->sex * 5 + propo->no]);
        nlPopMatrix(1);
    } else {
        col = GetCollision2D(&propo->pos, 16.5f);
        if (col->surface != COL_SFC_NONE) {
            CalcShadow4Normal(&propo->shadow, &col->normal);
        }

        nlPushMatrix(NULL);
        nlTranslateV(&propo->pos);
        nlRotateAY(propo->ang.y);
        nlRotateAX(propo->ang.x);
        nlRotateAZ(propo->ang.z);
        nlTranslate(0.0f, 0.0f, 3.0f);
        if (propo->mode == 1) {
            FcvPlay(gAnimList[Propo_Motion_Table[propo->sex][propo->no][propo->mode - 1]].pHead,
                    propo_char[propo->sex * 5 + propo->no], propo->frame);
        } else {
            VSklPlay(gAnimList[Propo_Motion_Table[propo->sex][propo->no][propo->mode - 1]].pHead,
                    propo_char[propo->sex * 5 + propo->no], propo->frame, 0);
        }

        CalcShadow2Matrix(&propo->shadow);
        nlObjPutUseViewMatrix((int *) 1453);                // YH_psg_shadow.shp
        nlPopMatrix(1);
        propo->frame++;
    }
}

/*
================
Run_Proposal

Moves the girl towards her stop. She switches from running to her part of the proposal
when she is less than three units from the center
================
*/
static void Run_Proposal(PROPOSAL *propo)
{
    NLpoint3 vec;

    nlScaleVector(&vec, &propo->vec, 0.625f);
    nlAddVector(&propo->pos, &vec);

    if (nlLength(&Center_of_Circle[propo->no], &propo->pos) < 3.0f) {
        propo->mode++;
    }
}
