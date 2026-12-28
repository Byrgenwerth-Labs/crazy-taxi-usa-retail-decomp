// etc_car.c -- cable cars, trains, subways, and convoy trailers: their routes, stations, tunnels, and spawning

#include "common.h"
#include "nlvect.h"

static void CableControlMain(CABLE_CONTROL *ev);
static void RailroadControlMain(RAILROAD_CONTROL *ev);
static void CableCarMain(CAR *ev);
static void TrailerMain(CAR *ev);
static void TrainCarMain(CAR *ev);
static void TrainMain(CAR *ev);

static const int sndBellTable[] = { 16777277, 16777278, 16777279, 16777277 };
static const int trainGridStatus[3] = { 0, -2088701948, 8487299 };
static const SPLINE_EVENT TunnelSpline_02_Tbl[] = {
    { 47, 222 },
    { 279, 478 },
    { 518, 589 },
    { 783, 829 }
};
static const SPLINE_EVENT TunnelSpline_04_Tbl[] = {
    { 0, 166 },
    { 195, 274 },
    { 305, 420 },
    { 461, 545 },
    { 644, 802 }
};
static const int TunnelSpline_Tbl[][3] = {
    { CSTBL_CRAZY_DC_TRAIN_02, (int) TunnelSpline_02_Tbl, sizeof(TunnelSpline_02_Tbl) / sizeof(SPLINE_EVENT) },
    { CSTBL_CRAZY_DC_TRAIN_04, (int) TunnelSpline_04_Tbl, sizeof(TunnelSpline_04_Tbl) / sizeof(SPLINE_EVENT) }
};
static const SPLINE_EVENT TrainStation_01_Tbl[] = {
    { 109, 146 },
    { 322, 360 },
    { 560, 589 },
    { 789, 828 }
};
static const SPLINE_EVENT TrainStation_02_Tbl[] = {
    { 14, 40 },
    { 244, 277 },
    { 479, 517 },
    { 692, 734 }
};
static const SPLINE_EVENT TrainStation_03_Tbl[] = { { 347, 387 } };
static const SPLINE_EVENT TrainStation_04_Tbl[] = {
    { 174, 194 },
    { 275, 297 },
    { 553, 612 }
};
static int TrainStation_Tbl[][3] = {
    { 0, (int) TrainStation_01_Tbl, sizeof(TrainStation_01_Tbl) / sizeof(SPLINE_EVENT) },
    { 0, (int) TrainStation_02_Tbl, sizeof(TrainStation_02_Tbl) / sizeof(SPLINE_EVENT) },
    { 0, (int) TrainStation_03_Tbl, sizeof(TrainStation_03_Tbl) / sizeof(SPLINE_EVENT) },
    { 0, (int) TrainStation_04_Tbl, sizeof(TrainStation_04_Tbl) / sizeof(SPLINE_EVENT) }
};
static const SPLINE_EVENT TrainSignal_01_Tbl[] = {
    { 0, 40 },
    { 801, 834 },
    { 561, 635 }
};
static const SPLINE_EVENT TrainSignal_02_Tbl[] = {
    { 804, 844 },
    { 0, 34 },
    { 200, 274 }
};
static const int TrainSignal_Tbl[][4] = {
    { 124, 145, 214, 193 },
    { 124, 145, 214, 193 },
    { 132, 153, 222, 201 }
};
int TunnelArea;
static int cableStationCtrl;
static int trainSoundCtrl;
static int trainGridCtrl;

/*
================
RailroadAreaCheck

Checks whether the given point lies inside a tunnel on the console course, switches the tunnel fog on or off
when that state changes, and updates whether the player is in a grid near the train tracks. Call with init 0
to reset the tunnel, grid, and station wait states
================
*/
void RailroadAreaCheck(int init, NLpoint3 *p)
{
    SPLINE_EVENT *se;
    int csNo;
    int tblPt;
    int flag;
    int i;
    int j;
    int select;

    if (!init) {
        TunnelArea = _TUNNEL_AREA_OFF;
        trainGridCtrl = 0;
        for (i = 0; i < 4; i++) {
            TrainStation_Tbl[i][0] = 0;
        }
        return;
    }

    if (CourseMode != COURSE_ID_DC3) {
        return;
    }

    if (TunnelArea == _TUNNEL_AREA_SET_OFF) {
        TunnelArea = _TUNNEL_AREA_OFF;
    } else if (TunnelArea == _TUNNEL_AREA_SET_ON) {
        TunnelArea = _TUNNEL_AREA_ON;
    }

    flag = _TUNNEL_AREA_OFF;
    select = -1;
    for (i = 0; i < sizeof(TunnelSpline_Tbl) / sizeof(TunnelSpline_Tbl[0]); i++) {
        csNo = TunnelSpline_Tbl[i][0];
        tblPt = 0;
        if (getNearLineIndex(SEARCH_ALL, CourseTable[csNo].csTbl, *CourseTable[csNo].num, &tblPt, p) < 100.0f) {
            se = (SPLINE_EVENT *) TunnelSpline_Tbl[i][1];
            for (j = 0; j < TunnelSpline_Tbl[i][2]; j++, se++) {
                if (tblPt >= se->start && tblPt <= se->end) {
                    flag = _TUNNEL_AREA_ON;
                    select = i;
                }
            }
        }
    }

    if (flag != TunnelArea) {
        if (flag == _TUNNEL_AREA_ON) {
            TunnelArea = _TUNNEL_AREA_SET_ON;
        } else {
            TunnelArea = _TUNNEL_AREA_SET_OFF;
        }
    }

    if (TunnelArea == _TUNNEL_AREA_SET_ON) {
        if (select == 0) {
            Start_Fog(2);
        } else if (select == 1) {
            Start_Fog(1);
        }
    } else if (TunnelArea == _TUNNEL_AREA_SET_OFF) {
        Start_Fog(0);
    }

    i = playerEV.cd->gr_num >> 5;
    j = playerEV.cd->gr_num & 0x1F;
    if ((trainGridStatus[i] & (1 << j)) && playerEV.cd->pd.pos.y < 2000.0f) {
        trainGridCtrl = 1;
    } else {
        trainGridCtrl = 0;
    }
}

