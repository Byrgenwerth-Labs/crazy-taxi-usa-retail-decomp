// popular_car.c -- the ordinary cars: driving, changing lanes, standing at the side, parking, and how they pass the player's

#include "common.h"
#include "nlvect.h"

static void carControl(CAR *ev);
static void PcarMain(CAR *ev);
static void StopingCarMain(CAR *ev);
static void ParkingCarMain(CAR *ev);

static const int sndHornTable[] = { 16777223, 16777224, 16777226, 16777225 };
static const int sndPassTable[2][2] = {
    { 83886118, 83886119 },
    { 150994982, 150994983 }
};
static const int sndCrushTable[] = { 16777219, 16777221, 16777220, 16777220, 16777218, 16777217, 16777217 };
float gCarRadius[] = {
    26.688393f, 21.116903f, 25.491673f, 26.528833f, 29.260216f, 26.069838f, 25.664108f, 25.149586f, 34.875736f,
    35.776787f, 65.442314f, 50.664536f, 72.99593f, 71.60611f, 26.935007f, 48.884174f, 85.54239f, 82.634735f,
    85.54239f, 82.20462f, 82.19489f, 82.20462f
};

/*
================
lineChange

Decides near the end of a road segment whether a traffic car takes a branch and which turn signal to show, and clears
the turn flags once the car is past the start of a segment.
================
*/
static void lineChange(CAR *ev)
{
    int i;
    COURSE_CONTROL *cc;

    i = MAX(*CourseTable[ev->courseNo].num - 14, 2);
    if (ev->csTblPt < i && ev->csTblPt > 0) {
        ev->calcFlag &= ~0x7200;
    } else if (!(ev->calcFlag & 0x1000)) {
        ev->calcFlag |= 0x1000;
        ev->calcFlag &= ~0xC00;
        cc = CourseTable[ev->courseNo].csCtrl;
        if (cc->next[1]) {
            if (extRand() & 1) {
                ev->calcFlag |= 0x200;
            }
        }
        if (!(ev->calcFlag & 0x200)) {
            i = (cc->flag >> 16) & 3;
        } else {
            i = (cc->flag >> 18) & 3;
        }
        if (i == CL_RIGHT) {
            ev->calcFlag |= 0x4000;
        } else if (i == CL_LEFT) {
            ev->calcFlag |= 0x2000;
        }
    }
}

/*
================
laneChange

Decides now and then whether a car changes to the lane beside its own, shows its turn signal for a while, and moves it over as
soon as there is room. A crazy car does it whenever something is in its way.
================
*/
static void laneChange(CAR *ev)
{
    int i;
    int csTblPtEnd;
    int csNo;
    int tblPt;

    if (ev->calcFlag & 0x8000) {
        return;
    }

    if (!(ev->calcFlag & 0xC00)) {
        csNo = CourseTable[ev->courseNo].csCtrl->change;
        if (csNo) {
            if (!(ev->calcFlag & 0x2)) {
                i = extRand() & 0x3FF;
            } else if (ev->calcFlag & 0x100) {
                i = 0;
            } else {
                i = 1;
            }
            if (i) {
                return;
            }

            csTblPtEnd = *CourseTable[ev->courseNo].num;
            if (ev->csTblPt > 23 && ev->csTblPt < csTblPtEnd - 23) {
                tblPt = ev->csTblPt;
                getNearLineIndex(SEARCH_FIRST_FR, CourseTable[csNo].csTbl, *CourseTable[csNo].num, &tblPt, &ev->p);
                if (!courseStatusGet(csNo, tblPt - 2, CS_CHAIN_1, 8)) {
                    if (CourseTable[ev->courseNo].csCtrl->flag & 0x4000) {
                        ev->calcFlag |= 0x800;
                    } else {
                        ev->calcFlag |= 0x400;
                    }
                    if (!(ev->calcFlag & 0x2)) {
                        ev->laneChgTimer = 450;
                    } else {
                        ev->laneChgTimer = 360;
                    }
                } else if (ev->calcFlag & 0x2) {
                    ev->calcFlag |= 0x8000;
                    ev->laneChgTimer = 360;
                }
            }
        } else if (ev->calcFlag & 0x2) {
            if (ev->calcFlag & 0x100) {
                ev->calcFlag |= 0x8000;
                ev->laneChgTimer = 360;
            }
        }
    } else {
        if (ev->laneChgTimer) {
            ev->laneChgTimer--;
        }
        if (ev->laneChgTimer == 150.0f) {
            ev->laneChgTimer = 0;
        } else if (ev->laneChgTimer < 330.0f && ev->laneChgTimer > 150.0f) {
            csTblPtEnd = *CourseTable[ev->courseNo].num;
            if (ev->csTblPt > 23 && ev->csTblPt < csTblPtEnd - 23) {
                csNo = CourseTable[ev->courseNo].csCtrl->change;
                tblPt = ev->csTblPt;
                getNearLineIndex(SEARCH_FIRST_FR, CourseTable[csNo].csTbl, *CourseTable[csNo].num, &tblPt, &ev->p);
                if (!courseStatusGet(csNo, tblPt - 2, CS_CHAIN_1, 8)) {
                    ev->courseNo = csNo;
                    ev->csTblPt = tblPt;
                    ev->laneChgTimer = 150;
                }
            }
        }

        if (!(ev->calcFlag & 0x2)) {
            // 10 km/h
            if (ev->laneChgTimer == 0 || ev->speedV < 10.0f / 21.6f) {
                ev->calcFlag &= ~0xC00;
                ev->laneChgTimer = 0;
            }
        } else if (ev->laneChgTimer == 0) {
            ev->calcFlag &= ~0xC00;
            ev->laneChgTimer = 0;
        }
    }
}

