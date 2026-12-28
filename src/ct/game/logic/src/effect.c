// effect.c -- smoke, spray, bubbles and flames, the marks and noises of the car's tires, and the helicopter

#include "common.h"
#include "nlvect.h"

// Sounds are numbers for Sound_Request: 0x1000000 starts one, 0x2000000 stops it. nlsnd.c has the list

// Our names. The number of an object is its place in gPs2_Obj, where its file's name is
#define OBJ_SMOKE_1 ((int *) 253)                           // EK_smokeS1
#define OBJ_SMOKE_2 ((int *) 254)                           // EK_smokeS2
#define OBJ_SMOKE_3 ((int *) 255)                           // EK_smokeS3
#define OBJ_SMOKE_4 ((int *) 256)                           // EK_smokeS4
#define OBJ_SPRAY ((int *) 257)                             // EK_splash1
#define OBJ_BUBBLE ((int *) 259)                            // OZ_awa (awa means foam)
#define OBJ_SHADOW ((int *) 1121)                           // OY_obj_shadow
#define OBJ_HELICOPTER ((int *) 1879)                       // BT_SOBJ_Heri
#define OBJ_HELICOPTER_ROTOR ((int *) 1880)                 // BT_SOBJ_Heri_Propera

static int tire_stress[4] = { 0 };
static int tire_old_flag[4] = { 0 };
static int sound_rock = 0;
static int sound_rock_timer = 0;
static int sound_wood = 0;
static int sound_wood_timer = 0;
float Jump_Distance = 0.0f;
static NLpoint3 Jump_Pos = { 0.0f };
float SeaLevel;
static int jump_count;
static int jump_wall_flag;
static int jump_tip;
static int drift_count;
static int drift_tip;
static NLpoint3 heli_dest;
static NLpoint3 heli_look;
static HeliEv *ptrHeliEv;
static int heli_flag;

/*
================
InitEffect

For a new run: forgets the marks of the tires, the jump and the drift, and chooses how high the water of the course stands.
================
*/
void InitEffect(void)
{
    int i;
    static int *obj_tbl[8] = {
        OBJ_SMOKE_1, OBJ_SMOKE_2, OBJ_SMOKE_3, OBJ_SMOKE_4, OBJ_SPRAY, OBJ_SPRAY, OBJ_SPRAY, OBJ_SPRAY
    };

    for (i = 0; i < 4; i++) {
        tire_stress[i] = tire_old_flag[i] = 0;
    }
    sound_rock = sound_rock_timer = sound_wood = sound_wood_timer = 0;
    jump_count = 30;
    jump_wall_flag = 0;
    drift_count = 30;
    jump_tip = drift_tip = 1;

    if (CourseMode == COURSE_ID_COURSE4) {
        SeaLevel = -1237.0f;
    } else if (CourseMode == COURSE_ID_DC3) {
        SeaLevel = -30.0f;
    } else {
        if (MiniGame_No == BOX_FLAG) {
            SeaLevel = -9.8f;
        } else {
            SeaLevel = 0.0f;
        }
    }

    nlli_transl_line[2] |= 0x800000;
}

/*
================
Put2DObj

Draws a flat object at the current place, facing the camera.
================
*/
void Put2DObj(int *obj, Float scaleX, Float scaleY)
{
    nlPushMultiViewMatrix();
    nlUnitRotation();
    nlScale(scaleX, scaleY, 1.0f);
    nlObjPut(obj);
    nlPopMatrix(1);
}

/*
================
Put2DObjUp

The same, but nearer to the camera by up, so that nothing around it hides it. It looks as large as it would further back.
================
*/
void Put2DObjUp(int *obj, Float scaleX, Float scaleY, Float up)
{
    NLpoint3 pos;

    nlPushMultiViewMatrix();
    nlGetTranslate(&pos);
    if (pos.z < -up) {
        up = (pos.z + up) / pos.z;
        nlUnitMatrix();
        nlScale(up, up, up);
        nlTranslateV(&pos);
        nlScale(scaleX, scaleY, 1.0f);
        nlObjPut(obj);
    }
    nlPopMatrix(1);
}

