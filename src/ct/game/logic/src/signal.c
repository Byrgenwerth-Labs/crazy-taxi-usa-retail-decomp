// signal.c -- the traffic lights

#include "common.h"
#include "nlvect.h"

static void signalMain(SIGNAL *ev);

static const SIGNAL_SET AC_SignalLaneSetTable[34] = {
    { { 1, 2, 7, 8, -40, -256, 49, 50, 55, 56 } },
    { { 5, 6, 11, 12, -121, -174, 84, 83, 78, 77 } },
    { { 9, 10, 15, 16, -204, -92, 92, 91, 86, 85 } },
    { { 13, 14, 0, 0, -286, -7, 72, 71, 66, 65 } },
    { { 68, 67, 19, 20, 0, 0, 61, 62 } },
    { { 52, 51, 74, 73, 0, 0, 82, 81 } },
    { { 53, 54, 59, 60, 0, 0, 80, 79 } },
    { { 76, 75, 70, 69, 0, 0, 90, 89 } },
    { { 57, 58, 63, 64, 0, 0, 88, 87 } },
    { { 241, 242, 0, 0, 0, 0, 96, 97, 98, 135, 136, 137 } },
    { { 93, 94, 95, 102, 103, 104, 143, 144 } },
    { { 99, 100, 101, 108, 109, 110, 163, 164 } },
    { { 105, 106, 107, 114, 115, 116, 147, 148 } },
    { { 111, 112, 113, 120, 121, 122, 23, 24 } },
    { { 117, 118, 119, 126, 127, 128, 151, 152 } },
    { { 123, 124, 125, 132, 133, 134, 171, 172 } },
    { { 129, 130, 131, 138, 139, 140, 155, 156 } },
    { { 153, 154, 159, 160, 0, 0, 141, 142 } },
    { { 157, 158, 165, 166, 0, 0, 161, 162, 169, 170 } },
    { { 145, 146, 167, 168, 0, 0, 149, 150 } },
    { { 21, 22, 0, 0, 0, 0, 175, 176, 193, 70 } },
    { { 173, 174, 179, 180, 0, 0, 200, 199 } },
    { { 177, 178, 183, 184, 0, 0, 204, 203 } },
    { { 182, 181, 188, 187, 0, 0, 27, 28 } },
    { { 192, 191, 186, 185, 0, 0, 207, 208 } },
    { { 190, 189, 196, 195, 0, 0, 211, 212 } },
    { { 197, 198, 206, 205, 0, 0, 201, 202, 209, 210 } },
    { { 245, 246, 251, 252, 0, 0, 254 } },
    { { 249, 250, 35, 36, 0, 0, 253 } },
    { { 33, 34, 39, 40, 0, 0, 220, 219, 230, 229 } },
    { { 37, 38, 43, 44, 0, 0, 233, 234, 239, 240 } },
    { { 41, 42, 47, 48, 0, 0, 221, 222, 227, 228 } },
    { { 217, 218, 223, 224, 0, 0, 235, 236 } },
    { { 232, 231, 226, 225, 0, 0, 237, 238 } }
};
static const SIGNAL_SET DC_SignalLaneSetTable[44] = {
    { { 7, 35, 133, 154, 0, 0, 109, 81 } },
    { { 24, 52, 110, 82, 0, 0, 105, 77, 25, 53 } },
    { { 26, 54, 111, 83, 0, 0, 119, 28 } },
    { { 27, 55, 17, 45, 0, 0, 85, 57 } },
    { { 106, 78, 21, 49, 0, 0, 23, 51 } },
    { { 16, 44, 101, 73, 0, 0, 107, 79 } },
    { { 6, 34, 91, 63, 0, 0, 14, 42 } },
    { { 108, 80, 0, 0, 0, 0, 13, 41, 98, 70 } },
    { { 28, 56, 0, 0, 0, 0, 12, 40, 97, 69 } },
    { { 22, 50, 0, 0, 0, 0, 11, 39, 96, 68 } },
    { { 102, 74, 0, 0, 0, 0, 10, 38, 95, 67 } },
    { { 100, 72, 0, 0, 0, 0, 9, 37, 94, 66 } },
    { { 99, 71, 0, 0, 0, 0, 8, 36, 93, 65 } },
    { { 2, 30, 0, 0, 0, 0, 87, 59, 92, 64 } },
    { { 112, 84, 0, 0, 0, 0, 5, 33, 90, 62 } },
    { { 20, 48, 0, 0, 0, 0, 4, 32, 89, 61 } },
    { { 18, 46, 103, 75, 0, 0, 104, 76 } },
    { { 15, 43, 88, 60, 0, 0, 3, 31, 19, 47 } },
    { { 227, 228, 229, 206, 185, 173, 290, 271 } },
    { { 314, 313, 0, 0, 0, 0, 232, 231, 230, 202, 181, 170 } },
    { { 117, 138, 158, 0, 207, 186, 209, 188, 174 } },
    { { 215, 194, 178, 0, 0, 0, 210, 189, 175, 120, 141, 159 } },
    { { 0, 0, 0, 0, 0, 0, 203, 182, 171, 113, 134, 155 } },
    { { 211, 190, 176, 0, 0, 0, 204, 183, 0, 114, 135, 156 } },
    { { 122, 143, 161, 212, 191, 177, 121, 142, 160 } },
    { { 123, 144, 162, 0, 0, 0, 216, 195, 0, 126, 147, 163 } },
    { { 115, 136, 0, 205, 184, 172, 219, 198, 180 } },
    { { 116, 137, 157, 0, 0, 0, 217, 196, 179, 0, 127, 148 } },
    { { 130, 151, 165, 0, 218, 197, 128, 149, 164, 0, 220, 199 } },
    { { 118, 139, 0, 0, 0, 0, 208, 187, 125, 146 } },
    { { 213, 192, 0, 0, 0, 0, 166, 168, 226, 224 } },
    { { 129, 150, 0, 0, 0, 0, 225, 223, 167, 169 } },
    { { 311, 312, 0, 0, 0, 0, 131, 152, 221, 200 } },
    { { 307, 288, 0, 0, 0, 0, 298, 279, 240, 259 } },
    { { 247, 266, 0, 0, 0, 0, 238, 257, 296, 277 } },
    { { 304, 285, 0, 0, 0, 0, 299, 280, 241, 260 } },
    { { 237, 256, 295, 276, 0, 0, 300, 281 } },
    { { 242, 261, 0, 0, 0, 0, 243, 262, 301, 282 } },
    { { 248, 267, 0, 0, 0, 0, 244, 263, 302, 283 } },
    { { 294, 275, 0, 0, 0, 0, 306, 287, 236, 255 } },
    { { 305, 286, 0, 0, 0, 0, 293, 274, 235, 254 } },
    { { 249, 268, 246, 265, 0, 0, 292, 273, 234, 253 } },
    { { 251, 270, 0, 0, 0, 0, 291, 272, 233, 252 } },
    { { 308, 289, 245, 264, 0, 0, 303, 284, 250, 269 } }
};
static SIGNAL_SET *SignalLaneSetTable[] = { AC_SignalLaneSetTable, DC_SignalLaneSetTable };