/*
================
cableCarControl

Drives a cable car along its line: updates its steering target, waits at the turntable until released onto
the return track, slows for obstacles ahead, adjusts gas and brake, and rings its bell when near the player
================
*/
static void cableCarControl(CAR *ev)
{
    NLpoint3 *csTbl;
    int csTblPtEnd;
    int i;
    int dry;
    float TspeedV;
    float d;
    NLpoint3 vt;    // unused in the original as well

    csTbl = CourseTable[ev->courseNo].csTbl;
    csTblPtEnd = *CourseTable[ev->courseNo].num;
    getNearLineIndex(SEARCH_FIRST_F, csTbl, csTblPtEnd, &ev->csTblPt, &ev->p);

    i = ev->csTblPt + 2;
    ev->tp.x += (csTbl[i].x - ev->tp.x) * 0.2f;
    ev->tp.y += (csTbl[i].y - ev->tp.y) * 0.2f;
    ev->tp.z += (csTbl[i].z - ev->tp.z) * 0.2f;

    ev->dangerFlag = DANGER_LEVEL_0;
    if (ev->csTblPt >= csTblPtEnd - 3) {
        ev->dangerFlag = DANGER_LEVEL_4;
        if ((ev->courseNo == CSTBL_CRAZY_4_CABLE_1
                && (cableStationCtrl & 0xF0) == (CTRL_CABLE_DEPARTURE_STANDBY << 4))
                || (ev->courseNo == CSTBL_CRAZY_4_CABLE_2
                && (cableStationCtrl & 0xF) == CTRL_CABLE_DEPARTURE_STANDBY)) {
            ev->courseNo = CourseTable[ev->courseNo].csCtrl->next[0];
            ev->csTblPt = 0;
            csTbl = CourseTable[ev->courseNo].csTbl;
            csTblPtEnd = *CourseTable[ev->courseNo].num;
            getNearLineIndex(SEARCH_FIRST_F, csTbl, csTblPtEnd, &ev->csTblPt, &ev->p);
            ev->tp = csTbl[ev->csTblPt + 2];
        }
    } else if (ev->csTblPt > csTblPtEnd - 8) {
        ev->dangerFlag = DANGER_LEVEL_2;
    } else if (ev->colliobj.flag_j & 0x5FFF) {
        ev->dangerFlag = DANGER_LEVEL_5;
    } else {
        i = courseStatusGet(ev->courseNo, ev->csTblPt, CS_CHAIN_1, 10) >> 1;
        if (i & 0x1F) {
            ev->dangerFlag = DANGER_LEVEL_4;
        } else if (i) {
            ev->dangerFlag = DANGER_LEVEL_3;
        }
    }

    ev->steer += getSteering(ev, &dry);

    TspeedV = CourseSpeedTable[CourseTable[ev->courseNo].csCtrl->flag & 0xF];
    switch (ev->dangerFlag) {
    case DANGER_LEVEL_5:
    case DANGER_LEVEL_4:
        TspeedV = 0.0f;
        break;
    case DANGER_LEVEL_3:
        TspeedV = 3.0f / 21.6f;
        break;
    case DANGER_LEVEL_2:
        TspeedV = 7.0f / 21.6f;
        break;
    case DANGER_LEVEL_1:
        TspeedV = 10.0f / 21.6f;
        break;
    case DANGER_LEVEL_0:
        break;
    }

    ev->brake = 0.0f;
    d = nlAbs(TspeedV - ev->speedV);
    if (TspeedV == 0.0f) {
        ev->accel = 0.0f;
        ev->brake = ev->Taccel;
    } else {
        if (ev->speedV <= TspeedV) {
            if (ev->accel < ev->Taccel * 2.0f) {
                ev->accel += MIN(ev->Taccel * 0.03f, 0.001f);
            }
        } else if (d < 5.0f / 21.6f) {
            ev->accel *= 0.5f;
        } else {
            ev->accel = 0.0f;
            if (d > 10.0f / 21.6f) {
                ev->brake = ev->Taccel * 0.5f;
            }
        }
        if (ev->accel > ev->Taccel * 2.0f) {
            ev->accel = ev->Taccel;
        }
    }

    if (ev->colliobj.distance < 800.0f && !(GlbCntr & 0x7F)) {
        Sound_Request(sndBellTable[(GlbCntr & 0x180) >> 7], 2);
    }
}

