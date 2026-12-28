// lcdlib.c -- pictures for the small screens of the Dreamcast's memory cards

#include "common.h"

static Uint8 lcdDispBuffer[8][1536];                        // 48 x 32 points for each of the two slots of four controllers
int _dmy;

/*
================
lcdInit
================
*/
void lcdInit(void)
{
    int cnt;
    int i;

    for (cnt = 0; cnt < 8; cnt++) {
        for (i = 0; i < 1536; i++) {
            lcdDispBuffer[cnt][i] = 0;
        }
    }
}

/*
================
lcdSync

Sends a port's picture to its screen. This console's cards have none: pdVmsLcdWrite1 does nothing
================
*/
void lcdSync(Uint32 port)
{
    int port_tbl;

    port_tbl = port / 6 * 2 + port % 6 - 1;
    pdVmsLcdWrite1(port, lcdDispBuffer[port_tbl]);
}

/*
================
lcdDisp
================
*/
void lcdDisp(void)
{
}

/*
================
_dummyfx
================
*/
void _dummyfx(void)
{
    _dmy++;
}

/*
================
lcdSetFrameBuf
================
*/
void lcdSetFrameBuf(int port_tbl)
{
}

/*
================
lcdFillData
================
*/
void lcdFillData(Uint8 data, Uint32 port)
{
    int xcnt;
    int ycnt;
    Uint8 *buf;

    buf = lcdDispBuffer[port / 6 * 2 + port % 6 - 1];
    for (ycnt = 0; ycnt < 32; ycnt++) {
        for (xcnt = 0; xcnt < 48; xcnt++) {
            buf[ycnt * 48 + xcnt] = data;
        }
    }
}

/*
================
lcdSetData

Copies a small picture, which begins with its width and height, into that of a port. What lies outside the screen is left out
================
*/
void lcdSetData(Uint8 *objbuf, int xpos, int ypos, int priority, Uint32 port)
{
    int xcnt;
    int ycnt;
    int xsize;
    int ysize;
    int index;
    Uint8 *buf;

    buf = lcdDispBuffer[port / 6 * 2 + port % 6 - 1];
    xsize = objbuf[0] * 256 + objbuf[1];
    ysize = objbuf[2] * 256 + objbuf[3];
    objbuf += 4;
    for (ycnt = ypos; ycnt < ysize + ypos; ycnt++) {
        for (xcnt = xpos; xcnt < xsize + xpos; xcnt++) {
            if (xcnt >= 0 && xcnt < 48 && ycnt >= 0 && ycnt < 32) {
                index = ycnt * 48 + xcnt;
                buf[index] = *objbuf;
            }
            objbuf++;
        }
    }
}

/*
================
lcdResetData

Clears the screen of one port, or of all eight when flag is 1
================
*/
static void lcdResetData(Uint32 portno, int flag)
{
    int i;
    int j;

    if (flag == 1) {
        for (i = 0; i < 4; i++) {
            for (j = 1; j < 3; j++) {
                portno = i * 6 + j;
                lcdFillData(128, portno);
                lcdSync(portno);
                lcdSync(portno);
            }
        }
    } else {
        // BUG: lcdFillData divides by 6 itself, so this clears another picture, or what lies in front of the first
        lcdFillData(128, portno / 6);
        lcdSync(portno);
        lcdSync(portno);
    }
}
