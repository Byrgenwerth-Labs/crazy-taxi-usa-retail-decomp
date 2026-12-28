// inp.c -- the controllers, and a mouse and a keyboard on the USB ports. A member of sInput::state belongs to each button and to each
// half of a stick's axis: its low byte has INP_DOWN or INP_UP in the frame in which it changes, the bits above how hard it is pressed,
// up to 0x10000

#include "common.h"

#define INP_NUM_PADS 2
#define INP_NUM_DEVICES 4                                   // two controllers, the mouse, the keyboard

#define INP_NUM_STATES 24
#define INP_NUM_BUTTONS 16                                  // the first ones of the states; the others are the sticks
#define INP_NUM_KEYS 192

// what Pad_Update does next with a controller, in sInput::phase. The steps have the numbers of Sony's example program
#define PAD_PHASE_START 0
#define PAD_PHASE_SET_MODE 40                               // a digital one: can it be switched to analog?
#define PAD_PHASE_SET_MODE_SEND 41
#define PAD_PHASE_SET_MODE_WAIT 42
#define PAD_PHASE_SET_ALIGN 70                              // an analog one: tell it which motor is which
#define PAD_PHASE_SET_ALIGN_WAIT 71
#define PAD_PHASE_SET_PRESS 72                              // and whether its buttons can say how hard they are pressed
#define PAD_PHASE_SET_PRESS_SEND 76
#define PAD_PHASE_SET_PRESS_WAIT 77
#define PAD_PHASE_READY 99

// the driver for USB devices on the I/O processor, and its commands. The names are ours
#define USB_RPC_NUMBER 0x80000210
#define USB_CMD_READ_MOUSE 2
#define USB_CMD_READ_KEYBOARD 3

static u32 Pad_Update(sInput *pPad, u32 usec);
static int init_usbinterface(void);
static int read_usbmouse(sceUsbMouseData *md);
static u32 USBMouse_Update(sInput *pPad, u32 usec);
static int read_usbkeyboard(u32 **buff);
static u32 USBKeyboard_Update(sInputKey *pKey, u32 usec);

u32 gInp_PadData;
p32 gpMemDeviceList;
p32 gpMemPad1;
p32 gpMemPad2;
p32 gpMemPad3;
p32 gpMemKey1;
static u_long128 pad_dma_buf[INP_NUM_PADS][16];
static sceSifClientData cdUsbInterface;
static u_long128 sdata[32];
static u_long128 rdata[32];                                 // the mouse's answer, and from the fifth one on the keyboard's

/*
================
Inp_Init

Opens both controllers, and makes the list of devices. The mouse and the keyboard are in it, but nothing reads them
================
*/
void Inp_Init(void)
{
    s32 lp;

    scePadInit(0);
    scePadPortOpen(0, 0, pad_dma_buf[0]);
    scePadPortOpen(1, 0, pad_dma_buf[1]);

    {
        sInput **pDeviceList;
        sInput *pPad;
        sInputKey *pKey;

        pDeviceList = Mem_Malloc(INP_NUM_DEVICES * sizeof(p32), "p32");
        if (!pDeviceList) {
            return;
        }
        gpMemDeviceList = pDeviceList;

        pPad = Mem_Malloc(sizeof(sInput), "sInput");
        if (!pPad) {
            return;
        }
        pDeviceList[0] = pPad;
        gpMemPad1 = pPad;
        pPad->port = 0;
        pPad->slot = 0;
        pPad->states = INP_NUM_STATES;

        for (lp = 0; lp < 6; lp++) {
            pPad->act_direct[lp] = 0;
            pPad->act_align[lp] = 255;
        }

        pPad->act_align[0] = 0;
        pPad->act_align[1] = 1;

        pPad = Mem_Malloc(sizeof(sInput), "sInput");
        if (!pPad) {
            return;
        }
        pDeviceList[1] = pPad;
        gpMemPad2 = pPad;
        pPad->port = 1;
        pPad->slot = 0;
        pPad->states = INP_NUM_STATES;

        for (lp = 0; lp < 6; lp++) {
            pPad->act_direct[lp] = 0;
            pPad->act_align[lp] = 255;
        }

        pPad->act_align[0] = 0;
        pPad->act_align[1] = 1;

        // the mouse
        pPad = Mem_Malloc(sizeof(sInput), "sInput");
        if (!pPad) {
            return;
        }
        pDeviceList[2] = pPad;
        gpMemPad3 = pPad;
        pPad->dev_id = 0xFFFE;
        pPad->port = 2;
        pPad->slot = 0;
        pPad->states = INP_NUM_STATES;
        pPad->sensitivity = 1;

        pKey = Mem_Malloc(sizeof(sInputKey), "sInputKey");
        if (!pKey) {
            return;
        }
        pDeviceList[3] = (sInput *) pKey;
        gpMemKey1 = pKey;
        pKey->dev_id = 0xFFFF;
        pKey->port = 3;
        pKey->slot = 0;
        pKey->states = INP_NUM_KEYS;
        pKey->repDelay = 333333;                            // a third and a tenth of a second
        pKey->repRate = 100000;
    }
}