/*
================
trainCarControl

Drives a lead train or subway car along its loop: follows the track, stops for obstacles or station platforms
for a random wait, controls gas and brake, and triggers brake or horn sounds when its danger level changes
near the player
================
*/
static void trainCarControl(CAR *ev)
{
    NLpoint3 *csTbl;
    int csTblPtEnd;
    int i;
    int dry;
    float TspeedV;
    float d;
    NLpoint3 vt;    // unused in the original as well
    int dangerFlagBK;
    SPLINE_EVENT *se;
    int *tbl;

    csTbl = CourseTable[ev->courseNo].csTbl;
    csTblPtEnd = *CourseTable[ev->courseNo].num;
    getNearLineIndex(SEARCH_FIRST_F, csTbl, csTblPtEnd, &ev->csTblPt, &ev->p);

    i = ev->csTblPt + 2;
    if (i >= csTblPtEnd) {
        i -= csTblPtEnd;
    }
    ev->tp.x += (csTbl[i].x - ev->tp.x) * 0.2f;
    ev->tp.y += (csTbl[i].y - ev->tp.y) * 0.2f;
    ev->tp.z += (csTbl[i].z - ev->tp.z) * 0.2f;

    dangerFlagBK = ev->dangerFlag;
    ev->dangerFlag = DANGER_LEVEL_0;
    if (ev->colliobj.flag_j & 0x3FFF) {
        ev->dangerFlag = DANGER_LEVEL_5;
    } else {
        i = courseStatusGet(ev->courseNo, ev->csTblPt, CS_CHAIN_1, 10) >> 1;
        if (i & 0x1F) {
            ev->dangerFlag = DANGER_LEVEL_4;
        } else if (i) {
            ev->dangerFlag = DANGER_LEVEL_3;
        } else {
            tbl = TrainStation_Tbl[ev->courseNo - CSTBL_CRAZY_DC_TRAIN_01];
            se = (SPLINE_EVENT *) tbl[1];
            dry = 0;

            for (i = 0; i < tbl[2]; i++, se++) {
                if (ev->csTblPt > se->start && ev->csTblPt < se->end) {
                    if (tbl[0] > 0) {
                        if (ev->csTblPt >= se->end - 2) {
                            tbl[0]--;
                            ev->dangerFlag = DANGER_LEVEL_4;
                        } else if (ev->csTblPt >= se->end - 10) {
                            ev->dangerFlag = DANGER_LEVEL_3;
                        } else {
                            ev->dangerFlag = DANGER_LEVEL_1;
                        }
                    }
                    dry++;
                }
            }

            if (!dry) {
                tbl[0] = (extRand() & 1) * 300;
            }
        }
    }

    ev->steer += getSteering(ev, &dry);

    TspeedV = CourseSpeedTable[CourseTable[ev->courseNo].csCtrl->flag & 0xF];
    switch (ev->dangerFlag) {
    case DANGER_LEVEL_5:
    case DANGER_LEVEL_4:
        TspeedV = 0.0f;
        break;
    case DANGER_LEVEL_3:
        TspeedV = 20.0f / 21.6f;
        break;
    case DANGER_LEVEL_2:
        TspeedV = 40.0f / 21.6f;
        break;
    case DANGER_LEVEL_1:
        TspeedV = 60.0f / 21.6f;
        break;
    case DANGER_LEVEL_0:
        break;
    }

    ev->brake = 0.0f;
    d = nlAbs(TspeedV - ev->speedV);
    if (TspeedV == 0.0f) {
        ev->accel = 0.0f;
        ev->brake = ev->Taccel;
    } else {
        if (ev->speedV <= TspeedV) {
            if (ev->accel < ev->Taccel * 2.0f) {
                ev->accel += MIN(ev->Taccel * 0.03f, 0.001f);
            }
        } else if (d < 5.0f / 21.6f) {
            ev->accel *= 0.5f;
        } else {
            ev->accel = 0.0f;
            if (d > 10.0f / 21.6f) {
                ev->brake = ev->Taccel * 0.5f;
            }
        }
        if (ev->accel > ev->Taccel * 2.0f) {
            ev->accel = ev->Taccel;
        }
    }

    if (ev->colliobj.distance < 800.0f) {
        if (ev->dangerFlag - dangerFlagBK > 0) {
            if (ev->dangerFlag == DANGER_LEVEL_5) {
                Sound_Request(0x100004B, 1);
            }
            if (ev->dangerFlag - dangerFlagBK >= 3) {
                Sound_Request(0x1000048, 1);
            } else if (ev->dangerFlag - dangerFlagBK >= 2) {
                Sound_Request(0x1000047, 1);
            }
        } else if (ev->dangerFlag - dangerFlagBK < 0) {
            Sound_Request(0x1000046, 1);
        }
    }
}

/*
================
CableControlInit

Starts the controller for the two cable car turntables on the arcade course and spawns two cable cars on each
direction of the line
================
*/
void CableControlInit(int tableNo)
{
    CABLE_CONTROL *ev;
    COURSE_TABLE *CSTBL;

    cableStationCtrl = 0;
    ev = nlSetEvent(sizeof(CABLE_CONTROL), CableControlMain);
    if (!ev) {
        return;
    }

    ev->tableNo = tableNo;
    ev->turnTblNo[0] = 0;
    ev->flag[0] = CTRL_CABLE_RUN;
    ev->p[0].x = 5300.0f;
    ev->p[0].y = 1370.2f;
    ev->p[0].z = 3100.0f;
    ev->ry[0] = ev->try[0] = 0;
    ev->timer[0] = 0;
    ev->turnTblNo[1] = 4;
    ev->flag[1] = CTRL_CABLE_RUN;
    ev->p[1].x = 5150.0f;
    ev->p[1].y = -1049.8f;
    ev->p[1].z = 11530.0f;
    ev->ry[1] = ev->try[1] = 0x6000;
    ev->timer[1] = 0;
    ev->soundControl = 0;

    CSTBL = &CourseTable[CSTBL_CRAZY_4_CABLE_1];
    TrainCarInit(CAR_CABLE, CSTBL_CRAZY_4_CABLE_1, CSTBL->csTbl + *CSTBL->num - 10);
    TrainCarInit(CAR_CABLE, CSTBL_CRAZY_4_CABLE_1, CSTBL->csTbl + *CSTBL->num - 160);
    CSTBL = &CourseTable[CSTBL_CRAZY_4_CABLE_2];
    TrainCarInit(CAR_CABLE, CSTBL_CRAZY_4_CABLE_2, CSTBL->csTbl + *CSTBL->num - 10);
    TrainCarInit(CAR_CABLE, CSTBL_CRAZY_4_CABLE_2, CSTBL->csTbl + *CSTBL->num - 160);
}