/*
================
Put2DObjUpAlpha

The same for an object that one can see through, with the alpha of Ps2_SetObjAlpha.
================
*/
void Put2DObjUpAlpha(int *obj, Float scaleX, Float scaleY, Float up)
{
    NLpoint3 pos;

    nlPushMultiViewMatrix();
    nlGetTranslate(&pos);
    if (pos.z < -up) {
        up = (pos.z + up) / pos.z;
        nlUnitMatrix();
        nlScale(up, up, up);
        nlTranslateV(&pos);
        nlScale(scaleX, scaleY, 1.0f);
        Ps2_ObjPutAlpha(obj);
    }
    nlPopMatrix(1);
}

/*
================
PutSmoke

The event of a cloud behind a tire: it rises, grows and fades away in half a second. kind 1 is the bluish smoke of a drift, 2 the brown dust of soft
ground.
================
*/
static void PutSmoke(EffectEv *ev)
{
    static int *obj_tbl[4] = { OBJ_SMOKE_1, OBJ_SMOKE_2, OBJ_SMOKE_3, OBJ_SMOKE_4 };
    int *obj;

    obj = obj_tbl[ev->num];
    nlPushUnitMatrix();
    nlTranslateV(&ev->pos);
    Ps2_SetObjAlpha((Float) ev->count / 30.0f);
    if (ev->kind == 2) {
        SetFadeColorBaseMulti(0.8f, 0.6f, 0.3f);
        Put2DObjUpAlpha(obj, ev->scale, ev->scale * 0.7f, 4.0f);
        ResetFadeColor();
    } else if (ev->kind == 1) {
        nlObjPutSetFadeColorBase(0.8f, 0.8f, 1.0f);
        Put2DObjUpAlpha(obj, ev->scale, ev->scale * 0.7f, 4.0f);
        ResetFadeColor();
    } else {
        Put2DObjUpAlpha(obj, ev->scale, ev->scale * 0.6f, 4.0f);
    }
    Ps2_ResetObjAlpha();
    nlPopMatrix(1);

    ev->count--;
    if (ev->count <= 0) {
        nlCloseEvent(ev);
        return;
    }

    nlAddVector(&ev->pos, &ev->vec);
    nlScaleVector(&ev->vec, &ev->vec, 0.95f);
    ev->pos.y += 0.05f;
    if (ev->kind == 0) {
        ev->scale += 0.08f;
    } else {
        ev->scale += 0.09f;
    }
}

/*
================
PutSpray

The event of a splash of water: it flies up, falls and grows.
================
*/
static void PutSpray(EffectEv *ev)
{
    nlPushUnitMatrix();
    nlTranslateV(&ev->pos);
    nlObjPutSetFadeColorBase(1.0f, 1.0f, 1.0f);
    Put2DObjUpAlpha(OBJ_SPRAY, ev->scale, ev->scale, 4.0f);
    ResetFadeColor();
    nlPopMatrix(1);
    ev->count--;
    if (ev->count <= 0) {
        nlCloseEvent(ev);
        return;
    }
    nlAddVector(&ev->pos, &ev->vec);
    nlScaleVector(&ev->vec, &ev->vec, 0.95f);
    ev->vec.y -= 0.166666f;
    ev->scale += 0.08f;
}

/*
================
SetEffect

Starts a cloud at pos that moves with vec, and lets the controller rumble. kind is 0 or 1 for smoke, 2 for dust and 3 for water.
================
*/
void SetEffect(NLpoint3 *pos, NLvector *vec, int kind)
{
    EffectEv *ev;

    if (kind == 3) {
        ev = nlSetEvent(sizeof(EffectEv), PutSpray);
    } else {
        ev = nlSetEvent(sizeof(EffectEv), PutSmoke);
    }
    if (ev) {
        ev->pos = *pos;
        ev->pos.y -= 2.0f;
        ev->vec = *vec;
        ev->scale = nlRandom() * 0.2f + 0.2f;
        ev->num = nlRand() & 3;
        ev->count = 30;
        ev->kind = kind;

        switch (kind) {
        case 1:
            ev->scale *= 1.5f;
            ndPuru2Start(TaxiSW[0].Puru2Port, 0x10000, 0);
            break;
        case 2:
            ev->scale *= 2.0f;
            ndPuru2Start(TaxiSW[0].Puru2Port, 0x10000, 1);
            break;
        case 3:
            {
                float f;

                f = nlScalor(vec) - 0.4f;
                ev->vec.x += nlRandom() - 0.5;
                ev->vec.y += f * 0.1f + 0.3f + nlRandom();
                ev->vec.z += nlRandom() - 0.5;
                ev->count = 20;
                ndPuru2Start(TaxiSW[0].Puru2Port, 0x10000, 2);
            }
            break;
        }
    }
}

