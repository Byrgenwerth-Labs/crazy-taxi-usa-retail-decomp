// rin_Motion.c -- drawing and blending the motions of drivers, passengers and pedestrians

#include "common.h"

static const NLvector MPARTS_TRANSL_HEAD = { 4.4849f, 0.0f, 0.0f };
static const NLvector MPARTS_TRANSL_UPARM_L = { 3.6611f, 0.056f, -1.7876f };
static const NLvector MPARTS_TRANSL_LOWARM_L = { 2.508f, 0.0f, 0.0f };
static const NLvector MPARTS_TRANSL_HAND_L = { 2.5145f, 0.0f, 0.0f };
static const NLvector MPARTS_TRANSL_UPARM_R = { 3.6611f, 0.056f, 1.7876f };
static const NLvector MPARTS_TRANSL_LOWARM_R = { 2.508f, 0.0f, 0.0f };
static const NLvector MPARTS_TRANSL_HAND_R = { 2.5145f, 0.0f, 0.0f };
static const NLvector MPARTS_TRANSL_UPLEG_L = { 1.1603f, 0.1486f, -1.1764f };
static const NLvector MPARTS_TRANSL_LOWLEG_L = { 4.051f, 0.0f, 0.0f };
static const NLvector MPARTS_TRANSL_HEEL_L = { 4.2466f, 0.0f, 0.0f };
static const NLvector MPARTS_TRANSL_UPLEG_R = { 1.1603f, 0.1486f, 1.1764f };
static const NLvector MPARTS_TRANSL_LOWLEG_R = { 4.051f, 0.0f, 0.0f };
static const NLvector MPARTS_TRANSL_HEEL_R = { 4.2466f, 0.0f, 0.0f };
int canPutHandOpt = 1;
int canCalcIraHeadPos = 0;
int canCalcIraWaistPos = 0;
NLvector posIraHead = { 0.0f };
NLvector posIraWaist = { 0.0f };

/*
================
FcvPlay

Draws the figure from the motion curves at frame frm, relative to the caller's matrix.
The last frame wraps to the first. The hand and foot positions determine how far the elbows and knees bend
================
*/
void FcvPlay(Uint32 addr, int ManType, float frm)
{
    int **mptbl = mptbl_All[ManType];
    NLvector posUdeL;
    NLvector posUdeR;
    NLvector posAshiL;
    NLvector posAshiR;
    NLvector posChn;
    Sint32 angA;
    Sint32 angB;

    frm -= nlFloor(frm / (((FCVHEAD *) addr)->numFrames - 1)) * (((FCVHEAD *) addr)->numFrames - 1);

    nlPushMatrix(NULL);

    // The targets are relative to the caller's matrix. The file counts offsets in words from its start
    nlPushMatrix(NULL);
    FcvMultiTranslate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[5]), frm);
    nlGetTranslate(&posUdeL);
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    FcvMultiTranslate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[8]), frm);
    nlGetTranslate(&posUdeR);
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    FcvMultiTranslate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[12]), frm);
    nlGetTranslate(&posAshiL);
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    FcvMultiTranslate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[15]), frm);
    nlGetTranslate(&posAshiR);
    nlPopMatrix(1);

    FcvMultiTranslate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[0]), frm);
    FcvMultiRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[1]), frm);
    nlRotateAY(0x4000);

    // The head and both arms start at the chest
    nlPushMatrix(NULL);
    FcvMultiRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[2]), frm);
    if (mptbl[8]) {
        nlObjPutUseViewMatrix(mptbl[8]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1156);                // MP_YH_plyrA_muneB.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 307);                 // MP_YH_plyrC_muneB.shp
        break;
    case 12:
        nlObjPutUseViewMatrix((int *) 1387);                // MP_YH_pplWA_muneB.shp
        break;
    case 17:
        nlObjPutUseViewMatrix((int *) 353);                 // MP_YH_pplYA_muneB.shp
        break;
    case 18:
        nlObjPutUseViewMatrix((int *) 365);                 // MP_YH_pplYB_muneB.shp
        break;
    case 19:
        nlObjPutUseViewMatrix((int *) 378);                 // MP_YH_pplYC_muneB.shp
        break;
    case 20:
        nlObjPutUseViewMatrix((int *) 391);                 // MP_YH_pplYD_muneB.shp
        break;
    case 21:
        nlObjPutUseViewMatrix((int *) 404);                 // MP_YH_pplYE_muneB.shp
        break;
    case 23:
        nlObjPutUseViewMatrix((int *) 435);                 // MP_YH_psgAA_muneB.shp
        break;
    case 34:
        nlObjPutUseViewMatrix((int *) 681);                 // MP_YH_psgAN_muneB.shp
        break;
    case 37:
        nlObjPutUseViewMatrix((int *) 747);                 // MP_YH_psgAQ_muneB.shp
        break;
    case 53:
        nlObjPutUseViewMatrix((int *) 1108);                // MP_YH_psgCA_muneB.shp
        break;
    case 29:
    case 54:
        nlObjPutUseViewMatrix((int *) 571);                 // MP_YH_psgAI_muneB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1183);                // MP_YH_plyrA_sl_muneB.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 320);                 // MP_YH_plyrC_sl_muneB.shp
        break;
    }

    nlPushMatrix(NULL);
    nlRotateAZ(-0x4000);
    nlTranslate(0.0f, 4.4849f, 0.0f);
    FcvMultiRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[3]), frm);
    if (mptbl[1]) {
        nlObjPutUseViewMatrix(mptbl[1]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1138);                // MP_YH_plyrA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1139);                // MP_YH_plyrA_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1140);                // MP_YH_plyrA_atamaD.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1193);                // MP_YH_plyrB_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1192);                // MP_YH_plyrB_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1194);                // MP_YH_plyrB_atamaD.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 296);                 // MP_YH_plyrC_atamaB.shp
        nlObjPutUseViewMatrix((int *) 297);                 // MP_YH_plyrC_atamaC.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1246);                // MP_YH_plyrD_atamaB.shp
        break;
    case 11:
        nlObjPutUseViewMatrix((int *) 1369);                // MP_YH_pplMI_atamaB.shp
        break;
    case 13:
        nlObjPutUseViewMatrix((int *) 1393);                // MP_YH_pplWB_atamaB.shp
        break;
    case 14:
        nlObjPutUseViewMatrix((int *) 1404);                // MP_YH_pplXA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1405);                // MP_YH_pplXA_atamaC.shp
        break;
    case 15:
        nlObjPutUseViewMatrix((int *) 1422);                // MP_YH_pplXB_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1423);                // MP_YH_pplXB_atamaC.shp
        break;
    case 16:
        nlObjPutUseViewMatrix((int *) 1440);                // MP_YH_pplXD_atamaB.shp
        break;
    case 17:
        nlObjPutUseViewMatrix((int *) 346);                 // MP_YH_pplYA_atamaB.shp
        break;
    case 19:
        nlObjPutUseViewMatrix((int *) 371);                 // MP_YH_pplYC_atamaB.shp
        break;
    case 20:
        nlObjPutUseViewMatrix((int *) 384);                 // MP_YH_pplYD_atamaB.shp
        break;
    case 22:
        nlObjPutUseViewMatrix((int *) 410);                 // MP_YH_pplYF_atamaB.shp
        break;
    case 23:
        nlObjPutUseViewMatrix((int *) 426);                 // MP_YH_psgAA_atamaB.shp
        break;
    case 27:
        nlObjPutUseViewMatrix((int *) 517);                 // MP_YH_psgAE_atamaB.shp
        nlObjPutUseViewMatrix((int *) 518);                 // MP_YH_psgAE_atamaC.shp
        nlObjPutUseViewMatrix((int *) 519);                 // MP_YH_psgAE_atamaD.shp
        break;
    case 30:
        nlObjPutUseViewMatrix((int *) 585);                 // MP_YH_psgAJ_atamaB.shp
        nlObjPutUseViewMatrix((int *) 586);                 // MP_YH_psgAJ_atamaC.shp
        break;
    case 34:
        nlObjPutUseViewMatrix((int *) 672);                 // MP_YH_psgAN_atamaB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 696);                 // MP_YH_psgAO_atamaB.shp
        break;
    case 39:
        nlObjPutUseViewMatrix((int *) 782);                 // MP_YH_psgAT_atamaB.shp
        break;
    case 40:
        nlObjPutUseViewMatrix((int *) 805);                 // MP_YH_psgAU_atamaB.shp
        nlObjPutUseViewMatrix((int *) 806);                 // MP_YH_psgAU_atamaC.shp
        break;
    case 41:
        nlObjPutUseViewMatrix((int *) 828);                 // MP_YH_psgAW_atamaB.shp
        break;
    case 43:
        nlObjPutUseViewMatrix((int *) 875);                 // MP_YH_psgBA_atamaB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 897);                 // MP_YH_psgBB_atamaB.shp
        break;
    case 46:
        nlObjPutUseViewMatrix((int *) 944);                 // MP_YH_psgBD_atamaB.shp
        break;
    case 47:
        nlObjPutUseViewMatrix((int *) 967);                 // MP_YH_psgBE_atamaB.shp
        break;
    case 48:
        nlObjPutUseViewMatrix((int *) 989);                 // MP_YH_psgBF_atamaB.shp
        break;
    case 50:
        nlObjPutUseViewMatrix((int *) 1032);                // MP_YH_psgBH_atamaB.shp
        break;
    case 51:
        nlObjPutUseViewMatrix((int *) 1054);                // MP_YH_psgBI_atamaB.shp
        break;
    case 52:
        nlObjPutUseViewMatrix((int *) 1077);                // MP_YH_psgBJ_atamaB.shp
        break;
    // Models 54 to 58 share the diver's extra head piece
    case 21:
    case 54:
    case 55:
    case 57:
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 56:
        nlObjPutUseViewMatrix((int *) 875);                 // MP_YH_psgBA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 58:
        nlObjPutUseViewMatrix((int *) 1077);                // MP_YH_psgBJ_atamaB.shp
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1164);                // MP_YH_plyrA_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1165);                // MP_YH_plyrA_sl_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1166);                // MP_YH_plyrA_sl_atamaD.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1221);                // MP_YH_plyrB_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1220);                // MP_YH_plyrB_sl_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1219);                // MP_YH_plyrB_sl_atamaD.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 309);                 // MP_YH_plyrC_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 310);                 // MP_YH_plyrC_sl_atamaC.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1271);                // MP_YH_plyrD_sl_atamaB.shp
        break;
    }
    if (canCalcIraHeadPos) {
        nlGetTranslate(&posIraHead);
    }

    nlGetPushedMatrix(NULL);

    nlTranslate(3.6611f, 0.056f, -1.7876f);                 // left shoulder
    nlGetTranslate(&posChn);
    FcvMultiRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[4]), frm);

    nlPushMatrix(NULL);
    InverseKinematics(0, &posChn, &posUdeL, &angA, &angB);
    nlRotateAZ(angA);
    if (mptbl[4]) {
        nlObjPutUseViewMatrix(mptbl[4]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1147);                // MP_YH_plyrA_kata_lB.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1201);                // MP_YH_plyrB_kata_lB.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1254);                // MP_YH_plyrD_kata_lB.shp
        break;
    case 25:
        nlObjPutUseViewMatrix((int *) 474);                 // MP_YH_psgAC_kata_lB.shp
        break;
    case 32:
        nlObjPutUseViewMatrix((int *) 633);                 // MP_YH_psgAL_kata_lB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 853);                 // MP_YH_psgAZ_kata_lB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1174);                // MP_YH_plyrA_sl_kata_lB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1228);                // MP_YH_plyrB_sl_kata_lB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1279);                // MP_YH_plyrD_sl_kata_lB.shp
        break;
    }

    nlTranslate(2.508f, 0.0f, 0.0f);
    nlRotateAZ(angB);
    if (mptbl[3]) {
        nlObjPutUseViewMatrix(mptbl[3]);
    }
    switch (ManType) {
    case 4:
        nlObjPutUseViewMatrix((int *) 1252);                // MP_YH_plyrD_ude_lB.shp
        break;
    case 5:
        nlObjPutUseViewMatrix((int *) 1299);                // MP_YH_pplMC_ude_lB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1277);                // MP_YH_plyrD_sl_ude_lB.shp
        break;
    }

    nlTranslate(2.5145f, 0.0f, 0.0f);
    FcvMultiRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[6]), frm);
    if (mptbl[2]) {
        nlObjPutUseViewMatrix(mptbl[2]);
    }
    if (canPutHandOpt) {
        switch (ManType) {
        case 33:
            nlObjPutUseViewMatrix((int *) 664);             // MP_YH_psgAM_te_lB.shp
            break;
        case 36:
            nlObjPutUseViewMatrix((int *) 730);             // MP_YH_psgAP_te_lB.shp
            break;
        }
    }
    nlPopMatrix(1);

    nlGetPushedMatrix(NULL);

    nlTranslate(3.6611f, 0.056f, 1.7876f);                  // right shoulder
    nlGetTranslate(&posChn);
    FcvMultiRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[7]), frm);

    nlPushMatrix(NULL);
    InverseKinematics(0, &posChn, &posUdeR, &angA, &angB);
    nlRotateAZ(angA);
    if (mptbl[7]) {
        nlObjPutUseViewMatrix(mptbl[7]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1154);                // MP_YH_plyrA_kata_rB.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1208);                // MP_YH_plyrB_kata_rB.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1261);                // MP_YH_plyrD_kata_rB.shp
        break;
    case 25:
        nlObjPutUseViewMatrix((int *) 476);                 // MP_YH_psgAC_kata_rB.shp
        break;
    case 32:
        nlObjPutUseViewMatrix((int *) 635);                 // MP_YH_psgAL_kata_rB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 855);                 // MP_YH_psgAZ_kata_rB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1181);                // MP_YH_plyrA_sl_kata_rB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1235);                // MP_YH_plyrB_sl_kata_rB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1286);                // MP_YH_plyrD_sl_kata_rB.shp
        break;
    }

    nlTranslate(2.508f, 0.0f, 0.0f);
    nlRotateAZ(angB);
    if (mptbl[6]) {
        nlObjPutUseViewMatrix(mptbl[6]);
    }

    nlTranslate(2.5145f, 0.0f, 0.0f);
    FcvMultiRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[9]), frm);
    if (mptbl[5]) {
        nlObjPutUseViewMatrix(mptbl[5]);
    }
    if (canPutHandOpt && ManType == 35) {
        nlObjPutUseViewMatrix((int *) 715);                 // MP_YH_psgAO_te_rB.shp
    }
    nlPopMatrix(2);

    // Both legs start at the waist, independent of the turn of the chest
    nlGetPushedMatrix(NULL);

    FcvMultiRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[10]), frm);
    if (mptbl[15]) {
        nlObjPutUseViewMatrix(mptbl[15]);
    }
    switch (ManType) {
    case 2:
        nlObjPutUseViewMatrix((int *) 1217);                // MP_YH_plyrB_koshiB.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 303);                 // MP_YH_plyrC_koshiB.shp
        break;
    case 14:
        nlObjPutUseViewMatrix((int *) 1420);                // MP_YH_pplXA_koshiB.shp
        break;
    case 15:
        nlObjPutUseViewMatrix((int *) 1438);                // MP_YH_pplXB_koshiB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 702);                 // MP_YH_psgAO_koshiB.shp
        break;
    case 37:
        nlObjPutUseViewMatrix((int *) 743);                 // MP_YH_psgAQ_koshiB.shp
        break;
    case 39:
        nlObjPutUseViewMatrix((int *) 788);                 // MP_YH_psgAT_koshiB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 903);                 // MP_YH_psgBB_koshiB.shp
        break;
    case 45:
        nlObjPutUseViewMatrix((int *) 927);                 // MP_YH_psgBC_koshiB.shp
        break;
    case 46:
        nlObjPutUseViewMatrix((int *) 950);                 // MP_YH_psgBD_koshiB.shp
        break;
    case 51:
        nlObjPutUseViewMatrix((int *) 1060);                // MP_YH_psgBI_koshiB.shp
        break;
    case 29:
    case 54:
        nlObjPutUseViewMatrix((int *) 567);                 // MP_YH_psgAI_koshiB.shp
        break;
    case 31:
    case 55:
        nlObjPutUseViewMatrix((int *) 613);                 // MP_YH_psgAK_koshiB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1244);                // MP_YH_plyrB_sl_koshiB.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 316);                 // MP_YH_plyrC_sl_koshiB.shp
        break;
    }
    if (canCalcIraWaistPos) {
        nlGetTranslate(&posIraWaist);
    }

    nlPushMatrix(NULL);
    nlTranslate(1.1603f, 0.1486f, -1.1764f);               // left hip
    nlGetTranslate(&posChn);
    FcvMultiRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[11]), frm);

    nlPushMatrix(NULL);
    InverseKinematics(1, &posChn, &posAshiL, &angA, &angB);
    nlRotateAZ(angA);
    if (mptbl[11]) {
        nlObjPutUseViewMatrix(mptbl[11]);
    }
    switch (ManType) {
    case 25:
        nlObjPutUseViewMatrix((int *) 479);                 // MP_YH_psgAC_momo_lB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 704);                 // MP_YH_psgAO_momo_lB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 858);                 // MP_YH_psgAZ_momo_lB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 905);                 // MP_YH_psgBB_momo_lB.shp
        break;
    }

    nlTranslate(4.051f, 0.0f, 0.0f);
    nlRotateAZ(angB);
    if (mptbl[10]) {
        nlObjPutUseViewMatrix(mptbl[10]);
    }

    nlTranslate(4.2466f, 0.0f, 0.0f);
    FcvMultiRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[13]), frm);
    if (mptbl[9]) {
        nlObjPutUseViewMatrix(mptbl[9]);
    }
    nlPopMatrix(1);

    nlGetPushedMatrix(NULL);

    nlTranslate(1.1603f, 0.1486f, 1.1764f);                // right hip
    nlGetTranslate(&posChn);
    FcvMultiRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[14]), frm);

    nlPushMatrix(NULL);
    InverseKinematics(1, &posChn, &posAshiR, &angA, &angB);
    nlRotateAZ(angA);
    if (mptbl[14]) {
        nlObjPutUseViewMatrix(mptbl[14]);
    }
    switch (ManType) {
    case 25:
        nlObjPutUseViewMatrix((int *) 481);                 // MP_YH_psgAC_momo_rB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 706);                 // MP_YH_psgAO_momo_rB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 860);                 // MP_YH_psgAZ_momo_rB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 907);                 // MP_YH_psgBB_momo_rB.shp
        break;
    }

    nlTranslate(4.051f, 0.0f, 0.0f);
    nlRotateAZ(angB);
    if (mptbl[13]) {
        nlObjPutUseViewMatrix(mptbl[13]);
    }

    nlTranslate(4.2466f, 0.0f, 0.0f);
    FcvMultiRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[16]), frm);
    if (mptbl[12]) {
        nlObjPutUseViewMatrix(mptbl[12]);
    }

    nlPopMatrix(4);
}