/*
================
RailroadControl

Starts the console course's railroad controller and spawns the lead cars for the two surface train lines and
the two subway lines
================
*/
void RailroadControl(void)
{
    RAILROAD_CONTROL *ev;
    CAR *tev;
    COURSE_TABLE *CSTBL;
    int i;

    ev = nlSetEvent(sizeof(RAILROAD_CONTROL), RailroadControlMain);
    if (!ev) {
        return;
    }

    ev->soundControl = 0;
    trainSoundCtrl = 0;

    for (i = CSTBL_CRAZY_DC_TRAIN_01; i <= CSTBL_CRAZY_DC_TRAIN_02; i++) {
        CSTBL = &CourseTable[i];
        tev = TrainCarInit(CAR_RAILROAD_A, i, CSTBL->csTbl + *CSTBL->num - 10);
        tev->calcFlag &= ~0x1;
    }
    for (i = CSTBL_CRAZY_DC_TRAIN_03; i <= CSTBL_CRAZY_DC_TRAIN_04; i++) {
        CSTBL = &CourseTable[i];
        tev = TrainCarInit(CAR_SUBWAY_A, i, CSTBL->csTbl + *CSTBL->num - 10);
        tev->calcFlag &= ~0x1;
    }
}

/*
================
TrainCarInit

Spawns a cable car or a lead train or subway car on the given course, placing it near the end of the spline
when setPoint is NULL, and returns the new event
================
*/
CAR *TrainCarInit(int carNo, int courseNo, NLpoint3 *setPoint)
{
    CAR *ev;

    if (carNo == CAR_CABLE) {
        ev = nlSetEvent(sizeof(CAR), CableCarMain);
    } else {
        ev = nlSetEvent(sizeof(CAR), TrainCarMain);
    }
    if (!ev) {
        // BUG: returns without a value
        return;
    }

    ev->entryNo = EntryNo++;
    CarEntryNum++;
    ev->carNo = carNo;
    ev->courseNo = courseNo;
    if (!setPoint) {
        ev->p = CourseTable[courseNo].csTbl[*CourseTable[courseNo].num - 10];
    } else {
        ev->p = *setPoint;
    }
    PcarEvInit(ev);

    ev->Taccel = 1000.0f / ev->weight * 0.01f + 0.06f;
    courseStatusEntry(ev->courseNo, ev->csTblPt);
    calcCheckExec(ev, ev->calcFlag);

    return ev;
}

/*
================
TrailerInit

Spawns a trailer behind a convoy cab tev, offset backwards by chainNo lengths along the cab's heading and
aligned with the ground or course height
================
*/
void TrailerInit(CAR *tev, int chainNo)
{
    CAR *ev;
    NLpoint3 *csTbl;
    NLpoint3 vt;
    ColliData *CD;

    ev = nlSetEventNext(sizeof(CAR), TrailerMain, tev);
    if (!ev) {
        return;
    }

    ev->entryNo = EntryNo++;
    CarEntryNum++;
    ev->carNo = CAR_CONVOY_TLR + (extRand() & 1);
    ev->courseNo = tev->courseNo;
    ev->p = tev->p;
    ev->csTblPt = tev->csTblPt;
    vt.x = vt.y = 0.0f;
    vt.z = -(chainNo * 100.0f);
    nlPushUnitMatrix();
    nlRotateAY(tev->r.y);
    nlCalcVector(&vt, &vt);
    nlAddVector(&ev->p, &vt);
    nlPopMatrix(1);

    PcarEvInit(ev);

    if (!ev->courseNo) {
        CD = GetCollision2D(&ev->p, 30.0f);
        if (CD->surface != COL_SFC_NONE) {
            ev->p.y = CD->t + 1.0f;
        }
    } else {
        csTbl = CourseTable[ev->courseNo].csTbl;
        ev->p.y = csTbl[ev->csTblPt].y + 1.0f;
    }

    ev->v = tev->v;
    ev->r = tev->r;
    courseStatusEntry(ev->courseNo, ev->csTblPt);
    courseStatusEntry(ev->courseNo, ev->csTblPt + 1);
    calcCheckExec(ev, ev->calcFlag);
}

/*
================
TrainInit

Spawns a following car behind a lead train or subway car tev at six spline points per chainNo step behind it,
using the tail car model when chainNo is 5
================
*/
void TrainInit(CAR *tev, int chainNo)
{
    CAR *ev;
    NLpoint3 *csTbl;
    NLpoint3 vt;    // unused in the original as well

    ev = nlSetEventNext(sizeof(CAR), TrainMain, tev);
    if (!ev) {
        return;
    }

    ev->entryNo = EntryNo++;
    CarEntryNum++;
    if (chainNo == 5) {
        ev->carNo = tev->carNo + 2;
    } else {
        ev->carNo = tev->carNo + 1;
    }
    ev->courseNo = tev->courseNo;
    ev->csTblPt = tev->csTblPt - chainNo * 6;
    getCoursePointMove(&ev->courseNo, &ev->csTblPt, CS_CHAIN_1);
    csTbl = CourseTable[ev->courseNo].csTbl;
    ev->p = csTbl[ev->csTblPt];

    PcarEvInit(ev);

    csTbl = CourseTable[ev->courseNo].csTbl;
    ev->p.y = csTbl[ev->csTblPt].y + 1.0f;
    ev->v = tev->v;
    ev->r = tev->r;
    courseStatusEntry(ev->courseNo, ev->csTblPt);
    courseStatusEntry(ev->courseNo, ev->csTblPt + 1);
    calcCheckExec(ev, ev->calcFlag);
}