/*
================
laneEnter

Lets a stopped or parked car signal to pull out into traffic, then checks for an opening on the nearest lane before
switching it back to normal driving.
================
*/
static void laneEnter(CAR *ev)
{
    int i;

    i = ev->calcFlag & 0xC00;
    if (i == 0x400 || i == 0x800) {
        if (ev->laneChgTimer > 150.0f) {
            ev->laneChgTimer--;
        } else {
            getNearCourseIndex(SEARCH_FIRST_FR, CS_CHAIN_1, &ev->courseNo, &ev->csTblPt, &ev->p);
            if (!courseStatusGet(ev->courseNo, ev->csTblPt - 2, CS_CHAIN_1, 8)) {
                ev->evnt.evExad = PcarMain;
                ev->calcFlag &= ~0x10;
                ev->Taccel = 1000.0f / ev->weight * 0.01f + 0.06f;
            }
        }
    } else if (!(extRand() & 0x3FF)) {
        ev->calcFlag &= ~0xC00;
        if (CourseTable[ev->courseNo].csCtrl->flag & 0x4000) {
            ev->calcFlag |= 0x800;
        } else {
            ev->calcFlag |= 0x400;
        }
        ev->laneChgTimer = 270;
    }
}

/*
================
makeSplinePoint

Evaluates a cubic interpolating spline through four control points at parameter t.
================
*/
static NLpoint3 makeSplinePoint(NLpoint3 *pt, float t)
{
    float a_1;
    float a_2;
    float a_3;
    float b_1;
    float b_2;
    float b_3;
    float b_4;
    NLpoint3 pos;

    a_1 = t - 1.0f;
    a_2 = a_1 - 1.0f;
    a_3 = a_1 + 2.0f;

    b_1 = -t * (a_2 * a_1 / 6.0f);
    b_2 = a_1 * (a_3 * a_2 / 2.0f);
    b_3 = -t * (a_3 * a_2 / 2.0f);
    b_4 = t * (a_3 * a_1 / 6.0f);

    pos.x = b_1 * pt[0].x + b_2 * pt[1].x + b_3 * pt[2].x + b_4 * pt[3].x;
    pos.y = b_1 * pt[0].y + b_2 * pt[1].y + b_3 * pt[2].y + b_4 * pt[3].y;
    pos.z = b_1 * pt[0].z + b_2 * pt[1].z + b_3 * pt[2].z + b_4 * pt[3].z;

    return pos;
}