/*
================
FcvStoreBuffer

Saves the figure's position, the four hand and foot targets and twelve rotations for blending or drawing.
As in FcvPlay, the last frame wraps to the first
================
*/
void FcvStoreBuffer(Uint32 addr, float frm, FCVIPBUFFER *pBuff)
{
    frm -= nlFloor(frm / (((FCVHEAD *) addr)->numFrames - 1)) * (((FCVHEAD *) addr)->numFrames - 1);

    // The four targets for the hands and feet, then the position of the whole figure
    FcvGetTranslate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[5]), frm, &pBuff->tns[1]);
    FcvGetTranslate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[8]), frm, &pBuff->tns[2]);
    FcvGetTranslate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[12]), frm, &pBuff->tns[3]);
    FcvGetTranslate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[15]), frm, &pBuff->tns[4]);
    FcvGetTranslate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[0]), frm, &pBuff->tns[0]);

    // The rotations keep their file order, skipping the five positions
    FcvGetRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[1]), frm, &pBuff->rot[0]);
    FcvGetRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[2]), frm, &pBuff->rot[1]);
    FcvGetRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[3]), frm, &pBuff->rot[2]);
    FcvGetRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[4]), frm, &pBuff->rot[3]);
    FcvGetRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[6]), frm, &pBuff->rot[4]);
    FcvGetRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[7]), frm, &pBuff->rot[5]);
    FcvGetRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[9]), frm, &pBuff->rot[6]);
    FcvGetRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[10]), frm, &pBuff->rot[7]);
    FcvGetRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[11]), frm, &pBuff->rot[8]);
    FcvGetRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[13]), frm, &pBuff->rot[9]);
    FcvGetRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[14]), frm, &pBuff->rot[10]);
    FcvGetRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[16]), frm, &pBuff->rot[11]);
}

/*
================
FcvStorePartsBuffer

Replaces one position or rotation in a saved pose. PartsID is the index in the motion file, from 0 to 16.
The motion plays through the last frame before it loops
================
*/
void FcvStorePartsBuffer(Uint32 addr, float frm, int PartsID, FCVIPBUFFER *pBuff)
{
    int BuffIndexTbl[17] = {
        0, 0, 1, 2,     // root position, then root, chest and head rotations
        3, 1, 4,        // left shoulder, hand target and hand rotation
        5, 2, 6,        // right shoulder, hand target and hand rotation
        7,              // waist
        8, 3, 9,        // left hip, foot target and foot rotation
        10, 4, 11       // right hip, foot target and foot rotation
    };

    frm -= nlFloor(frm / ((FCVHEAD *) addr)->numFrames) * ((FCVHEAD *) addr)->numFrames;

    switch (PartsID) {
    case 0:
    case 5:
    case 8:
    case 12:
    case 15:
        FcvGetTranslate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[PartsID]), frm,
                &pBuff->tns[BuffIndexTbl[PartsID]]);
        break;
    default:
        FcvGetRotate((FCVKEYINFO *) ((Uint32 *) addr + ((FCVHEAD *) addr)->ofs[PartsID]), frm,
                &pBuff->rot[BuffIndexTbl[PartsID]]);
        break;
    }
}

/*
================
FcvInterpolateBuffer

Blends the second pose into pBuff0. A ratio of 0 keeps the first pose and 1 takes the second
================
*/
void FcvInterpolateBuffer(FCVIPBUFFER *pBuff0, FCVIPBUFFER *pBuff1, float ratio)
{
    NLvector vec;
    float ratio2 = 1.0f - ratio;
    int i;
    AngleSR *pbr0;
    AngleSR *pbr1;

    for (i = 0; i < 5; i++) {
        nlGetAverageVector(&pBuff0->tns[i], &pBuff1->tns[i], ratio2, ratio, &vec);
        pBuff0->tns[i] = vec;
    }

    // GetAverageAngle takes the share of the first pose
    pbr0 = pBuff0->rot;
    pbr1 = pBuff1->rot;
    i = 0;
    while (i < 12) {
        pbr0->x = GetAverageAngle(pbr0->x, pbr1->x, ratio2);
        pbr0->y = GetAverageAngle(pbr0->y, pbr1->y, ratio2);
        pbr0->z = GetAverageAngle(pbr0->z, pbr1->z, ratio2);
        i++;
        pbr0++;
        pbr1++;
    }
}

/*
================
FcvInterpolateBuffer3op

Writes the blended pose to pResult. A ratio of 0 gives pBuff0 and 1 gives pBuff1
================
*/
void FcvInterpolateBuffer3op(FCVIPBUFFER *pBuff0, FCVIPBUFFER *pBuff1, float ratio, FCVIPBUFFER *pResult)
{
    float ratio2 = 1.0f - ratio;
    int i;                                                  // our name

    for (i = 0; i < 5; i++) {
        nlGetAverageVector(&pBuff0->tns[i], &pBuff1->tns[i], ratio2, ratio, &pResult->tns[i]);
    }

    for (i = 0; i < 12; i++) {
        pResult->rot[i].x = GetAverageAngle(pBuff0->rot[i].x, pBuff1->rot[i].x, ratio2);
        pResult->rot[i].y = GetAverageAngle(pBuff0->rot[i].y, pBuff1->rot[i].y, ratio2);
        pResult->rot[i].z = GetAverageAngle(pBuff0->rot[i].z, pBuff1->rot[i].z, ratio2);
    }
}

