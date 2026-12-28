// nd_DCfog.c -- fog in the subway, in tunnels and under the sea

#include "common.h"

int IsSeaFog(void);                                         // functions.h says why it isn't there

static void Set_Fog(void);
static void HomingDensity(void);
static void HomingColor(void);
static void SubwayCheck(void);

FOGTBL f_parm[] = {
    { 850000.0f, 255.0f, 255.0f, 255.0f, 0.2f },
    { 2000.0f, 0.0f, 0.0f, 3.0f, 0.01f },
    { 2000.0f, 0.0f, 0.0f, 16.0f, 0.01f },
    { 3000.0f, 29.0f, 142.0f, 160.0f, 1.0f }
};
char *fog_name[] = { "NORMAL", "SUBWAY", "TUNNEL", "SEA" };
int SubwayCamera;
static NLfloat nd_fog[128];
int Fog_Manager;
static int Fog_Man_Bk;
static int Fog_Change;
FOGTBL now_fog;
static float change_inter;
static FOGTBL change;
static int toGround;
static int _k;
static int col_flag_bk;

/*
================
Init_Fog

Sets up the fog table and starts with a clear view above ground
================
*/
void Init_Fog(void)
{
    int i;

    for (i = 0; i < 128; i++) {
        nd_fog[i] = 1.0f - i / 127.0f;
    }

    _DC_Fog_Color = 0xFFFFFF;
    _DC_Fog_Density = 850000.0f;
    nlFogTableSet(nd_fog);
    nlFogDensity(0x807F);

    now_fog._r = f_parm[0]._r;
    now_fog._g = f_parm[0]._g;
    now_fog._b = f_parm[0]._b;
    now_fog.density = f_parm[0].density;
    Fog_Manager = 0;
    Fog_Man_Bk = 0;
    Fog_Change = 2;
    toGround = 0;
    _k = 0;
    col_flag_bk = 0;
}

/*
================
Start_Fog

Starts a change to the fog setting at index status in f_parm.
Select normal fog first when switching between the subway, the tunnel and the sea
================
*/
void Start_Fog(int status)
{
    if (status == Fog_Man_Bk) {
        return;
    }

    change_inter = 1.0f;
    switch (status) {
    case 0:                                                 // Normal
        if (Fog_Man_Bk == 1) {
            change_inter = 24.0f;
        } else if (Fog_Man_Bk == 2) {
            change_inter = 45.0f;
        } else if (Fog_Man_Bk == 3) {
            change_inter = 1.0f;
        }
        toGround = 1;
        _k = 0;
        break;
    case 1:                                                 // Subway
        if (Fog_Man_Bk) {
            return;
        }
        change_inter = 8.0f;
        toGround = 0;
        now_fog._r = 0.0f;
        now_fog._g = 0.0f;
        now_fog._b = 0.0f;
        now_fog.density = 1000.0f;
        break;
    case 2:                                                 // Tunnel
        if (Fog_Man_Bk) {
            return;
        }
        change_inter = 15.0f;
        toGround = 0;
        now_fog._r = 0.0f;
        now_fog._g = 0.0f;
        now_fog._b = 0.0f;
        now_fog.density = 1000.0f;
        break;
    case 3:                                                 // Sea
        if (Fog_Man_Bk) {
            return;
        }
        change_inter = 1.0f;
        toGround = 0;
        break;
    }

    change.density = (f_parm[status].density - now_fog.density) / change_inter;
    change._r = (f_parm[status]._r - now_fog._r) / change_inter;
    change._g = (f_parm[status]._g - now_fog._g) / change_inter;
    change._b = (f_parm[status]._b - now_fog._b) / change_inter;
    Fog_Manager = status;
    Fog_Change = 0;
}

/*
================
Exec_Fog

Checks whether the camera is in the subway and advances the fog change by one frame
================
*/
void Exec_Fog(void)
{
    SubwayCheck();
    Set_Fog();
}