/*
================
CableControlMain

Runs the arcade course's two cable car turntables: aligns each platform to an incoming car, rotates the car
around to the return track, blocks cross traffic when a car crosses the street, manages cable car and
turntable sounds, and draws both turntables
================
*/
static void CableControlMain(CABLE_CONTROL *ev)
{
    CAR *cableEv;
    NLpoint3 *csTbl;
    int csTblPtEnd;
    int i;
    int j;
    int dry;
    NLvector vt;

    i = playerEV.cd->gr_num;
    if (i < GRID_STARTAREA || i > GRID_SEASIDE) {
        return;
    }

    for (i = 0; i < 2; i++) {
        switch (ev->flag[i]) {
        case CTRL_CABLE_RUN:
            if (courseStatusGet(CSTBL_CRAZY_4_CABLE_2 - i, *CourseTable[CSTBL_CRAZY_4_CABLE_2 - i].num - 1,
                    CS_CHAIN_1, -16)) {
                ev->flag[i]++;
                csTbl = CourseTable[CSTBL_CRAZY_4_CABLE_2 - i].csTbl;
                csTblPtEnd = *CourseTable[CSTBL_CRAZY_4_CABLE_2 - i].num;
                csTbl += csTblPtEnd - 3;
                ev->ry[i] += 0x8000;
                ev->try[i] = nlArcTan2(csTbl[2].x - csTbl[0].x, csTbl[2].z - csTbl[0].z) & 0xFFFF;
            }
            break;
        case CTRL_CABLE_ARRIVE_STANDBY:
            if (ev->ry[i] == ev->try[i]) {
                ev->flag[i]++;
            } else {
                ev->ry[i] += convergeRotLimit(ev->ry[i], ev->try[i], 0.5f, 24.0f);
                if (abs((Sint16) ((Uint16) ev->ry[i] - (Uint16) ev->try[i])) < 24) {
                    ev->ry[i] = ev->try[i];
                }
            }
            break;
        case CTRL_CABLE_ARRIVE_WAIT:
            cableEv = (CAR *) ev;
            for (j = 0; j < 4; j++) {
                cableEv = (CAR *) cableEv->evnt.evNxt;
                if (cableEv->courseNo == CSTBL_CRAZY_4_CABLE_2 - i && cableEv->csTblPt > 290
                        && nlAbs(cableEv->speedV) < 0.002f) {
                    ev->flag[i]++;
                    csTbl = CourseTable[CSTBL_CRAZY_4_CABLE_1 + i].csTbl;
                    ev->try[i] = nlArcTan2(csTbl[2].x - csTbl[0].x, csTbl[2].z - csTbl[0].z) & 0xFFFF;
                    ev->timer[i] = 180;
                    break;
                }
            }
            break;
        case CTRL_CABLE_ARRIVE:
            if (--ev->timer[i] == 0) {
                ev->flag[i]++;
            }
            break;
        case CTRL_CABLE_TURN:
            if (ev->ry[i] == ev->try[i]) {
                ev->flag[i]++;
                ev->timer[i] = 180;
            } else {
                dry = convergeRotLimit(ev->ry[i], ev->try[i], 0.5f, 24.0f);
                if (abs(dry) >= 24) {
                    ev->ry[i] += dry;
                } else {
                    ev->ry[i] = ev->try[i];
                }

                cableEv = (CAR *) ev;
                for (j = 0; j < 4; j++) {
                    cableEv = (CAR *) cableEv->evnt.evNxt;
                    if (cableEv->courseNo == CSTBL_CRAZY_4_CABLE_2 - i && cableEv->csTblPt > 290) {
                        nlPushUnitMatrix();
                        nlRotateAY(cableEv->r.y);
                        nlRotateAX(cableEv->r.x);
                        nlRotateAZ(cableEv->r.z);
                        nlRotateAY(dry);
                        getYXZrot(&cableEv->r);
                        nlSubVector3op(&vt, &cableEv->colliobj.pos, &ev->p[i]);
                        nlUnitMatrix();
                        nlRotateAY(dry);
                        nlCalcVector(&vt, &vt);
                        nlAddVector(&vt, &ev->p[i]);
                        cableEv->colliobj.pos = vt;
                        nlPopMatrix(1);
                        break;
                    }
                }
            }
            break;
        case CTRL_CABLE_DEPARTURE_WAIT:
            if (--ev->timer[i] == 0) {
                ev->flag[i]++;
            }
            break;
        case CTRL_CABLE_DEPARTURE_STANDBY:
            ev->flag[i] = CTRL_CABLE_RUN;
            break;
        }

        cableStationCtrl &= ~(0xF << ev->turnTblNo[i]);
        cableStationCtrl |= ev->flag[i] << ev->turnTblNo[i];

        if (courseStatusGet(CSTBL_CRAZY_4_CABLE_2 - i, *CourseTable[CSTBL_CRAZY_4_CABLE_2 - i].num - 17,
                CS_CHAIN_1, 23)) {
            courseStatusEntry(CSTBL_CRAZY_4_CABLE_2 - i, *CourseTable[CSTBL_CRAZY_4_CABLE_2 - i].num - 18);
        }
    }

    if (courseStatusGet(CSTBL_CRAZY_4_CABLE_2, 7, CS_CHAIN_1, 14)) {
        courseStatusEntry(CSTBL_CRAZY_4_POPULAR_A_14, *CourseTable[CSTBL_CRAZY_4_POPULAR_A_14].num - 2);
    }

    j = dry = 0;
    cableEv = (CAR *) ev;
    for (i = 0; i < 4; i++) {
        cableEv = (CAR *) cableEv->evnt.evNxt;
        if (cableEv->carNo == CAR_CABLE && cableEv->colliobj.distance < 800.0f) {
            j |= 0x1;
        }
    }
    for (i = 0; i < 2; i++) {
        if (nlLength(&playerEV.cd->pd.pos, &ev->p[i]) < 800.0f
                && (ev->flag[i] == CTRL_CABLE_ARRIVE_STANDBY || ev->flag[i] == CTRL_CABLE_TURN)) {
            dry |= 0x2;
        }
    }

    if (j != (ev->soundControl & 0x1)) {
        if (j) {
            ev->soundControl |= 0x1;
            Sound_Request(0x1000040, 1);
        } else {
            ev->soundControl &= ~0x1;
            Sound_Request(0x2000040, 1);
        }
    }

    if (dry != (ev->soundControl & 0x2)) {
        if (dry) {
            ev->soundControl |= 0x2;
            Sound_Request(0x1000041, 1);
        } else {
            ev->soundControl &= ~0x2;
            Sound_Request(0x2000041, 1);
        }
    }

    for (i = 0; i < 2; i++) {
        nlPushMatrix(NULL);
        nlTranslateV(&ev->p[i]);
        nlRotateAY(ev->ry[i]);
        nlObjPutUseViewMatrix((int *) 1881);    // CABLE_DAI.shp
        nlPopMatrix(1);
    }
}