/*
================
carControl

Drives a traffic car along its course: where to steer to, how fast it may go there, gas and brake, and the horn when it has
to wait for the player for more than two seconds.
================
*/
static void carControl(CAR *ev)
{
    NLpoint3 *csTbl;
    int csNo;
    int tblPt;
    NLpoint3 vt;
    int i;
    int j;
    int dry;
    float TspeedV;
    float d;
    int select;

    lineChange(ev);
    if (ev->calcFlag & 0x200) {
        select = CS_CHAIN_2;
    } else {
        select = CS_CHAIN_1;
    }
    if (!(ev->calcFlag & 0x1000)) {
        laneChange(ev);
    }
    getNearCourseIndex(SEARCH_FIRST_FR, select, &ev->courseNo, &ev->csTblPt, &ev->p);

    // the point to steer to, three ahead, and farther while the car changes its lane
    csNo = ev->courseNo;
    if ((ev->calcFlag & 0xC00) && ev->laneChgTimer < 150.0f) {
        tblPt = ev->csTblPt + 3 + (ev->laneChgTimer >> 4);
    } else {
        tblPt = ev->csTblPt + 3;
    }
    getCoursePointMove(&csNo, &tblPt, select);

    if (ev->gear > 0 && ev->errorTime >= 0) {
        if (tblPt < 3) {
            NLpoint3 pt[4];
            float len;    // our name

            // from one course into the next, on a curve through the ends of both
            csTbl = CourseTable[ev->courseNo].csTbl;
            i = *CourseTable[ev->courseNo].num;
            pt[0] = csTbl[i - 2];
            pt[1] = csTbl[i - 1];
            tblPt = 0;
            csTbl = CourseTable[csNo].csTbl;
            if (ev->courseNo >= 283) {
                getNearLineIndex(SEARCH_ALL, csTbl, *CourseTable[csNo].num, &tblPt, &ev->p);
                tblPt += 2;
            }
            pt[2] = csTbl[tblPt];
            pt[3] = csTbl[tblPt + 1];

            TspeedV = 10000.0f;
            for (d = 0.05f; d <= 1.0f; d += 0.05f) {
                vt = makeSplinePoint(pt, d);
                len = nlLength(&ev->p, &vt);
                if (len < TspeedV) {
                    TspeedV = len;
                } else {
                    vt = makeSplinePoint(pt, d + 0.2f);
                    break;
                }
            }
            ev->tp = vt;
        } else {
            csTbl = CourseTable[csNo].csTbl;
            vt = csTbl[tblPt];
            if (ev->calcFlag & 0x8000) {
                NLpoint3 pp;

                // around what stands in the way
                pp = vt;
                nlSubVector(&pp, &csTbl[ev->csTblPt]);
                nlScaleUnitVector(&pp, &pp, 30.0f);
                nlPushUnitMatrix();
                if (CourseTable[ev->courseNo].csCtrl->flag & 0x4000) {
                    nlRotateAY(0x4000);
                } else {
                    nlRotateAY(0xC000);
                }
                nlCalcVector(&pp, &pp);
                nlAddVector(&vt, &pp);
                nlPopMatrix(1);
            }
            nlGetAverageVector(&ev->tp, &vt, 0.6f, 0.4f, &ev->tp);
        }
    } else {
        csTbl = CourseTable[csNo].csTbl;
        vt = csTbl[tblPt];
        nlGetAverageVector(&ev->tp, &vt, 0.7f, 0.3f, &ev->tp);
    }

    if (ev->calcFlag & 0x8000) {
        if (ev->laneChgTimer) {
            ev->laneChgTimer--;
        } else {
            ev->calcFlag &= ~0x8000;
        }
    }
    ev->steer += getSteering(ev, &dry);

    // how careful it has to be, from the hit that it got down to the car in front of it
    ev->dangerFlag = 0;
    ev->calcFlag &= ~0x100;
    if (!(ev->calcFlag & 0x8000)) {
        if (ev->colliobj.flag & 0x1) {
            if (ev->brush.ip > 0.05f || ev->brush.ip < -0.1f) {
                ev->confuseTime = 180;
            }
        }
        if (ev->confuseTime > 0) {
            ev->confuseTime--;
            ev->accel = 0.0f;
            ev->brake = 0.0f;
            return;
        }

        if (ev->colliobj.flag_j & 0xE001) {
            ev->dangerFlag = 5;
            ev->calcFlag |= 0x100;
        } else {
            if (ev->carNo <= CAR_ICEBOX) {
                j = 7;
            } else {
                j = 9;
            }
            i = courseStatusGet(ev->courseNo, ev->csTblPt, select, j) >> 1;
            j = 32 - (j >> 1);
            if (i & ((0xFFFFFFFF << j) >> j)) {
                ev->dangerFlag = 4;
                ev->calcFlag |= 0x100;
            } else if (i) {
                ev->dangerFlag = 3;
                ev->calcFlag |= 0x100;
            }
        }
    }

    if (ev->dangerFlag == 0) {
        if (ev->gear > 0) {
            if (nlAbs(ev->speedV) < ev->accel * 2.0f) {
                ev->errorTime++;
            } else if (ev->errorTime > 0) {
                ev->errorTime--;
            } else if (ev->errorTime < 0) {
                ev->errorTime++;
            }
            if (ev->errorTime > 120) {
                ev->gear = -1;
            }

            i = ABS(dry);
            if (i > 0x1000) {
                ev->dangerFlag = 3;
            } else if (i > 0xD00) {
                ev->dangerFlag = 2;
            } else if (i > 0xA00) {
                ev->dangerFlag = 1;
            } else {
                NLpoint3 vt2;

                // is there a bend ahead?
                csNo = ev->courseNo;
                tblPt = ev->csTblPt + 8;
                getCoursePointMove(&csNo, &tblPt, CS_CHAIN_1);
                csTbl = CourseTable[csNo].csTbl;
                vt = ev->tp;
                nlSubVector(&vt, &ev->p);
                vt2 = csTbl[tblPt];
                nlSubVector(&vt2, &ev->tp);
                vt.y = vt2.y = 0.0f;
                nlUnitVector(&vt);
                nlUnitVector(&vt2);
                d = nlAbs(nlInnerProduct(&vt, &vt2));
                if (d < 0.9f) {
                    ev->dangerFlag = 2;
                } else if (d < 0.95f) {
                    ev->dangerFlag = 1;
                }
            }
        } else {
            if (ev->errorTime == 0) {
                ev->gear = 1;
                ev->errorTime = -180;
            }
            ev->errorTime--;
            ev->dangerFlag = 6;
        }
    }

    // the speed for that
    TspeedV = CourseSpeedTable[CourseTable[ev->courseNo].csCtrl->flag & 0xF];
    switch (ev->dangerFlag) {
    case 6:
        TspeedV = -15.0f / 21.6f;
        break;
    case 5:
    case 4:
        TspeedV = 0.0f;
        ev->errorTime = 0;
        break;
    case 3:
        TspeedV = 15.0f / 21.6f;
        ev->errorTime = 0;
        break;
    case 2:
        TspeedV = MIN(TspeedV, 30.0f / 21.6f);
        ev->errorTime = 0;
        break;
    case 1:
        TspeedV = MIN(TspeedV, 45.0f / 21.6f);
        break;
    case 0:
        break;
    }
    if (ev->calcFlag & 0x2) {
        if ((ev->calcFlag & 0x8000) || ev->dangerFlag == 0) {
            TspeedV = MAX(TspeedV * 1.3f, 100.0f / 21.6f);
        } else if (ev->dangerFlag < 3) {
            TspeedV *= 2.5f;
        }
    }

    ev->brake = 0.0f;
    d = nlAbs(TspeedV - ev->speedV);
    if (TspeedV == 0.0f) {
        ev->accel = 0.0f;
        if (d > 30.0f / 21.6f) {
            ev->brake = ev->Taccel * 2.0f;
        } else {
            ev->brake = ev->Taccel;
        }
    } else if (TspeedV > 0.0f) {
        if (ev->speedV <= TspeedV) {
            if (ev->accel < ev->Taccel * 2.0f) {
                ev->accel += MIN(ev->Taccel * 0.03f, 0.001f);
            }
        } else if (d < 15.0f / 21.6f) {
            ev->accel *= 0.5f;
        } else {
            ev->accel = 0.0f;
            if (d > 30.0f / 21.6f) {
                ev->brake = ev->Taccel * 0.5f;
            }
        }
        if (ev->accel > ev->Taccel * 2.0f) {
            ev->accel = ev->Taccel;
        }
    } else if (TspeedV < 0.0f) {
        if (d < 15.0f / 21.6f) {
            ev->accel -= MIN(ev->Taccel * 0.03f, 0.001f);
        } else {
            ev->accel = 0.0f;
        }
    }

    if (ev->colliobj.distance < 800.0f) {
        if (TspeedV != 0.0f) {
            ev->soundTime = 0;
        } else {
            ev->soundTime++;
            if (ev->soundTime == 121) {
                Sound_Request(sndHornTable[ev->carNo & 3], 2);
            } else if (ev->soundTime > (nlRand() & 0xF) + 240) {
                ev->soundTime = 120;
            }
        }
    }
}