/*
================
Set_Fog

Counts the density and the color separately as each reaches its new setting
================
*/
static void Set_Fog(void)
{
    if (Fog_Change < 2) {
        if (nlAbs(f_parm[Fog_Manager].density - now_fog.density) >= 100.0) {
            HomingDensity();
            if (nlAbs(f_parm[Fog_Manager].density - now_fog.density) < 100.0) {
                now_fog.density = f_parm[Fog_Manager].density;
                _DC_Fog_Density = now_fog.density;
                Fog_Change++;
            }
        }

        if (nlAbs(f_parm[Fog_Manager]._r - now_fog._r) >= 2.0
                || nlAbs(f_parm[Fog_Manager]._g - now_fog._g) >= 2.0
                || nlAbs(f_parm[Fog_Manager]._b - now_fog._b) >= 2.0) {
            HomingColor();
            if (nlAbs(f_parm[Fog_Manager]._r - now_fog._r) < 2.0
                    && nlAbs(f_parm[Fog_Manager]._g - now_fog._g) < 2.0
                    && nlAbs(f_parm[Fog_Manager]._b - now_fog._b) < 2.0) {
                now_fog._r = f_parm[Fog_Manager]._r;
                now_fog._g = f_parm[Fog_Manager]._g;
                now_fog._b = f_parm[Fog_Manager]._b;
                _DC_Fog_Color = ((int) now_fog._r << 16) | ((int) now_fog._g << 8) | (int) now_fog._b;
                Fog_Change++;
            }
        }
    }

    if (Fog_Man_Bk != Fog_Manager) {
        Fog_Man_Bk = Fog_Manager;
    }
}

/*
================
HomingDensity

The fog thickens gradually in the subway and tunnels.
The density changes at once on entering or leaving the sea
================
*/
static void HomingDensity(void)
{
    Float parm;

    if (Fog_Manager == 3 || Fog_Man_Bk == 3) {
        now_fog.density = f_parm[Fog_Manager].density;
    } else if (toGround) {
        // nlLdexpf returns zero here, so the density stays the same on the way out
        now_fog.density += nlLdexpf(1.0f, _k++);
        if (now_fog.density > f_parm[Fog_Manager].density) {
            now_fog.density = f_parm[Fog_Manager].density;
        }
    } else {
        parm = f_parm[Fog_Manager].density - now_fog.density;
        now_fog.density += parm * f_parm[Fog_Manager].ratio;
    }

    _DC_Fog_Density = now_fog.density;
}

/*
================
HomingColor

Changes the fog color at once for the sea and in steps for the subway and tunnel
================
*/
static void HomingColor(void)
{
    Float parm;
    Uint32 _color;

    if (Fog_Manager == 3 || Fog_Man_Bk == 3) {
        now_fog._r = f_parm[Fog_Manager]._r;
        now_fog._g = f_parm[Fog_Manager]._g;
        now_fog._b = f_parm[Fog_Manager]._b;
    } else if (toGround) {
        now_fog._r += change._r;
        now_fog._g += change._g;
        now_fog._b += change._b;
    } else {
        parm = f_parm[Fog_Manager]._r - now_fog._r;
        now_fog._r += parm * f_parm[Fog_Manager].ratio;
        parm = f_parm[Fog_Manager]._g - now_fog._g;
        now_fog._g += parm * f_parm[Fog_Manager].ratio;
        parm = f_parm[Fog_Manager]._b - now_fog._b;
        now_fog._b += parm * f_parm[Fog_Manager].ratio;
    }

    _color = ((int) now_fog._r << 16) | ((int) now_fog._g << 8) | (int) now_fog._b;
    _DC_Fog_Color = _color;
}

/*
================
Exec_SeaFog

Checks for a tire in the sea when the camera is low and outside the subway.
The underwater fog lasts until the camera rises or enters the subway
================
*/
void Exec_SeaFog(void)
{
    int i;
    CAR_DATA *cd;
    CAR_TIRE *ct;

    cd = &Car_Data[0];
    ct = cd->ct;
    if (Cam_Pos.y <= -30.0f && !SubwayCamera) {
        ResetSpark();
        if (!IsSeaFog()) {
            for (i = 0; i < 4; i++) {
                if (ct->flag == COL_SFC_SEA) {
                    Start_Fog(3);
                    break;
                }
                ct++;
            }
        }
    } else if (IsSeaFog()) {
        Start_Fog(0);
    }
}

/*
================
IsSeaFog

Returns 1 while the underwater fog is selected
================
*/
int IsSeaFog(void)
{
    return Fog_Manager == 3;
}

/*
================
SubwayCheck

Tracks whether the camera is in the subway, where the train can appear and sea fog stays off.
Keeps the previous setting where no ground is found
================
*/
static void SubwayCheck(void)
{
    int col_check = col_flag_bk;
    ColliData *col;

    col = GetCollision2D(&Cam_Pos, 5.0f);
    if (col->surface != COL_SFC_NONE) {
        if (col->surface >= COL_SFC_TOSUBWAY_SLOPE) {
            if (col_flag_bk != COL_SFC_SUBWAY_ROAD) {
                col_check = SubwayFlag;
                col_flag_bk = col_check;
            }
        } else if (col_flag_bk > 0) {
            if (col->t < Cam_Pos.y) {
                col_check = 0;
                col_flag_bk = 0;
            }
        }
    }
    SubwayCamera = col_check;
}