/*
================
FcvPlayBuffer

Draws a saved or blended pose relative to the caller's matrix. The arms and legs reach for the targets
in the buffer. The passenger's clock can use the waist and head positions saved during drawing
================
*/
void FcvPlayBuffer(FCVIPBUFFER *pBuff, int ManType)
{
    int **mptbl = mptbl_All[ManType];
    NLvector posUdeL;
    NLvector posUdeR;
    NLvector posAshiL;
    NLvector posAshiR;
    NLvector posChn;
    Sint32 angA;
    Sint32 angB;

    nlPushMatrix(NULL);

    // All four targets are relative to the same starting point
    nlPushMatrix(NULL);
    nlTranslateV(&pBuff->tns[1]);
    nlGetTranslate(&posUdeL);
    nlGetPushedMatrix(NULL);
    nlTranslateV(&pBuff->tns[2]);
    nlGetTranslate(&posUdeR);
    nlGetPushedMatrix(NULL);
    nlTranslateV(&pBuff->tns[3]);
    nlGetTranslate(&posAshiL);
    nlGetPushedMatrix(NULL);
    nlTranslateV(&pBuff->tns[4]);
    nlGetTranslate(&posAshiR);
    nlPopMatrix(1);

    nlTranslateV(&pBuff->tns[0]);
    SoftImageRotate(&pBuff->rot[0]);
    nlRotateAY(0x4000);

    // The head and both shoulders turn with the chest
    nlPushMatrix(NULL);
    SoftImageRotate(&pBuff->rot[1]);
    if (mptbl[8]) {
        nlObjPutUseViewMatrix(mptbl[8]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1156);                // MP_YH_plyrA_muneB.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 307);                 // MP_YH_plyrC_muneB.shp
        break;
    case 12:
        nlObjPutUseViewMatrix((int *) 1387);                // MP_YH_pplWA_muneB.shp
        break;
    case 17:
        nlObjPutUseViewMatrix((int *) 353);                 // MP_YH_pplYA_muneB.shp
        break;
    case 18:
        nlObjPutUseViewMatrix((int *) 365);                 // MP_YH_pplYB_muneB.shp
        break;
    case 19:
        nlObjPutUseViewMatrix((int *) 378);                 // MP_YH_pplYC_muneB.shp
        break;
    case 20:
        nlObjPutUseViewMatrix((int *) 391);                 // MP_YH_pplYD_muneB.shp
        break;
    case 21:
        nlObjPutUseViewMatrix((int *) 404);                 // MP_YH_pplYE_muneB.shp
        break;
    case 23:
        nlObjPutUseViewMatrix((int *) 435);                 // MP_YH_psgAA_muneB.shp
        break;
    case 34:
        nlObjPutUseViewMatrix((int *) 681);                 // MP_YH_psgAN_muneB.shp
        break;
    case 37:
        nlObjPutUseViewMatrix((int *) 747);                 // MP_YH_psgAQ_muneB.shp
        break;
    case 53:
        nlObjPutUseViewMatrix((int *) 1108);                // MP_YH_psgCA_muneB.shp
        break;
    case 29:
    case 54:
        nlObjPutUseViewMatrix((int *) 571);                 // MP_YH_psgAI_muneB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1183);                // MP_YH_plyrA_sl_muneB.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 320);                 // MP_YH_plyrC_sl_muneB.shp
        break;
    }

    nlPushMatrix(NULL);
    nlRotateAZ(-0x4000);
    nlTranslate(0.0f, 4.4849f, 0.0f);
    SoftImageRotate(&pBuff->rot[2]);
    if (mptbl[1]) {
        nlObjPutUseViewMatrix(mptbl[1]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1138);                // MP_YH_plyrA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1139);                // MP_YH_plyrA_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1140);                // MP_YH_plyrA_atamaD.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1193);                // MP_YH_plyrB_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1192);                // MP_YH_plyrB_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1194);                // MP_YH_plyrB_atamaD.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 296);                 // MP_YH_plyrC_atamaB.shp
        nlObjPutUseViewMatrix((int *) 297);                 // MP_YH_plyrC_atamaC.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1246);                // MP_YH_plyrD_atamaB.shp
        break;
    case 11:
        nlObjPutUseViewMatrix((int *) 1369);                // MP_YH_pplMI_atamaB.shp
        break;
    case 13:
        nlObjPutUseViewMatrix((int *) 1393);                // MP_YH_pplWB_atamaB.shp
        break;
    case 14:
        nlObjPutUseViewMatrix((int *) 1404);                // MP_YH_pplXA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1405);                // MP_YH_pplXA_atamaC.shp
        break;
    case 15:
        nlObjPutUseViewMatrix((int *) 1422);                // MP_YH_pplXB_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1423);                // MP_YH_pplXB_atamaC.shp
        break;
    case 16:
        nlObjPutUseViewMatrix((int *) 1440);                // MP_YH_pplXD_atamaB.shp
        break;
    case 17:
        nlObjPutUseViewMatrix((int *) 346);                 // MP_YH_pplYA_atamaB.shp
        break;
    case 19:
        nlObjPutUseViewMatrix((int *) 371);                 // MP_YH_pplYC_atamaB.shp
        break;
    case 20:
        nlObjPutUseViewMatrix((int *) 384);                 // MP_YH_pplYD_atamaB.shp
        break;
    case 22:
        nlObjPutUseViewMatrix((int *) 410);                 // MP_YH_pplYF_atamaB.shp
        break;
    case 23:
        nlObjPutUseViewMatrix((int *) 426);                 // MP_YH_psgAA_atamaB.shp
        break;
    case 27:
        nlObjPutUseViewMatrix((int *) 517);                 // MP_YH_psgAE_atamaB.shp
        nlObjPutUseViewMatrix((int *) 518);                 // MP_YH_psgAE_atamaC.shp
        nlObjPutUseViewMatrix((int *) 519);                 // MP_YH_psgAE_atamaD.shp
        break;
    case 30:
        nlObjPutUseViewMatrix((int *) 585);                 // MP_YH_psgAJ_atamaB.shp
        nlObjPutUseViewMatrix((int *) 586);                 // MP_YH_psgAJ_atamaC.shp
        break;
    case 34:
        nlObjPutUseViewMatrix((int *) 672);                 // MP_YH_psgAN_atamaB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 696);                 // MP_YH_psgAO_atamaB.shp
        break;
    case 39:
        nlObjPutUseViewMatrix((int *) 782);                 // MP_YH_psgAT_atamaB.shp
        break;
    case 40:
        nlObjPutUseViewMatrix((int *) 805);                 // MP_YH_psgAU_atamaB.shp
        nlObjPutUseViewMatrix((int *) 806);                 // MP_YH_psgAU_atamaC.shp
        break;
    case 41:
        nlObjPutUseViewMatrix((int *) 828);                 // MP_YH_psgAW_atamaB.shp
        break;
    case 43:
        nlObjPutUseViewMatrix((int *) 875);                 // MP_YH_psgBA_atamaB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 897);                 // MP_YH_psgBB_atamaB.shp
        break;
    case 46:
        nlObjPutUseViewMatrix((int *) 944);                 // MP_YH_psgBD_atamaB.shp
        break;
    case 47:
        nlObjPutUseViewMatrix((int *) 967);                 // MP_YH_psgBE_atamaB.shp
        break;
    case 48:
        nlObjPutUseViewMatrix((int *) 989);                 // MP_YH_psgBF_atamaB.shp
        break;
    case 50:
        nlObjPutUseViewMatrix((int *) 1032);                // MP_YH_psgBH_atamaB.shp
        break;
    case 51:
        nlObjPutUseViewMatrix((int *) 1054);                // MP_YH_psgBI_atamaB.shp
        break;
    case 52:
        nlObjPutUseViewMatrix((int *) 1077);                // MP_YH_psgBJ_atamaB.shp
        break;
    case 21:
    case 54:
    case 55:
    case 57:
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 56:
        nlObjPutUseViewMatrix((int *) 875);                 // MP_YH_psgBA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 58:
        nlObjPutUseViewMatrix((int *) 1077);                // MP_YH_psgBJ_atamaB.shp
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1164);                // MP_YH_plyrA_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1165);                // MP_YH_plyrA_sl_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1166);                // MP_YH_plyrA_sl_atamaD.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1221);                // MP_YH_plyrB_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1220);                // MP_YH_plyrB_sl_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1219);                // MP_YH_plyrB_sl_atamaD.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 309);                 // MP_YH_plyrC_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 310);                 // MP_YH_plyrC_sl_atamaC.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1271);                // MP_YH_plyrD_sl_atamaB.shp
        break;
    }
    if (canCalcIraHeadPos) {
        nlGetTranslate(&posIraHead);
    }
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlTranslate(3.6611f, 0.056f, -1.7876f);                 // left shoulder
    nlGetTranslate(&posChn);
    SoftImageRotate(&pBuff->rot[3]);

    nlPushMatrix(NULL);
    InverseKinematics(0, &posChn, &posUdeL, &angA, &angB);
    nlRotateAZ(angA);
    if (mptbl[4]) {
        nlObjPutUseViewMatrix(mptbl[4]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1147);                // MP_YH_plyrA_kata_lB.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1201);                // MP_YH_plyrB_kata_lB.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1254);                // MP_YH_plyrD_kata_lB.shp
        break;
    case 25:
        nlObjPutUseViewMatrix((int *) 474);                 // MP_YH_psgAC_kata_lB.shp
        break;
    case 32:
        nlObjPutUseViewMatrix((int *) 633);                 // MP_YH_psgAL_kata_lB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 853);                 // MP_YH_psgAZ_kata_lB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1174);                // MP_YH_plyrA_sl_kata_lB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1228);                // MP_YH_plyrB_sl_kata_lB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1279);                // MP_YH_plyrD_sl_kata_lB.shp
        break;
    }

    nlTranslate(2.508f, 0.0f, 0.0f);
    nlRotateAZ(angB);
    if (mptbl[3]) {
        nlObjPutUseViewMatrix(mptbl[3]);
    }
    switch (ManType) {
    case 4:
        nlObjPutUseViewMatrix((int *) 1252);                // MP_YH_plyrD_ude_lB.shp
        break;
    case 5:
        nlObjPutUseViewMatrix((int *) 1299);                // MP_YH_pplMC_ude_lB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1277);                // MP_YH_plyrD_sl_ude_lB.shp
        break;
    }

    nlTranslate(2.5145f, 0.0f, 0.0f);
    SoftImageRotate(&pBuff->rot[4]);
    if (mptbl[2]) {
        nlObjPutUseViewMatrix(mptbl[2]);
    }
    if (canPutHandOpt) {
        switch (ManType) {
        case 33:
            nlObjPutUseViewMatrix((int *) 664);             // MP_YH_psgAM_te_lB.shp
            break;
        case 36:
            nlObjPutUseViewMatrix((int *) 730);             // MP_YH_psgAP_te_lB.shp
            break;
        }
    }
    nlPopMatrix(1);
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlTranslate(3.6611f, 0.056f, 1.7876f);                  // right shoulder
    nlGetTranslate(&posChn);
    SoftImageRotate(&pBuff->rot[5]);

    nlPushMatrix(NULL);
    InverseKinematics(0, &posChn, &posUdeR, &angA, &angB);
    nlRotateAZ(angA);
    if (mptbl[7]) {
        nlObjPutUseViewMatrix(mptbl[7]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1154);                // MP_YH_plyrA_kata_rB.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1208);                // MP_YH_plyrB_kata_rB.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1261);                // MP_YH_plyrD_kata_rB.shp
        break;
    case 25:
        nlObjPutUseViewMatrix((int *) 476);                 // MP_YH_psgAC_kata_rB.shp
        break;
    case 32:
        nlObjPutUseViewMatrix((int *) 635);                 // MP_YH_psgAL_kata_rB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 855);                 // MP_YH_psgAZ_kata_rB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1181);                // MP_YH_plyrA_sl_kata_rB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1235);                // MP_YH_plyrB_sl_kata_rB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1286);                // MP_YH_plyrD_sl_kata_rB.shp
        break;
    }

    nlTranslate(2.508f, 0.0f, 0.0f);
    nlRotateAZ(angB);
    if (mptbl[6]) {
        nlObjPutUseViewMatrix(mptbl[6]);
    }

    nlTranslate(2.5145f, 0.0f, 0.0f);
    SoftImageRotate(&pBuff->rot[6]);
    if (mptbl[5]) {
        nlObjPutUseViewMatrix(mptbl[5]);
    }
    if (canPutHandOpt && ManType == 35) {
        nlObjPutUseViewMatrix((int *) 715);                 // MP_YH_psgAO_te_rB.shp
    }
    nlPopMatrix(1);
    nlPopMatrix(1);
    nlPopMatrix(1);

    // The hips turn with the waist
    nlPushMatrix(NULL);
    SoftImageRotate(&pBuff->rot[7]);
    if (mptbl[15]) {
        nlObjPutUseViewMatrix(mptbl[15]);
    }
    switch (ManType) {
    case 2:
        nlObjPutUseViewMatrix((int *) 1217);                // MP_YH_plyrB_koshiB.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 303);                 // MP_YH_plyrC_koshiB.shp
        break;
    case 14:
        nlObjPutUseViewMatrix((int *) 1420);                // MP_YH_pplXA_koshiB.shp
        break;
    case 15:
        nlObjPutUseViewMatrix((int *) 1438);                // MP_YH_pplXB_koshiB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 702);                 // MP_YH_psgAO_koshiB.shp
        break;
    case 37:
        nlObjPutUseViewMatrix((int *) 743);                 // MP_YH_psgAQ_koshiB.shp
        break;
    case 39:
        nlObjPutUseViewMatrix((int *) 788);                 // MP_YH_psgAT_koshiB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 903);                 // MP_YH_psgBB_koshiB.shp
        break;
    case 45:
        nlObjPutUseViewMatrix((int *) 927);                 // MP_YH_psgBC_koshiB.shp
        break;
    case 46:
        nlObjPutUseViewMatrix((int *) 950);                 // MP_YH_psgBD_koshiB.shp
        break;
    case 51:
        nlObjPutUseViewMatrix((int *) 1060);                // MP_YH_psgBI_koshiB.shp
        break;
    case 29:
    case 54:
        nlObjPutUseViewMatrix((int *) 567);                 // MP_YH_psgAI_koshiB.shp
        break;
    case 31:
    case 55:
        nlObjPutUseViewMatrix((int *) 613);                 // MP_YH_psgAK_koshiB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1244);                // MP_YH_plyrB_sl_koshiB.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 316);                 // MP_YH_plyrC_sl_koshiB.shp
        break;
    }
    if (canCalcIraWaistPos) {
        nlGetTranslate(&posIraWaist);
    }

    nlPushMatrix(NULL);
    nlTranslate(1.1603f, 0.1486f, -1.1764f);               // left hip
    nlGetTranslate(&posChn);
    SoftImageRotate(&pBuff->rot[8]);

    nlPushMatrix(NULL);
    InverseKinematics(1, &posChn, &posAshiL, &angA, &angB);
    nlRotateAZ(angA);
    if (mptbl[11]) {
        nlObjPutUseViewMatrix(mptbl[11]);
    }
    switch (ManType) {
    case 25:
        nlObjPutUseViewMatrix((int *) 479);                 // MP_YH_psgAC_momo_lB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 704);                 // MP_YH_psgAO_momo_lB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 858);                 // MP_YH_psgAZ_momo_lB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 905);                 // MP_YH_psgBB_momo_lB.shp
        break;
    }

    nlTranslate(4.051f, 0.0f, 0.0f);
    nlRotateAZ(angB);
    if (mptbl[10]) {
        nlObjPutUseViewMatrix(mptbl[10]);
    }

    nlTranslate(4.2466f, 0.0f, 0.0f);
    SoftImageRotate(&pBuff->rot[9]);
    if (mptbl[9]) {
        nlObjPutUseViewMatrix(mptbl[9]);
    }
    nlPopMatrix(1);
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlTranslate(1.1603f, 0.1486f, 1.1764f);                 // right hip
    nlGetTranslate(&posChn);
    SoftImageRotate(&pBuff->rot[10]);

    nlPushMatrix(NULL);
    InverseKinematics(1, &posChn, &posAshiR, &angA, &angB);
    nlRotateAZ(angA);
    if (mptbl[14]) {
        nlObjPutUseViewMatrix(mptbl[14]);
    }
    switch (ManType) {
    case 25:
        nlObjPutUseViewMatrix((int *) 481);                 // MP_YH_psgAC_momo_rB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 706);                 // MP_YH_psgAO_momo_rB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 860);                 // MP_YH_psgAZ_momo_rB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 907);                 // MP_YH_psgBB_momo_rB.shp
        break;
    }

    nlTranslate(4.051f, 0.0f, 0.0f);
    nlRotateAZ(angB);
    if (mptbl[13]) {
        nlObjPutUseViewMatrix(mptbl[13]);
    }

    nlTranslate(4.2466f, 0.0f, 0.0f);
    SoftImageRotate(&pBuff->rot[11]);
    if (mptbl[12]) {
        nlObjPutUseViewMatrix(mptbl[12]);
    }

    nlPopMatrix(1);
    nlPopMatrix(1);
    nlPopMatrix(1);
    nlPopMatrix(1);
}

/*
================
FcvGetTranslate

Reads the position at frame frm from three consecutive sets of keys, one per axis.
A coordinate keeps its old value if no pair of keys covers the frame
================
*/
void FcvGetTranslate(FCVKEYINFO *pKeyInfo, float frm, NLvector *pTns)
{
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < pKeyInfo->numKeys - 1; j++) {
            if (pKeyInfo->Key[j].frmID <= frm && frm < pKeyInfo->Key[j + 1].frmID) {
                (&pTns->x)[i] = CalcFcurveTns(pKeyInfo->Key + j, pKeyInfo->Key + j + 1,
                        (frm - pKeyInfo->Key[j].frmID) / (pKeyInfo->Key[j + 1].frmID - pKeyInfo->Key[j].frmID));
                break;
            }
            if (pKeyInfo->Key[j + 1].frmID == frm) {
                (&pTns->x)[i] = pKeyInfo->Key[j + 1].Value.tns;
                break;
            }
        }

        // The next axis starts just past the last key
        pKeyInfo = (FCVKEYINFO *) &pKeyInfo->Key[pKeyInfo->numKeys];
    }
}

/*
================
FcvGetRotate

Reads the three angles at frame frm. An axis keeps its old angle if no pair of keys covers the frame
================
*/
void FcvGetRotate(FCVKEYINFO *pKeyInfo, float frm, AngleSR *pRot)
{
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < pKeyInfo->numKeys - 1; j++) {
            if (pKeyInfo->Key[j].frmID <= frm && frm < pKeyInfo->Key[j + 1].frmID) {
                (&pRot->x)[i] = CalcFcurveRot(pKeyInfo->Key + j, pKeyInfo->Key + j + 1,
                        (frm - pKeyInfo->Key[j].frmID) / (pKeyInfo->Key[j + 1].frmID - pKeyInfo->Key[j].frmID));
                break;
            }
            if (pKeyInfo->Key[j + 1].frmID == frm) {
                (&pRot->x)[i] = pKeyInfo->Key[j + 1].Value.rot;
                break;
            }
        }

        pKeyInfo = (FCVKEYINFO *) &pKeyInfo->Key[pKeyInfo->numKeys];
    }
}

/*
================
FcvMultiTranslate

Moves the current matrix by the offset at frame frm. The keys must cover that frame on all three axes
================
*/
void FcvMultiTranslate(FCVKEYINFO *pKeyInfo, float frm)
{
    NLvector tns;

    FcvGetTranslate(pKeyInfo, frm, &tns);
    nlTranslateV(&tns);
}

/*
================
FcvMultiRotate

Turns the current matrix by the angles at frame frm in Softimage's order.
The keys must cover that frame on all three axes
================
*/
void FcvMultiRotate(FCVKEYINFO *pKeyInfo, float frm)
{
    static NLmatrix siRot = { {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    } };
    float Sx;
    float Sy;
    float Sz;
    float Cx;
    float Cy;
    float Cz;
    AngleSR ang;

    FcvGetRotate(pKeyInfo, frm, &ang);
    nlFastSinCos(ang.x, &Sx, &Cx);
    nlFastSinCos(ang.y, &Sy, &Cy);
    nlFastSinCos(ang.z, &Sz, &Cz);

    siRot.f[0] = Cz * Cy;
    siRot.f[1] = Sz * Cy;
    siRot.f[2] = -Sy;

    siRot.f[4] = Cz * Sy * Sx - Sz * Cx;
    siRot.f[5] = Sz * Sy * Sx + Cz * Cx;
    siRot.f[6] = Cy * Sx;

    siRot.f[8] = Cz * Sy * Cx + Sz * Sx;
    siRot.f[9] = Sz * Sy * Cx - Cz * Sx;
    siRot.f[10] = Cy * Cx;

    nlMultiMatrix(&siRot);
}

/*
================
CalcFcurveTns

Interpolates one coordinate along the Hermite curve between two keys.
Values of t below 0 give the first coordinate and values above 1 give the second
================
*/
float CalcFcurveTns(FCVKEY *pKey0, FCVKEY *pKey1, float t)
{
    float t2;
    float t3;

    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    t2 = t * t;
    t3 = t2 * t;

    return pKey0->Value.tns * (2.0f * t3 - 3.0f * t2 + 1.0f)
            + pKey1->Value.tns * (3.0f * t2 - 2.0f * t3)
            + pKey0->SlopeR.tns * (t3 - 2.0f * t2 + t)
            + pKey1->SlopeL.tns * (t3 - t2);
}

/*
================
CalcFcurveRot

Interpolates one angle along the Hermite curve between two keys, with t limited to the range from 0 to 1.
The result keeps whole turns, each worth 65536 units
================
*/
Sint32 CalcFcurveRot(FCVKEY *pKey0, FCVKEY *pKey1, float t)
{
    float t2;
    float t3;

    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    t2 = t * t;
    t3 = t2 * t;

    return (Sint32) ((2.0f * t3 - 3.0f * t2) * pKey0->Value.rot + pKey0->Value.rot
            + pKey1->Value.rot * (3.0f * t2 - 2.0f * t3)
            + pKey0->SlopeR.rot * (t3 - 2.0f * t2 + t)
            + pKey1->SlopeL.rot * (t3 - t2));
}

/*
================
InverseKinematics

Points the current matrix from shoulder to hand for an arm (IkType 0) or from hip to foot for a leg (1).
The caller turns about z by the first angle at the shoulder or hip and by the second at the elbow or knee
================
*/
void InverseKinematics(int IkType, NLvector *pPosChn, NLvector *pPosEff, Sint32 *pAng0, Sint32 *pAng1)
{
    float lenA[2] = { 2.507976f, 4.050959f };
    float lenB[2] = { 2.514477f, 4.246628f };
    float lenA2[2] = { 6.2899437f, 16.410269f };
    float lenB2[2] = { 6.3225946f, 18.03385f };
    NLvector chnX;
    NLvector chnY;
    NLvector chnZ;
    NLvector effX;
    NLvector effY;
    NLvector effZ;
    NLvector vecX;
    NLvector vec;
    float lenX;
    float lenX2;
    float x;                                                // our name
    float y;

    nlCalcVector(&vecAxisX, &chnX);
    nlCalcVector(&vecAxisY, &chnY);
    nlCalcVector(&vecAxisZ, &chnZ);

    nlSubVector3op(&vecX, pPosEff, pPosChn);
    lenX = nlUnitVectorsd(&vecX, &effX);
    lenX2 = lenX * lenX;
    nlOuterProduct(&chnZ, &effX, &effY);
    nlOuterProduct(&effX, &effY, &effZ);

    // Express the direction to the target in the axes of the shoulder or hip
    vec.x = nlInnerProduct(&effX, &chnX);
    vec.y = nlInnerProduct(&effX, &chnY);
    vec.z = nlInnerProduct(&effX, &chnZ);
    nlRotateV(&vecAxisX, &vec);
    nlCalcVector(&vecAxisX, &effX);
    nlCalcVector(&vecAxisY, &effY);
    nlCalcVector(&vecAxisZ, &effZ);
    nlRotateAX(-nlArcTan2(nlInnerProduct(&chnY, &effZ), nlInnerProduct(&chnZ, &effZ)));

    // The two bones and the distance to the target form a triangle.
    // For a target beyond reach nlArcCos limits both cosines to 1, straightening the limb
    x = (lenX2 + lenA2[IkType] - lenB2[IkType]) / (2.0f * lenX * lenA[IkType]);
    y = (lenX2 - lenA2[IkType] - lenB2[IkType]) / (2.0f * lenA[IkType] * lenB[IkType]);

    *pAng0 = nlArcCos(x);
    *pAng1 = -nlArcCos(y);
}