/*
================
calcColliCheck

Puts a stationary car's physics to sleep when it has come to rest on the ground, or wakes it up again when moving or
disturbed.
================
*/
void calcColliCheck(CAR *ev)
{
    if (ev->accel == 0.0f && nlAbs(ev->speedV) < 0.002f && nlAbs(ev->rotvec.moment.y) < 0.0000001f
            && ABS((Sint16) ev->roll.x) < 16 && nlAbs(ev->momentRz) < 0.0000001f
            && nlAbs(ev->p.y - ev->groundY) < 0.07350001f) {
        ev->calcFlag &= ~0x4;
        ev->v = F3_gZERO;
    } else {
        ev->calcFlag |= 0x4;
    }
}

/*
================
calcCheck

Updates whether a traffic car is inside the active area around the player, and puts its physics to sleep or wakes it up
based on its motion.
================
*/
void calcCheck(CAR *ev)
{
    if (nlLength2(&playerEV.ctrlP, &ev->p) < (CarControlArea + 30.0f) * (CarControlArea + 30.0f)) {
        ev->calcFlag |= 0xD;
    } else {
        ev->calcFlag &= ~0xD;
    }

    if (ev->accel == 0.0f && nlAbs(ev->speedV) < 0.002f && nlAbs(ev->rotvec.moment.y) < 0.0000001f
            && ABS((Sint16) ev->roll.x) < 16 && nlAbs(ev->momentRz) < 0.0000001f
            && nlAbs(ev->p.y - ev->groundY) < 0.07350001f) {
        ev->calcFlag &= ~0x4;
        ev->v = F3_gZERO;
    } else {
        ev->calcFlag |= 0x4;
    }
}

/*
================
calcCheckExec

Registers or removes a car's collision object when its active flags change. Returns 0 when the car is no longer active
and should be removed, or 1 to keep it running.
================
*/
Bool calcCheckExec(CAR *ev, int chgFlg)
{
    if (chgFlg & 0x8) {
        if (ev->calcFlag & 0x8) {
            ev->colliobj.pos = ev->p;
            ev->colliobj.vec = ev->v;
            ev->colliobj.etc = &ev->rotvec;
            ev->colliobj.link_address = NULL;
            ev->rotvec.moment = F3_gZERO;
            ev->rotvec.vz = F3_gZERO;
            ev->brush.flag = 0;
            ev->brush.relative_sp = 0.0f;
            ev->brush.ip = 0.0f;
            SetColliObj(&ev->colliobj, carTbl[ev->carNo].colliID);
        } else {
            KillColliObj(&ev->colliobj);
        }
    }

    if (!(ev->calcFlag & 0x1)) {
        if (ev->calcFlag & 0x8) {
            KillColliObj(&ev->colliobj);
        }
        return 0;
    }

    return 1;
}

