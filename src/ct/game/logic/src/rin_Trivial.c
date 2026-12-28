// rin_Trivial.c -- small scenes at the roadside and under water

#include "common.h"
#include "nlvect.h"

static void PlayTennis(int Court);

static Uint32 TrivialFlags = 0;
static int TennisCounter = 0;
static int TennisMode = 0;
static Uint32 TennisAddr[] = { 286, 288, 288, 286, 287, 288, 288, 287 };
static const NLvector CourtCenter[] = {
    { -6793.3f, 1217.9f, 2015.375f },
    { -5076.4f, 1270.8f, 1625.25f }
};
static const NLvector PlayerPos[] = {
    { -6901.7f, 1217.66f, 2091.3f },
    { -6698.2f, 1217.66f, 2113.6f },
    { -5028.2f, 1270.39f, 1683.8f },
    { -5159.6f, 1270.39f, 1543.5f }
};
static Sint32 PlayerAng[] = { 47360, 15744, 5504, 38912 };
static SNORKEL SnorkelGirl[3];
PRETTIES Pretty[30];

/*
================
LetsPlayTennis

The players on the two tennis courts, as long as the camera is near and looks at them.
================
*/
void LetsPlayTennis(void)
{
    if (nlLength(&CourtCenter[0], &Cam_Pos) < 750.0f) {
        if (CheckClipping(&CourtCenter[0], 200.0f)) {
            PlayTennis(0);
        }
    }

    if (nlLength(&CourtCenter[1], &Cam_Pos) < 750.0f) {
        if (CheckClipping(&CourtCenter[1], 200.0f)) {
            PlayTennis(1);
        }
    }

    TennisCounter++;
}

/*
================
PlayTennis

Draws the two players of a court. After 60 frames each begins the next of four motions.
================
*/
static void PlayTennis(int Court)
{
    Court <<= 1;

    nlPushMatrix(NULL);
    nlTranslateV(&PlayerPos[Court]);
    nlRotateAY(PlayerAng[Court]);
    VSklPlay(gAnimList[TennisAddr[TennisMode * 2]].pHead, 16, TennisCounter, 0);
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlTranslateV(&PlayerPos[Court + 1]);
    nlRotateAY(PlayerAng[Court + 1]);
    VSklPlay(gAnimList[TennisAddr[TennisMode * 2 + 1]].pHead, 16, TennisCounter, 0);
    nlPopMatrix(1);

    TennisCounter %= 60;
    if (TennisCounter == 0) {
        TennisMode = (TennisMode + 1) % 4;
    }
}

/*
================
HesLate

Somebody who waits at the destination 15. The figure appears when a passenger who wants to go there comes near, and is gone when the
passenger has arrived or the camera is far away.
================
*/
void HesLate(void)
{
    static PASSENGER *pPsg = NULL;
    NLvector pos = { 11052.74f, -971.86f, 246.17f };

    if (!(TrivialFlags & 1)) {
        if (TaxiDriver.isPsgOn) {
            if (nlLength(&pos, &Cam_Pos) < 350.0f) {
                pPsg = TaxiDriver.ppsg;
                if (pPsg) {
                    if (pPsg->LandmarkID == 15) {
                        TrivialFlags |= 1;
                    }
                }
            }
        }
    } else {
        if (CheckClipping(&pos, 10.0f)) {
            nlPushMatrix(NULL);
            nlTranslateV(&pos);
            nlRotateAY(0xD680);
            VSklPlay(gAnimList[306].pHead, 22, 0, 0);
            nlPopMatrix(1);
        }

        if (pPsg) {
            if (pPsg->ActType == PSG_GETOFF && pPsg->Mode == 3) {
                TrivialFlags &= ~1;
                pPsg = NULL;
            }
        }

        if (nlLength(&pos, &Cam_Pos) > 350.0f) {
            TrivialFlags &= ~1;
            pPsg = NULL;
        }
    }
}

static const NLvector SnorkelPos[3] = {
    { 10393.34f, -1240.0f, 13714.37f },
    { 10242.14f, -1240.0f, 13720.3f },
    { 10332.63f, -1240.0f, 13613.1f }
};

/*
================
Snorkel_CalcFramerate

How far the motion goes on in a frame for a speed.
================
*/
static float Snorkel_CalcFramerate(float speed)
{
    return speed * 10.0f;
}

/*
================
Snorkel_Init
================
*/
static void Snorkel_Init(SNORKEL *pSkl, NLvector *pPos)
{
    pSkl->pos = *pPos;
    pSkl->angX = pSkl->angY = pSkl->angYnext = 0;
    pSkl->speed = 0.0f;
    pSkl->frm = 0.0f;

    pSkl->lang = 240;
    pSkl->mode = 0;
}