/*
================
SklPlay

Draws one frame of a skeletal motion using the stored joint angles. The loop includes frame 0.
Set bTransOff to keep the vertical movement and leave horizontal movement to the caller
================
*/
void SklPlay(Uint32 addr, int ManType, int frm, int bTransOff)
{
    NLvector *pPos;
    AngleSR16 *pAng;
    int **mptbl = mptbl_All[ManType];

    frm %= ((SKLHEAD *) addr)->numFrames;

    // Both offsets count bytes back from the header. Each frame has one position and 16 rotations
    pPos = (NLvector *) (addr - ((SKLHEAD *) addr)->minusOfsPos) + frm;
    pAng = (AngleSR16 *) (addr - ((SKLHEAD *) addr)->minusOfsAng) + frm * 16;

    nlPushMatrix(NULL);
    if (!bTransOff) {
        nlTranslateV(pPos);
    } else {
        nlTranslate(0.0f, pPos->y, 0.0f);
    }
    SoftImageRotate16(&pAng[0]);

    // The head and both arms turn with the chest
    nlPushMatrix(NULL);
    SoftImageRotate16(&pAng[8]);
    if (mptbl[8]) {
        nlObjPutUseViewMatrix(mptbl[8]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1156);                // MP_YH_plyrA_muneB.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 307);                 // MP_YH_plyrC_muneB.shp
        break;
    case 12:
        nlObjPutUseViewMatrix((int *) 1387);                // MP_YH_pplWA_muneB.shp
        break;
    case 17:
        nlObjPutUseViewMatrix((int *) 353);                 // MP_YH_pplYA_muneB.shp
        break;
    case 18:
        nlObjPutUseViewMatrix((int *) 365);                 // MP_YH_pplYB_muneB.shp
        break;
    case 19:
        nlObjPutUseViewMatrix((int *) 378);                 // MP_YH_pplYC_muneB.shp
        break;
    case 20:
        nlObjPutUseViewMatrix((int *) 391);                 // MP_YH_pplYD_muneB.shp
        break;
    case 21:
        nlObjPutUseViewMatrix((int *) 404);                 // MP_YH_pplYE_muneB.shp
        break;
    case 23:
        nlObjPutUseViewMatrix((int *) 435);                 // MP_YH_psgAA_muneB.shp
        break;
    case 34:
        nlObjPutUseViewMatrix((int *) 681);                 // MP_YH_psgAN_muneB.shp
        break;
    case 37:
        nlObjPutUseViewMatrix((int *) 747);                 // MP_YH_psgAQ_muneB.shp
        break;
    case 53:
        nlObjPutUseViewMatrix((int *) 1108);                // MP_YH_psgCA_muneB.shp
        break;
    case 29:
    case 54:
        nlObjPutUseViewMatrix((int *) 571);                 // MP_YH_psgAI_muneB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1183);                // MP_YH_plyrA_sl_muneB.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 320);                 // MP_YH_plyrC_sl_muneB.shp
        break;
    }

    nlPushMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_HEAD);
    SoftImageRotate16(&pAng[1]);
    if (mptbl[1]) {
        nlObjPutUseViewMatrix(mptbl[1]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1138);                // MP_YH_plyrA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1139);                // MP_YH_plyrA_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1140);                // MP_YH_plyrA_atamaD.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1193);                // MP_YH_plyrB_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1192);                // MP_YH_plyrB_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1194);                // MP_YH_plyrB_atamaD.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 296);                 // MP_YH_plyrC_atamaB.shp
        nlObjPutUseViewMatrix((int *) 297);                 // MP_YH_plyrC_atamaC.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1246);                // MP_YH_plyrD_atamaB.shp
        break;
    case 11:
        nlObjPutUseViewMatrix((int *) 1369);                // MP_YH_pplMI_atamaB.shp
        break;
    case 13:
        nlObjPutUseViewMatrix((int *) 1393);                // MP_YH_pplWB_atamaB.shp
        break;
    case 14:
        nlObjPutUseViewMatrix((int *) 1404);                // MP_YH_pplXA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1405);                // MP_YH_pplXA_atamaC.shp
        break;
    case 15:
        nlObjPutUseViewMatrix((int *) 1422);                // MP_YH_pplXB_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1423);                // MP_YH_pplXB_atamaC.shp
        break;
    case 16:
        nlObjPutUseViewMatrix((int *) 1440);                // MP_YH_pplXD_atamaB.shp
        break;
    case 17:
        nlObjPutUseViewMatrix((int *) 346);                 // MP_YH_pplYA_atamaB.shp
        break;
    case 19:
        nlObjPutUseViewMatrix((int *) 371);                 // MP_YH_pplYC_atamaB.shp
        break;
    case 20:
        nlObjPutUseViewMatrix((int *) 384);                 // MP_YH_pplYD_atamaB.shp
        break;
    case 22:
        nlObjPutUseViewMatrix((int *) 410);                 // MP_YH_pplYF_atamaB.shp
        break;
    case 23:
        nlObjPutUseViewMatrix((int *) 426);                 // MP_YH_psgAA_atamaB.shp
        break;
    case 27:
        nlObjPutUseViewMatrix((int *) 517);                 // MP_YH_psgAE_atamaB.shp
        nlObjPutUseViewMatrix((int *) 518);                 // MP_YH_psgAE_atamaC.shp
        nlObjPutUseViewMatrix((int *) 519);                 // MP_YH_psgAE_atamaD.shp
        break;
    case 30:
        nlObjPutUseViewMatrix((int *) 585);                 // MP_YH_psgAJ_atamaB.shp
        nlObjPutUseViewMatrix((int *) 586);                 // MP_YH_psgAJ_atamaC.shp
        break;
    case 34:
        nlObjPutUseViewMatrix((int *) 672);                 // MP_YH_psgAN_atamaB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 696);                 // MP_YH_psgAO_atamaB.shp
        break;
    case 39:
        nlObjPutUseViewMatrix((int *) 782);                 // MP_YH_psgAT_atamaB.shp
        break;
    case 40:
        nlObjPutUseViewMatrix((int *) 805);                 // MP_YH_psgAU_atamaB.shp
        nlObjPutUseViewMatrix((int *) 806);                 // MP_YH_psgAU_atamaC.shp
        break;
    case 41:
        nlObjPutUseViewMatrix((int *) 828);                 // MP_YH_psgAW_atamaB.shp
        break;
    case 43:
        nlObjPutUseViewMatrix((int *) 875);                 // MP_YH_psgBA_atamaB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 897);                 // MP_YH_psgBB_atamaB.shp
        break;
    case 46:
        nlObjPutUseViewMatrix((int *) 944);                 // MP_YH_psgBD_atamaB.shp
        break;
    case 47:
        nlObjPutUseViewMatrix((int *) 967);                 // MP_YH_psgBE_atamaB.shp
        break;
    case 48:
        nlObjPutUseViewMatrix((int *) 989);                 // MP_YH_psgBF_atamaB.shp
        break;
    case 50:
        nlObjPutUseViewMatrix((int *) 1032);                // MP_YH_psgBH_atamaB.shp
        break;
    case 51:
        nlObjPutUseViewMatrix((int *) 1054);                // MP_YH_psgBI_atamaB.shp
        break;
    case 52:
        nlObjPutUseViewMatrix((int *) 1077);                // MP_YH_psgBJ_atamaB.shp
        break;
    case 21:
    case 54:
    case 55:
    case 57:
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 56:
        nlObjPutUseViewMatrix((int *) 875);                 // MP_YH_psgBA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 58:
        nlObjPutUseViewMatrix((int *) 1077);                // MP_YH_psgBJ_atamaB.shp
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1164);                // MP_YH_plyrA_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1165);                // MP_YH_plyrA_sl_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1166);                // MP_YH_plyrA_sl_atamaD.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1221);                // MP_YH_plyrB_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1220);                // MP_YH_plyrB_sl_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1219);                // MP_YH_plyrB_sl_atamaD.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 309);                 // MP_YH_plyrC_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 310);                 // MP_YH_plyrC_sl_atamaC.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1271);                // MP_YH_plyrD_sl_atamaB.shp
        break;
    }
    if (canCalcIraHeadPos) {
        nlGetTranslate(&posIraHead);
    }
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_UPARM_L);
    SoftImageRotate16(&pAng[4]);
    if (mptbl[4]) {
        nlObjPutUseViewMatrix(mptbl[4]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1147);                // MP_YH_plyrA_kata_lB.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1201);                // MP_YH_plyrB_kata_lB.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1254);                // MP_YH_plyrD_kata_lB.shp
        break;
    case 25:
        nlObjPutUseViewMatrix((int *) 474);                 // MP_YH_psgAC_kata_lB.shp
        break;
    case 32:
        nlObjPutUseViewMatrix((int *) 633);                 // MP_YH_psgAL_kata_lB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 853);                 // MP_YH_psgAZ_kata_lB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1174);                // MP_YH_plyrA_sl_kata_lB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1228);                // MP_YH_plyrB_sl_kata_lB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1279);                // MP_YH_plyrD_sl_kata_lB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_LOWARM_L);
    SoftImageRotate16(&pAng[3]);
    if (mptbl[3]) {
        nlObjPutUseViewMatrix(mptbl[3]);
    }
    switch (ManType) {
    case 4:
        nlObjPutUseViewMatrix((int *) 1252);                // MP_YH_plyrD_ude_lB.shp
        break;
    case 5:
        nlObjPutUseViewMatrix((int *) 1299);                // MP_YH_pplMC_ude_lB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1277);                // MP_YH_plyrD_sl_ude_lB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_HAND_L);
    SoftImageRotate16(&pAng[2]);
    if (mptbl[2]) {
        nlObjPutUseViewMatrix(mptbl[2]);
    }
    if (canPutHandOpt) {
        switch (ManType) {
        case 33:
            nlObjPutUseViewMatrix((int *) 664);             // MP_YH_psgAM_te_lB.shp
            break;
        case 36:
            nlObjPutUseViewMatrix((int *) 730);             // MP_YH_psgAP_te_lB.shp
            break;
        }
    }
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_UPARM_R);
    SoftImageRotate16(&pAng[7]);
    if (mptbl[7]) {
        nlObjPutUseViewMatrix(mptbl[7]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1154);                // MP_YH_plyrA_kata_rB.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1208);                // MP_YH_plyrB_kata_rB.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1261);                // MP_YH_plyrD_kata_rB.shp
        break;
    case 25:
        nlObjPutUseViewMatrix((int *) 476);                 // MP_YH_psgAC_kata_rB.shp
        break;
    case 32:
        nlObjPutUseViewMatrix((int *) 635);                 // MP_YH_psgAL_kata_rB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 855);                 // MP_YH_psgAZ_kata_rB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1181);                // MP_YH_plyrA_sl_kata_rB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1235);                // MP_YH_plyrB_sl_kata_rB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1286);                // MP_YH_plyrD_sl_kata_rB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_LOWARM_R);
    SoftImageRotate16(&pAng[6]);
    if (mptbl[6]) {
        nlObjPutUseViewMatrix(mptbl[6]);
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_HAND_R);
    SoftImageRotate16(&pAng[5]);
    if (mptbl[5]) {
        nlObjPutUseViewMatrix(mptbl[5]);
    }
    if (canPutHandOpt && ManType == 35) {
        nlObjPutUseViewMatrix((int *) 715);                 // MP_YH_psgAO_te_rB.shp
    }
    nlPopMatrix(2);

    // Both legs turn with the waist
    nlPushMatrix(NULL);
    SoftImageRotate16(&pAng[15]);
    if (mptbl[15]) {
        nlObjPutUseViewMatrix(mptbl[15]);
    }
    switch (ManType) {
    case 2:
        nlObjPutUseViewMatrix((int *) 1217);                // MP_YH_plyrB_koshiB.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 303);                 // MP_YH_plyrC_koshiB.shp
        break;
    case 14:
        nlObjPutUseViewMatrix((int *) 1420);                // MP_YH_pplXA_koshiB.shp
        break;
    case 15:
        nlObjPutUseViewMatrix((int *) 1438);                // MP_YH_pplXB_koshiB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 702);                 // MP_YH_psgAO_koshiB.shp
        break;
    case 37:
        nlObjPutUseViewMatrix((int *) 743);                 // MP_YH_psgAQ_koshiB.shp
        break;
    case 39:
        nlObjPutUseViewMatrix((int *) 788);                 // MP_YH_psgAT_koshiB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 903);                 // MP_YH_psgBB_koshiB.shp
        break;
    case 45:
        nlObjPutUseViewMatrix((int *) 927);                 // MP_YH_psgBC_koshiB.shp
        break;
    case 46:
        nlObjPutUseViewMatrix((int *) 950);                 // MP_YH_psgBD_koshiB.shp
        break;
    case 51:
        nlObjPutUseViewMatrix((int *) 1060);                // MP_YH_psgBI_koshiB.shp
        break;
    case 29:
    case 54:
        nlObjPutUseViewMatrix((int *) 567);                 // MP_YH_psgAI_koshiB.shp
        break;
    case 31:
    case 55:
        nlObjPutUseViewMatrix((int *) 613);                 // MP_YH_psgAK_koshiB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1244);                // MP_YH_plyrB_sl_koshiB.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 316);                 // MP_YH_plyrC_sl_koshiB.shp
        break;
    }
    if (canCalcIraWaistPos) {
        nlGetTranslate(&posIraWaist);
    }

    nlPushMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_UPLEG_L);
    SoftImageRotate16(&pAng[11]);
    if (mptbl[11]) {
        nlObjPutUseViewMatrix(mptbl[11]);
    }
    switch (ManType) {
    case 25:
        nlObjPutUseViewMatrix((int *) 479);                 // MP_YH_psgAC_momo_lB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 704);                 // MP_YH_psgAO_momo_lB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 858);                 // MP_YH_psgAZ_momo_lB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 905);                 // MP_YH_psgBB_momo_lB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_LOWLEG_L);
    SoftImageRotate16(&pAng[10]);
    if (mptbl[10]) {
        nlObjPutUseViewMatrix(mptbl[10]);
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_HEEL_L);
    SoftImageRotate16(&pAng[9]);
    if (mptbl[9]) {
        nlObjPutUseViewMatrix(mptbl[9]);
    }
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_UPLEG_R);
    SoftImageRotate16(&pAng[14]);
    if (mptbl[14]) {
        nlObjPutUseViewMatrix(mptbl[14]);
    }
    switch (ManType) {
    case 25:
        nlObjPutUseViewMatrix((int *) 481);                 // MP_YH_psgAC_momo_rB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 706);                 // MP_YH_psgAO_momo_rB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 860);                 // MP_YH_psgAZ_momo_rB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 907);                 // MP_YH_psgBB_momo_rB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_LOWLEG_R);
    SoftImageRotate16(&pAng[13]);
    if (mptbl[13]) {
        nlObjPutUseViewMatrix(mptbl[13]);
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_HEEL_R);
    SoftImageRotate16(&pAng[12]);
    if (mptbl[12]) {
        nlObjPutUseViewMatrix(mptbl[12]);
    }

    nlPopMatrix(3);
}

/*
================
SklIpPlay

Draws a blend of two motions using their joint angles, starting at stored frame 1 in each motion.
A ratio of 0 gives pose A and 1 gives pose B. Set bTransOff to keep only the vertical movement
================
*/
void SklIpPlay(Uint32 addrA, int frmA, Uint32 addrB, int frmB, float ratio, int ManType, int bTransOff)
{
    int **mptbl = mptbl_All[ManType];
    AngleSR16 *pAngA;
    AngleSR16 *pAngB;
    AngleSR16 *pAngPartsA;
    AngleSR16 *pAngPartsB;
    NLvector pos;
    AngleSR16 ang;
    float ratio2 = 1.0f - ratio;

    frmA = frmA % (((SKLHEAD *) addrA)->numFrames - 1) + 1;
    frmB = frmB % (((SKLHEAD *) addrB)->numFrames - 1) + 1;

    pAngA = (AngleSR16 *) (addrA - ((SKLHEAD *) addrA)->minusOfsAng) + frmA * 16;
    pAngB = (AngleSR16 *) (addrB - ((SKLHEAD *) addrB)->minusOfsAng) + frmB * 16;

    nlPushMatrix(NULL);

    nlGetAverageVector((NLvector *) (addrA - ((SKLHEAD *) addrA)->minusOfsPos) + frmA,
            (NLvector *) (addrB - ((SKLHEAD *) addrB)->minusOfsPos) + frmB, ratio2, ratio, &pos);
    if (!bTransOff) {
        nlTranslateV(&pos);
    } else {
        nlTranslate(0.0f, pos.y, 0.0f);
    }

    // GetAverageAngle takes the share of the first pose
    pAngPartsA = &pAngA[0];
    pAngPartsB = &pAngB[0];
    ang.x = GetAverageAngle(pAngPartsA->x, pAngPartsB->x, ratio2);
    ang.y = GetAverageAngle(pAngPartsA->y, pAngPartsB->y, ratio2);
    ang.z = GetAverageAngle(pAngPartsA->z, pAngPartsB->z, ratio2);
    SoftImageRotate16(&ang);

    // The head and both arms turn with the chest
    nlPushMatrix(NULL);
    pAngPartsA = &pAngA[8];
    pAngPartsB = &pAngB[8];
    ang.x = GetAverageAngle(pAngPartsA->x, pAngPartsB->x, ratio2);
    ang.y = GetAverageAngle(pAngPartsA->y, pAngPartsB->y, ratio2);
    ang.z = GetAverageAngle(pAngPartsA->z, pAngPartsB->z, ratio2);
    SoftImageRotate16(&ang);
    if (mptbl[8]) {
        nlObjPutUseViewMatrix(mptbl[8]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1156);                // MP_YH_plyrA_muneB.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 307);                 // MP_YH_plyrC_muneB.shp
        break;
    case 12:
        nlObjPutUseViewMatrix((int *) 1387);                // MP_YH_pplWA_muneB.shp
        break;
    case 17:
        nlObjPutUseViewMatrix((int *) 353);                 // MP_YH_pplYA_muneB.shp
        break;
    case 18:
        nlObjPutUseViewMatrix((int *) 365);                 // MP_YH_pplYB_muneB.shp
        break;
    case 19:
        nlObjPutUseViewMatrix((int *) 378);                 // MP_YH_pplYC_muneB.shp
        break;
    case 20:
        nlObjPutUseViewMatrix((int *) 391);                 // MP_YH_pplYD_muneB.shp
        break;
    case 21:
        nlObjPutUseViewMatrix((int *) 404);                 // MP_YH_pplYE_muneB.shp
        break;
    case 23:
        nlObjPutUseViewMatrix((int *) 435);                 // MP_YH_psgAA_muneB.shp
        break;
    case 34:
        nlObjPutUseViewMatrix((int *) 681);                 // MP_YH_psgAN_muneB.shp
        break;
    case 37:
        nlObjPutUseViewMatrix((int *) 747);                 // MP_YH_psgAQ_muneB.shp
        break;
    case 53:
        nlObjPutUseViewMatrix((int *) 1108);                // MP_YH_psgCA_muneB.shp
        break;
    case 29:
    case 54:
        nlObjPutUseViewMatrix((int *) 571);                 // MP_YH_psgAI_muneB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1183);                // MP_YH_plyrA_sl_muneB.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 320);                 // MP_YH_plyrC_sl_muneB.shp
        break;
    }

    nlPushMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_HEAD);
    pAngPartsA = &pAngA[1];
    pAngPartsB = &pAngB[1];
    ang.x = GetAverageAngle(pAngPartsA->x, pAngPartsB->x, ratio2);
    ang.y = GetAverageAngle(pAngPartsA->y, pAngPartsB->y, ratio2);
    ang.z = GetAverageAngle(pAngPartsA->z, pAngPartsB->z, ratio2);
    SoftImageRotate16(&ang);
    if (mptbl[1]) {
        nlObjPutUseViewMatrix(mptbl[1]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1138);                // MP_YH_plyrA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1139);                // MP_YH_plyrA_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1140);                // MP_YH_plyrA_atamaD.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1193);                // MP_YH_plyrB_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1192);                // MP_YH_plyrB_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1194);                // MP_YH_plyrB_atamaD.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 296);                 // MP_YH_plyrC_atamaB.shp
        nlObjPutUseViewMatrix((int *) 297);                 // MP_YH_plyrC_atamaC.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1246);                // MP_YH_plyrD_atamaB.shp
        break;
    case 11:
        nlObjPutUseViewMatrix((int *) 1369);                // MP_YH_pplMI_atamaB.shp
        break;
    case 13:
        nlObjPutUseViewMatrix((int *) 1393);                // MP_YH_pplWB_atamaB.shp
        break;
    case 14:
        nlObjPutUseViewMatrix((int *) 1404);                // MP_YH_pplXA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1405);                // MP_YH_pplXA_atamaC.shp
        break;
    case 15:
        nlObjPutUseViewMatrix((int *) 1422);                // MP_YH_pplXB_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1423);                // MP_YH_pplXB_atamaC.shp
        break;
    case 16:
        nlObjPutUseViewMatrix((int *) 1440);                // MP_YH_pplXD_atamaB.shp
        break;
    case 17:
        nlObjPutUseViewMatrix((int *) 346);                 // MP_YH_pplYA_atamaB.shp
        break;
    case 19:
        nlObjPutUseViewMatrix((int *) 371);                 // MP_YH_pplYC_atamaB.shp
        break;
    case 20:
        nlObjPutUseViewMatrix((int *) 384);                 // MP_YH_pplYD_atamaB.shp
        break;
    case 22:
        nlObjPutUseViewMatrix((int *) 410);                 // MP_YH_pplYF_atamaB.shp
        break;
    case 23:
        nlObjPutUseViewMatrix((int *) 426);                 // MP_YH_psgAA_atamaB.shp
        break;
    case 27:
        nlObjPutUseViewMatrix((int *) 517);                 // MP_YH_psgAE_atamaB.shp
        nlObjPutUseViewMatrix((int *) 518);                 // MP_YH_psgAE_atamaC.shp
        nlObjPutUseViewMatrix((int *) 519);                 // MP_YH_psgAE_atamaD.shp
        break;
    case 30:
        nlObjPutUseViewMatrix((int *) 585);                 // MP_YH_psgAJ_atamaB.shp
        nlObjPutUseViewMatrix((int *) 586);                 // MP_YH_psgAJ_atamaC.shp
        break;
    case 34:
        nlObjPutUseViewMatrix((int *) 672);                 // MP_YH_psgAN_atamaB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 696);                 // MP_YH_psgAO_atamaB.shp
        break;
    case 39:
        nlObjPutUseViewMatrix((int *) 782);                 // MP_YH_psgAT_atamaB.shp
        break;
    case 40:
        nlObjPutUseViewMatrix((int *) 805);                 // MP_YH_psgAU_atamaB.shp
        nlObjPutUseViewMatrix((int *) 806);                 // MP_YH_psgAU_atamaC.shp
        break;
    case 41:
        nlObjPutUseViewMatrix((int *) 828);                 // MP_YH_psgAW_atamaB.shp
        break;
    case 43:
        nlObjPutUseViewMatrix((int *) 875);                 // MP_YH_psgBA_atamaB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 897);                 // MP_YH_psgBB_atamaB.shp
        break;
    case 46:
        nlObjPutUseViewMatrix((int *) 944);                 // MP_YH_psgBD_atamaB.shp
        break;
    case 47:
        nlObjPutUseViewMatrix((int *) 967);                 // MP_YH_psgBE_atamaB.shp
        break;
    case 48:
        nlObjPutUseViewMatrix((int *) 989);                 // MP_YH_psgBF_atamaB.shp
        break;
    case 50:
        nlObjPutUseViewMatrix((int *) 1032);                // MP_YH_psgBH_atamaB.shp
        break;
    case 51:
        nlObjPutUseViewMatrix((int *) 1054);                // MP_YH_psgBI_atamaB.shp
        break;
    case 52:
        nlObjPutUseViewMatrix((int *) 1077);                // MP_YH_psgBJ_atamaB.shp
        break;
    case 21:
    case 54:
    case 55:
    case 57:
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 56:
        nlObjPutUseViewMatrix((int *) 875);                 // MP_YH_psgBA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 58:
        nlObjPutUseViewMatrix((int *) 1077);                // MP_YH_psgBJ_atamaB.shp
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1164);                // MP_YH_plyrA_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1165);                // MP_YH_plyrA_sl_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1166);                // MP_YH_plyrA_sl_atamaD.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1221);                // MP_YH_plyrB_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1220);                // MP_YH_plyrB_sl_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1219);                // MP_YH_plyrB_sl_atamaD.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 309);                 // MP_YH_plyrC_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 310);                 // MP_YH_plyrC_sl_atamaC.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1271);                // MP_YH_plyrD_sl_atamaB.shp
        break;
    }
    if (canCalcIraHeadPos) {
        nlGetTranslate(&posIraHead);
    }
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_UPARM_L);
    pAngPartsA = &pAngA[4];
    pAngPartsB = &pAngB[4];
    ang.x = GetAverageAngle(pAngPartsA->x, pAngPartsB->x, ratio2);
    ang.y = GetAverageAngle(pAngPartsA->y, pAngPartsB->y, ratio2);
    ang.z = GetAverageAngle(pAngPartsA->z, pAngPartsB->z, ratio2);
    SoftImageRotate16(&ang);
    if (mptbl[4]) {
        nlObjPutUseViewMatrix(mptbl[4]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1147);                // MP_YH_plyrA_kata_lB.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1201);                // MP_YH_plyrB_kata_lB.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1254);                // MP_YH_plyrD_kata_lB.shp
        break;
    case 25:
        nlObjPutUseViewMatrix((int *) 474);                 // MP_YH_psgAC_kata_lB.shp
        break;
    case 32:
        nlObjPutUseViewMatrix((int *) 633);                 // MP_YH_psgAL_kata_lB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 853);                 // MP_YH_psgAZ_kata_lB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1174);                // MP_YH_plyrA_sl_kata_lB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1228);                // MP_YH_plyrB_sl_kata_lB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1279);                // MP_YH_plyrD_sl_kata_lB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_LOWARM_L);
    pAngPartsA = &pAngA[3];
    pAngPartsB = &pAngB[3];
    ang.x = GetAverageAngle(pAngPartsA->x, pAngPartsB->x, ratio2);
    ang.y = GetAverageAngle(pAngPartsA->y, pAngPartsB->y, ratio2);
    ang.z = GetAverageAngle(pAngPartsA->z, pAngPartsB->z, ratio2);
    SoftImageRotate16(&ang);
    if (mptbl[3]) {
        nlObjPutUseViewMatrix(mptbl[3]);
    }
    switch (ManType) {
    case 4:
        nlObjPutUseViewMatrix((int *) 1252);                // MP_YH_plyrD_ude_lB.shp
        break;
    case 5:
        nlObjPutUseViewMatrix((int *) 1299);                // MP_YH_pplMC_ude_lB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1277);                // MP_YH_plyrD_sl_ude_lB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_HAND_L);
    pAngPartsA = &pAngA[2];
    pAngPartsB = &pAngB[2];
    ang.x = GetAverageAngle(pAngPartsA->x, pAngPartsB->x, ratio2);
    ang.y = GetAverageAngle(pAngPartsA->y, pAngPartsB->y, ratio2);
    ang.z = GetAverageAngle(pAngPartsA->z, pAngPartsB->z, ratio2);
    SoftImageRotate16(&ang);
    if (mptbl[2]) {
        nlObjPutUseViewMatrix(mptbl[2]);
    }
    if (canPutHandOpt) {
        switch (ManType) {
        case 33:
            nlObjPutUseViewMatrix((int *) 664);             // MP_YH_psgAM_te_lB.shp
            break;
        case 36:
            nlObjPutUseViewMatrix((int *) 730);             // MP_YH_psgAP_te_lB.shp
            break;
        }
    }
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_UPARM_R);
    pAngPartsA = &pAngA[7];
    pAngPartsB = &pAngB[7];
    ang.x = GetAverageAngle(pAngPartsA->x, pAngPartsB->x, ratio2);
    ang.y = GetAverageAngle(pAngPartsA->y, pAngPartsB->y, ratio2);
    ang.z = GetAverageAngle(pAngPartsA->z, pAngPartsB->z, ratio2);
    SoftImageRotate16(&ang);
    if (mptbl[7]) {
        nlObjPutUseViewMatrix(mptbl[7]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1154);                // MP_YH_plyrA_kata_rB.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1208);                // MP_YH_plyrB_kata_rB.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1261);                // MP_YH_plyrD_kata_rB.shp
        break;
    case 25:
        nlObjPutUseViewMatrix((int *) 476);                 // MP_YH_psgAC_kata_rB.shp
        break;
    case 32:
        nlObjPutUseViewMatrix((int *) 635);                 // MP_YH_psgAL_kata_rB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 855);                 // MP_YH_psgAZ_kata_rB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1181);                // MP_YH_plyrA_sl_kata_rB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1235);                // MP_YH_plyrB_sl_kata_rB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1286);                // MP_YH_plyrD_sl_kata_rB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_LOWARM_R);
    pAngPartsA = &pAngA[6];
    pAngPartsB = &pAngB[6];
    ang.x = GetAverageAngle(pAngPartsA->x, pAngPartsB->x, ratio2);
    ang.y = GetAverageAngle(pAngPartsA->y, pAngPartsB->y, ratio2);
    ang.z = GetAverageAngle(pAngPartsA->z, pAngPartsB->z, ratio2);
    SoftImageRotate16(&ang);
    if (mptbl[6]) {
        nlObjPutUseViewMatrix(mptbl[6]);
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_HAND_R);
    pAngPartsA = &pAngA[5];
    pAngPartsB = &pAngB[5];
    ang.x = GetAverageAngle(pAngPartsA->x, pAngPartsB->x, ratio2);
    ang.y = GetAverageAngle(pAngPartsA->y, pAngPartsB->y, ratio2);
    ang.z = GetAverageAngle(pAngPartsA->z, pAngPartsB->z, ratio2);
    SoftImageRotate16(&ang);
    if (mptbl[5]) {
        nlObjPutUseViewMatrix(mptbl[5]);
    }
    if (canPutHandOpt && ManType == 35) {
        nlObjPutUseViewMatrix((int *) 715);                 // MP_YH_psgAO_te_rB.shp
    }
    nlPopMatrix(1);
    nlPopMatrix(1);

    // Both legs turn with the waist
    nlPushMatrix(NULL);
    pAngPartsA = &pAngA[15];
    pAngPartsB = &pAngB[15];
    ang.x = GetAverageAngle(pAngPartsA->x, pAngPartsB->x, ratio2);
    ang.y = GetAverageAngle(pAngPartsA->y, pAngPartsB->y, ratio2);
    ang.z = GetAverageAngle(pAngPartsA->z, pAngPartsB->z, ratio2);
    SoftImageRotate16(&ang);
    if (mptbl[15]) {
        nlObjPutUseViewMatrix(mptbl[15]);
    }
    switch (ManType) {
    case 2:
        nlObjPutUseViewMatrix((int *) 1217);                // MP_YH_plyrB_koshiB.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 303);                 // MP_YH_plyrC_koshiB.shp
        break;
    case 14:
        nlObjPutUseViewMatrix((int *) 1420);                // MP_YH_pplXA_koshiB.shp
        break;
    case 15:
        nlObjPutUseViewMatrix((int *) 1438);                // MP_YH_pplXB_koshiB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 702);                 // MP_YH_psgAO_koshiB.shp
        break;
    case 37:
        nlObjPutUseViewMatrix((int *) 743);                 // MP_YH_psgAQ_koshiB.shp
        break;
    case 39:
        nlObjPutUseViewMatrix((int *) 788);                 // MP_YH_psgAT_koshiB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 903);                 // MP_YH_psgBB_koshiB.shp
        break;
    case 45:
        nlObjPutUseViewMatrix((int *) 927);                 // MP_YH_psgBC_koshiB.shp
        break;
    case 46:
        nlObjPutUseViewMatrix((int *) 950);                 // MP_YH_psgBD_koshiB.shp
        break;
    case 51:
        nlObjPutUseViewMatrix((int *) 1060);                // MP_YH_psgBI_koshiB.shp
        break;
    case 29:
    case 54:
        nlObjPutUseViewMatrix((int *) 567);                 // MP_YH_psgAI_koshiB.shp
        break;
    case 31:
    case 55:
        nlObjPutUseViewMatrix((int *) 613);                 // MP_YH_psgAK_koshiB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1244);                // MP_YH_plyrB_sl_koshiB.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 316);                 // MP_YH_plyrC_sl_koshiB.shp
        break;
    }
    if (canCalcIraWaistPos) {
        nlGetTranslate(&posIraWaist);
    }

    nlPushMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_UPLEG_L);
    pAngPartsA = &pAngA[11];
    pAngPartsB = &pAngB[11];
    ang.x = GetAverageAngle(pAngPartsA->x, pAngPartsB->x, ratio2);
    ang.y = GetAverageAngle(pAngPartsA->y, pAngPartsB->y, ratio2);
    ang.z = GetAverageAngle(pAngPartsA->z, pAngPartsB->z, ratio2);
    SoftImageRotate16(&ang);
    if (mptbl[11]) {
        nlObjPutUseViewMatrix(mptbl[11]);
    }
    switch (ManType) {
    case 25:
        nlObjPutUseViewMatrix((int *) 479);                 // MP_YH_psgAC_momo_lB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 704);                 // MP_YH_psgAO_momo_lB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 858);                 // MP_YH_psgAZ_momo_lB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 905);                 // MP_YH_psgBB_momo_lB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_LOWLEG_L);
    pAngPartsA = &pAngA[10];
    pAngPartsB = &pAngB[10];
    ang.x = GetAverageAngle(pAngPartsA->x, pAngPartsB->x, ratio2);
    ang.y = GetAverageAngle(pAngPartsA->y, pAngPartsB->y, ratio2);
    ang.z = GetAverageAngle(pAngPartsA->z, pAngPartsB->z, ratio2);
    SoftImageRotate16(&ang);
    if (mptbl[10]) {
        nlObjPutUseViewMatrix(mptbl[10]);
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_HEEL_L);
    pAngPartsA = &pAngA[9];
    pAngPartsB = &pAngB[9];
    ang.x = GetAverageAngle(pAngPartsA->x, pAngPartsB->x, ratio2);
    ang.y = GetAverageAngle(pAngPartsA->y, pAngPartsB->y, ratio2);
    ang.z = GetAverageAngle(pAngPartsA->z, pAngPartsB->z, ratio2);
    SoftImageRotate16(&ang);
    if (mptbl[9]) {
        nlObjPutUseViewMatrix(mptbl[9]);
    }
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_UPLEG_R);
    pAngPartsA = &pAngA[14];
    pAngPartsB = &pAngB[14];
    ang.x = GetAverageAngle(pAngPartsA->x, pAngPartsB->x, ratio2);
    ang.y = GetAverageAngle(pAngPartsA->y, pAngPartsB->y, ratio2);
    ang.z = GetAverageAngle(pAngPartsA->z, pAngPartsB->z, ratio2);
    SoftImageRotate16(&ang);
    if (mptbl[14]) {
        nlObjPutUseViewMatrix(mptbl[14]);
    }
    switch (ManType) {
    case 25:
        nlObjPutUseViewMatrix((int *) 481);                 // MP_YH_psgAC_momo_rB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 706);                 // MP_YH_psgAO_momo_rB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 860);                 // MP_YH_psgAZ_momo_rB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 907);                 // MP_YH_psgBB_momo_rB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_LOWLEG_R);
    pAngPartsA = &pAngA[13];
    pAngPartsB = &pAngB[13];
    ang.x = GetAverageAngle(pAngPartsA->x, pAngPartsB->x, ratio2);
    ang.y = GetAverageAngle(pAngPartsA->y, pAngPartsB->y, ratio2);
    ang.z = GetAverageAngle(pAngPartsA->z, pAngPartsB->z, ratio2);
    SoftImageRotate16(&ang);
    if (mptbl[13]) {
        nlObjPutUseViewMatrix(mptbl[13]);
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_HEEL_R);
    pAngPartsA = &pAngA[12];
    pAngPartsB = &pAngB[12];
    ang.x = GetAverageAngle(pAngPartsA->x, pAngPartsB->x, ratio2);
    ang.y = GetAverageAngle(pAngPartsA->y, pAngPartsB->y, ratio2);
    ang.z = GetAverageAngle(pAngPartsA->z, pAngPartsB->z, ratio2);
    SoftImageRotate16(&ang);
    if (mptbl[12]) {
        nlObjPutUseViewMatrix(mptbl[12]);
    }

    nlPopMatrix(1);
    nlPopMatrix(1);
    nlPopMatrix(1);
}

/*
================
SklSfPlay

Draws a skeletal motion between frames by blending the joint angles. A frame number of 0 selects stored frame 1.
Set bTransOff to keep only the vertical movement of the figure
================
*/
void SklSfPlay(Uint32 addr, float frm, int ManType, int bTransOff)
{
    int frmA;
    int frmB;

    frmA = (int) nlFloor(frm);
    frmB = (int) nlCeil(frm);
    frm = nlFraction(frm);

    SklIpPlay(addr, frmA, addr, frmB, frm, ManType, bTransOff);
}

/*
================
SoftImageRotate

Applies the rotation of a saved pose to the current matrix. A point turns about x, then y, then z
================
*/
void SoftImageRotate(AngleSR *pAng)
{
    static NLmatrix siRot = { {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    } };
    float Sx;
    float Sy;
    float Sz;
    float Cx;
    float Cy;
    float Cz;

    nlFastSinCos(pAng->x, &Sx, &Cx);
    nlFastSinCos(pAng->y, &Sy, &Cy);
    nlFastSinCos(pAng->z, &Sz, &Cz);

    siRot.f[0] = Cz * Cy;
    siRot.f[1] = Sz * Cy;
    siRot.f[2] = -Sy;

    siRot.f[4] = Cz * Sy * Sx - Sz * Cx;
    siRot.f[5] = Sz * Sy * Sx + Cz * Cx;
    siRot.f[6] = Cy * Sx;

    siRot.f[8] = Cz * Sy * Cx + Sz * Sx;
    siRot.f[9] = Sz * Sy * Cx - Cz * Sx;
    siRot.f[10] = Cy * Cx;

    nlMultiMatrix(&siRot);
}

/*
================
SoftImageRotate16

Applies the 16-bit joint angles of a skeletal motion in the same order as SoftImageRotate
================
*/
void SoftImageRotate16(AngleSR16 *pAng)
{
    static NLmatrix siRot = { {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    } };
    float Sx;
    float Sy;
    float Sz;
    float Cx;
    float Cy;
    float Cz;

    nlFastSinCos(pAng->x, &Sx, &Cx);
    nlFastSinCos(pAng->y, &Sy, &Cy);
    nlFastSinCos(pAng->z, &Sz, &Cz);

    siRot.f[0] = Cz * Cy;
    siRot.f[1] = Sz * Cy;
    siRot.f[2] = -Sy;

    siRot.f[4] = Cz * Sy * Sx - Sz * Cx;
    siRot.f[5] = Sz * Sy * Sx + Cz * Cx;
    siRot.f[6] = Cy * Sx;

    siRot.f[8] = Cz * Sy * Cx + Sz * Sx;
    siRot.f[9] = Sz * Sy * Cx - Cz * Sx;
    siRot.f[10] = Cy * Cx;

    nlMultiMatrix(&siRot);
}

/*
================
VSklPlay

Draws a figure from the x and y axes of its joints. The motion loops from its last frame back to frame 1.
Set bTransOff when the caller already moves the figure along x and z
================
*/
void VSklPlay(Uint32 addr, int ManType, int frm, int bTransOff)
{
    NLvector *pMotion;
    int **mptbl = mptbl_All[ManType];

    frm = frm % (((VSKLHEAD *) addr)->numFrames - 1) + 1;

    // Each frame has one position, then a pair of axes for the whole figure and one pair for each part
    pMotion = ((VSKLHEAD *) addr)->pMotion + frm * (((((VSKLHEAD *) addr)->numParts + 1) << 1) + 1);

    nlPushMatrix(NULL);
    if (!bTransOff) {
        nlTranslateV(pMotion);
    } else {
        nlTranslate(0.0f, pMotion->y, 0.0f);
    }
    MultiCartesian(&pMotion[1], &pMotion[2]);
    pMotion++;

    // The head and both arms turn with the chest
    nlPushMatrix(NULL);
    MultiCartesian(&pMotion[8 * 2], &pMotion[8 * 2 + 1]);
    if (mptbl[8]) {
        nlObjPutUseViewMatrix(mptbl[8]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1156);                // MP_YH_plyrA_muneB.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 307);                 // MP_YH_plyrC_muneB.shp
        break;
    case 12:
        nlObjPutUseViewMatrix((int *) 1387);                // MP_YH_pplWA_muneB.shp
        break;
    case 17:
        nlObjPutUseViewMatrix((int *) 353);                 // MP_YH_pplYA_muneB.shp
        break;
    case 18:
        nlObjPutUseViewMatrix((int *) 365);                 // MP_YH_pplYB_muneB.shp
        break;
    case 19:
        nlObjPutUseViewMatrix((int *) 378);                 // MP_YH_pplYC_muneB.shp
        break;
    case 20:
        nlObjPutUseViewMatrix((int *) 391);                 // MP_YH_pplYD_muneB.shp
        break;
    case 21:
        nlObjPutUseViewMatrix((int *) 404);                 // MP_YH_pplYE_muneB.shp
        break;
    case 23:
        nlObjPutUseViewMatrix((int *) 435);                 // MP_YH_psgAA_muneB.shp
        break;
    case 34:
        nlObjPutUseViewMatrix((int *) 681);                 // MP_YH_psgAN_muneB.shp
        break;
    case 37:
        nlObjPutUseViewMatrix((int *) 747);                 // MP_YH_psgAQ_muneB.shp
        break;
    case 53:
        nlObjPutUseViewMatrix((int *) 1108);                // MP_YH_psgCA_muneB.shp
        break;
    case 29:
    case 54:
        nlObjPutUseViewMatrix((int *) 571);                 // MP_YH_psgAI_muneB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1183);                // MP_YH_plyrA_sl_muneB.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 320);                 // MP_YH_plyrC_sl_muneB.shp
        break;
    }

    nlPushMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_HEAD);
    MultiCartesian(&pMotion[1 * 2], &pMotion[1 * 2 + 1]);
    if (mptbl[1]) {
        nlObjPutUseViewMatrix(mptbl[1]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1138);                // MP_YH_plyrA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1139);                // MP_YH_plyrA_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1140);                // MP_YH_plyrA_atamaD.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1193);                // MP_YH_plyrB_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1192);                // MP_YH_plyrB_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1194);                // MP_YH_plyrB_atamaD.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 296);                 // MP_YH_plyrC_atamaB.shp
        nlObjPutUseViewMatrix((int *) 297);                 // MP_YH_plyrC_atamaC.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1246);                // MP_YH_plyrD_atamaB.shp
        break;
    case 11:
        nlObjPutUseViewMatrix((int *) 1369);                // MP_YH_pplMI_atamaB.shp
        break;
    case 13:
        nlObjPutUseViewMatrix((int *) 1393);                // MP_YH_pplWB_atamaB.shp
        break;
    case 14:
        nlObjPutUseViewMatrix((int *) 1404);                // MP_YH_pplXA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1405);                // MP_YH_pplXA_atamaC.shp
        break;
    case 15:
        nlObjPutUseViewMatrix((int *) 1422);                // MP_YH_pplXB_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1423);                // MP_YH_pplXB_atamaC.shp
        break;
    case 16:
        nlObjPutUseViewMatrix((int *) 1440);                // MP_YH_pplXD_atamaB.shp
        break;
    case 17:
        nlObjPutUseViewMatrix((int *) 346);                 // MP_YH_pplYA_atamaB.shp
        break;
    case 19:
        nlObjPutUseViewMatrix((int *) 371);                 // MP_YH_pplYC_atamaB.shp
        break;
    case 20:
        nlObjPutUseViewMatrix((int *) 384);                 // MP_YH_pplYD_atamaB.shp
        break;
    case 22:
        nlObjPutUseViewMatrix((int *) 410);                 // MP_YH_pplYF_atamaB.shp
        break;
    case 23:
        nlObjPutUseViewMatrix((int *) 426);                 // MP_YH_psgAA_atamaB.shp
        break;
    case 27:
        nlObjPutUseViewMatrix((int *) 517);                 // MP_YH_psgAE_atamaB.shp
        nlObjPutUseViewMatrix((int *) 518);                 // MP_YH_psgAE_atamaC.shp
        nlObjPutUseViewMatrix((int *) 519);                 // MP_YH_psgAE_atamaD.shp
        break;
    case 30:
        nlObjPutUseViewMatrix((int *) 585);                 // MP_YH_psgAJ_atamaB.shp
        nlObjPutUseViewMatrix((int *) 586);                 // MP_YH_psgAJ_atamaC.shp
        break;
    case 34:
        nlObjPutUseViewMatrix((int *) 672);                 // MP_YH_psgAN_atamaB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 696);                 // MP_YH_psgAO_atamaB.shp
        break;
    case 39:
        nlObjPutUseViewMatrix((int *) 782);                 // MP_YH_psgAT_atamaB.shp
        break;
    case 40:
        nlObjPutUseViewMatrix((int *) 805);                 // MP_YH_psgAU_atamaB.shp
        nlObjPutUseViewMatrix((int *) 806);                 // MP_YH_psgAU_atamaC.shp
        break;
    case 41:
        nlObjPutUseViewMatrix((int *) 828);                 // MP_YH_psgAW_atamaB.shp
        break;
    case 43:
        nlObjPutUseViewMatrix((int *) 875);                 // MP_YH_psgBA_atamaB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 897);                 // MP_YH_psgBB_atamaB.shp
        break;
    case 46:
        nlObjPutUseViewMatrix((int *) 944);                 // MP_YH_psgBD_atamaB.shp
        break;
    case 47:
        nlObjPutUseViewMatrix((int *) 967);                 // MP_YH_psgBE_atamaB.shp
        break;
    case 48:
        nlObjPutUseViewMatrix((int *) 989);                 // MP_YH_psgBF_atamaB.shp
        break;
    case 50:
        nlObjPutUseViewMatrix((int *) 1032);                // MP_YH_psgBH_atamaB.shp
        break;
    case 51:
        nlObjPutUseViewMatrix((int *) 1054);                // MP_YH_psgBI_atamaB.shp
        break;
    case 52:
        nlObjPutUseViewMatrix((int *) 1077);                // MP_YH_psgBJ_atamaB.shp
        break;
    case 21:
    case 54:
    case 55:
    case 57:
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 56:
        nlObjPutUseViewMatrix((int *) 875);                 // MP_YH_psgBA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 58:
        nlObjPutUseViewMatrix((int *) 1077);                // MP_YH_psgBJ_atamaB.shp
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1164);                // MP_YH_plyrA_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1165);                // MP_YH_plyrA_sl_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1166);                // MP_YH_plyrA_sl_atamaD.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1221);                // MP_YH_plyrB_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1220);                // MP_YH_plyrB_sl_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1219);                // MP_YH_plyrB_sl_atamaD.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 309);                 // MP_YH_plyrC_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 310);                 // MP_YH_plyrC_sl_atamaC.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1271);                // MP_YH_plyrD_sl_atamaB.shp
        break;
    }
    if (canCalcIraHeadPos) {
        nlGetTranslate(&posIraHead);
    }
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_UPARM_L);
    MultiCartesian(&pMotion[4 * 2], &pMotion[4 * 2 + 1]);
    if (mptbl[4]) {
        nlObjPutUseViewMatrix(mptbl[4]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1147);                // MP_YH_plyrA_kata_lB.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1201);                // MP_YH_plyrB_kata_lB.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1254);                // MP_YH_plyrD_kata_lB.shp
        break;
    case 25:
        nlObjPutUseViewMatrix((int *) 474);                 // MP_YH_psgAC_kata_lB.shp
        break;
    case 32:
        nlObjPutUseViewMatrix((int *) 633);                 // MP_YH_psgAL_kata_lB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 853);                 // MP_YH_psgAZ_kata_lB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1174);                // MP_YH_plyrA_sl_kata_lB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1228);                // MP_YH_plyrB_sl_kata_lB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1279);                // MP_YH_plyrD_sl_kata_lB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_LOWARM_L);
    MultiCartesian(&pMotion[3 * 2], &pMotion[3 * 2 + 1]);
    if (mptbl[3]) {
        nlObjPutUseViewMatrix(mptbl[3]);
    }
    switch (ManType) {
    case 4:
        nlObjPutUseViewMatrix((int *) 1252);                // MP_YH_plyrD_ude_lB.shp
        break;
    case 5:
        nlObjPutUseViewMatrix((int *) 1299);                // MP_YH_pplMC_ude_lB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1277);                // MP_YH_plyrD_sl_ude_lB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_HAND_L);
    MultiCartesian(&pMotion[2 * 2], &pMotion[2 * 2 + 1]);
    if (mptbl[2]) {
        nlObjPutUseViewMatrix(mptbl[2]);
    }
    if (canPutHandOpt) {
        switch (ManType) {
        case 33:
            nlObjPutUseViewMatrix((int *) 664);             // MP_YH_psgAM_te_lB.shp
            break;
        case 36:
            nlObjPutUseViewMatrix((int *) 730);             // MP_YH_psgAP_te_lB.shp
            break;
        }
    }
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_UPARM_R);
    MultiCartesian(&pMotion[7 * 2], &pMotion[7 * 2 + 1]);
    if (mptbl[7]) {
        nlObjPutUseViewMatrix(mptbl[7]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1154);                // MP_YH_plyrA_kata_rB.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1208);                // MP_YH_plyrB_kata_rB.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1261);                // MP_YH_plyrD_kata_rB.shp
        break;
    case 25:
        nlObjPutUseViewMatrix((int *) 476);                 // MP_YH_psgAC_kata_rB.shp
        break;
    case 32:
        nlObjPutUseViewMatrix((int *) 635);                 // MP_YH_psgAL_kata_rB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 855);                 // MP_YH_psgAZ_kata_rB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1181);                // MP_YH_plyrA_sl_kata_rB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1235);                // MP_YH_plyrB_sl_kata_rB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1286);                // MP_YH_plyrD_sl_kata_rB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_LOWARM_R);
    MultiCartesian(&pMotion[6 * 2], &pMotion[6 * 2 + 1]);
    if (mptbl[6]) {
        nlObjPutUseViewMatrix(mptbl[6]);
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_HAND_R);
    MultiCartesian(&pMotion[5 * 2], &pMotion[5 * 2 + 1]);
    if (mptbl[5]) {
        nlObjPutUseViewMatrix(mptbl[5]);
    }
    if (canPutHandOpt && ManType == 35) {
        nlObjPutUseViewMatrix((int *) 715);                 // MP_YH_psgAO_te_rB.shp
    }
    nlPopMatrix(2);

    // Both legs turn with the waist
    MultiCartesian(&pMotion[15 * 2], &pMotion[15 * 2 + 1]);
    if (mptbl[15]) {
        nlObjPutUseViewMatrix(mptbl[15]);
    }
    switch (ManType) {
    case 2:
        nlObjPutUseViewMatrix((int *) 1217);                // MP_YH_plyrB_koshiB.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 303);                 // MP_YH_plyrC_koshiB.shp
        break;
    case 14:
        nlObjPutUseViewMatrix((int *) 1420);                // MP_YH_pplXA_koshiB.shp
        break;
    case 15:
        nlObjPutUseViewMatrix((int *) 1438);                // MP_YH_pplXB_koshiB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 702);                 // MP_YH_psgAO_koshiB.shp
        break;
    case 37:
        nlObjPutUseViewMatrix((int *) 743);                 // MP_YH_psgAQ_koshiB.shp
        break;
    case 39:
        nlObjPutUseViewMatrix((int *) 788);                 // MP_YH_psgAT_koshiB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 903);                 // MP_YH_psgBB_koshiB.shp
        break;
    case 45:
        nlObjPutUseViewMatrix((int *) 927);                 // MP_YH_psgBC_koshiB.shp
        break;
    case 46:
        nlObjPutUseViewMatrix((int *) 950);                 // MP_YH_psgBD_koshiB.shp
        break;
    case 51:
        nlObjPutUseViewMatrix((int *) 1060);                // MP_YH_psgBI_koshiB.shp
        break;
    case 29:
    case 54:
        nlObjPutUseViewMatrix((int *) 567);                 // MP_YH_psgAI_koshiB.shp
        break;
    case 31:
    case 55:
        nlObjPutUseViewMatrix((int *) 613);                 // MP_YH_psgAK_koshiB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1244);                // MP_YH_plyrB_sl_koshiB.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 316);                 // MP_YH_plyrC_sl_koshiB.shp
        break;
    }
    if (canCalcIraWaistPos) {
        nlGetTranslate(&posIraWaist);
    }

    nlPushMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_UPLEG_L);
    MultiCartesian(&pMotion[11 * 2], &pMotion[11 * 2 + 1]);
    if (mptbl[11]) {
        nlObjPutUseViewMatrix(mptbl[11]);
    }
    switch (ManType) {
    case 25:
        nlObjPutUseViewMatrix((int *) 479);                 // MP_YH_psgAC_momo_lB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 704);                 // MP_YH_psgAO_momo_lB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 858);                 // MP_YH_psgAZ_momo_lB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 905);                 // MP_YH_psgBB_momo_lB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_LOWLEG_L);
    MultiCartesian(&pMotion[10 * 2], &pMotion[10 * 2 + 1]);
    if (mptbl[10]) {
        nlObjPutUseViewMatrix(mptbl[10]);
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_HEEL_L);
    MultiCartesian(&pMotion[9 * 2], &pMotion[9 * 2 + 1]);
    if (mptbl[9]) {
        nlObjPutUseViewMatrix(mptbl[9]);
    }
    nlPopMatrix(1);

    nlTranslateV((NLvector *) &MPARTS_TRANSL_UPLEG_R);
    MultiCartesian(&pMotion[14 * 2], &pMotion[14 * 2 + 1]);
    if (mptbl[14]) {
        nlObjPutUseViewMatrix(mptbl[14]);
    }
    switch (ManType) {
    case 25:
        nlObjPutUseViewMatrix((int *) 481);                 // MP_YH_psgAC_momo_rB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 706);                 // MP_YH_psgAO_momo_rB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 860);                 // MP_YH_psgAZ_momo_rB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 907);                 // MP_YH_psgBB_momo_rB.shp
        break;
    }

    nlPushMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_LOWLEG_R);
    MultiCartesian(&pMotion[13 * 2], &pMotion[13 * 2 + 1]);
    if (mptbl[13]) {
        nlObjPutUseViewMatrix(mptbl[13]);
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_HEEL_R);
    MultiCartesian(&pMotion[12 * 2], &pMotion[12 * 2 + 1]);
    if (mptbl[12]) {
        nlObjPutUseViewMatrix(mptbl[12]);
    }

    nlPopMatrix(2);
}

