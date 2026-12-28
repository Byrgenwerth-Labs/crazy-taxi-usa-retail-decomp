// read_usbkeyboard (common/game/inp/src/inp.c, 136 bytes): 6 of 34 instructions differ, in their order only: the original makes &rdata[4] and &cdUsbInterface first, ours just before the call
// Tried without success (6 as before): &rdata[4], (char *) rdata + 64, ((unsigned int *) rdata)[16], (u32) rdata + 64, NULL as last argument, p++ on its own,
// do { } while, the result kept in i, p set before the call as well. Worse: p used for the call (27), an index variable (17), p[16] and &p[17] (26), rdata | 64 (15).
// Locals for the two addresses, set at the declaration or right in front of the call, give 6, 13 or 27; the call in an `if`, its result in i,
// or casts 6; the call in a loop 14 to 35.
// read_usbmouse, the same with rdata itself, matches.

/*
================
read_usbkeyboard

Asks the driver which keys have gone down or up. Returns how many, and in `buff` where they stand
================
*/
static int read_usbkeyboard(u32 **buff)
{
    unsigned int *p;
    unsigned int i;

    sceSifCallRpc(&cdUsbInterface, USB_CMD_READ_KEYBOARD, 1, sdata, sizeof(sdata), rdata + 4, 64, NULL, 0);

    while (sceSifCheckStatRpc(&cdUsbInterface.rpcd)) {
    }

    p = (unsigned int *) (rdata + 4);

    i = *p++;
    if (buff) {
        *buff = p;
    }

    return i;
}
