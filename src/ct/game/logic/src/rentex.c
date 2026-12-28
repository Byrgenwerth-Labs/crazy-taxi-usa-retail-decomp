// rentex.c -- motion blur, the pause menu background and the landmark picture

#include "common.h"

// Each corner has x, y, z on the screen and u, v in the saved picture
static Float polygon_point[] = {
      0.0f,   0.0f, 10.0f, 0.1875f, 0.0f,
      0.0f, 480.0f, 10.0f, 0.1875f, 0.9375f,
    320.0f,   0.0f, 10.0f, 0.8125f, 0.0f,
    320.0f, 480.0f, 10.0f, 0.8125f, 0.9375f
};
static Float polygon_point2[] = {
      0.0f,   0.0f, 100.0f, 0.0f, 0.0f,
      0.0f, 480.0f, 100.0f, 0.0f, 0.9375f,
    512.0f,   0.0f, 100.0f, 1.0f, 0.0f,
    512.0f, 480.0f, 100.0f, 1.0f, 0.9375f
};
static Float polygon_point3[] = {
      0.0f,   0.0f, 2.0f, 0.0f, 0.0f,
      0.0f, 480.0f, 2.0f, 0.0f, 0.9375f,
    640.0f,   0.0f, 2.0f, 1.0f, 0.0f,
    640.0f, 480.0f, 2.0f, 1.0f, 0.9375f
};

static int rentex_flag = 0;
static Float rentex_strength = 0.5f;
static Float rentex_r = 1.0f;
static Float rentex_g = 1.0f;
static Float rentex_b = 1.0f;
static Sint32 rentex_color = 0xFFFFFF;
NLsint32 render_texwork[31];

/*
================
InitRenderTexture1st

Requests two render textures, the first for a 512 by 512 picture. The PS2 ignores both requests
================
*/
void InitRenderTexture1st(void)
{
    nlRenderTextureInit(render_texwork, 2);
    nlRenderTextureSet(0, txn_TRtest1, 512, 512);
}

/*
================
InitRenderTexture2nd

Fits the saved picture to the display mode. Call only once, since it scales the corners in place
================
*/
void InitRenderTexture2nd(int flag_15k)
{
    int i;

    if (flag_15k) {
        for (i = 0; i < 4; i++) {
            polygon_point[i * 5 + 1] *= 0.5f;
            polygon_point[i * 5 + 4] *= 0.5f;
        }
    }

    if (SystemFlag.DisplayMode == NLA_DISPLAY_15K_PAL50) {
        for (i = 0; i < 4; i++) {
            polygon_point[i * 5 + 4] *= 1.066f;
            polygon_point2[i * 5 + 4] *= 1.066f;
            polygon_point3[i * 5 + 4] *= 1.066f;
        }
    }
}

/*
================
MotionBlurOn

Starts motion blur for the replay. Repeated calls don't restart the effect
================
*/
void MotionBlurOn(void)
{
    if (rentex_flag != 2) {
        rentex_flag = 1;
    }
}

/*
================
MotionBlurOff

Leaves one last picture for ExecRenderTexture2nd to save before motion blur stops
================
*/
void MotionBlurOff(void)
{
    if (rentex_flag > 0) {
        rentex_flag = -1;
    }
}

/*
================
SetMotionBlurStrength

Keeps the strength between 0 and 1. Zero and values outside that range also end the effect if it's running
================
*/
void SetMotionBlurStrength(Float strength)
{
    if (strength <= 0.0f) {
        strength = 0.0f;
        if (rentex_flag) {
            rentex_flag = -1;
        }
    } else if (strength > 1.0f) {
        strength = 1.0f;
        if (rentex_flag) {
            rentex_flag = -1;
        }
    }

    rentex_strength = strength;
}

/*
================
SetMotionBlurColor

Records the tint for motion blur, with red, green and blue between 0 and 1. The PS2 renderer ignores the tint
================
*/
void SetMotionBlurColor(Float r, Float g, Float b)
{
    rentex_r = r >= 0.0f ? MIN(r, 1.0f) : 0.0f;
    rentex_g = g >= 0.0f ? MIN(g, 1.0f) : 0.0f;
    rentex_b = b >= 0.0f ? MIN(b, 1.0f) : 0.0f;

    rentex_color = ((Sint32) (rentex_r * 255.0f) << 16) | ((Sint32) (rentex_g * 255.0f) << 8) | (Sint32) (rentex_b * 255.0f);
}

/*
================
PutRenderTexture

Asks the renderer to draw over the saved picture. If a picture is also being saved, the request waits. The PS2 ignores flag
================
*/
void PutRenderTexture(int flag)
{
    gRdr_FsNoClear = 1;
    gRdr_PutRendTex = 1;
}

/*
================
ExecRenderTexture1st

Prepares the picture for motion blur before the replay is drawn. Call even on the last frame of the effect
================
*/
void ExecRenderTexture1st(void)
{
    void SetScreenRatio();    // BUG: without its parameter, so the call passes a double, where the function takes a float

    if (rentex_flag) {
        nlRenderTextureBegin(0);
        SetScreenRatio(512.0f / 480.0f);
    }
}

/*
================
ExecRenderTexture2nd

Call after drawing the replay. The renderer saves a picture on every frame of motion blur, including the last
================
*/
void ExecRenderTexture2nd(void)
{
    if (rentex_flag) {
        switch (rentex_flag) {
        case 2:                                             // Blur is running
            PutRenderTexture(2);
            break;
        case 1:                                             // First frame
            rentex_flag = 2;
            break;
        case -1:                                            // Last frame
            rentex_flag = 0;
            break;
        }

        nlRenderTextureEnd();
        PutRenderTexture(0);
    }
}

/*
================
ShotLandmark

The PS2 takes no picture of the requested landmark
================
*/
void ShotLandmark(int num)
{
}

/*
================
LoadLandmark

The PS2 leaves the landmark picture in place regardless of num
================
*/
void LoadLandmark(int num)
{
}

/*
================
PutShotLandmark

Shows the landmark picture at the upper right if it is loaded. The PS2 uses the same picture for every landmark number
================
*/
void PutShotLandmark(int num)
{
    NLsprarg sp;

    LoadLandmark(num);

    sp.sprno = txn_TR_landmark;
    sp.x = 500.0f;
    sp.y = 128.0f;
    sp.z = 0.3f;
    sp.zm_x = sp.zm_y = 1.0f;
    sp.u0 = sp.v0 = 0.0f;
    sp.u1 = sp.v1 = 1.0f;
    sp.ang = 0;
    sp.trnsl = 1.0f;
    sp.attr = 0x725;
    sp.listType = 0;

    nlSprPut(&sp);
}
