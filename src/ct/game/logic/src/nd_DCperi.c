// nd_DCperi.c -- controller input and vibration during play and in the menus

#include "common.h"

static int wait_time = 40;
const Sint32 Port_No[12] = { 0, 6, 12, 18, 1, 7, 13, 19, 2, 8, 14, 20 };
char *port_name[12] = { "A-0", "B-0", "C-0", "D-0", "A-1", "B-1", "C-1", "D-1", "A-2", "B-2", "C-2", "D-2" };
char *port_name2[4] = { "A", "B", "C", "D" };
static const int type_no[] = { 1, 128, 4, 256 };
static char *type_name[] = { "Controller   ", "GunController", "Visual Memory", "PuruPuru Pack" };
Uint32 bit_check[] = { 0xF0000000, 0xF000000, 0xF00000, 0xF0000, 61440, 3840, 240, 15 };
PDS_VIBPARAM Puru2_Data[] = {
    { 1, 1, 3, 59, 0, { 0 } },
    { 1, 128, 1, 59, 4, { 0 } },
    { 1, 128, 5, 59, 7, { 0 } },
    { 1, 8, -4, 59, 1, { 0 } },
    { 1, 128, -1, 59, 1, { 0 } },
    { 1, 128, 2, 7, 1, { 0 } },
    { 1, 128, -1, 30, 1, { 0 } },
    { 1, 1, -7, 7, 0, { 0 } },
    { 1, 128, 1, 7, 2, { 0 } },
    { 1, 1, 5, 7, 1, { 0 } },
    { 1, 8, -3, 7, 1, { 0 } },
    { 1, 128, -1, 15, 1, { 0 } },
    { 1, 128, 2, 7, 1, { 0 } },
    { 1, 128, -1, 15, 1, { 0 } }
};
static char *vib_type_name[] = {
    "PDD_VIB_FLAG_CONTINUOUS", "PDD_VIB_FLAG_EXHALATION", "PDD_VIB_FLAG_CONVERGENCE",
    "PDD_VIB_FLAG_CONTINUOUS | PDD_VIB_FLAG_EXHALATION", "PDD_VIB_FLAG_CONTINUOUS | PDD_VIB_FLAG_CONVERGENCE"
};
static Uint8 vib_type_flag[] = { 1, 8, 128, 9, 129 };
int Puru2_Request_Wait;
int Puru2_Request_No;
PDS_VIBPARAM Puru2_Param;
static PDS_PERIPHERAL *per;
static PDS_VIBINFO info;
static int test_select_no;
static int test_type_no;
static int test_power;
static int test_freq;
static int test_inc;
Uint32 Puru2_Request_Manager;
static int GameMode_Check;
static int stop_loop_cnt;
static int p_type;
static int BT_Frame[18];
static int BT_Frame_Flag[18];

/*
================
nd_Init_Puru2

Stops the motors and clears the vibration requests before play
================
*/
void nd_Init_Puru2(void)
{
    Uint8 unit[1];
    Uint8 time[1];

    unit[0] = 1;
    time[0] = 1;

    Puru2_Param.unit = 1;
    Puru2_Param.flag = 0;
    Puru2_Param.power = 0;
    Puru2_Param.freq = 0;
    Puru2_Param.inc = 0;

    test_select_no = 0;
    test_type_no = 0;
    test_power = 0;
    test_freq = 0;
    test_inc = 0;
    Puru2_Request_Manager = 0;
    Puru2_Request_Wait = 0;
    Puru2_Request_No = 0;

    pdVibSetStopTime(TaxiSW[0].Puru2Port, unit, time, 1);

    GameMode_Check = 1;
    stop_loop_cnt = 0;
    p_type = 0;
}

/*
================
ndPuru2Check

Returns 1 if the controller can rumble. The fishing controller has its own set of vibration patterns
================
*/
int ndPuru2Check(Uint32 port)
{
    per = pdGetPeripheral(port);

    if (TaxiSW[0].PeriType == PERI_FISHING) {
        if (TaxiSW[0].Puru2Port == 5) {
            p_type = 1;
            return 1;
        }
        return 0;
    }

    if (TaxiSW[0].Puru2Port == 2) {
        if (per->info->type & PDD_DEVTYPE_VIBRATION) {
            p_type = 0;
            return 1;
        }
    }
    return 0;
}