/*
================
carKill

Removes a traffic car and its collision object from the world. For a convoy cab, also marks its trailer for removal.
================
*/
static void carKill(CAR *ev)
{
    if (ev->carNo == CAR_CONVOY) {
        CAR *tev;

        tev = (CAR *) ev->evnt.evNxt;
        tev->calcFlag &= ~0x1;
    }

    KillColliObj(&ev->colliobj);
    nlCloseEvent(ev);
    CarEntryNum--;
}

/*
================
dropOutCheck

Returns 1 if a car has fallen far below the world, or 0 otherwise.
================
*/
Bool dropOutCheck(CAR *ev)
{
    if (ev->p.y < -35000.0f) {
        return 1;
    }

    return 0;
}

/*
================
technicalCheck

Awards near-miss technical bonuses and plays passing whoosh sounds when the player brushes past a traffic car, or
cancels the bonus and triggers crash audio and vibration on a hard collision.
================
*/
void technicalCheck(CAR *ev)
{
    if (CourseMode == COURSE_ID_DCM && MiniGame_No != BOX_THROUGH && MiniGame_No != BOX_JAM) {
        return;
    }

    if (ev->colliobj.flag & 0x1) {
        if (ev->brush.ip > 0.05f || ev->brush.ip < -0.1f) {
            ev->techFlag = -1;
            setTechnicalBonus(-1, 0);
            TrafficLevelChange(-1);
            if (!SoundCounter) {
                int i;

                i = (int) (ev->colliobj.force * 1.5f);
                if (i >= sizeof(sndCrushTable) / sizeof(sndCrushTable[0])) {
                    i = sizeof(sndCrushTable) / sizeof(sndCrushTable[0]) - 1;
                }
                Sound_Request(sndCrushTable[i], 1);
            }
            SoundCounter = 5;
        } else {
#include "nd_DCperi.h"
            ndPuru2Start(TaxiSW[0].Puru2Port, 0x1000000, 0);
        }
    }

    if (ev->techFlag == -1) {
        if (!ev->brush.flag) {
            ev->techFlag = 0;
        }
        return;
    }

    if (ev->brush.flag) {
        if (!ev->techFlag) {
            NLpoint3 vt;

            nlProjectScreen3D(&ev->p, &vt);
            if (vt.x < 0.0f) {
                Sound_Request(sndPassTable[0][ev->carNo & 1], 2);
            } else {
                Sound_Request(sndPassTable[1][ev->carNo & 1], 2);
            }
        }
        if (ev->brush.relative_sp > 2.5f) {
            ev->techFlag = 1;
        } else {
            ev->techFlag = -1;
        }
    } else if (ev->techFlag) {
        ev->techFlag = 0;
        if (playerEV.cd->CKflag == 1) {
            setTechnicalBonus(0, (int) (ev->brush.relative_sp * 0.2f) + 1);
        }
    }
}

/*
================
PcarEvInit

Initializes a newly spawned traffic car's physical state, random color and bus ad variant, initial heading along its
course spline, and collision linkage. The caller must set carNo, courseNo and p first.
================
*/
void PcarEvInit(CAR *ev)
{
    NLpoint3 *csTbl;
    int csNo;
    int tblPt;
    int *color;

    ev->p.y += 1.0f;
    ev->v = F3_gZERO;
    ev->r = I3_gZERO;
    ev->roll = I3_gZERO;

    ev->colliR = gCarRadius[ev->carNo];
    color = carTbl[ev->carNo].colorTbl;
    if (color) {
        ev->colorNo = color[extRand() & 0x1F];
    } else {
        ev->colorNo = -1;
    }

    ev->weight = carTbl[ev->carNo].weight;
    ev->tireR = 0.0f;
    ev->gear = 1;
    ev->steer = 0;
    ev->accel = 0.0f;
    ev->brake = 0.0f;
    ev->speedV = 0.0f;
    ev->Taccel = 0.0f;
    ev->sway = 0;
    ev->sus = 0.0f;
    ev->biasY = 0.0f;
    ev->momentRz = 0.0f;
    ev->groundY = 0.0f;
    ev->groundR = I3_gZERO;
    ev->h = F3_gZERO;
    ev->h.y = 1.0f;
    ev->touch = 0;
    ev->errorTime = 0;
    ev->confuseTime = 0;
    ev->laneChgTimer = 0;
    ev->soundTime = 0;
    ev->dangerFlag = 0;
    ev->calcFlag = 0xD;
    ev->techFlag = 0;

    if (ev->carNo == CAR_BUS) {
        ev->publicModel = (int) carBusPublicTable[extRand() % 4];
    } else {
        ev->publicModel = 0;
    }

    csTbl = CourseTable[ev->courseNo].csTbl;
    getNearLineIndex(SEARCH_ALL, csTbl, *CourseTable[ev->courseNo].num, &ev->csTblPt, &ev->p);

    csNo = ev->courseNo;
    tblPt = ev->csTblPt + 3;
    getCoursePointMove(&csNo, &tblPt, CS_CHAIN_1);
    csTbl = CourseTable[csNo].csTbl;
    ev->tp = csTbl[tblPt];
    ev->r.y = nlArcTan2(ev->tp.x - ev->p.x, ev->tp.z - ev->p.z);

    ev->rotvec.moment = F3_gZERO;
    ev->rotvec.vz = F3_gZERO;
    ev->colliobj.link_address = NULL;
    ev->colliobj.etc = &ev->rotvec;
}