/*
================
Inp_GetDevice

What is known about a controller (port 0 and 1), the mouse (2) or the keyboard (3), or NULL. The slot isn't used
================
*/
void *Inp_GetDevice(u32 port, u32 slot)
{
    sInput **pDeviceList;

    pDeviceList = gpMemDeviceList;

    if (port >= INP_NUM_DEVICES) {
        return NULL;
    }

    return pDeviceList[port];
}

// where each state stands in the data of the controller. 0: this button only knows up and down
static const u8 ch_trans[INP_NUM_STATES] = { 18, 19, 16, 17, 12, 13, 14, 15, 0, 0, 0, 0, 10, 8, 11, 9, 7, 7, 6, 6, 5, 5, 4, 4 };

/*
================
Pad_Update

Goes one step on in finding out what a controller can do, or reads its buttons and sticks. Returns the buttons that are down, one bit for each
================
*/
static u32 Pad_Update(sInput *pPad, u32 usec)
{
    int cn;
    int port;
    int slot;
    u32 pad_onoff;
    u8 *rdata;
    u8 adata[32];
    int state;

    port = pPad->port;
    slot = pPad->slot;
    pad_onoff = 0;
    rdata = NULL;

    state = scePadGetState(port, slot);
    if (state == scePadStateDiscon) {
        pPad->phase = PAD_PHASE_START;
    }

    switch (pPad->phase) {
    case PAD_PHASE_START: {
        int id;
        int exid;

        if (state != scePadStateStable && state != scePadStateFindCTP1) {
            pPad->type = -1;
            break;
        }

        id = scePadInfoMode(port, slot, InfoModeCurID, -1);
        if (id == 0) {
            pPad->type = -1;
            break;
        }

        exid = scePadInfoMode(port, slot, InfoModeCurExID, 0);
        if (exid > 0) {
            id = exid;
        }

        switch (id) {
        case PAD_TYPE_DIGITAL:
            pPad->phase = PAD_PHASE_SET_MODE;
            pPad->type = id;
            break;

        case PAD_TYPE_ANALOG:
            pPad->phase = PAD_PHASE_SET_ALIGN;
            pPad->type = id;
            break;

        default:
            pPad->phase = PAD_PHASE_READY;
            pPad->type = -1;
            break;
        }
        break;
    }

    case PAD_PHASE_SET_MODE:
        if (scePadInfoMode(port, slot, InfoModeIdTable, -1) == 0) {
            pPad->phase = PAD_PHASE_READY;
            break;
        }
        pPad->phase++;

    case PAD_PHASE_SET_MODE_SEND:
        if (scePadSetMainMode(port, slot, 1, 3) == 1) {
            pPad->phase++;
        }
        break;

    case PAD_PHASE_SET_MODE_WAIT:
        if (scePadGetReqState(port, slot) == scePadReqStateFaild) {
            pPad->phase--;
        }
        if (scePadGetReqState(port, slot) == scePadReqStateComplete) {
            pPad->phase = PAD_PHASE_START;
        }
        break;

    case PAD_PHASE_SET_ALIGN:
        if (scePadInfoAct(port, slot, -1, 0) == 0) {
            pPad->phase = PAD_PHASE_READY;
            break;
        }
        if (scePadSetActAlign(port, slot, pPad->act_align) != 0) {
            pPad->phase++;
        }
        break;

    case PAD_PHASE_SET_ALIGN_WAIT:
        if (scePadGetReqState(port, slot) == scePadReqStateFaild) {
            pPad->phase--;
        }
        if (scePadGetReqState(port, slot) == scePadReqStateComplete) {
            pPad->phase++;
        }
        break;

    case PAD_PHASE_SET_PRESS:
        if (scePadInfoPressMode(port, slot) == 1) {
            pPad->phase = PAD_PHASE_SET_PRESS_SEND;
            break;
        }
        pPad->phase = PAD_PHASE_READY;
        break;

    case PAD_PHASE_SET_PRESS_SEND:
        if (scePadEnterPressMode(port, slot) == 1) {
            pPad->phase++;
        }
        break;

    case PAD_PHASE_SET_PRESS_WAIT:
        if (scePadGetReqState(port, slot) == scePadReqStateFaild) {
            pPad->phase--;
        }
        if (scePadGetReqState(port, slot) == scePadReqStateComplete) {
            pPad->phase = PAD_PHASE_READY;
        }
        break;

    default:
        if (state == scePadStateStable || state == scePadStateFindCTP1) {
            int size = scePadRead(port, slot, adata); // our name

            if (size != 0) {
                if (adata[0] == 0) {
                    rdata = adata;

                    // another controller has been plugged in
                    if (pPad->dev_id != 0 && rdata[1] != pPad->dev_id) {
                        pPad->phase = PAD_PHASE_START;
                    }
                    pPad->dev_id = rdata[1];
                }
            }
        }
        break;
    }

    if (rdata) {
        pad_onoff = 0xFFFF ^ ((rdata[2] << 8) | rdata[3]);
    }

    for (cn = 0; cn < INP_NUM_STATES; cn++) {
        u32 last_press = pPad->state[cn] >> 8;
        u32 press = 0;

        if (rdata && cn < INP_NUM_BUTTONS) {
            press = pad_onoff & (1 << cn) ? 0x8000 : 0;
            if (pPad->dev_id >= 0x79 && pPad->dev_id <= 0x7F && press != 0) {
                int ch = ch_trans[cn];

                if (ch != 0) {
                    press = ((u32) rdata[ch] << 16) / 255;
                }
            }
        }

        if (rdata && cn >= INP_NUM_BUTTONS && ((pPad->dev_id & 0xF0) == 0x70 || (pPad->dev_id & 0xF0) == 0x50)) {
            int value = rdata[ch_trans[cn]];
            s32 state = 0;

            // the middle of the stick counts as zero
            if (value > 160) {
                state = ((value - 160) << 16) / 95;
            }
            if (value < 96) {
                state = -(((96 - value) << 16) / 96);
            }

            if (cn & 1) {
                press = MAX(state, 0);
            } else {
                press = state < 0 ? -state : 0;
            }
        }

        pPad->state[cn] = press << 8;
        if (last_press == 0 && press != 0) {
            pPad->state[cn] |= INP_DOWN;
        } else if (last_press != 0 && press == 0) {
            pPad->state[cn] |= INP_UP;
        }
    }

    return pad_onoff;
}

