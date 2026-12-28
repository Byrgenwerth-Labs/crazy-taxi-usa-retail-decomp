// light.c -- the light on everything that is drawn, and the colors that things fade to

#include "common.h"

static Sint32 light_x = 0x2200;                             // 65536 is a full turn
static Sint32 light_y = 0x2900;
static Float light_ambience = 0.65f;
static Float base_r = 1.0f;
static Float base_g = 1.0f;
static Float base_b = 1.0f;
static Float offset_r = 1.0f;
static Float offset_g = 1.0f;
static Float offset_b = 1.0f;
static NLvector light_vec;

/*
================
SetLight

The light's direction, as the turns around x and y
================
*/
void SetLight(Sint32 x, Sint32 y)
{
    light_x = x;
    light_y = y;
    light_vec.x = nlFastCos(x) * nlFastSin(y);
    light_vec.y = nlFastSin(x);
    light_vec.z = nlFastCos(x) * nlFastCos(y);
    nlObjPutSetLightDirectionV(&light_vec);
}

/*
================
GetLightVector
================
*/
void GetLightVector(NLvector *vec)
{
    *vec = light_vec;
}

/*
================
SetLightAmbience
================
*/
void SetLightAmbience(Float ambience)
{
    light_ambience = ambience;
    nlObjPutSetGlobalAmbience(ambience);
}

/*
================
GetLightAmbience
================
*/
Float GetLightAmbience(void)
{
    return light_ambience;
}

/*
================
ResetLight

Sets the light again after something was drawn with another one
================
*/
void ResetLight(void)
{
    nlObjPutSetLightDirectionV(&light_vec);
    nlObjPutSetGlobalAmbience(light_ambience);
}

/*
================
SetFadeColorBase

This and SetFadeColorOffset only note the colors: ResetFadeColor sets them
================
*/
void SetFadeColorBase(Float r, Float g, Float b)
{
    base_r = r;
    base_g = g;
    base_b = b;
}

/*
================
SetFadeColorOffset
================
*/
void SetFadeColorOffset(Float r, Float g, Float b)
{
    offset_r = r;
    offset_g = g;
    offset_b = b;
}

/*
================
SetFadeColorMulti

Sets both colors, multiplied by another one, until ResetFadeColor
================
*/
void SetFadeColorMulti(Float r, Float g, Float b)
{
    nlObjPutSetFadeColorBase(base_r * r, base_g * g, base_b * b);
    nlObjPutSetFadeColorOffset(offset_r * r, offset_g * g, offset_b * b);
}

/*
================
SetFadeColorBaseMulti
================
*/
void SetFadeColorBaseMulti(Float r, Float g, Float b)
{
    nlObjPutSetFadeColorBase(base_r * r, base_g * g, base_b * b);
}

/*
================
SetFadeColorOffsetMulti
================
*/
void SetFadeColorOffsetMulti(Float r, Float g, Float b)
{
    nlObjPutSetFadeColorOffset(offset_r * r, offset_g * g, offset_b * b);
}

/*
================
ResetFadeColor
================
*/
void ResetFadeColor(void)
{
    nlObjPutSetFadeColorBase(base_r, base_g, base_b);
    nlObjPutSetFadeColorOffset(offset_r, offset_g, offset_b);
}

/*
================
LightEffect

mode 0: things have their own colors. Any other: they are bluish and darker
================
*/
void LightEffect(int mode)
{
    if (mode) {
        SetFadeColorBase(0.5f, 0.7f, 1.0f);
        SetFadeColorOffset(0.5f, 0.6f, 0.7f);
    } else {
        SetFadeColorBase(1.0f, 1.0f, 1.0f);
        SetFadeColorOffset(1.0f, 1.0f, 1.0f);
    }
    ResetFadeColor();

    // BUG: this file has no prototype of the function, so a double is passed, and the function takes whatever is in the register for floats
    Ps2_SetObjDefaultAlpha(1.0f);
    Ps2_ResetObjAlpha();
}