/*
================
PcarInit

Spawns a moving traffic car on the given course at setPoint (or the start of the course when setPoint is NULL), with an
initial cruising velocity and an occasional aggressive taxi variant. Attaches a trailer for convoy cabs.
================
*/
void PcarInit(int carNo, int courseNo, NLpoint3 *setPoint)
{
    CAR *ev;
    int crazy;

    ev = nlSetEvent(sizeof(CAR), PcarMain);
    if (!ev) {
        return;
    }

    ev->entryNo = EntryNo++;
    CarEntryNum++;
    ev->carNo = carNo;
    if (extRand() & 0xF) {
        crazy = 0;
    } else {
        crazy = 1;
    }
    if (crazy) {
        ev->carNo = CAR_TAXI;
    }

    ev->courseNo = courseNo;
    if (!setPoint) {
        ev->p = CourseTable[courseNo].csTbl[0];
    } else {
        ev->p = *setPoint;
    }
    PcarEvInit(ev);

    ev->Taccel = 1000.0f / ev->weight * 0.01f + 0.06f;
    if (crazy) {
        ev->calcFlag |= 0x2;
    }

    {
        float TspeedV;

        ev->v = ev->tp;
        nlSubVector(&ev->v, &ev->p);
        TspeedV = CourseSpeedTable[CourseTable[ev->courseNo].csCtrl->flag & 0xF];
        nlScaleUnitVector(&ev->v, &ev->v, TspeedV * 0.7f);
    }

    courseStatusEntry(ev->courseNo, ev->csTblPt);
    calcCheckExec(ev, ev->calcFlag);

    if (ev->carNo == CAR_CONVOY) {
        TrailerInit(ev, 1);
    }
}

/*
================
StopingCarInit

Spawns a stationary car pulled over to the side of the given course, angled or with hazard lights on, and discards it
if the ground below is missing or a jump surface.
================
*/
void StopingCarInit(int carNo, int courseNo, NLpoint3 *setPoint)
{
    CAR *ev;
    NLpoint3 vt;
    ColliData *pCD;

    ev = nlSetEvent(sizeof(CAR), StopingCarMain);
    if (!ev) {
        return;
    }

    ev->entryNo = EntryNo++;
    CarEntryNum++;
    ev->carNo = carNo;
    ev->courseNo = courseNo;
    if (!setPoint) {
        ev->p = CourseTable[courseNo].csTbl[0];
    } else {
        ev->p = *setPoint;
    }
    PcarEvInit(ev);

    ev->calcFlag |= 0x10;
    vt = F3_gZERO;
    vt.x = -50.0f;
    nlPushUnitMatrix();
    nlRotateAY(ev->r.y);
    nlCalcPoint(&vt, &vt);
    nlAddVector(&ev->p, &vt);
    nlAddVector(&ev->tp, &vt);
    nlPopMatrix(1);

    if ((extRand() & 3) && ev->carNo < CAR_SEDAN_C) {
        ev->r.y += 0x2000;
    } else {
        ev->calcFlag |= 0xC00;
    }

    ev->brake = 0.01f;
    pCD = GetCollision2D(&ev->p, 30.0f);
    if (pCD->surface != COL_SFC_NONE && pCD->surface != COL_SFC_JUMP) {
        ev->h = pCD->normal;
        ev->touch = 10;
        ev->p.y = ev->groundY = pCD->t;
    } else {
        nlCloseEvent(ev);
        CarEntryNum--;
        return;
    }

    vt = F3_gZERO;
    carBalance(ev, &vt);
    ev->r = ev->groundR;
    calcCheckExec(ev, ev->calcFlag);
}