/*
================
Inp_PadSetMotors

Lets a controller shake. The first motor can only be on or off, the second has a strength up to 255
================
*/
void Inp_PadSetMotors(sInput *pPad, s32 motor0, s32 motor1)
{
    pPad->act_direct[0] = motor0 > 0;
    pPad->act_direct[1] = motor1;

    scePadSetActDirect(pPad->port, pPad->slot, pPad->act_direct);
}

/*
================
init_usbinterface

Waits until the driver for the USB devices answers. Nothing calls it
================
*/
static int init_usbinterface(void)
{
    unsigned int i;

    while (1) {
        if (sceSifBindRpc(&cdUsbInterface, USB_RPC_NUMBER, 0) < 0) {
            printf("bind errr\n");
            while (1) {
            }
        }
        if (cdUsbInterface.serve) {
            break;
        }

        i = 0x10000;
        while (i--) {
        }
    }

    return 0;
}

/*
================
read_usbmouse

Asks the driver how far the mouse has moved and which of its buttons are down
================
*/
static int read_usbmouse(sceUsbMouseData *md)
{
    unsigned int *p;

    sceSifCallRpc(&cdUsbInterface, USB_CMD_READ_MOUSE, 1, sdata, sizeof(sdata), rdata, 64, NULL, 0);

    while (sceSifCheckStatRpc(&cdUsbInterface.rpcd)) {
    }

    p = (unsigned int *) rdata;

    md->n = *p++;
    md->c = *p++;
    md->b = *p++;
    md->x = *p++;
    md->y = *p++;
    md->w = *p++;

    return 0;
}