/*
================
signalInit

Sets up the traffic lights of one crossing. Each has twelve places at the ends of lanes: the first six belong
to one direction, the others to the one that crosses it. A negative number in the table is a point of course
288 or 289 instead of a course.
================
*/
void signalInit(int courseMode, int signalNo)
{
    SIGNAL *ev;
    int i;
    int *signal;    // our name

    ev = nlSetEvent(sizeof(SIGNAL), signalMain);
    if (ev) {
        // the crossings begin with different directions
        if (signalNo & 1) {
            ev->select = 0;
        } else {
            ev->select = 0x1000;
        }
        ev->interval = 600;
        ev->timer = 600;

        signal = SignalLaneSetTable[courseMode][signalNo].signal;
        for (i = 0; i < 12; i++) {
            ev->courseNo[i] = signal[i];
            if (ev->courseNo[i] >= 0) {
                ev->pointNo[i] = *CourseTable[ev->courseNo[i]].num - 2;
            } else {
                ev->pointNo[i] = -ev->courseNo[i];
                if ((i & 1) == 0) {
                    ev->courseNo[i] = 288;
                } else {
                    ev->courseNo[i] = 289;
                }
            }
        }

        // the middle of the crossing
        ev->p = CourseTable[ev->courseNo[0]].csTbl[ev->pointNo[0]];
        nlAddVector(&ev->p, &CourseTable[ev->courseNo[6]].csTbl[ev->pointNo[6]]);
        nlScaleVector(&ev->p, &ev->p, 0.5f);
    }
}

/*
================
signalMain

Lets the two directions take turns, every ten seconds. The lanes that have to wait are entered as occupied, which
stops the cars in front of them; in the last three seconds all lanes are. A crossing that comes near enough to
the player changes at once.
================
*/
static void signalMain(SIGNAL *ev)
{
    int i;
    int j;
    int k;
    Float len;    // our name

    if (ev->select & 0x1000) {
        len = nlLength(&playerEV.cd->pd.pos, &ev->p);
        if (len > CarControlArea && len < CarControlArea + 30.0f) {
            ev->timer = 9;
            ev->select = 0x1000 | 0x10;
        }
    }

    if (ev->timer < 0) {
        i = ev->select & 0x1000;
        j = (ev->select + 1) & 1;
        ev->select = i + j;
        ev->timer = ev->interval;
    } else if (ev->timer < 180) {
        ev->select |= 0x10;
    }

    j = (ev->select & 0xF) * 6;
    k = j + 6;
    for (i = 0; i < 12; i++) {
        if (i < j || i >= k || (ev->select & 0x10)) {
            if (ev->courseNo[i]) {
                courseStatusEntry(ev->courseNo[i], ev->pointNo[i]);
            }
        }
    }
    ev->timer--;
}