/*
================
Snorkel_Think

What a diver does: rest (mode 0), swim about just below the surface (1), or dive and come up again (2). pPos is the place where the diver
began, at the surface.
================
*/
static void Snorkel_Think(SNORKEL *pSkl, NLvector *pPos)
{
    switch (pSkl->mode) {
    case 0:
        if (pSkl->speed < 0.01f) {
            pSkl->speed = 0.01f;
        } else {
            pSkl->speed *= 0.9f;
        }
        pSkl->angX = GetAverageAngle(pSkl->angX, 16, 0.99f);
        pSkl->lang = 240;
        if (GlbCntr % 120 == 0) {
            pSkl->mode = nlRand() % 3;
        }
        break;
    case 1:
        if (GlbCntr % 45 == pSkl->mode) {
            pSkl->angYnext = pSkl->angY + (nlRand() % 5 - 1) * 1274.0f;
        }
        pSkl->angY = GetAverageAngle(pSkl->angY, pSkl->angYnext, 0.95f);
        pSkl->angX = GetAverageAngle(pSkl->angX, -182, 0.95f);
        pSkl->lang--;
        if (pSkl->speed < 0.1f) {
            pSkl->speed += 0.01f;
        }
        if (pSkl->lang < -240) {
            pSkl->mode = 0;
        }
        break;
    case 2:
        if (pSkl->lang >= 0) {
            pSkl->angX = GetAverageAngle(pSkl->angX, -9102, 0.99f);
            pSkl->lang--;
            if (pSkl->speed < 0.2f) {
                pSkl->speed += 0.01f;
            }
        } else {
            pSkl->angX = GetAverageAngle(pSkl->angX, 12743, 0.99f);
            if (pSkl->speed < 0.4f) {
                pSkl->speed += 0.01f;
            }
            if (pSkl->pos.y >= pPos->y - 0.5f) {
                pSkl->mode = 0;
            }
        }
        break;
    }
}

/*
================
Snorkel_Move

One step of a diver, who stays within 50 units of pPos, above the ground and below the surface.
================
*/
static void Snorkel_Move(SNORKEL *pSkl, NLvector *pPos)
{
    NLvector dir;
    ColliData *pColly;                                      // our name

    nlPushMatrix(NULL);
    nlRotateAY(pSkl->angY);
    nlRotateAX(pSkl->angX);
    nlCalcVector(&vecAxisNZ, &dir);
    nlPopMatrix(1);

    nlGetAverageVector(&pSkl->pos, &dir, 1.0f, pSkl->speed, &pSkl->pos);

    if (pSkl->pos.x - pPos->x > 50.0f) {
        pSkl->pos.x = pPos->x + 50.0f;
    } else if (pSkl->pos.x - pPos->x < -50.0f) {
        pSkl->pos.x = pPos->x - 50.0f;
    }
    if (pSkl->pos.z - pPos->z > 50.0f) {
        pSkl->pos.z = pPos->z + 50.0f;
    } else if (pSkl->pos.z - pPos->z < -50.0f) {
        pSkl->pos.z = pPos->z - 50.0f;
    }

    pColly = GetCollision2D(&pSkl->pos, 0.0f);
    if (pSkl->pos.y < pColly->pos.y - 2.5f) {
        pSkl->pos.y = pColly->pos.y - 2.5f;
    }
    if (pSkl->pos.y > pPos->y) {
        pSkl->pos.y = pPos->y;
    }
}

/*
================
Snorkel_Put

Draws a diver and moves the motion on.
================
*/
static void Snorkel_Put(SNORKEL *pSkl)
{
    nlPushMatrix(NULL);
    nlTranslateV(&pSkl->pos);
    nlRotateAY(pSkl->angY);
    nlRotateAX(pSkl->angX);
    FcvPlay(gAnimList[274].pHead, 21, pSkl->frm);

    pSkl->frm += Snorkel_CalcFramerate(pSkl->speed);
    if (pSkl->frm >= 49.0f) {
        pSkl->frm -= 49.0f;
    }

    nlPopMatrix(1);
}

/*
================
Snorkel_Execute

One frame of a diver, if the camera sees it.
================
*/
static void Snorkel_Execute(SNORKEL *pSkl, NLvector *pPos)
{
    if (CheckClipping(&pSkl->pos, 10.0f)) {
        Snorkel_Think(pSkl, pPos);
        Snorkel_Move(pSkl, pPos);
        Snorkel_Put(pSkl);
    }
}

/*
================
KeepYourBreath

Starts the three divers.
================
*/
void KeepYourBreath(void)
{
    int i;                                                  // our name

    for (i = 0; i < 3; i++) {
        Snorkel_Init(&SnorkelGirl[i], &SnorkelPos[i]);
    }
}

/*
================
AreYouBreathing

One frame of the three divers.
================
*/
void AreYouBreathing(void)
{
    int i;                                                  // our name

    for (i = 0; i < 3; i++) {
        Snorkel_Execute(&SnorkelGirl[i], &SnorkelPos[i]);
    }
}