/*
================
USBMouse_Update

Writes what the mouse does into the states of a controller: its movement into the left stick, the wheel and the buttons into buttons. Nothing calls it
================
*/
static u32 USBMouse_Update(sInput *pPad, u32 usec)
{
    u32 cn;
    sceUsbMouseData md;

    read_usbmouse(&md);

    for (cn = 0; cn < INP_NUM_STATES; cn++) {
        u32 last_press = pPad->state[cn] >> 8;
        u32 press = 0;
        u32 sensitivity = pPad->sensitivity;

        switch (cn) {
        case 16:
            if (md.y < 0) {
                press = -md.y * sensitivity;
            }
            break;

        case 17:
            if (md.y > 0) {
                press = md.y * sensitivity;
            }
            break;

        case 18:
            if (md.x < 0) {
                press = -md.x * sensitivity;
            }
            break;

        case 19:
            if (md.x > 0) {
                press = md.x * sensitivity;
            }
            break;

        case 3:
            if (md.w > 0) {
                press = md.w << 14;
            }
            break;

        case 1:
            if (md.w < 0) {
                press = -md.w << 14;
            }
            break;

        case 7:
            press = (md.b & 1) << 15;
            break;

        case 5:
            press = (md.b << 14) & 0x8000;
            break;

        case 4:
            press = (md.b << 13) & 0x8000;
            break;

        case 6:
            press = (md.b << 12) & 0x8000;
            break;
        }

        if (press > 0x10000) {
            press = 0x10000;
        }

        pPad->state[cn] = press << 8;
        if (last_press == 0 && press != 0) {
            pPad->state[cn] |= INP_DOWN;
        } else if (last_press != 0 && press == 0) {
            pPad->state[cn] |= INP_UP;
        }
    }

    return 0;
}