static Sint32 ret = 0;
static int cra_bk = 0;
static int spa_bk = 0;
static int dr_bk = 0;

/*
================
ndPuru2Start

Queues a vibration for nd_Exec_Puru2. While the game is paused it accepts only the request to test vibration
================
*/
void ndPuru2Start(Uint32 port, Uint32 status, int pow)
{
    if ((MainMode != 1 && MainMode != 3) || SubMode != 1) {
        return;
    }
    if (!Taxi_BACKUP.setup.vibration) {
        return;
    }
    if (PauseDC && status != 1) {
        return;
    }
    if (status != 0x10000000 && Puru2_Request_No == 0x10000000) {
        return;
    }

    Puru2_Request_Manager |= status;
    if (status == 0x10000000) {
        cra_bk = pow;
    } else if (status == 0x1000000) {
        spa_bk = pow;
    } else if (status == 0x10000) {
        dr_bk = pow;
    }
}

/*
================
nd_Exec_Puru2

Plays the highest priority vibration requested this frame. During play the controller gives a light rumble between effects
================
*/
void nd_Exec_Puru2(Uint32 port)
{
    Uint32 slot;                                            // our name, never read. guess: the remainder

    if ((MainMode != 1 && MainMode != 3) || SubMode != 1) {
        if (GameMode_Check == 1) {
            ndPuru2Stop(port);
            Puru2_Request_Manager = 0;
            GameMode_Check = 2;
        }
        return;
    }
    if (GameMode_Check != 1) {
        GameMode_Check = 1;
    }

    if (!Taxi_BACKUP.setup.vibration) {
        return;
    }
    if (PauseDC && !(Puru2_Request_Manager & 1)) {
        if (++stop_loop_cnt < 10) {
            ndPuru2Stop(port);
        }
    } else {
        stop_loop_cnt = 0;

        if (!ndPuru2Check(port)) {
            return;
        }

        slot = port % 6;

        // A jolt from the taxi takes precedence over every other request
        if (Puru2_Request_Manager & 0x10000000) {
            if (p_type == 1) {
                Puru2_Param = Puru2_Data[7];
                Puru2_Param.power = ~cra_bk;
                if (Puru2_Param.power < -7) {
                    Puru2_Param.power = -7;
                }
                pdVibStart(port, &Puru2_Param, 1);
            } else {
                Puru2_Param = Puru2_Data[0];
                Puru2_Param.power = cra_bk;
                pdVibStart(port, &Puru2_Param, 1);
            }
            Puru2_Request_No = 0x10000000;
            Puru2_Request_Wait = wait_time;
            Puru2_Request_Manager = 0;
        } else if (Puru2_Request_Manager & 0x1000000) {
            // Sparks from a collision
            if (Puru2_Request_No <= 0x1000000) {
                if (Puru2_Request_Wait) {
                    ndPuru2Stop(port);
                    return;
                }

                if (p_type == 1) {
                    pdVibStart(port, &Puru2_Data[8], 1);
                } else {
                    pdVibStart(port, &Puru2_Data[1], 1);
                }
            }
            Puru2_Request_No = 0x1000000;
            Puru2_Request_Wait = wait_time;
            Puru2_Request_Manager &= ~(0x1000000 | 0x100000 | 0x10000 | 0x1000 | 0x10 | 1);
        } else if (Puru2_Request_Manager & 0x100000) {
            // Crazy Dash
            if (Puru2_Request_No <= 0x100000) {
                if (Puru2_Request_Wait) {
                    ndPuru2Stop(port);
                    return;
                }

                if (p_type == 1) {
                    pdVibStart(port, &Puru2_Data[9], 1);
                } else {
                    pdVibStart(port, &Puru2_Data[2], 1);
                }
            }
            Puru2_Request_No = 0x100000;
            Puru2_Request_Wait = wait_time;
            Puru2_Request_Manager &= ~(0x100000 | 0x10000 | 0x1000 | 0x10 | 1);
        } else if (Puru2_Request_Manager & 0x10000) {
            // Smoke, dust or spray from the tires
            if (Puru2_Request_No <= 0x10000) {
                if (Puru2_Request_Wait) {
                    ndPuru2Stop(port);
                    return;
                }

                if (dr_bk == 0) {
                    if (p_type == 1) {
                        pdVibStart(port, &Puru2_Data[10], 1);
                    } else {
                        pdVibStart(port, &Puru2_Data[3], 1);
                    }
                } else {
                    if (p_type == 1) {
                        pdVibStart(port, &Puru2_Data[11], 1);
                    } else {
                        pdVibStart(port, &Puru2_Data[4], 1);
                    }
                }
            }
            Puru2_Request_No = 0x10000;
            Puru2_Request_Wait = wait_time;
            Puru2_Request_Manager &= ~(0x10000 | 0x1000 | 0x10 | 1);
        } else if (Puru2_Request_Manager & 0x1000) {
            // A passenger gets in
            if (Puru2_Request_No <= 0x1000) {
                if (Puru2_Request_Wait) {
                    ndPuru2Stop(port);
                    return;
                }

                if (p_type == 1) {
                    pdVibStart(port, &Puru2_Data[12], 1);
                } else {
                    pdVibStart(port, &Puru2_Data[5], 1);
                }
            }
            Puru2_Request_No = 0x1000;
            Puru2_Request_Wait = wait_time;
            Puru2_Request_Manager &= ~(0x1000 | 0x10 | 1);
        } else if (Puru2_Request_Manager & 1) {
            // A short test when the player turns vibration on
            Puru2_Param.flag = 0x80;
            Puru2_Param.power = 4;
            Puru2_Param.freq = 7;
            Puru2_Param.inc = 1;
            syCacheOCWB(&Puru2_Param, 128);
            pdVibStart(port, &Puru2_Param, 1);
            Puru2_Request_No = 1;
            Puru2_Request_Wait = 3;
            Puru2_Request_Manager = 0;
        } else if (MainMode == 1 && SubMode == 1 && Puru2_Request_Wait == 0) {
            if (p_type != 1) {
                if (pdVibStart(port, &Puru2_Data[6], 1) == -1) {
                    return;
                }
            }
            Puru2_Request_Wait = 10;
            Puru2_Request_No = 0x10;
        }
    }

    if (Puru2_Request_Wait > 0) {
        Puru2_Request_Wait--;
    }
    if (Puru2_Request_Wait == 0) {
        ndPuru2Stop(port);
        Puru2_Request_Manager = 0;
    }
}