/*
================
PutBubble

The event of an air bubble, which rises until it is at the surface of the sea.
================
*/
static void PutBubble(EffectEv *ev)
{
    nlPushUnitMatrix();
    nlTranslateV(&ev->pos);
    nlObjPutSetFadeColorBase(1.0f, 1.0f, 1.0f);
    Put2DObjUp(OBJ_BUBBLE, ev->scale, ev->scale, 4.0f);
    ResetFadeColor();
    nlPopMatrix(1);

    nlAddVector(&ev->pos, &ev->vec);
    if (ev->pos.y >= SeaLevel) {
        nlCloseEvent(ev);
        return;
    }

    nlScaleVector(&ev->vec, &ev->vec, 0.9f);
    ev->vec.x += (nlRandom() - 0.5f) * 0.1f;
    ev->vec.y += 0.05f;
    ev->vec.z += (nlRandom() - 0.5f) * 0.1f;
    ev->scale += 0.01f;
}

/*
================
SetBubble

Starts an air bubble at pos that moves with vec at first.
================
*/
void SetBubble(NLpoint3 *pos, NLvector *vec)
{
    EffectEv *ev;

    ev = nlSetEvent(sizeof(EffectEv), PutBubble);
    if (!ev) {
        return;
    }
    ev->pos = *pos;
    ev->vec = *vec;
    ev->scale = nlRandom() * 0.2f + 0.2f;
}