/*
================
ParkingCarInit

Spawns a parked car for a point event at setPoint with heading ry (jittered and optionally flipped when ry is
non-negative). Returns the new car event, or NULL if allocation fails.
================
*/
CAR *ParkingCarInit(int carNo, int evNo, int csNo, NLpoint3 *setPoint, int ry)
{
    CAR *ev;
    NLpoint3 vt;
    ColliData *pCD;
    int rnd;

    rnd = extRand() << 4;
    ev = nlSetEvent(sizeof(CAR), ParkingCarMain);
    if (!ev) {
        return NULL;
    }

    ev->entryNo = EntryNo++;
    CarEntryNum++;
    ev->carNo = carNo;

    ev->courseNo = 0;
    if (!(rnd & 0x8000)) {
        if (csNo) {
            ev->courseNo = csNo;
        }
    }

    if (!setPoint) {
        ev->p = CourseTable[ev->courseNo].csTbl[0];
    } else {
        ev->p = *setPoint;
    }
    PcarEvInit(ev);

    ev->calcFlag |= 0x10;
    if (ev->carNo == CAR_TAXI) {
        ev->calcFlag |= 0x2;
    }

    ev->BcsTblPt = evNo;
    ev->brake = 0.01f;
    if (ry < 0) {
        ev->r.y = ry + (rnd & 0x3FF);
    } else {
        ev->r.y = ry + (rnd & ~0x7C00);
    }

    pCD = GetCollision2D(&ev->p, 30.0f);
    if (pCD->surface != COL_SFC_NONE) {
        ev->h = pCD->normal;
        ev->touch = 10;
        ev->p.y = ev->groundY = pCD->t;
    }

    vt = F3_gZERO;
    carBalance(ev, &vt);
    ev->r = ev->groundR;
    calcCheckExec(ev, ev->calcFlag);

    if (ev->carNo == CAR_CONVOY) {
        TrailerInit(ev, 1);
    }

    return ev;
}

/*
================
PcarMain

Per-frame update for a moving traffic car: runs near-miss checks, AI driving, physics and ground collision, queues the
car for rendering, and syncs its collision state.
================
*/
static void PcarMain(CAR *ev)
{
    ColliData *pCD;
    NLvector a;
    NLpoint3 vt;
    int i;
    float mntRz = 0.0f;

    a = ev->v;
    technicalCheck(ev);

    i = ev->calcFlag;
    calcCheck(ev);
    i ^= ev->calcFlag;
    if (i) {
        if (!calcCheckExec(ev, i)) {
            carKill(ev);
            return;
        }
    }

    carControl(ev);

    if (ev->calcFlag & 0x8) {
        ev->p = ev->colliobj.pos;
        ev->v = ev->colliobj.vec;
        ev->momentRz = mntRz = nlInnerProduct(&ev->rotvec.moment, &ev->rotvec.vz);
    }

    if (ev->calcFlag & 0x4) {
        ev->v.y -= 0.07350001f;
        if (ev->touch > 0) {
            ev->touch--;
            if (!(ev->calcFlag & 0x20) && ev->rotvec.moment.y < 0.00001f) {
                carSteering(ev);
            }
            carResistance(ev);
        }
        nlScaleVector(&ev->v, &ev->v, 0.9998f);
        nlAddVector(&ev->p, &ev->v);
        pCD = GetCollision2D(&ev->p, 30.0f);
        if (pCD->surface != COL_SFC_NONE) {
            ev->h = pCD->normal;
            ev->groundY = pCD->t;
            if (ev->carNo == CAR_BUS) {
                carMultiCollision(ev, 36.7f);
            }
            if (ev->p.y < ev->groundY) {
                ev->p.y = ev->groundY;
                carColliReflection(ev);
                ev->touch += 5.0f;
            }
        } else if (dropOutCheck(ev)) {
            carKill(ev);
            return;
        }
        if (ev->touch > 10) {
            ev->touch = 10;
        }
        nlSubVector3op(&a, &ev->v, &a);
        ev->sus -= a.y * 2.0f;
        ev->sus *= 0.85f;
        carBalance(ev, &a);
    }

    nlPushUnitMatrix();
    nlRotateAZ(-ev->r.z);
    nlRotateAX(-ev->r.x);
    nlRotateAY(-ev->r.y);
    nlCalcVector(&ev->v, &vt);
    ev->speedV = vt.z;
    nlPopMatrix(1);

    carEntry(ev);

    ev->colliobj.pos = ev->p;
    ev->colliobj.vec = ev->v;
    nlScaleVector(&vt, &ev->rotvec.vz, ev->momentRz - mntRz);
    nlAddVector(&ev->rotvec.moment, &vt);
    nlScaleVector(&ev->rotvec.moment, &ev->rotvec.moment, 0.997f);
    GetRotVec4Ang(&ev->rotvec, ev->r.x, ev->r.y, ev->r.z);
    ev->brush.flag = 0;
}

