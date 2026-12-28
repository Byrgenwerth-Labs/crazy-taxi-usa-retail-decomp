// set_obj.c -- roadside props and obstacles: spawning groups near the taxi, tumbling physics and drawing

#include "common.h"
#include "nlvect.h"

static Float set_obj_set_len;
static Float set_obj_del_len;
static int Setobj_Loop_Start;
static int Setobj_Loop_End;
DefPos *DefPosTbl;
DefPos *DEF_POS_END;

/*
================
SetObjFly

Draws a placed object and, once it has been knocked loose, updates its motion, spin and ground bounces until it comes to rest
================
*/
void SetObjFly(SetObj *obj)
{
    NLpoint3 fpos;
    NLpoint3 pos;
    NLpoint3 *pos_ptr;
    NLvector vec;
    NLvector v;
    NLvector n;
    ColliFlag *flag_ptr;
    ColliData *collidata;
    Float f;
    int i;
    int num;
    int flag;

    if (obj->colliobj.flag) {
        obj->flag = 1;
        if ((obj->colliobj.flag & (1 << COLLI_OBJ_ID_PLAYER)) && obj->obj != (int *) 2629) { // pin.shp
            if (obj->colliobj.force > 0.01f) {
                Sound_Request(obj->ptr->sound, 1);
            }
        }
    }

    f = nlScalor(&obj->rotv.moment);
    if (f <= 0.001f && obj->flag == 5) {
        obj->rotv.moment = obj->colliobj.vec = obj->oldv = ZERO_POINT;
        obj->flag = 0;
    }
    if (obj->flag == 0 && obj->colliobj.distance >= 1000.0f) {
        return;
    }

    nlPushUnitMatrix();
    nlTranslateV(&obj->colliobj.pos);
    if (f > 0.001f) {
        nlRotate(&obj->rotv.moment, (Angle) (f * (65536.0f / (2.0f * PI)) + 0.5f) & 0xFFFF);
    }
    MultiRot4Vec(&obj->rotv);
    if (obj->colliobj.distance < 1000.0f) {
        nlObjPutUseViewMatrix(obj->obj);
    }
    if (obj->flag == 0) {
        nlPopMatrix(1);
        return;
    }

    GetRotVec(&obj->rotv);
    nlScaleVector(&obj->colliobj.vec, &obj->colliobj.vec, 0.98f);
    nlScaleVector(&obj->rotv.moment, &obj->rotv.moment, 0.96f);

    obj->colliobj.vec.y -= 1.0f / 6.0f;
    nlAddVector(&obj->colliobj.pos, &obj->colliobj.vec);
    CheckColliWall(&obj->colliobj.pos, obj->ptr->r);

    fpos = ZERO_POINT;
    f = 0.0f;
    pos_ptr = obj->ptr->pos;
    flag_ptr = obj->ptr->flag;
    for (num = flag = 0, i = obj->ptr->num; i; i--, flag_ptr++) {
        if (flag_ptr->length < 0.0f) {
            nlCalcPoint(pos_ptr++, &pos);
            nlOuterProduct(&obj->rotv.vy, &Eyp, &vec);
            nlOuterProduct(&obj->rotv.vy, &vec, &vec);
            nlScaleUnitVector(&vec, &vec, -flag_ptr->length);
            nlAddVector(&pos, &vec);
        } else {
            nlCalcVector(pos_ptr++, &pos);
            if ((pos.y -= flag_ptr->length) > 0.0f) {
                continue;
            }
            nlAddVector(&pos, &obj->colliobj.pos);
        }

        collidata = GetCollision2D(&pos, 10.0f);
        if (collidata->surface != COL_SFC_NONE) {
            Float d;

            d = pos.y - collidata->t;
            if (d < 0.0f) {
                nlAddVector(&fpos, &pos);
                if (d < f) {
                    f = d;
                }
                num++;
                flag += flag_ptr->flag;
            }
        }
    }

    if (num) {
        collidata = GetCollision2D(&pos, 10.0f);
        n = collidata->normal;

        nlScaleVector(&fpos, &fpos, 1.0f / (Float) num);
        nlSubVector(&fpos, &obj->colliobj.pos);
        obj->colliobj.pos.y -= f;

        nlOuterProduct(&obj->rotv.moment, &fpos, &vec);
        nlAddVector(&vec, &obj->colliobj.vec);
        f = -nlInnerProduct(&vec, &n);
        if (f > 0.0f) {
            if (obj->flag < 3) {
                Float t;

                t = nlInnerProduct(&n, &fpos);
                t = -t * t;
                t += nlScalor2(&fpos);
                t = nlSqrt(t);
                t *= obj->ptr->I;

                nlScaleVector(&v, &n, f);
                nlAddVector(&v, &vec);
                nlScaleVector(&v, &v, 0.01f);

                f *= 1.6f;

                nlScaleVector(&vec, &n, f * (1.0f - t));
                nlSubVector(&vec, &v);
                nlAddVector(&obj->colliobj.vec, &vec);
                nlScaleVector(&vec, &n, f * t / obj->ptr->m);
                nlSubVector(&vec, &v);
                nlOuterProduct(&fpos, &vec, &vec);
                nlAddVector(&obj->rotv.moment, &vec);
                obj->flag++;
            } else {
                nlSubVector(&obj->colliobj.vec, &vec);
                nlScaleVector(&vec, &vec, -0.3333333f / obj->ptr->m);
                nlOuterProduct(&fpos, &vec, &vec);
                nlAddVector(&obj->rotv.moment, &vec);
                if (flag >= 3) {
                    nlScaleVector(&obj->rotv.moment, &obj->rotv.moment, 0.9f);
                    obj->flag = 5;
                }
            }
        } else {
            obj->flag = 1;
        }
    }

    nlPopMatrix(1);
    if (obj->ptr->func) {
        obj->ptr->func(obj);
    }
}