/*
================
ndPuru2Stop

Stops the current vibration without discarding queued requests. Returns zero on success or when the controller cannot rumble
================
*/
Sint32 ndPuru2Stop(Uint32 port)
{
    Sint32 ret;
    Uint32 slot;                                            // our name, never read. guess: the remainder

    ret = ndPuru2Check(port);
    if (ret) {
        slot = port % 6;
        Puru2_Param.flag = 0;
        Puru2_Param.power = 0;
        Puru2_Param.freq = 0;
        Puru2_Param.inc = 0;
        ret = pdVibStart(port, &Puru2_Param, 1);
        if (ret == 0) {
            Puru2_Request_No = 0;
            Puru2_Request_Wait = 0;
        }
    }
    return ret;
}

/*
================
ndPuru2Reset

Stops vibration on a soft reset. Port 2 needs a controller reading from ndGetPeripheral or ndPuru2Check first
================
*/
void ndPuru2Reset(Uint32 port)
{
    pdGetPeripheral(port);

    if (TaxiSW[0].Puru2Port == 2) {
        if (!(per->info->type & PDD_DEVTYPE_VIBRATION)) {
            return;
        }
        // BUG: ndPuru2Stop returns zero on success, so this goes on until it fails
        while (ndPuru2Stop(port) == 0) {
        }
    }
    Puru2_Request_Manager = 0;
}

/*
================
ndInitPeripheralPack

Starts button timing from zero
================
*/
void ndInitPeripheralPack(void)
{
    int i;

    for (i = 0; i < 18; i++) {
        BT_Frame[i] = 0;
        BT_Frame_Flag[i] = 0;
    }
}

/*
================
ndGetPeripheral

Reads the controller on this port and keeps its state for the peripheral checks
================
*/
void ndGetPeripheral(int port)
{
    per = pdGetPeripheral(port);
}