/*
================
RailroadControlMain

Starts and stops the surface train and subway loop sounds when nearby moving trains enter or leave earshot,
suppressing subway sounds while the subway camera is inactive
================
*/
static void RailroadControlMain(RAILROAD_CONTROL *ev)
{
    int i;
    NLvector vt;    // unused in the original as well

    for (i = 0; i < 4; i++) {
        if (i >= 2 && !SubwayCamera) {
            trainSoundCtrl &= ~0xC;
        }
        if ((trainSoundCtrl & (1 << i)) != (ev->soundControl & (1 << i))) {
            if (trainSoundCtrl & (1 << i)) {
                ev->soundControl |= 1 << i;
                if (i == 0) {
                    Sound_Request(0x1000049, 1);
                } else if (i == 1) {
                    Sound_Request(0x1000045, 0);
                } else if (i == 2) {
                    Sound_Request(0x100004A, 1);
                } else if (i == 3) {
                    Sound_Request(0x1000044, 0);
                }
            } else {
                ev->soundControl &= ~(1 << i);
                if (i == 1) {
                    Sound_Request(0x2000045, 0);
                } else if (i == 3) {
                    Sound_Request(0x2000044, 0);
                }
            }
        }
    }
    trainSoundCtrl = 0;
}

/*
================
CableCarMain

Per-frame update for a cable car while the player is in the cable car district: runs near-miss checks, line
driving, ground physics, rendering queue entry, and collision syncing
================
*/
static void CableCarMain(CAR *ev)
{
    ColliData *CD;
    NLpoint3 vt;
    NLvector a;
    int i;
    float mntRz = 0.0f;

    i = playerEV.cd->gr_num;
    if (i < GRID_STARTAREA || i > GRID_SEASIDE) {
        return;
    }

    a = ev->v;
    technicalCheck(ev);

    ev->calcFlag |= 0xD;
    cableCarControl(ev);

    if (ev->calcFlag & 0x8) {
        ev->p = ev->colliobj.pos;
        ev->v = ev->colliobj.vec;
        nlScaleVector(&ev->rotvec.moment, &ev->rotvec.moment, 0.2f);
        ev->momentRz = mntRz = nlInnerProduct(&ev->rotvec.moment, &ev->rotvec.vz);
    }

    if (ev->calcFlag & 0x4) {
        ev->v.y -= 0.07350001f;
        if (ev->touch > 0) {
            ev->touch--;
            carSteering(ev);
            carResistance(ev);
        }
        nlScaleVector(&ev->v, &ev->v, 0.9998f);
        nlAddVector(&ev->p, &ev->v);
        CD = GetCollision2D(&ev->p, 30.0f);
        if (CD->surface != COL_SFC_NONE) {
            ev->h = CD->normal;
            ev->groundY = CD->t;
            carMultiCollision(ev, 28.5f);
            if (ev->p.y < ev->groundY) {
                ev->p.y = ev->groundY;
                carColliReflection(ev);
                ev->touch += 5.0f;
            }
        } else {
            dropOutCheck(ev);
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
    nlScaleVector(&ev->rotvec.moment, &ev->rotvec.moment, 0.9f);
    GetRotVec4Ang(&ev->rotvec, ev->r.x, ev->r.y, ev->r.z);
    ev->brush.flag = 0;
}

/*
================
TrailerMain

Per-frame update for a convoy trailer: removes itself when its cab marks it inactive, otherwise follows the
hitch behind the preceding event, clamps its jackknife angle, updates ground contact, and queues itself for
rendering
================
*/
static void TrailerMain(CAR *ev)
{
    CAR *tev;
    ColliData *CD;
    NLpoint3 tp;
    NLpoint3 pBK;
    NLpoint3 vt;
    NLpoint3 vt2;
    int dry;

    technicalCheck(ev);

    if (!(ev->calcFlag & 0x1)) {
        KillColliObj(&ev->colliobj);
        nlCloseEvent(ev);
        CarEntryNum--;
        return;
    }

    tev = (CAR *) ev->evnt.evBfr;
    nlPushUnitMatrix();
    nlTranslateV(&tev->p);
    nlRotateAY(tev->r.y);
    nlRotateAX(tev->r.x);
    nlRotateAZ(tev->r.z);
    nlTranslate(0.0f, tev->sus + tev->biasY, -32.0f);
    nlGetTranslate(&tp);
    nlPopMatrix(1);

    ev->calcFlag = tev->calcFlag;
    ev->brake = tev->brake;

    pBK = ev->p;
    ev->p = ev->colliobj.pos;
    ev->v = ev->colliobj.vec;

    ev->v.y -= 0.07350001f;
    nlAddVector(&ev->p, &ev->v);
    CD = GetCollision2D(&ev->p, 30.0f);
    if (CD->surface != COL_SFC_NONE) {
        ev->h = CD->normal;
        ev->groundY = CD->t;
        if (ev->p.y < ev->groundY) {
            ev->p.y = ev->groundY;
            carColliReflection(ev);
        }
    }

    nlPushUnitMatrix();
    vt2.x = vt2.y = 0.0f;
    vt2.z = 1.0f;
    nlSubVector3op(&vt, &tp, &ev->p);
    nlUnitVector(&vt);
    nlRotateV(&vt2, &vt);
    getYXZrot(&ev->r);

    nlPushUnitMatrix();
    nlRotateAX(-ev->r.x);
    nlRotateAY(-ev->r.y);
    nlCalcVector(&ev->h, &vt);
    ev->r.z = -nlArcTan2(vt.x, vt.y);
    nlPopMatrix(1);
    nlPopMatrix(1);

    nlSubVector3op(&vt, &tp, &ev->p);
    vt2 = vt;
    nlScaleUnitVector(&vt2, &vt2, 100.0f);
    nlSubVector(&vt, &vt2);
    nlAddVector(&ev->p, &vt);

    dry = convergeRot(ev->r.y, tev->r.y, 1.0f);
    if (nlAbs(dry) > 0x3000) {
        if (dry < 0) {
            dry += 0x3000;
        } else {
            dry -= 0x3000;
        }
        nlPushUnitMatrix();
        nlSubVector3op(&vt, &ev->p, &tp);
        nlRotateAY(dry);
        nlCalcVector(&vt, &vt2);
        nlAddVector3op(&ev->p, &tp, &vt2);
        ev->r.y += dry;
        nlPopMatrix(1);
    }

    nlSubVector3op(&ev->v, &ev->p, &pBK);
    carResistance(ev);
    nlScaleVector(&ev->v, &ev->v, 0.9998f);
    ev->groundR = ev->r;

    getNearCourseIndex(SEARCH_FIRST_FR, CS_CHAIN_1, &ev->courseNo, &ev->csTblPt, &ev->p);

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
    ev->rotvec.moment = F3_gZERO;
    GetRotVec4Ang(&ev->rotvec, ev->r.x, ev->r.y, ev->r.z);
    ev->brush.flag = 0;
}

/*
================
getPointToLine

Finds the point on course spline csNo (near tblPt) that lies at distance dist from p, searching forward when
flag is non-negative and backward when flag is negative
================
*/
static NLpoint3 getPointToLine(int flag, float dist, NLpoint3 *p, int csNo, int tblPt)
{
    NLpoint3 ptF;
    NLpoint3 ptB;
    NLpoint3 ptCtr;
    float d;
    float dt;
    int i;

    getNearCourseIndex(SEARCH_FIRST_FR, CS_CHAIN_1, &csNo, &tblPt, p);
    ptF = CourseTable[csNo].csTbl[tblPt];
    if (flag >= 0) {
        i = 1;
    } else {
        i = -1;
    }

    while (1) {
        tblPt += i;
        getCoursePointMove(&csNo, &tblPt, CS_CHAIN_1);
        ptB = ptF;
        ptF = CourseTable[csNo].csTbl[tblPt];
        d = nlLength(p, &ptF);
        if (d > dist) {
            dt = d;
            while (1) {
                nlGetAverageVector(&ptF, &ptB, 0.5f, 0.5f, &ptCtr);
                d = nlLength(p, &ptCtr);
                if (d > dist) {
                    ptF = ptCtr;
                } else {
                    ptB = ptCtr;
                }
                d = nlAbs(d - dist);
                if (nlAbs(d - dt) < 0.001f) {
                    break;
                }
                dt = d;
            }
            break;
        }
    }

    return ptCtr;
}

/*
================
TrainCarMain

Per-frame update for a lead surface train or subway car: spawns or dismisses its five trailing cars based on
distance and zone, requests running sounds, drives the car along its loop, and blocks road crossings as it
passes through them
================
*/
static void TrainCarMain(CAR *ev)
{
    ColliData *CD;
    NLpoint3 vt;
    NLpoint3 tp;    // unused in the original as well
    NLpoint3 pBK;   // never read
    NLvector a;
    int i;
    int j;
    float mntRz = 0.0f;
    NLpoint3 fp;    // unused in the original as well
    NLpoint3 rp;    // unused in the original as well
    CAR *tev;
    float len;      // our name

    technicalCheck(ev);

    ev->calcFlag |= 0xC;
    len = nlLength(&playerEV.cd->pd.pos, &ev->p);
    if (len < 3000.0f
            && ((ev->carNo == CAR_SUBWAY_A && SubwayCamera)
            || (ev->carNo == CAR_RAILROAD_A && trainGridCtrl == 1))) {
        if (!(ev->calcFlag & 0x1)) {
            ev->calcFlag |= 0x1;
            for (i = 5; i > 0; i--) {
                TrainInit(ev, i);
            }
        }
    } else if (ev->calcFlag & 0x1) {
        ev->calcFlag &= ~0x1;
        tev = ev;
        for (i = 0; i < 5; i++) {
            tev = (CAR *) tev->evnt.evNxt;
            tev->calcFlag &= ~0x1;
        }
    }

    if (len < 800.0f && ev->speedV > 15.0f / 21.6f) {
        if (ev->carNo == CAR_RAILROAD_A) {
            trainSoundCtrl |= 0x3;
        } else if (ev->carNo == CAR_SUBWAY_A) {
            trainSoundCtrl |= 0xC;
        }
    }

    trainCarControl(ev);

    a = ev->v;
    if (ev->calcFlag & 0x8) {
        pBK = ev->p;    // never read
        nlScaleVector(&ev->rotvec.moment, &ev->rotvec.moment, 0.2f);
        ev->momentRz = mntRz = nlInnerProduct(&ev->rotvec.moment, &ev->rotvec.vz);
    }

    if (ev->calcFlag & 0x4) {
        ev->v.y -= 0.07350001f;
        if (ev->touch > 0) {
            ev->touch--;
            carSteering(ev);
            carResistance(ev);
        }
        nlScaleVector(&ev->v, &ev->v, 0.9998f);
        nlAddVector(&ev->p, &ev->v);
        CD = GetCollision2D(&ev->p, 30.0f);
        if (CD->surface != COL_SFC_NONE) {
            ev->h = CD->normal;
            ev->groundY = CD->t;
            carMultiCollision(ev, 45.0f);
            if (ev->p.y < ev->groundY) {
                ev->p.y = ev->groundY;
                carColliReflection(ev);
                ev->touch += 5.0f;
            }
        } else {
            dropOutCheck(ev);
        }
        if (ev->touch > 10) {
            ev->touch = 10;
        }
        ev->touch = 10;
        getNearLineIndex(SEARCH_FIRST_FR, CourseTable[ev->courseNo].csTbl, *CourseTable[ev->courseNo].num,
                &ev->csTblPt, &ev->p);
        nlSubVector3op(&a, &ev->v, &a);
        carBalance(ev, &a);
        ev->groundR = ev->r;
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
    nlScaleVector(&ev->rotvec.moment, &ev->rotvec.moment, 0.9f);
    GetRotVec4Ang(&ev->rotvec, ev->r.x, ev->r.y, ev->r.z);
    ev->brush.flag = 0;

    if (ev->courseNo == CSTBL_CRAZY_DC_TRAIN_01) {
        for (i = 0; i < sizeof(TrainSignal_01_Tbl) / sizeof(TrainSignal_01_Tbl[0]); i++) {
            if (ev->csTblPt >= TrainSignal_01_Tbl[i].start && ev->csTblPt <= TrainSignal_01_Tbl[i].end) {
                for (j = 0; j < 4; j++) {
                    courseStatusEntry(TrainSignal_Tbl[i][j], *CourseTable[TrainSignal_Tbl[i][j]].num - 1);
                }
                break;
            }
        }
    } else if (ev->courseNo == CSTBL_CRAZY_DC_TRAIN_02) {
        for (i = 0; i < sizeof(TrainSignal_02_Tbl) / sizeof(TrainSignal_02_Tbl[0]); i++) {
            if (ev->csTblPt >= TrainSignal_02_Tbl[i].start && ev->csTblPt <= TrainSignal_02_Tbl[i].end) {
                for (j = 0; j < 4; j++) {
                    courseStatusEntry(TrainSignal_Tbl[i][j], *CourseTable[TrainSignal_Tbl[i][j]].num - 1);
                }
                break;
            }
        }
    }
}

/*
================
TrainMain

Per-frame update for a trailing surface train or subway car: removes itself when marked inactive, otherwise
places its front and rear bogies along the track behind the preceding car, aligns its body and bogie angles
to the ground and spline, queues itself for rendering, and requests running sounds when moving near the player
================
*/
static void TrainMain(CAR *ev)
{
    CAR *tev;
    ColliData *CD;
    NLpoint3 tp;
    NLpoint3 pBK;
    NLpoint3 vt;
    NLpoint3 vt2;
    NLpoint3 fp;
    NLpoint3 rp;

    technicalCheck(ev);

    if (!(ev->calcFlag & 0x1)) {
        KillColliObj(&ev->colliobj);
        nlCloseEvent(ev);
        CarEntryNum--;
        return;
    }

    tev = (CAR *) ev->evnt.evBfr;
    nlPushUnitMatrix();
    nlTranslateV(&tev->p);
    nlRotateAY(tev->r.y);
    nlRotateAX(tev->r.x);
    nlRotateAZ(tev->r.z);
    nlTranslate(0.0f, tev->sus + tev->biasY, -85.0f);
    nlGetTranslate(&tp);
    nlPopMatrix(1);

    ev->calcFlag = tev->calcFlag;
    ev->brake = tev->brake;
    ev->dangerFlag = tev->dangerFlag;

    pBK = ev->p;

    ev->v.y -= 0.07350001f;

    fp = getPointToLine(-1, 40.0f, &tp, ev->courseNo, tev->csTblPt);
    rp = getPointToLine(-1, 90.0f, &fp, ev->courseNo, ev->csTblPt);

    CD = GetCollision2D(&fp, 10.0f);
    if (CD->surface != COL_SFC_NONE) {
        ev->h = CD->normal;
        fp.y = CD->t;
        ev->groundY = CD->t;
    }

    CD = GetCollision2D(&rp, 10.0f);
    if (CD->surface != COL_SFC_NONE) {
        nlGetAverageVector(&ev->h, &CD->normal, 0.5f, 0.5f, &ev->h);
        rp.y = CD->t;
        ev->groundY = (CD->t + ev->groundY) * 0.5f;
    }

    nlGetAverageVector(&fp, &rp, 0.5f, 0.5f, &ev->p);

    nlPushUnitMatrix();
    vt2.x = vt2.y = 0.0f;
    vt2.z = 1.0f;
    nlSubVector3op(&vt, &fp, &rp);
    nlUnitVector(&vt);
    nlRotateV(&vt2, &vt);
    getYXZrot(&ev->r);

    nlPushUnitMatrix();
    nlRotateAX(-ev->r.x);
    nlRotateAY(-ev->r.y);
    nlCalcVector(&ev->h, &vt);
    ev->r.z = -nlArcTan2(vt.x, vt.y);
    nlPopMatrix(1);
    nlPopMatrix(1);

    nlSubVector3op(&ev->v, &ev->p, &pBK);

    tp = getPointToLine(1, 30.0f, &fp, ev->courseNo, ev->csTblPt);
    nlSubVector(&fp, &tp);
    tp = getPointToLine(1, 30.0f, &rp, ev->courseNo, ev->csTblPt);
    nlSubVector(&rp, &tp);

    nlPushUnitMatrix();
    nlRotateAZ(-ev->r.z);
    nlRotateAX(-ev->r.x);
    nlRotateAY(-ev->r.y);
    nlCalcVector(&fp, &vt);
    ev->steer = nlArcTan2(vt.x, vt.z);
    nlCalcVector(&rp, &vt);
    ev->roll.y = nlArcTan2(vt.x, vt.z);
    nlPopMatrix(1);

    ev->groundR = ev->r;

    getNearCourseIndex(SEARCH_FIRST_FR, CS_CHAIN_1, &ev->courseNo, &ev->csTblPt, &ev->p);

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
    ev->rotvec.moment = F3_gZERO;
    GetRotVec4Ang(&ev->rotvec, ev->r.x, ev->r.y, ev->r.z);
    ev->brush.flag = 0;

    if (nlLength(&playerEV.cd->pd.pos, &ev->p) < 800.0f && ev->speedV > 15.0f / 21.6f) {
        if (ev->carNo < CAR_SUBWAY_A) {
            trainSoundCtrl |= 0x2;
        } else {
            trainSoundCtrl |= 0x8;
        }
    }
}