/*
================
SetSetObject

Places one object from its placement entry and registers its collision shape
================
*/
static void SetSetObject(DefPos *defpos, SetObj *setobj)
{
    if (defpos->num == -1) {
        return;
    }

    setobj->colliobj.pos = defpos->pos;
    setobj->colliobj.vec = ZERO_POINT;
    setobj->colliobj.distance = 0.0f;
    nlPushUnitMatrix();
    nlRotateAY(defpos->ang);
    nlRotateAX(SetObjPtrTbl[defpos->num].def_ang_x);
    GetRotVec(&setobj->rotv);
    nlPopMatrix(1);
    setobj->rotv.moment = ZERO_POINT;
    setobj->colliobj.etc = &setobj->rotv;
    setobj->oldv = ZERO_POINT;

    if (defpos->num == 17 || defpos->num == 20 || defpos->num == 19 || defpos->num == 7 || defpos->num == 16) {
        setobj->flag = 0;
    } else {
        setobj->flag = 1;
    }
    setobj->ptr = &SetObjPtrTbl[defpos->num];
    setobj->num = defpos->kind;
    setobj->obj = SetObjObjTbl[defpos->num][defpos->kind];

    if (defpos->num == 7 || defpos->num == 8 || defpos->num == 10 || defpos->num == 14) {
        SetColliObj(&setobj->colliobj, COLLI_OBJ_ID_ETC2);
    } else if (defpos->num == 11 || defpos->num == 12 || defpos->num == 15 || defpos->num == 16) {
        SetColliObj(&setobj->colliobj, COLLI_OBJ_ID_ETC3);
    } else if (defpos->num == 19) {
        SetColliObj(&setobj->colliobj, COLLI_OBJ_ID_ETC4);
    } else if (defpos->num == 20) {
        SetColliObj(&setobj->colliobj, COLLI_OBJ_ID_ETC5);
    } else {
        SetColliObj(&setobj->colliobj, COLLI_OBJ_ID_ETC1);
    }
}

/*
================
ManageSetObject

Updates all active objects in a group, spawns missing ones when the taxi is in range,
and closes the group once every object has gone out of range
================
*/
static void ManageSetObject(DefPosEv *ev)
{
    DefPos *ptr;
    int i;
    int num;

    for (i = 0, num = 0; i < ev->defpos->num; i++) {
        if (ev->setobj[i].flag >= 0) {
            if (ev->setobj[i].colliobj.distance > set_obj_del_len) {
                KillColliObj(&ev->setobj[i].colliobj);
                ev->setobj[i].flag = -1;
            } else {
                SetObjFly(&ev->setobj[i]);
                num++;
            }
        }
    }

    if (nlLength(&ev->defpos->pos, &Car_Data[0].pd.pos) < set_obj_set_len) {
        if (num < ev->defpos->num) {
            ptr = ev->defpos->next;
            for (i = 0; ptr; ptr = ptr->next, i++) {
                if (ev->setobj[i].flag == -1) {
                    SetSetObject(ptr, &ev->setobj[i]);
                    if (MainMode == 1 && !EndingFlag) {
                        break;
                    }
                }
            }
        }
    } else if (num == 0) {
        ev->defpos->setobj = NULL;
        nlCloseEvent(ev);
    }
}

