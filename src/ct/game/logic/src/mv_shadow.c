// mv_shadow.c -- shadows for the player's cab

#include "common.h"
#include "vecmat.h"

static NLvector light;
sRdrVUStripShape shad_shape;

/*
================
InitMV

Saves the light direction for shadows. The calls that select individual cab parts do nothing on the PlayStation 2
================
*/
void InitMV(void)
{
    GetLightVector(&light);

    ChangeObjGroup(5, TggleObjShadow);
    ChangeObjGroup(3, TggleObjShadow);

    TggleObjShadow((int *) 2);                              // CZ_CADI.shp
    TggleObjShadow((int *) 9);                              // CZ_CADI_mabi.shp
    TggleObjShadow((int *) 14);                             // CZ_CADIstop_OFF.shp
    TggleObjShadow((int *) 24);                             // CZ_IMPALA.shp
    TggleObjShadow((int *) 25);                             // CZ_IMPALA_mabi.shp
    TggleObjShadow((int *) 28);                             // CZ_IMPALAstop_OFF.shp
    TggleObjShadow((int *) 30);                             // CZ_MERCURY.shp
    TggleObjShadow((int *) 37);                             // CZ_MERCURY_mabi.shp
    TggleObjShadow((int *) 42);                             // CZ_MERCURYstop_OFF.shp
    TggleObjShadow((int *) 44);                             // CZ_MUST.shp
    TggleObjShadow((int *) 51);                             // CZ_MUST_mabi.shp
    TggleObjShadow((int *) 56);                             // CZ_MUSTstop_OFF.shp
    TggleObjShadow((int *) 16);                             // CZ_CHARI.shp
    TggleObjShadow((int *) 20);                             // CZ_CHARI_pedalL.shp
    TggleObjShadow((int *) 21);                             // CZ_CHARI_pedalR.shp

    nlMvNotShadowObjPutPol((int *) 3);                      // CZ_CADI_DXflw.shp
    nlMvNotShadowObjPutPol((int *) 4);                      // CZ_CADI_DXfrw.shp
    nlMvNotShadowObjPutPol((int *) 5);                      // CZ_CADI_DXrlw.shp
    nlMvNotShadowObjPutPol((int *) 6);                      // CZ_CADI_DXrrw.shp
    nlMvNotShadowObjPutPol((int *) 7);                      // CZ_CADI_flw.shp
    nlMvNotShadowObjPutPol((int *) 8);                      // CZ_CADI_frw.shp
    nlMvNotShadowObjPutPol((int *) 10);                     // CZ_CADI_rlw.shp
    nlMvNotShadowObjPutPol((int *) 11);                     // CZ_CADI_rrw.shp

    nlMvNotShadowObjPutPol((int *) 31);                     // CZ_MERCURY_DXflw.shp
    nlMvNotShadowObjPutPol((int *) 32);                     // CZ_MERCURY_DXfrw.shp
    nlMvNotShadowObjPutPol((int *) 33);                     // CZ_MERCURY_DXrlw.shp
    nlMvNotShadowObjPutPol((int *) 34);                     // CZ_MERCURY_DXrrw.shp
    nlMvNotShadowObjPutPol((int *) 35);                     // CZ_MERCURY_flw.shp
    nlMvNotShadowObjPutPol((int *) 36);                     // CZ_MERCURY_frw.shp
    nlMvNotShadowObjPutPol((int *) 38);                     // CZ_MERCURY_rlw.shp
    nlMvNotShadowObjPutPol((int *) 39);                     // CZ_MERCURY_rrw.shp

    nlMvNotShadowObjPutPol((int *) 45);                     // CZ_MUST_DXflw.shp
    nlMvNotShadowObjPutPol((int *) 46);                     // CZ_MUST_DXfrw.shp
    nlMvNotShadowObjPutPol((int *) 47);                     // CZ_MUST_DXrlw.shp
    nlMvNotShadowObjPutPol((int *) 48);                     // CZ_MUST_DXrrw.shp
    nlMvNotShadowObjPutPol((int *) 49);                     // CZ_MUST_flw.shp
    nlMvNotShadowObjPutPol((int *) 50);                     // CZ_MUST_frw.shp
    nlMvNotShadowObjPutPol((int *) 52);                     // CZ_MUST_rlw.shp
    nlMvNotShadowObjPutPol((int *) 53);                     // CZ_MUST_rrw.shp

    nlMvNotShadowObjPutPol((int *) 17);                     // CZ_CHARI_Ftire.shp
    nlMvNotShadowObjPutPol((int *) 18);                     // CZ_CHARI_Rtire.shp

    nlObjPutSetVtxColorMode(1);
}

/*
================
SetMVShadow

Sets up the shadow for cab type num. Call before popping the cab body's matrix
================
*/
void SetMVShadow(int num)
{
    sRdrVUStripShape *pShape;

    pShape = &shad_shape;

    MAT33_FROM_NL_FLIP_Z(pShape->mat, XMTRX);
    pShape->pos.x = XMTRX->f[12];
    pShape->pos.y = XMTRX->f[13];
    pShape->pos.z = -XMTRX->f[14];

    gpRdrTaxiShp = pShape;
    gRdrShadTaxiNum = num;
    gRdrShadTaxiOn = 1;
}