// a key of a USB keyboard: its place in sInputKey::state, its character, that with the shift key and that with the alternate key. The layout is
// British
static const struct key_trans kb_trans0x00[128] = {
    { 255, 0, 0, 0 },         // 0x00
    { 255, 0, 0, 0 },         // 0x01
    { 255, 0, 0, 0 },         // 0x02
    { 255, 0, 0, 0 },         // 0x03
    { 65, 'a', 'A', 0 },      // 0x04
    { 66, 'b', 'B', 0 },      // 0x05
    { 67, 'c', 'C', 0 },      // 0x06
    { 68, 'd', 'D', 0 },      // 0x07
    { 69, 'e', 'E', 0 },      // 0x08
    { 70, 'f', 'F', 0 },      // 0x09
    { 71, 'g', 'G', 0 },      // 0x0A
    { 72, 'h', 'H', 0 },      // 0x0B
    { 73, 'i', 'I', 0 },      // 0x0C
    { 74, 'j', 'J', 0 },      // 0x0D
    { 75, 'k', 'K', 0 },      // 0x0E
    { 76, 'l', 'L', 0 },      // 0x0F
    { 77, 'm', 'M', 0 },      // 0x10
    { 78, 'n', 'N', 0 },      // 0x11
    { 79, 'o', 'O', 0 },      // 0x12
    { 80, 'p', 'P', 0 },      // 0x13
    { 81, 'q', 'Q', 0 },      // 0x14
    { 82, 'r', 'R', 0 },      // 0x15
    { 83, 's', 'S', 0 },      // 0x16
    { 84, 't', 'T', 0 },      // 0x17
    { 85, 'u', 'U', 0 },      // 0x18
    { 86, 'v', 'V', 0 },      // 0x19
    { 87, 'w', 'W', 0 },      // 0x1A
    { 88, 'x', 'X', 0 },      // 0x1B
    { 89, 'y', 'Y', 0 },      // 0x1C
    { 90, 'z', 'Z', 0 },      // 0x1D
    { 49, '1', '!', 0 },      // 0x1E
    { 50, '2', '"', 0 },      // 0x1F
    { 51, '3', 0xA3, 0 },     // 0x20
    { 52, '4', '$', 0x80 },   // 0x21
    { 53, '5', '%', 0 },      // 0x22
    { 54, '6', '^', 0 },      // 0x23
    { 55, '7', '&', 0 },      // 0x24
    { 56, '8', '*', 0 },      // 0x25
    { 57, '9', '(', 0 },      // 0x26
    { 48, '0', ')', 0 },      // 0x27
    { 118, '\r', '\r', 0 },   // 0x28
    { 8, 0x1B, 0x1B, 0 },     // 0x29
    { 112, '\b', '\b', 0 },   // 0x2A
    { 117, '\t', '\t', 0 },   // 0x2B
    { 32, ' ', ' ', 0 },      // 0x2C
    { 95, '-', '_', 0 },      // 0x2D
    { 61, '=', '+', 0 },      // 0x2E
    { 91, '[', '{', 0 },      // 0x2F
    { 93, ']', '}', 0 },      // 0x30
    { 92, '\\', '|', 0 },     // 0x31
    { 35, '#', '~', 0 },      // 0x32
    { 59, ';', ':', 0 },      // 0x33
    { 39, '\'', '@', 0 },     // 0x34
    { 96, '`', 0xAC, 0xA6 },  // 0x35
    { 60, ',', '<', 0 },      // 0x36
    { 62, '.', '>', 0 },      // 0x37
    { 63, '/', '?', 0 },      // 0x38
    { 122, 0, 0, 0 },         // 0x39
    { 97, 0, 0, 0 },          // 0x3A
    { 98, 0, 0, 0 },          // 0x3B
    { 99, 0, 0, 0 },          // 0x3C
    { 100, 0, 0, 0 },         // 0x3D
    { 101, 0, 0, 0 },         // 0x3E
    { 102, 0, 0, 0 },         // 0x3F
    { 103, 0, 0, 0 },         // 0x40
    { 104, 0, 0, 0 },         // 0x41
    { 105, 0, 0, 0 },         // 0x42
    { 106, 0, 0, 0 },         // 0x43
    { 107, 0, 0, 0 },         // 0x44
    { 108, 0, 0, 0 },         // 0x45
    { 109, 0, 0, 0 },         // 0x46
    { 110, 0, 0, 0 },         // 0x47
    { 11, 0, 0, 0 },          // 0x48
    { 113, 0, 0, 0 },         // 0x49
    { 114, 0, 0, 0 },         // 0x4A
    { 115, 0, 0, 0 },         // 0x4B
    { 119, 0x7F, 0x7F, 0 },   // 0x4C
    { 120, 0, 0, 0 },         // 0x4D
    { 121, 0, 0, 0 },         // 0x4E
    { 13, 0x1F, 0x1A, 0 },    // 0x4F
    { 15, 0x1E, 0x1B, 0 },    // 0x50
    { 14, 0x1D, 0x19, 0 },    // 0x51
    { 12, 0x1C, 0x18, 0 },    // 0x52
    { 116, 0, 0, 0 },         // 0x53
    { 47, '/', '/', 0 },      // 0x54
    { 42, '*', '*', 0 },      // 0x55
    { 45, '-', '-', 0 },      // 0x56
    { 43, '+', '+', 0 },      // 0x57
    { 123, '\r', '\r', 0 },   // 0x58
    { 130, '1', '1', 0 },     // 0x59
    { 131, '2', '2', 0 },     // 0x5A
    { 132, '3', '3', 0 },     // 0x5B
    { 133, '4', '4', 0 },     // 0x5C
    { 134, '5', '5', 0 },     // 0x5D
    { 135, '6', '6', 0 },     // 0x5E
    { 136, '7', '7', 0 },     // 0x5F
    { 137, '8', '8', 0 },     // 0x60
    { 138, '9', '9', 0 },     // 0x61
    { 129, '0', '0', 0 },     // 0x62
    { 46, '.', '.', 0 },      // 0x63
    { 92, '\\', '|', 0 },     // 0x64
    { 124, 0, 0, 0 },         // 0x65
    { 255, 0, 0, 0 },         // 0x66
    { 255, 0, 0, 0 },         // 0x67
    { 255, 0, 0, 0 },         // 0x68
    { 255, 0, 0, 0 },         // 0x69
    { 255, 0, 0, 0 },         // 0x6A
    { 255, 0, 0, 0 },         // 0x6B
    { 255, 0, 0, 0 },         // 0x6C
    { 255, 0, 0, 0 },         // 0x6D
    { 255, 0, 0, 0 },         // 0x6E
    { 255, 0, 0, 0 },         // 0x6F
    { 255, 0, 0, 0 },         // 0x70
    { 255, 0, 0, 0 },         // 0x71
    { 255, 0, 0, 0 },         // 0x72
    { 255, 0, 0, 0 },         // 0x73
    { 255, 0, 0, 0 },         // 0x74
    { 255, 0, 0, 0 },         // 0x75
    { 255, 0, 0, 0 },         // 0x76
    { 255, 0, 0, 0 },         // 0x77
    { 255, 0, 0, 0 },         // 0x78
    { 255, 0, 0, 0 },         // 0x79
    { 255, 0, 0, 0 },         // 0x7A
    { 255, 0, 0, 0 },         // 0x7B
    { 255, 0, 0, 0 },         // 0x7C
    { 255, 0, 0, 0 },         // 0x7D
    { 255, 0, 0, 0 },         // 0x7E
    { 255, 0, 0, 0 },         // 0x7F
};