/*
================
SetManageSetObject

Starts a group event and allocates the slots for its objects
================
*/
static void SetManageSetObject(DefPos *defpos)
{
    DefPosEv *ev;
    NL_WORK *wk;
    int i;

    if ((ev = nlSetEvent(sizeof(DefPosEv), ManageSetObject))) {
        if ((wk = nlMalloc(sizeof(NL_WORK) + sizeof(SetObj) * defpos->num))) {
            ev->ev.evWrk = wk;
            wk->wkNxt = NULL;
            ev->defpos = defpos;
            ev->setobj = defpos->setobj = (SetObj *) (wk + 1);
            for (i = 0; i < defpos->num; i++) {
                ev->setobj[i].flag = -1;
            }
        } else {
            nlCloseEvent(ev);
        }
    }
}

/*
================
ExecSetObject

Adjusts the spawn range on the Dreamcast course and starts any object group that comes within range of the taxi
================
*/
void ExecSetObject(void)
{
    int i;

    if (CourseMode == COURSE_ID_DC3) {
        if (_Grid_74_82) {
            set_obj_set_len = 1000.0f;
            set_obj_del_len = 1200.0f;
        } else {
            set_obj_set_len = 1800.0f;
            set_obj_del_len = 2000.0f;
        }
    }

    for (i = Setobj_Loop_Start; i < Setobj_Loop_End; i++) {
        if (DefPosTbl[i].num > 0 && !DefPosTbl[i].setobj) {
            if (nlLength(&DefPosTbl[i].pos, &Car_Data[0].pd.pos) < set_obj_set_len) {
                SetManageSetObject(&DefPosTbl[i]);
            }
        }
    }
}

/*
================
InitSetObject

Computes each object type's bounding radius and inertia factor, clears active groups,
and selects which groups belong to the current course or Crazy Box challenge
================
*/
void InitSetObject(void)
{
    int i;
    int j;

    for (i = 0; i < 28; i++) {
        NLpoint3 *pos = SetObjPtrTbl[i].pos;
        ColliFlag *flag_ptr = SetObjPtrTbl[i].flag;
        Float max = 0.0f;
        Float f;

        for (j = 0; j < SetObjPtrTbl[i].num; j++, flag_ptr++) {
            f = nlScalor(pos++);
            if (flag_ptr->length > 0.0f) {
                f += flag_ptr->length;
            }
            if (f > max) {
                max = f;
            }
        }
        SetObjPtrTbl[i].r = max;
        SetObjPtrTbl[i].I = 2.5f / (max * max);
    }

    if (CourseMode == COURSE_ID_DCM && MiniGame_No != BOX_JAM) {
        set_obj_set_len = FLT_MAX;
        set_obj_del_len = FLT_MAX;
    } else {
        set_obj_set_len = 1800.0f;
        set_obj_del_len = 2000.0f;
    }

    for (i = 0; i < 63; i++) {
        DefPosTbl[i].setobj = NULL;
    }

    if (CourseMode == COURSE_ID_COURSE4) {
        DefPosTbl[24].next = NULL;
        DefPosTbl[24].num = 0;
    }

    if (CourseMode == COURSE_ID_DCM) {
        if (MiniGame_No == BOX_BOWLING) {
            Setobj_Loop_Start = 0;
            Setobj_Loop_End = 1;
        } else if (MiniGame_No == BOX_FLAG) {
            Setobj_Loop_Start = 1;
            Setobj_Loop_End = 3;
        } else if (MiniGame_No == BOX_RUSH) {
            Setobj_Loop_Start = 3;
            Setobj_Loop_End = 4;
        } else if (MiniGame_No == BOX_JAM) {
            Setobj_Loop_Start = 4;
            Setobj_Loop_End = 10;
        } else if (MiniGame_No == BOX_PARTY) {
            Setobj_Loop_Start = 10;
            Setobj_Loop_End = 24;
        } else {
            Setobj_Loop_Start = 24;
            Setobj_Loop_End = 58;
        }
    } else if (CourseMode == COURSE_ID_DC3) {
        Setobj_Loop_Start = 0;
        Setobj_Loop_End = i;
    } else {
        Setobj_Loop_Start = 0;
        Setobj_Loop_End = 58;
    }
}

/*
================
MoveDefPosTbl

Shifts the linked-list pointers in the loaded placement table from their original base address to where DefPosTbl now lies
================
*/
void MoveDefPosTbl(void)
{
    DefPos *ptr;
    Sint32 d;

    ptr = DefPosTbl;
    d = ptr - (DefPos *) 0x0D5F0000;
    while (ptr < DEF_POS_END) {
        if (ptr->next) {
            ptr->next += d;
        }
        ptr++;
    }
}