/*
================
StopingCarMain

Per-frame update for a stopped roadside car: checks for pulling back into traffic, integrates physics when disturbed,
queues the car for rendering, and syncs its collision state.
================
*/
static void StopingCarMain(CAR *ev)
{
    ColliData *pCD;
    NLpoint3 vt;
    NLvector a;
    int i;
    float mntRz = 0.0f;

    a = ev->v;
    technicalCheck(ev);

    i = ev->calcFlag;
    calcCheck(ev);
    i ^= ev->calcFlag;
    if (i) {
        if (!calcCheckExec(ev, i)) {
            carKill(ev);
            return;
        }
    }

    laneEnter(ev);

    if (ev->calcFlag & 0x8) {
        ev->p = ev->colliobj.pos;
        ev->v = ev->colliobj.vec;
        ev->momentRz = mntRz = nlInnerProduct(&ev->rotvec.moment, &ev->rotvec.vz);
    }

    if (ev->calcFlag & 0x4) {
        ev->v.y -= 0.07350001f;
        if (ev->touch > 0) {
            ev->touch--;
            carResistance(ev);
        }
        nlScaleVector(&ev->v, &ev->v, 0.9998f);
        nlAddVector(&ev->p, &ev->v);
        pCD = GetCollision2D(&ev->p, 30.0f);
        if (pCD->surface != COL_SFC_NONE) {
            ev->h = pCD->normal;
            ev->groundY = pCD->t;
            if (ev->p.y < ev->groundY) {
                ev->p.y = ev->groundY;
                carColliReflection(ev);
                ev->touch += 5.0f;
            }
        } else if (dropOutCheck(ev)) {
            carKill(ev);
            return;
        }
        if (ev->touch > 10) {
            ev->touch = 10;
        }
        nlSubVector3op(&a, &ev->v, &a);
        ev->sus -= a.y * 2.0f;
        ev->sus *= 0.8f;
        carBalance(ev, &a);
    }

    nlPushUnitMatrix();
    nlRotateAZ(-ev->r.z);
    nlRotateAX(-ev->r.x);
    nlRotateAY(-ev->r.y);
    nlCalcVector(&ev->v, &vt);
    ev->speedV = vt.z;
    nlPopMatrix(1);

    carEntry(ev);

    ev->colliobj.pos = ev->p;
    ev->colliobj.vec = ev->v;
    nlScaleVector(&vt, &ev->rotvec.vz, ev->momentRz - mntRz);
    nlAddVector(&ev->rotvec.moment, &vt);
    nlScaleVector(&ev->rotvec.moment, &ev->rotvec.moment, 0.997f);
    GetRotVec4Ang(&ev->rotvec, ev->r.x, ev->r.y, ev->r.z);
    ev->brush.flag = 0;
}

/*
================
ParkingCarMain

Per-frame update for a parked point-event car: removes itself once its point event is inactive (unless flagged to stay),
optionally pulls out onto an assigned course, and runs physics and rendering.
================
*/
static void ParkingCarMain(CAR *ev)
{
    ColliData *pCD;
    NLpoint3 vt;
    NLvector a;
    float mntRz = 0.0f;

    a = ev->v;
    technicalCheck(ev);
    calcColliCheck(ev);

    if (!pointEventGet(ev->BcsTblPt)) {
        if (!(ev->calcFlag & 0x10000)) {
            carKill(ev);
            return;
        }
    }

    if (ev->courseNo) {
        laneEnter(ev);
    }

    if (ev->calcFlag & 0x8) {
        ev->p = ev->colliobj.pos;
        ev->v = ev->colliobj.vec;
        ev->momentRz = mntRz = nlInnerProduct(&ev->rotvec.moment, &ev->rotvec.vz);
    }

    if (ev->calcFlag & 0x4) {
        ev->v.y -= 0.07350001f;
        if (ev->touch > 0) {
            ev->touch--;
            carResistance(ev);
        }
        nlScaleVector(&ev->v, &ev->v, 0.9998f);
        nlAddVector(&ev->p, &ev->v);
        pCD = GetCollision2D(&ev->p, 30.0f);
        if (pCD->surface != COL_SFC_NONE) {
            ev->h = pCD->normal;
            ev->groundY = pCD->t;
            if (ev->p.y < ev->groundY) {
                ev->p.y = ev->groundY;
                carColliReflection(ev);
                ev->touch += 5.0f;
            }
        } else if (dropOutCheck(ev)) {
            carKill(ev);
            return;
        }
        if (ev->touch > 10) {
            ev->touch = 10;
        }
        nlSubVector3op(&a, &ev->v, &a);
        ev->sus -= a.y * 2.0f;
        ev->sus *= 0.8f;
        carBalance(ev, &a);
    }

    nlPushUnitMatrix();
    nlRotateAZ(-ev->r.z);
    nlRotateAX(-ev->r.x);
    nlRotateAY(-ev->r.y);
    nlCalcVector(&ev->v, &vt);
    ev->speedV = vt.z;
    nlPopMatrix(1);

    carEntry(ev);

    ev->colliobj.pos = ev->p;
    ev->colliobj.vec = ev->v;
    nlScaleVector(&vt, &ev->rotvec.vz, ev->momentRz - mntRz);
    nlAddVector(&ev->rotvec.moment, &vt);
    nlScaleVector(&ev->rotvec.moment, &ev->rotvec.moment, 0.997f);
    GetRotVec4Ang(&ev->rotvec, ev->r.x, ev->r.y, ev->r.z);
    ev->brush.flag = 0;
}