static int *FishTbl[] = {
    (int *) 260,                                            // OZ_fish01
    (int *) 261,                                            // OZ_fish01_mure, a swarm
    (int *) 262,                                            // OZ_fish02
    (int *) 263,
    (int *) 264,
    (int *) 265,
    (int *) 266                                             // OZ_fish06
};

static int PrettyBirthCount = 0;

/*
================
LetsMakeAquarium

Empties the sea.
================
*/
void LetsMakeAquarium(void)
{
    int i;                                                  // our name

    PrettyBirthCount = 0;

    for (i = 0; i < 30; i++) {
        Pretty[i].pos = vecZero;
        Pretty[i].ang = 0;
        Pretty[i].angTarget = 0;
        Pretty[i].speed = 0.25f;
        Pretty[i].pObj = NULL;
        Pretty[i].mode = 0;
        Pretty[i].cntr = 0;
    }
}

/*
================
ShallWeHaveSomeRelaxation

One frame of the fish in the sea, 30 at the most. Those that leave the picture are gone, and up to five new ones appear in each frame:
near the camera while the taxi stands, and in front of the taxi while it drives.
================
*/
void ShallWeHaveSomeRelaxation(float seaHeight)
{
    ColliData *pColly;
    NLmatrix mat;                                           // never used
    NLvector vec;
    int tmp;
    int i;
    int num = 0;                                            // our name

    for (i = 0; i < 30; i++) {
        if (Pretty[i].pObj) {
            nlPushUnitMatrix();
            nlTranslateV(&Pretty[i].pos);
            nlRotateAY(Pretty[i].ang);
            nlObjPutUseViewMatrix(Pretty[i].pObj);
            nlPopMatrix(1);

            switch (Pretty[i].mode) {
            case 0:
                nlPushUnitMatrix();
                nlRotateAY(Pretty[i].ang);
                nlCalcVector(&vecAxisZ, &vec);
                nlPopMatrix(1);
                nlScaleVector(&vec, &vec, Pretty[i].speed);
                nlAddVector(&Pretty[i].pos, &vec);

                Pretty[i].speed += (0.2f - Pretty[i].speed) * 0.075f;
                if (Pretty[i].cntr > 60) {
                    if (nlRand() & 1) {
                        Pretty[i].mode = 1;
                    }
                    Pretty[i].cntr = 0;
                }
                break;
            case 1:
                if (Pretty[i].cntr == 1) {
                    Pretty[i].angTarget = nlRand() & (Pretty[i].ang + 0x3FFF);
                }
                HomingAngle1(0.1f, Pretty[i].angTarget, &Pretty[i].ang);

                nlPushUnitMatrix();
                nlRotateAY(Pretty[i].ang);
                nlCalcVector(&vecAxisZ, &vec);
                nlPopMatrix(1);
                nlScaleVector(&vec, &vec, Pretty[i].speed);
                nlAddVector(&Pretty[i].pos, &vec);

                Pretty[i].speed += (0.5f - Pretty[i].speed) * 0.075f;
                if (Pretty[i].cntr > 30) {
                    Pretty[i].mode = 0;
                    Pretty[i].cntr = 0;
                }
                break;
            }

            Pretty[i].cntr++;
            nlProjectScreen3D(&Pretty[i].pos, &vec);
            if (vec.z < -300.0f || vec.z > 100.0f || vec.x < -520.0f || vec.x > 520.0f) {
                Pretty[i].pObj = NULL;
            }
        } else if (num < 5) {
            nlPushUnitMatrix();
            tmp = nlRand();
            nlRotateAY((tmp & 0x3FFF) - 0x2000);
            nlRotateAX((nlRand() & 0x3FFF) - 0x2000);
            nlCalcVector(&rinAxCarZ, &vec);
            if (Car_Data[0].gear == 0 && Car_Data[0].speed < 0.1f) {
                nlScaleVector(&vec, &vec, -50.0f);
                nlAddVector3op(&Pretty[i].pos, &Cam_Pos, &vec);
            } else {
                nlScaleVector(&vec, &vec, 200.0f);
                nlAddVector3op(&Pretty[i].pos, &Car_Data[0].pd.pos, &vec);
            }
            nlPopMatrix(1);

            if (Pretty[i].pos.y > seaHeight) {
                Pretty[i].pos.y = seaHeight;
            } else {
                pColly = GetCollision2D(&Pretty[i].pos, 0.0f);
                if (pColly->surface != COL_SFC_NONE) {
                    if (Pretty[i].pos.y < pColly->pos.y) {
                        Pretty[i].pos.y = pColly->pos.y + 2.5f;
                    }
                }
            }

            Pretty[i].ang = Pretty[i].angTarget = tmp & 0xFFFF;
            Pretty[i].pObj = FishTbl[(Uint32) PrettyBirthCount % 7];
            Pretty[i].mode = 0;
            Pretty[i].cntr = 0;

            PrettyBirthCount++;
            num++;
        }
    }
}