/*
================
VSklIpPlay

Draws a blend of two motions using their joint axes, starting at stored frame 1 in each motion.
A ratio of 0 gives pose A and 1 gives pose B. Set bTransOff to keep only the vertical movement
================
*/
void VSklIpPlay(Uint32 addrA, int frmA, Uint32 addrB, int frmB, float ratio, int ManType, int bTransOff)
{
    int **mptbl = mptbl_All[ManType];
    NLvector *pMotA;
    NLvector *pMotB;
    NLvector JntVecX;
    NLvector JntVecY;
    float ratio2 = 1.0f - ratio;

    frmA = frmA % (((VSKLHEAD *) addrA)->numFrames - 1) + 1;
    frmB = frmB % (((VSKLHEAD *) addrB)->numFrames - 1) + 1;

    // Each frame holds one position and 16 pairs of axes, starting with the whole figure
    pMotA = ((VSKLHEAD *) addrA)->pMotion + frmA * (1 + 16 * 2);
    pMotB = ((VSKLHEAD *) addrB)->pMotion + frmB * (1 + 16 * 2);

    nlPushMatrix(NULL);
    nlGetAverageVector(pMotA, pMotB, ratio2, ratio, &JntVecX);
    if (!bTransOff) {
        nlTranslateV(&JntVecX);
    } else {
        nlTranslate(0.0f, JntVecX.y, 0.0f);
    }

    nlGetAverageVector(&pMotA[1], &pMotB[1], ratio2, ratio, &JntVecX);
    nlUnitVector(&JntVecX);
    nlGetAverageVector(&pMotA[2], &pMotB[2], ratio2, ratio, &JntVecY);
    nlUnitVector(&JntVecY);
    MultiCartesian(&JntVecX, &JntVecY);
    pMotA++;
    pMotB++;

    // The head and both arms turn with the chest
    nlPushMatrix(NULL);
    nlGetAverageVector(&pMotA[8 * 2], &pMotB[8 * 2], ratio2, ratio, &JntVecX);
    nlGetAverageVector(&pMotA[8 * 2 + 1], &pMotB[8 * 2 + 1], ratio2, ratio, &JntVecY);
    nlUnitVector(&JntVecX);
    nlUnitVector(&JntVecY);
    MultiCartesian(&JntVecX, &JntVecY);
    if (mptbl[8]) {
        nlObjPutUseViewMatrix(mptbl[8]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1156);                // MP_YH_plyrA_muneB.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 307);                 // MP_YH_plyrC_muneB.shp
        break;
    case 12:
        nlObjPutUseViewMatrix((int *) 1387);                // MP_YH_pplWA_muneB.shp
        break;
    case 17:
        nlObjPutUseViewMatrix((int *) 353);                 // MP_YH_pplYA_muneB.shp
        break;
    case 18:
        nlObjPutUseViewMatrix((int *) 365);                 // MP_YH_pplYB_muneB.shp
        break;
    case 19:
        nlObjPutUseViewMatrix((int *) 378);                 // MP_YH_pplYC_muneB.shp
        break;
    case 20:
        nlObjPutUseViewMatrix((int *) 391);                 // MP_YH_pplYD_muneB.shp
        break;
    case 21:
        nlObjPutUseViewMatrix((int *) 404);                 // MP_YH_pplYE_muneB.shp
        break;
    case 23:
        nlObjPutUseViewMatrix((int *) 435);                 // MP_YH_psgAA_muneB.shp
        break;
    case 34:
        nlObjPutUseViewMatrix((int *) 681);                 // MP_YH_psgAN_muneB.shp
        break;
    case 37:
        nlObjPutUseViewMatrix((int *) 747);                 // MP_YH_psgAQ_muneB.shp
        break;
    case 53:
        nlObjPutUseViewMatrix((int *) 1108);                // MP_YH_psgCA_muneB.shp
        break;
    case 29:
    case 54:
        nlObjPutUseViewMatrix((int *) 571);                 // MP_YH_psgAI_muneB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1183);                // MP_YH_plyrA_sl_muneB.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 320);                 // MP_YH_plyrC_sl_muneB.shp
        break;
    }

    nlPushMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_HEAD);
    nlGetAverageVector(&pMotA[1 * 2], &pMotB[1 * 2], ratio2, ratio, &JntVecX);
    nlGetAverageVector(&pMotA[1 * 2 + 1], &pMotB[1 * 2 + 1], ratio2, ratio, &JntVecY);
    nlUnitVector(&JntVecX);
    nlUnitVector(&JntVecY);
    MultiCartesian(&JntVecX, &JntVecY);
    if (mptbl[1]) {
        nlObjPutUseViewMatrix(mptbl[1]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1138);                // MP_YH_plyrA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1139);                // MP_YH_plyrA_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1140);                // MP_YH_plyrA_atamaD.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1193);                // MP_YH_plyrB_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1192);                // MP_YH_plyrB_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1194);                // MP_YH_plyrB_atamaD.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 296);                 // MP_YH_plyrC_atamaB.shp
        nlObjPutUseViewMatrix((int *) 297);                 // MP_YH_plyrC_atamaC.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1246);                // MP_YH_plyrD_atamaB.shp
        break;
    case 11:
        nlObjPutUseViewMatrix((int *) 1369);                // MP_YH_pplMI_atamaB.shp
        break;
    case 13:
        nlObjPutUseViewMatrix((int *) 1393);                // MP_YH_pplWB_atamaB.shp
        break;
    case 14:
        nlObjPutUseViewMatrix((int *) 1404);                // MP_YH_pplXA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1405);                // MP_YH_pplXA_atamaC.shp
        break;
    case 15:
        nlObjPutUseViewMatrix((int *) 1422);                // MP_YH_pplXB_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1423);                // MP_YH_pplXB_atamaC.shp
        break;
    case 16:
        nlObjPutUseViewMatrix((int *) 1440);                // MP_YH_pplXD_atamaB.shp
        break;
    case 17:
        nlObjPutUseViewMatrix((int *) 346);                 // MP_YH_pplYA_atamaB.shp
        break;
    case 19:
        nlObjPutUseViewMatrix((int *) 371);                 // MP_YH_pplYC_atamaB.shp
        break;
    case 20:
        nlObjPutUseViewMatrix((int *) 384);                 // MP_YH_pplYD_atamaB.shp
        break;
    case 22:
        nlObjPutUseViewMatrix((int *) 410);                 // MP_YH_pplYF_atamaB.shp
        break;
    case 23:
        nlObjPutUseViewMatrix((int *) 426);                 // MP_YH_psgAA_atamaB.shp
        break;
    case 27:
        nlObjPutUseViewMatrix((int *) 517);                 // MP_YH_psgAE_atamaB.shp
        nlObjPutUseViewMatrix((int *) 518);                 // MP_YH_psgAE_atamaC.shp
        nlObjPutUseViewMatrix((int *) 519);                 // MP_YH_psgAE_atamaD.shp
        break;
    case 30:
        nlObjPutUseViewMatrix((int *) 585);                 // MP_YH_psgAJ_atamaB.shp
        nlObjPutUseViewMatrix((int *) 586);                 // MP_YH_psgAJ_atamaC.shp
        break;
    case 34:
        nlObjPutUseViewMatrix((int *) 672);                 // MP_YH_psgAN_atamaB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 696);                 // MP_YH_psgAO_atamaB.shp
        break;
    case 39:
        nlObjPutUseViewMatrix((int *) 782);                 // MP_YH_psgAT_atamaB.shp
        break;
    case 40:
        nlObjPutUseViewMatrix((int *) 805);                 // MP_YH_psgAU_atamaB.shp
        nlObjPutUseViewMatrix((int *) 806);                 // MP_YH_psgAU_atamaC.shp
        break;
    case 41:
        nlObjPutUseViewMatrix((int *) 828);                 // MP_YH_psgAW_atamaB.shp
        break;
    case 43:
        nlObjPutUseViewMatrix((int *) 875);                 // MP_YH_psgBA_atamaB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 897);                 // MP_YH_psgBB_atamaB.shp
        break;
    case 46:
        nlObjPutUseViewMatrix((int *) 944);                 // MP_YH_psgBD_atamaB.shp
        break;
    case 47:
        nlObjPutUseViewMatrix((int *) 967);                 // MP_YH_psgBE_atamaB.shp
        break;
    case 48:
        nlObjPutUseViewMatrix((int *) 989);                 // MP_YH_psgBF_atamaB.shp
        break;
    case 50:
        nlObjPutUseViewMatrix((int *) 1032);                // MP_YH_psgBH_atamaB.shp
        break;
    case 51:
        nlObjPutUseViewMatrix((int *) 1054);                // MP_YH_psgBI_atamaB.shp
        break;
    case 52:
        nlObjPutUseViewMatrix((int *) 1077);                // MP_YH_psgBJ_atamaB.shp
        break;
    case 21:
    case 54:
    case 55:
    case 57:
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 56:
        nlObjPutUseViewMatrix((int *) 875);                 // MP_YH_psgBA_atamaB.shp
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 58:
        nlObjPutUseViewMatrix((int *) 1077);                // MP_YH_psgBJ_atamaB.shp
        nlObjPutUseViewMatrix((int *) 397);                 // MP_YH_pplYE_atamaB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1164);                // MP_YH_plyrA_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1165);                // MP_YH_plyrA_sl_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1166);                // MP_YH_plyrA_sl_atamaD.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1221);                // MP_YH_plyrB_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 1220);                // MP_YH_plyrB_sl_atamaC.shp
        nlObjPutUseViewMatrix((int *) 1219);                // MP_YH_plyrB_sl_atamaD.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 309);                 // MP_YH_plyrC_sl_atamaB.shp
        nlObjPutUseViewMatrix((int *) 310);                 // MP_YH_plyrC_sl_atamaC.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1271);                // MP_YH_plyrD_sl_atamaB.shp
        break;
    }
    if (canCalcIraHeadPos) {
        nlGetTranslate(&posIraHead);
    }

    nlGetPushedMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_UPARM_L);
    nlGetAverageVector(&pMotA[4 * 2], &pMotB[4 * 2], ratio2, ratio, &JntVecX);
    nlGetAverageVector(&pMotA[4 * 2 + 1], &pMotB[4 * 2 + 1], ratio2, ratio, &JntVecY);
    nlUnitVector(&JntVecX);
    nlUnitVector(&JntVecY);
    MultiCartesian(&JntVecX, &JntVecY);
    if (mptbl[4]) {
        nlObjPutUseViewMatrix(mptbl[4]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1147);                // MP_YH_plyrA_kata_lB.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1201);                // MP_YH_plyrB_kata_lB.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1254);                // MP_YH_plyrD_kata_lB.shp
        break;
    case 25:
        nlObjPutUseViewMatrix((int *) 474);                 // MP_YH_psgAC_kata_lB.shp
        break;
    case 32:
        nlObjPutUseViewMatrix((int *) 633);                 // MP_YH_psgAL_kata_lB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 853);                 // MP_YH_psgAZ_kata_lB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1174);                // MP_YH_plyrA_sl_kata_lB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1228);                // MP_YH_plyrB_sl_kata_lB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1279);                // MP_YH_plyrD_sl_kata_lB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_LOWARM_L);
    nlGetAverageVector(&pMotA[3 * 2], &pMotB[3 * 2], ratio2, ratio, &JntVecX);
    nlGetAverageVector(&pMotA[3 * 2 + 1], &pMotB[3 * 2 + 1], ratio2, ratio, &JntVecY);
    nlUnitVector(&JntVecX);
    nlUnitVector(&JntVecY);
    MultiCartesian(&JntVecX, &JntVecY);
    if (mptbl[3]) {
        nlObjPutUseViewMatrix(mptbl[3]);
    }
    switch (ManType) {
    case 4:
        nlObjPutUseViewMatrix((int *) 1252);                // MP_YH_plyrD_ude_lB.shp
        break;
    case 5:
        nlObjPutUseViewMatrix((int *) 1299);                // MP_YH_pplMC_ude_lB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1277);                // MP_YH_plyrD_sl_ude_lB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_HAND_L);
    nlGetAverageVector(&pMotA[2 * 2], &pMotB[2 * 2], ratio2, ratio, &JntVecX);
    nlGetAverageVector(&pMotA[2 * 2 + 1], &pMotB[2 * 2 + 1], ratio2, ratio, &JntVecY);
    nlUnitVector(&JntVecX);
    nlUnitVector(&JntVecY);
    MultiCartesian(&JntVecX, &JntVecY);
    if (mptbl[2]) {
        nlObjPutUseViewMatrix(mptbl[2]);
    }
    if (canPutHandOpt) {
        switch (ManType) {
        case 33:
            nlObjPutUseViewMatrix((int *) 664);             // MP_YH_psgAM_te_lB.shp
            break;
        case 36:
            nlObjPutUseViewMatrix((int *) 730);             // MP_YH_psgAP_te_lB.shp
            break;
        }
    }

    nlGetPushedMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_UPARM_R);
    nlGetAverageVector(&pMotA[7 * 2], &pMotB[7 * 2], ratio2, ratio, &JntVecX);
    nlGetAverageVector(&pMotA[7 * 2 + 1], &pMotB[7 * 2 + 1], ratio2, ratio, &JntVecY);
    nlUnitVector(&JntVecX);
    nlUnitVector(&JntVecY);
    MultiCartesian(&JntVecX, &JntVecY);
    if (mptbl[7]) {
        nlObjPutUseViewMatrix(mptbl[7]);
    }
    switch (ManType) {
    case 1:
        nlObjPutUseViewMatrix((int *) 1154);                // MP_YH_plyrA_kata_rB.shp
        break;
    case 2:
        nlObjPutUseViewMatrix((int *) 1208);                // MP_YH_plyrB_kata_rB.shp
        break;
    case 4:
        nlObjPutUseViewMatrix((int *) 1261);                // MP_YH_plyrD_kata_rB.shp
        break;
    case 25:
        nlObjPutUseViewMatrix((int *) 476);                 // MP_YH_psgAC_kata_rB.shp
        break;
    case 32:
        nlObjPutUseViewMatrix((int *) 635);                 // MP_YH_psgAL_kata_rB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 855);                 // MP_YH_psgAZ_kata_rB.shp
        break;
    case 59:
        nlObjPutUseViewMatrix((int *) 1181);                // MP_YH_plyrA_sl_kata_rB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1235);                // MP_YH_plyrB_sl_kata_rB.shp
        break;
    case 62:
        nlObjPutUseViewMatrix((int *) 1286);                // MP_YH_plyrD_sl_kata_rB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_LOWARM_R);
    nlGetAverageVector(&pMotA[6 * 2], &pMotB[6 * 2], ratio2, ratio, &JntVecX);
    nlGetAverageVector(&pMotA[6 * 2 + 1], &pMotB[6 * 2 + 1], ratio2, ratio, &JntVecY);
    nlUnitVector(&JntVecX);
    nlUnitVector(&JntVecY);
    MultiCartesian(&JntVecX, &JntVecY);
    if (mptbl[6]) {
        nlObjPutUseViewMatrix(mptbl[6]);
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_HAND_R);
    nlGetAverageVector(&pMotA[5 * 2], &pMotB[5 * 2], ratio2, ratio, &JntVecX);
    nlGetAverageVector(&pMotA[5 * 2 + 1], &pMotB[5 * 2 + 1], ratio2, ratio, &JntVecY);
    nlUnitVector(&JntVecX);
    nlUnitVector(&JntVecY);
    MultiCartesian(&JntVecX, &JntVecY);
    if (mptbl[5]) {
        nlObjPutUseViewMatrix(mptbl[5]);
    }
    if (canPutHandOpt && ManType == 35) {
        nlObjPutUseViewMatrix((int *) 715);                 // MP_YH_psgAO_te_rB.shp
    }
    nlPopMatrix(2);

    // Both legs turn with the waist
    nlPushMatrix(NULL);
    nlGetAverageVector(&pMotA[15 * 2], &pMotB[15 * 2], ratio2, ratio, &JntVecX);
    nlGetAverageVector(&pMotA[15 * 2 + 1], &pMotB[15 * 2 + 1], ratio2, ratio, &JntVecY);
    nlUnitVector(&JntVecX);
    nlUnitVector(&JntVecY);
    MultiCartesian(&JntVecX, &JntVecY);
    if (mptbl[15]) {
        nlObjPutUseViewMatrix(mptbl[15]);
    }
    switch (ManType) {
    case 2:
        nlObjPutUseViewMatrix((int *) 1217);                // MP_YH_plyrB_koshiB.shp
        break;
    case 3:
        nlObjPutUseViewMatrix((int *) 303);                 // MP_YH_plyrC_koshiB.shp
        break;
    case 14:
        nlObjPutUseViewMatrix((int *) 1420);                // MP_YH_pplXA_koshiB.shp
        break;
    case 15:
        nlObjPutUseViewMatrix((int *) 1438);                // MP_YH_pplXB_koshiB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 702);                 // MP_YH_psgAO_koshiB.shp
        break;
    case 37:
        nlObjPutUseViewMatrix((int *) 743);                 // MP_YH_psgAQ_koshiB.shp
        break;
    case 39:
        nlObjPutUseViewMatrix((int *) 788);                 // MP_YH_psgAT_koshiB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 903);                 // MP_YH_psgBB_koshiB.shp
        break;
    case 45:
        nlObjPutUseViewMatrix((int *) 927);                 // MP_YH_psgBC_koshiB.shp
        break;
    case 46:
        nlObjPutUseViewMatrix((int *) 950);                 // MP_YH_psgBD_koshiB.shp
        break;
    case 51:
        nlObjPutUseViewMatrix((int *) 1060);                // MP_YH_psgBI_koshiB.shp
        break;
    case 29:
    case 54:
        nlObjPutUseViewMatrix((int *) 567);                 // MP_YH_psgAI_koshiB.shp
        break;
    case 31:
    case 55:
        nlObjPutUseViewMatrix((int *) 613);                 // MP_YH_psgAK_koshiB.shp
        break;
    case 60:
        nlObjPutUseViewMatrix((int *) 1244);                // MP_YH_plyrB_sl_koshiB.shp
        break;
    case 61:
        nlObjPutUseViewMatrix((int *) 316);                 // MP_YH_plyrC_sl_koshiB.shp
        break;
    }
    if (canCalcIraWaistPos) {
        nlGetTranslate(&posIraWaist);
    }

    nlPushMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_UPLEG_L);
    nlGetAverageVector(&pMotA[11 * 2], &pMotB[11 * 2], ratio2, ratio, &JntVecX);
    nlGetAverageVector(&pMotA[11 * 2 + 1], &pMotB[11 * 2 + 1], ratio2, ratio, &JntVecY);
    nlUnitVector(&JntVecX);
    nlUnitVector(&JntVecY);
    MultiCartesian(&JntVecX, &JntVecY);
    if (mptbl[11]) {
        nlObjPutUseViewMatrix(mptbl[11]);
    }
    switch (ManType) {
    case 25:
        nlObjPutUseViewMatrix((int *) 479);                 // MP_YH_psgAC_momo_lB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 704);                 // MP_YH_psgAO_momo_lB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 858);                 // MP_YH_psgAZ_momo_lB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 905);                 // MP_YH_psgBB_momo_lB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_LOWLEG_L);
    nlGetAverageVector(&pMotA[10 * 2], &pMotB[10 * 2], ratio2, ratio, &JntVecX);
    nlGetAverageVector(&pMotA[10 * 2 + 1], &pMotB[10 * 2 + 1], ratio2, ratio, &JntVecY);
    nlUnitVector(&JntVecX);
    nlUnitVector(&JntVecY);
    MultiCartesian(&JntVecX, &JntVecY);
    if (mptbl[10]) {
        nlObjPutUseViewMatrix(mptbl[10]);
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_HEEL_L);
    nlGetAverageVector(&pMotA[9 * 2], &pMotB[9 * 2], ratio2, ratio, &JntVecX);
    nlGetAverageVector(&pMotA[9 * 2 + 1], &pMotB[9 * 2 + 1], ratio2, ratio, &JntVecY);
    nlUnitVector(&JntVecX);
    nlUnitVector(&JntVecY);
    MultiCartesian(&JntVecX, &JntVecY);
    if (mptbl[9]) {
        nlObjPutUseViewMatrix(mptbl[9]);
    }

    nlGetPushedMatrix(NULL);
    nlTranslateV((NLvector *) &MPARTS_TRANSL_UPLEG_R);
    nlGetAverageVector(&pMotA[14 * 2], &pMotB[14 * 2], ratio2, ratio, &JntVecX);
    nlGetAverageVector(&pMotA[14 * 2 + 1], &pMotB[14 * 2 + 1], ratio2, ratio, &JntVecY);
    nlUnitVector(&JntVecX);
    nlUnitVector(&JntVecY);
    MultiCartesian(&JntVecX, &JntVecY);
    if (mptbl[14]) {
        nlObjPutUseViewMatrix(mptbl[14]);
    }
    switch (ManType) {
    case 25:
        nlObjPutUseViewMatrix((int *) 481);                 // MP_YH_psgAC_momo_rB.shp
        break;
    case 35:
        nlObjPutUseViewMatrix((int *) 706);                 // MP_YH_psgAO_momo_rB.shp
        break;
    case 42:
        nlObjPutUseViewMatrix((int *) 860);                 // MP_YH_psgAZ_momo_rB.shp
        break;
    case 44:
        nlObjPutUseViewMatrix((int *) 907);                 // MP_YH_psgBB_momo_rB.shp
        break;
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_LOWLEG_R);
    nlGetAverageVector(&pMotA[13 * 2], &pMotB[13 * 2], ratio2, ratio, &JntVecX);
    nlGetAverageVector(&pMotA[13 * 2 + 1], &pMotB[13 * 2 + 1], ratio2, ratio, &JntVecY);
    nlUnitVector(&JntVecX);
    nlUnitVector(&JntVecY);
    MultiCartesian(&JntVecX, &JntVecY);
    if (mptbl[13]) {
        nlObjPutUseViewMatrix(mptbl[13]);
    }

    nlTranslateV((NLvector *) &MPARTS_TRANSL_HEEL_R);
    nlGetAverageVector(&pMotA[12 * 2], &pMotB[12 * 2], ratio2, ratio, &JntVecX);
    nlGetAverageVector(&pMotA[12 * 2 + 1], &pMotB[12 * 2 + 1], ratio2, ratio, &JntVecY);
    nlUnitVector(&JntVecX);
    nlUnitVector(&JntVecY);
    MultiCartesian(&JntVecX, &JntVecY);
    if (mptbl[12]) {
        nlObjPutUseViewMatrix(mptbl[12]);
    }

    nlPopMatrix(3);
}

/*
================
VSklSfPlay

Draws a motion between frames by blending the joint axes. A frame number of 0 selects stored frame 1.
Set bTransOff to keep only the vertical movement of the figure
================
*/
void VSklSfPlay(Uint32 addr, float frm, int ManType, int bTransOff)
{
    int frmA;
    int frmB;

    frmA = (int) nlFloor(frm);
    frmB = (int) nlCeil(frm);
    frm = nlFraction(frm);

    VSklIpPlay(addr, frmA, addr, frmB, frm, ManType, bTransOff);
}

/*
================
MultiCartesian

Applies a joint's x and y axes to the current matrix. Their cross product supplies the z axis.
The caller supplies unit vectors
================
*/
void MultiCartesian(NLvector *pAxX, NLvector *pAxY)
{
    static NLmatrix matrix = { {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    } };

    *(NLvector *) &matrix.f[0] = *pAxX;
    *(NLvector *) &matrix.f[4] = *pAxY;
    nlOuterProduct(pAxX, pAxY, (NLvector *) &matrix.f[8]);

    nlMultiMatrix(&matrix);
}

/*
================
GetAverageAngle

Turns from ang1 toward ang0 along the shorter arc. A ratio of 0 gives ang1 and 1 gives ang0.
Exactly half a turn goes in the negative direction
================
*/
Sint16 GetAverageAngle(Sint16 ang0, Sint16 ang1, float ratio)
{
    Sint16 diff = ang0 - ang1;                              // our name

    // The signed difference already wraps at half a turn. The addition uses int, so the test always holds
    if (diff < diff + 0x8000) {
        ang1 += (int) (diff * ratio);
    } else {
        ang1 -= (int) ((ang1 - ang0) * ratio);
    }
    return ang1;
}