/*
================
ExecEffect

Once in each frame: what the four tires leave behind, the bonus for a long jump or drift, the noise of the water that the car stands in, and that of
what it has run into. vec is the car's movement.
================
*/
void ExecEffect(CAR_TIRE *tire, NLvector *vec)
{
    Float v;
    Float f;
    int flag;
    int water_flag;
    int jump_flag;
    int drift_flag;
    int i;                                                  // our name
    static int water_flag_old;
    static int water_sound = 0;
    static Uint32 snd_rock_tbl[8] = {
        0x1000000, 0x1000000, 0x1000000, 0x1000001, 0x1000001, 0x1000002, 0x1000002, 0x1000003
    };
    static Uint32 snd_wood_tbl[8] = {
        0x1000002, 0x1000002, 0x1000002, 0x1000002, 0x1000002, 0x1000002, 0x1000002, 0x1000002
    };

    v = nlScalor(vec);
    nlLocate(3, 50);

    drift_flag = (Uint16) (Car_Data[0].pd.ang.y - Car_Data[0].moveY);
    if (CourseMode != COURSE_ID_DCM
            || (CourseMode == COURSE_ID_DCM && MiniGame_No != BOX_DRIFT && MiniGame_No != BOX_TURN
                    && MiniGame_No != BOX_BOUND && MiniGame_No != BOX_ZIGZAG && MiniGame_No != BOX_ZIGZAG_2
                    && MiniGame_No != BOX_THROUGH)
            || (CourseMode == COURSE_ID_DCM && (MiniGame_No == BOX_THROUGH || MiniGame_No == BOX_DRIFT)
                    && (Car_Data[0].pd.ang.z < 0x800 || Car_Data[0].pd.ang.z > 0xF800))) {
        if (drift_flag > 0x1800 && drift_flag < 0xE800 && v > 2.0f) {
            drift_flag = 2;
        } else if (drift_flag > 0x1000 && drift_flag < 0xF000 && v > 1.0f) {
            drift_flag = 1;
        } else {
            drift_flag = 0;
        }
    } else {
        drift_flag = 0;
    }

    water_flag = 0;
    jump_flag = 0;
    for (i = 0; i < 4; i++) {
        if (tire->flag < 0) {
            tire_stress[i] = 100;
            if (CourseMode != COURSE_ID_DCM
                    || (CourseMode == COURSE_ID_DCM && MiniGame_No != BOX_DRIFT && MiniGame_No != BOX_TURN
                            && MiniGame_No != BOX_BOUND && MiniGame_No != BOX_ZIGZAG && MiniGame_No != BOX_ZIGZAG_2
                            && MiniGame_No != BOX_THROUGH && MiniGame_No != BOX_PARTY)) {
                jump_flag++;
            }
        } else {
            if (tire->flag == COL_SFC_GRASS || tire->flag == COL_SFC_TUTI
                    || tire->flag == COL_SFC_SUNA || tire->flag == COL_SFC_SEA) {
                flag = 2;
            } else if (tire->flag == COL_SFC_WATER) {
                flag = 3;
                water_flag++;
            } else {
                flag = 0;
            }

            if (tire_old_flag[i] != tire->flag) {
                if (flag != 0) {
                    tire_stress[i] = 100;
                }
            }

            if (i < 2) {
                f = Car_Data[0].slipF_ratioR - 0.6f;
            } else {
                f = Car_Data[0].slipR_ratioR - 0.4f;
            }

            if (drift_flag != 0 && flag == 0) {
                f = 1.0f;
                flag = 1;
            }

            if (f > 0.0f || (flag != 0 && v > 1.0f)) {
                tire_stress[i]++;
            }

            if (flag == 3) {
                if (tire_stress[i] > 0 && v > 0.4f) {
                    SetEffect(&tire->pos, vec, 3);
                    tire_stress[i] = 0;
                }
            } else if (tire_stress[i] >= 6) {
                SetEffect(&tire->pos, vec, flag);
                tire_stress[i] = 0;
                if (tire->flag == COL_SFC_SEA) {
                    SetBubble(&tire->pos, vec);
                }
            }
            tire_old_flag[i] = tire->flag;
        }
        tire++;
    }

    if (Car_Data[0].CKflag == 1) {
        if (jump_flag == 4) {
            if (--jump_count == 0 && jump_wall_flag == 0) {
                setTechnicalBonus(1, jump_tip);
                jump_count = 20;
                jump_tip++;
            }
            if (Car_Data[0].QColli.flag & 0x80007FFE) {
                jump_wall_flag = 1;
            }
        } else {
            jump_count = 30;
            jump_wall_flag = 0;
            jump_tip = 1;
            if (drift_flag == 2) {
                if (--drift_count == 0) {
                    setTechnicalBonus(2, drift_tip);
                    drift_count = 15;
                    drift_tip++;
                }
            } else {
                drift_count = 20;
                drift_tip = 1;
            }
        }
    } else {
        jump_count = 30;
        jump_wall_flag = 0;
        drift_count = 30;
        jump_tip = drift_tip = 1;
    }

    if (water_flag != 0 && water_flag_old == 0) {
        Sound_Request(0x1000038, 0);
        Sound_Request(0x1000036, 1);
        water_sound = 1;
    } else if (water_flag == 0 && water_flag_old != 0) {
        Sound_Request(0x2000038, 0);
        Sound_Request(0x1000037, 1);
        water_sound = 0;
    } else if (water_flag != 0 && water_flag_old != 0) {
        if (water_sound != 0) {
            if (v < 0.4f) {
                Sound_Request(0x2000038, 0);
                Sound_Request(0x1000036, 0);
                water_sound = 0;
            }
        } else if (v > 0.4f) {
            Sound_Request(0x1000038, 0);
            water_sound = 1;
        }
    }
    water_flag_old = water_flag;

    if (sound_rock_timer != 0) {
        if (sound_rock == 0) {
            sound_rock_timer--;
        }
    } else if (sound_rock != 0) {
        sound_rock_timer = 6;
        Sound_Request(snd_rock_tbl[nlRand() & 7], 0);
    }

    if (sound_wood_timer != 0) {
        if (sound_wood == 0) {
            sound_wood_timer--;
        }
    } else if (sound_wood != 0 && sound_rock_timer == 0) {
        sound_wood_timer = 6;
        Sound_Request(snd_wood_tbl[nlRand() & 7], 0);
    }

    sound_rock = sound_wood = 0;
}