// the keys from 0xE0 on: control, shift, alternate and the Windows key on the left, and the same on the right
static const struct key_trans kb_trans0xE0[8] = {
    { 7, 0, 0, 0 },           // 0xE0
    { 4, 0, 0, 0 },           // 0xE1
    { 2, 0, 0, 0 },           // 0xE2
    { 0, 0, 0, 0 },           // 0xE3
    { 6, 0, 0, 0 },           // 0xE4
    { 5, 0, 0, 0 },           // 0xE5
    { 3, 0, 0, 0 },           // 0xE6
    { 1, 0, 0, 0 },           // 0xE7
};

/*
================
USBKeyboard_Update

Takes over the keys that have changed, and appends the characters of those that went down to the keyboard's buffer. Nothing calls it
================
*/
static u32 USBKeyboard_Update(sInputKey *pKey, u32 usec)
{
    u32 *key_buf;
    u32 cn;
    u32 keyLeds;

    // INP_DOWN and INP_UP hold for one frame only
    for (cn = 0; cn < INP_NUM_KEYS; cn++) {
        pKey->state[cn] &= 0xFFFFFF00;
    }

    cn = read_usbkeyboard(&key_buf);
    keyLeds = key_buf[cn];

    while (cn--) {
        int key = *key_buf >> 8;
        int down = *key_buf++ & 1;
        const struct key_trans *trans = NULL;

        if (key >= 0 && key < 128) {
            trans = &kb_trans0x00[key];
        }
        if (key >= 0xE0 && key < 0xE8) {
            trans = &kb_trans0xE0[key - 0xE0];
        }

        if (trans) {
            {
                int ch = trans->ch;

                if (ch < pKey->states) {
                    pKey->state[ch] = down ? (0x8000 << 8) | INP_DOWN : INP_UP;
                }
            }

            if (down && ((pKey->write + 1) & 0xFF) != pKey->read) {
                int asc;

                // one of the shift keys
                if ((pKey->states > 4 && pKey->state[4] >> 8) || (pKey->states > 5 && pKey->state[5] >> 8)) {
                    asc = trans->shift;
                } else {
                    asc = trans->ascii;
                }

                // caps lock
                if (keyLeds & 2) {
                    if (asc >= 'a' && asc <= 'z') {
                        asc -= 'a' - 'A';
                    } else if (asc >= 'A' && asc <= 'Z') {
                        asc += 'a' - 'A';
                    }
                }

                pKey->ascii[pKey->write] = asc;
                pKey->unicode[pKey->write] = asc;
                pKey->write++;
            }
        }
    }

    return 0;
}

/*
================
Inp_FrameUpdate

Reads both controllers. The time isn't used
================
*/
void Inp_FrameUpdate(u32 usec)
{
    sInput **pDeviceList; // our name
    u32 cn;

    pDeviceList = gpMemDeviceList;

    cn = 0;
    while (cn < INP_NUM_DEVICES) {
        u32 state;
        sInput *pPad;

        state = 0;
        pPad = pDeviceList[cn];
        if (pPad && pPad->port < INP_NUM_PADS) {
            state = Pad_Update(pPad, usec);
        }

        if (cn == 0) {
            gInp_PadData = state;
        }

        cn++;
    }
}

/*
================
Inp_Term

Frees the memory
================
*/
void Inp_Term(void)
{
    if (gpMemDeviceList) {
        Mem_Free(gpMemDeviceList);
    }

    if (gpMemKey1) {
        Mem_Free(gpMemKey1);
    }

    if (gpMemPad1) {
        Mem_Free(gpMemPad1);
    }

    if (gpMemPad2) {
        Mem_Free(gpMemPad2);
    }

    if (gpMemPad3) {
        Mem_Free(gpMemPad3);
    }
}
