// nd_DClcd.c -- the logo and the loading and saving pictures for the Dreamcast's memory card screens

#include "common.h"

static void Exec_CTLogo(void);

const Uint8 title_logo_data[] = {
    0, 48, 0, 32, 28, 113, 199, 28, 113, 199, 28, 113, 199, 28, 113, 199, 227, 142, 56, 227, 142, 56, 227, 142, 56,
    227, 142, 56, 227, 142, 56, 227, 142, 56, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 240, 84, 155, 109, 216, 1, 8, 125,
    219, 111, 152, 2, 28, 0, 27, 111, 184, 2, 62, 0, 25, 205, 176, 2, 122, 0, 51, 143, 48, 30, 122, 0, 54, 207, 48,
    63, 234, 0, 54, 206, 252, 126, 90, 0, 54, 206, 252, 252, 54, 0, 0, 0, 1, 248, 62, 0, 0, 0, 1, 240, 92, 25, 246,
    219, 123, 240, 92, 25, 247, 219, 123, 224, 184, 24, 103, 222, 90, 225, 56, 28, 230, 158, 26, 99, 240, 60, 199,
    190, 218, 31, 160, 125, 199, 182, 218, 31, 64, 109, 247, 62, 249, 31, 128, 109, 247, 62, 240, 254, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 28, 113, 199, 28, 113, 199, 28, 113, 199, 28, 113, 199, 28, 113, 199, 28, 113, 199,
    227, 142, 56, 227, 142, 56, 227, 142, 56, 227, 142, 56
};
const Uint8 title_logo2_data[] = {
    0, 48, 0, 32, 227, 142, 56, 227, 142, 56, 227, 142, 56, 227, 142, 56, 28, 113, 199, 28, 113, 199, 28, 113, 199,
    28, 113, 199, 28, 113, 199, 28, 113, 199, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 240, 84, 155, 109, 216, 1, 8, 125,
    219, 111, 152, 2, 28, 0, 27, 111, 184, 2, 62, 0, 25, 205, 176, 2, 122, 0, 51, 143, 48, 30, 122, 0, 54, 207, 48,
    63, 234, 0, 54, 206, 252, 126, 90, 0, 54, 206, 252, 252, 54, 0, 0, 0, 1, 248, 62, 0, 0, 0, 1, 240, 92, 25, 246,
    219, 123, 240, 92, 25, 247, 219, 123, 224, 184, 24, 103, 222, 90, 225, 56, 28, 230, 158, 26, 99, 240, 60, 199,
    190, 218, 31, 160, 125, 199, 182, 218, 31, 64, 109, 247, 62, 249, 31, 128, 109, 247, 62, 240, 254, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 227, 142, 56, 227, 142, 56, 227, 142, 56, 227, 142, 56, 227, 142, 56, 227, 142, 56,
    28, 113, 199, 28, 113, 199, 28, 113, 199, 28, 113, 199
};
const Uint8 loading_data[] = {
    0, 48, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 60, 0, 0, 0, 0, 0, 124, 0, 0, 0, 0, 0, 96, 0, 0, 0, 0, 0,
    124, 205, 190, 110, 60, 252, 126, 205, 191, 127, 126, 252, 102, 205, 179, 115, 102, 12, 102, 205, 179, 115,
    102, 12, 126, 253, 191, 127, 126, 12, 60, 125, 190, 110, 60, 12, 0, 0, 48, 0, 0, 12, 0, 1, 176, 0, 0, 12, 0, 1,
    176, 0, 0, 12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 252, 121, 140, 0, 0, 1, 254, 253, 140, 0, 0, 1, 182, 205, 204, 0, 0, 1,
    182, 205, 236, 0, 0, 1, 182, 253, 252, 0, 0, 1, 182, 121, 188, 0, 0, 0, 0, 1, 156, 0, 0, 0, 0, 1, 140, 0, 0, 0,
    0, 1, 140, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
const Uint8 saving_data[] = {
    0, 48, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 30, 0, 0, 0, 0, 0, 62, 0, 0, 0, 0, 0, 48, 0, 0, 0, 0, 0, 62,
    102, 198, 55, 31, 0, 63, 102, 207, 63, 191, 0, 51, 102, 223, 185, 184, 0, 51, 102, 217, 185, 188, 0, 63, 126,
    217, 191, 158, 0, 30, 62, 217, 183, 15, 0, 0, 0, 0, 0, 7, 0, 0, 0, 192, 0, 63, 0, 0, 0, 192, 0, 62, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 252, 121, 140, 0, 0, 1, 254, 253, 140, 0, 0, 1, 182, 205, 204, 0, 0, 1, 182, 205, 236, 0, 0, 1,
    182, 253, 252, 0, 0, 1, 182, 121, 188, 0, 0, 0, 0, 1, 156, 0, 0, 0, 0, 1, 140, 0, 0, 0, 0, 1, 140, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0
};

static Uint32 VMS_Manager;                                  // 0x1 logo, 0x2 loading, 0x4 saving
static int vms_timer;
static int vmpos_x1[8];
static int vmpos_x2[8];
static int LCD_Do_Not_Access;

/*
================
Init_LCD

Clears the pictures for all eight card slots and starts the logo animation
================
*/
void Init_LCD(void)
{
    int i;

    lcdInit();
    for (i = 0; i < 8; i++) {
        vmpos_x1[i] = 0;
        vmpos_x2[i] = 120;
    }
    vms_timer = 0;
    LCD_Do_Not_Access = 0;
    StartVM_CTLogo();
}

/*
================
Exec_LCD

Updates the logo unless the menu has stopped updates or a card is loading or saving
================
*/
void Exec_LCD(void)
{
    if (!LCD_Do_Not_Access) {
        if (!(VMS_Manager & (0x2 | 0x4))) {
            Exec_CTLogo();
        }
    }
}

/*
================
LCDAccessOK

Lets the logo resume when the menu window closes
================
*/
void LCDAccessOK(void)
{
    LCD_Do_Not_Access = 0;
}

/*
================
DO_NOT_LCDAccess

Pauses the logo while a menu window is open
================
*/
void DO_NOT_LCDAccess(void)
{
    LCD_Do_Not_Access = 1;
}

/*
================
StartVM_CTLogo

Marks the logo as active without restarting its animation
================
*/
void StartVM_CTLogo(void)
{
    VMS_Manager |= 0x1;
}

/*
================
EndVM_CTLogo

Clears the logo flag. Exec_LCD ignores this flag, so the animation can continue
================
*/
void EndVM_CTLogo(void)
{
    VMS_Manager &= ~0x1;
}

static int _vm_port_counter_PORT = 0;
static int _vm_port_counter_SLOT = 1;

/*
================
Exec_CTLogo

Visits one card slot per call. The border of the logo changes after every two passes over all eight slots
================
*/
static void Exec_CTLogo(void)
{
    int port_no;

    port_no = _vm_port_counter_PORT * 6 + _vm_port_counter_SLOT;
    // The PlayStation 2 never reports a Visual Memory unit (type 0x4)
    if (pdGetPeripheral(port_no)->info->type & 0x4) {
        lcdFillData(0, port_no);
        if (vms_timer % 4 < 2) {
            lcdSetData((Uint8 *) title_logo_data, 0, 0, 1, port_no);
        } else {
            lcdSetData((Uint8 *) title_logo2_data, 0, 0, 1, port_no);
        }
        lcdSync(port_no);
    }

    if (_vm_port_counter_PORT == 3 && _vm_port_counter_SLOT == 2) {
        vms_timer++;
        if (vms_timer == 640) {
            vms_timer = 0;
        }
    }

    _vm_port_counter_SLOT++;
    if (_vm_port_counter_SLOT > 2) {
        _vm_port_counter_SLOT = 1;
        _vm_port_counter_PORT = (_vm_port_counter_PORT + 1) % 4;
    }
}

/*
================
Start_LoadSave

Shows the loading picture, or the saving picture if flag is nonzero. End_LoadSave lets the logo resume.
Returns 0 if the slot has no screen and gives no return value on success
================
*/
int Start_LoadSave(Uint32 port, int flag)
{
    static int timr = 0;                                    // unused

    if (port % 6 != 1 && port % 6 != 2) {
        return 0;
    }
    if (!(pdGetPeripheral(port)->info->type & 0x4)) {
        return 0;
    }

    if (flag) {
        VMS_Manager |= 0x4;
    } else {
        VMS_Manager |= 0x2;
    }

    lcdFillData(0, port);
    if (flag) {
        lcdSetData((Uint8 *) saving_data, 0, 0, 1, port);
    } else {
        lcdSetData((Uint8 *) loading_data, 0, 0, 1, port);
    }
    lcdSync(port);
}

/*
================
End_LoadSave

Lets the logo resume once loading and saving have both stopped.
Pass the same flag as for Start_LoadSave, zero for loading and nonzero for saving
================
*/
void End_LoadSave(int flag)
{
    if (flag) {
        VMS_Manager &= ~0x4;
    } else {
        VMS_Manager &= ~0x2;
    }
}