/*
================
PutCollisionEffect

The car has run into something: sparks and a hard noise, or with bit 0 of flag a wooden one. ExecEffect makes the noises.
================
*/
void PutCollisionEffect(NLpoint3 *pos, NLvector *vec, int flag)
{
    if ((flag & 1) == 0) {
        SetSpark(pos, vec, 4);
        ndPuru2Start(TaxiSW[0].Puru2Port, 0x1000000, 0);
        sound_rock++;
    } else {
        sound_wood++;
    }
}

/*
================
PutFlame

The event of a flame on the screen, which shrinks and fades. Nothing starts it.
================
*/
static void PutFlame(Effect2DEv *ev)
{
    static NLsprarg sprite = {
        txn_TT_test_fire, 0.0f, 0.0f, 0.5f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0, 0.5f, 2, 9994, 0, 0, { 0 }
    };

    sprite.x = ev->pos.x;
    sprite.y = ev->pos.y;
    sprite.z = ev->count * 0.03f;
    sprite.zm_x = ev->scale;
    sprite.zm_y = ev->scale;
    sprite.trnsl = ev->count * 0.08f;
    nlObjPutSetFadeColorBase(1.0f, ev->count * 0.1f, ev->count * 0.03f);
    nlSprPut(&sprite);
    ResetFadeColor();

    ev->count--;
    if (ev->count > 0) {
        ev->pos.x += ev->vec.x;
        ev->pos.y += ev->vec.y;
        ev->scale *= 0.95f;
    } else {
        nlCloseEvent(ev);
    }
}

/*
================
SetFlame

Empty: nothing starts a flame.
================
*/
void SetFlame(Float x, Float y)
{
}