/*
================
ndPeriCheck

Lists the controllers on ports A to D, then the devices in their first and second slots
================
*/
void ndPeriCheck(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        ndGetPeripheral(Port_No[i]);

        if (per->info->type & type_no[1]) {
            nlLocate(5, 40 + i);
            nlPrintf("port %s : %s", port_name[i], type_name[1]);
        } else if (per->info->type & type_no[0]) {
            nlLocate(5, 40 + i);
            nlPrintf("port %s : %s", port_name[i], type_name[0]);
        } else {
            nlLocate(5, 40 + i);
            nlPrintf("port %s : * No Device *", port_name[i]);
        }
    }

    for (i = 4; i < 12; i++) {
        ndGetPeripheral(Port_No[i]);

        if (per->info->type & type_no[2]) {
            nlLocate(5, 40 + i);
            nlPrintf("port %s : %s", port_name[i], type_name[2]);
        } else if (per->info->type & type_no[3]) {
            nlLocate(5, 40 + i);
            nlPrintf("port %s : %s", port_name[i], type_name[3]);
        } else {
            nlLocate(5, 40 + i);
            nlPrintf("port %s : * No Device *", port_name[i]);
        }
    }
}

/*
================
ndPeriCheck2

Each port has four bits in pad_ent (1 for a controller, 2 for a gun).
Each slot has four bits in vms_ent (1 for Visual Memory, 2 for a PuruPuru Pack).
Only the first slot counts for the entry shown on screen
================
*/
void ndPeriCheck2(Uint16 *pad_ent, Uint32 *vms_ent)
{
    int i;
    Uint16 bit0;
    Uint16 bit1 = 0x1000;
    Uint32 bit2;

    // Both masks start with port A in the high bits and follow the order of Port_No
    *vms_ent = *pad_ent = 0;

    for (i = 0; i < 4; i++) {
        per = pdGetPeripheral(Port_No[i]);
        bit0 = bit1 >> (i * 4);

        if ((per->info->type & type_no[1]) || (per->info->type & type_no[0])) {
            if (per->info->type & type_no[1]) {
                *pad_ent |= bit0 << 1;
            } else {
                *pad_ent |= bit0;
            }
        } else {
            nlLocate(5, 40 + i);
            nlPrintf("port %s  NO ENTRY", port_name2[i]);
        }
    }

    for (i = 4; i < 12; i++) {
        if (*pad_ent & bit_check[i % 4 + 4]) {
            per = pdGetPeripheral(Port_No[i]);
            bit2 = ((Uint32) bit1 << 16) >> ((i - 4) * 4);

            if ((per->info->type & type_no[2]) || (per->info->type & type_no[3])) {
                if (per->info->type & type_no[3]) {
                    *vms_ent |= bit2 << 1;
                } else if (per->info->type & type_no[2]) {
                    *vms_ent |= bit2;
                    if (i < 8) {
                        nlLocate(5, 40 + i % 4);
                        nlPrintf("port %s * ENTRY *", port_name2[i % 4]);
                    }
                    continue;
                }
                if (i < 8) {
                    nlLocate(5, 40 + i % 4);
                    nlPrintf("port %s  NO VMS  ", port_name2[i % 4]);
                }
            } else if (i < 8) {
                nlLocate(5, 40 + i % 4);
                nlPrintf("port %s  NO VMS  ", port_name2[i % 4]);
            }
        }
    }
}

/*
================
ndCheckButtonFrame

Counts frames for each button held on the last controller read. A count starts over on the next press after all buttons are up
================
*/
void ndCheckButtonFrame(void)
{
    int i;

    for (i = 0; i < 18; i++) {
        if (per->on) {
            if (per->on & (1 << i)) {
                if (BT_Frame_Flag[i] == 0) {
                    BT_Frame[i] = 0;
                    BT_Frame_Flag[i] = 1;
                }
                BT_Frame[i]++;
            }
        } else if (BT_Frame_Flag[i] == 1) {
            BT_Frame_Flag[i] = 0;
        }
    }
}

/*
================
ndGetButtonFrame

Returns the frame count for a button number from 0 to 17. The count stays available after release
================
*/
int ndGetButtonFrame(int button)
{
    return BT_Frame[button];
}

/*
================
ndCurrentPeriCheck

Returns the first port with a controller, or 0xFFFFFFFF if none is connected
================
*/
Uint32 ndCurrentPeriCheck(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        ndGetPeripheral(Port_No[i]);
        if (per->info->type & PDD_DEVTYPE_CONTROLLER) {
            return Port_No[i];
        }
    }
    return 0xFFFFFFFF;
}