/*
================
HelicopterEv

The event of the helicopter: it flies towards heli_dest and turns its nose to heli_look. The rotor's lift (pow) carries it, and it leans to where it
wants to go. It ends when it is far enough from the car after the player has left its part of the course.
================
*/
static void HelicopterEv(HeliEv *ev)
{
    ColliData *colli_data;
    NLvector v;
    Sint16 ang;
    Float f;

    nlScaleVector(&v, &ev->vec, 120.0f);
    nlAddVector(&v, &ev->pos);
    nlSubVector3op(&v, &heli_dest, &v);
    v.y = 0.0f;
    f = nlUnitVector(&v);

    if (ev->pos.y < heli_dest.y) {
        ev->pow += 0.005f;
    } else if (ev->pos.y > heli_dest.y + 50.0f) {
        ev->pow -= 0.005f;
    }
    ev->pow += (0.1666666f - ev->pow) * 0.1f;
    if (ev->pow < 0.0f) {
        ev->pow = 0.0f;
    }

    if (f > 500.0f) {
        if (nlInnerProduct(&v, &ev->rotv.vz) > 0.7f) {
            nlAddVector(&ev->vec, &ev->rotv.vz);
        }
        ev->pow += 0.005f;
        f = 500.0f;
    }

    nlScaleVector(&v, &v, f / 500.0f);
    nlAddVector(&v, (NLvector *) &Eyp);
    nlSubVector(&v, &ev->rotv.vy);
    nlOuterProduct(&ev->rotv.vy, &v, &v);
    f = nlScalor(&v);

    nlPushUnitMatrix();
    nlTranslateV(&ev->pos);
    if (f > 0.0f) {
        nlRotate(&v, (Angle) (f * 50.0f));
    }
    MultiRot4Vec(&ev->rotv);
    nlRotateAY(ev->ang);
    nlObjPutUseViewMatrix(OBJ_HELICOPTER);
    GetRotVec(&ev->rotv);
    nlPushMatrix(NULL);
    nlQuickInvertMatrix();
    nlCalcPoint(&heli_look, &v);
    nlPopMatrix(1);
    nlRotateAY(ev->rot);
    nlObjPutUseViewMatrix(OBJ_HELICOPTER_ROTOR);
    nlPopMatrix(1);

    ang = nlArcTan2(-v.x, v.z);
    if (ang > 0x1000) {
        ang = 0x1000;
    }
    if (ang < -0x1000) {
        ang = -0x1000;
    }
    ev->ang -= ang >> 10;
    ev->ang *= 0.98f;
    nlScaleVector(&ev->vec, &ev->vec, 0.98f);
    ev->vec.y -= 0.1666666f;
    nlScaleVector(&v, &ev->rotv.vy, ev->pow);
    nlAddVector(&ev->vec, &v);
    nlAddVector(&ev->pos, &ev->vec);

    colli_data = GetCollision2D(&ev->pos, 40.0f);
    if (colli_data->surface != COL_SFC_NONE) {
        NLvector v;

        if (ev->pos.y < colli_data->t + 100.0f) {
            ev->pow += 0.01f;
        }
        if (ev->pos.y - 15.0f < colli_data->t) {
            ev->pos.y = colli_data->t + 15.0f;
            if (ev->vec.y < 0.0f) {
                ev->vec.y *= -0.6f;
            }
            nlScaleVector(&ev->vec, &ev->vec, 0.9f);
        }
        CalcShadow4Normal(&v, &colli_data->normal);
        nlPushUnitMatrix();
        nlTranslateV(&colli_data->pos);
        CalcShadow2Matrix(&v);
        nlScale(20.0f, 20.0f, 20.0f);
        nlTranslate(0.0f, 0.1f, 0.0f);
        nlSetScaleFactor(20.0f);
        nlObjPutUseViewMatrix(OBJ_SHADOW);
        nlPopMatrix(1);
    }

    ev->rot += ev->pow * 1000.0f + 8225.0f;
    f = nlLength2(&ev->pos, &Car_Data[0].pd.pos);
    if (f > 2000.0f * 2000.0f && heli_flag != 0) {
        Sound_Request(0x2000043, 0);
    }
    if (f > 4000.0f * 4000.0f && heli_flag != 0) {
        nlCloseEvent(ev);
        ptrHeliEv = NULL;
    }
}

/*
================
SetHelicopter

Starts the helicopter at its place on the course.
================
*/
static void SetHelicopter(void)
{
    HeliEv *ev;                                             // our name

    ev = nlSetEvent(sizeof(HeliEv), HelicopterEv);
    ptrHeliEv = ev;
    if (!ev) {
        return;
    }
    ev->pos.x = 8860.0f;
    ev->pos.y = -200.0f;
    ev->pos.z = -3487.0f;
    ev->vec = ZERO_POINT;
    ev->ang = 0;
    ev->rotv = UNIT_ROTATEVECTOR;
    ev->pow = 0.16666666f;
    ev->rot = 0;
    heli_dest = ev->pos;
}

/*
================
InitHelicopter

It can appear once in a run.
================
*/
void InitHelicopter(void)
{
    ptrHeliEv = NULL;
    heli_flag = 0;
}

/*
================
ExecHelicopter

Lets the helicopter take off when the player comes into its part of the course (group 8), and fly ahead of the car until the player leaves that part.
================
*/
void ExecHelicopter(void)
{
    if (!ptrHeliEv) {
        if (heli_flag != 0 || Car_Data[0].gr_num != 8) {
            return;
        }
        SetHelicopter();
        Sound_Request(0x1000043, 0);
        return;
    }
    if (heli_flag == 0) {
        nlScaleVector(&heli_dest, &Car_Data[0].RVec.vz, 1000.0f);
        heli_dest.y += 200.0f;
        nlAddVector(&heli_dest, &Car_Data[0].pd.pos);
        heli_look = Car_Data[0].pd.pos;
        if (Car_Data[0].gr_num != 8) {
            heli_flag++;
            heli_dest = ZERO_POINT;
            heli_dest.y += 2000.0f;
        }
    }
}
