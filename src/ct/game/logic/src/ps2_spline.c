// ps2_spline.c -- puts right the addresses in the tables of the course's lines

#include "common.h"

#define SPLINE_DC_ADDR 0x0C328000                           // our name: where the arcade board had this file in its memory

/*
================
ps2_SplineConstruct

The table still has the addresses of the arcade board. newBaseAddr is where the file with the points lies now.
================
*/
void ps2_SplineConstruct(COURSE_TABLE *courseTable, u32 entries, u32 newBaseAddr)
{
    u32 tmp;
    u32 lp;

    for (lp = 0; lp < entries; lp++) {
        // the rest of this table doesn't point into the file
        if (courseTable != CourseTable_DC || lp < 319) {
            tmp = (u32) courseTable[lp].csTbl;
            tmp -= SPLINE_DC_ADDR;
            tmp += newBaseAddr;
            courseTable[lp].csTbl = (NLpoint3 *) tmp;

            tmp = (u32) courseTable[lp].num;
            tmp -= SPLINE_DC_ADDR;
            tmp += newBaseAddr;
            courseTable[lp].num = (int *) tmp;
        }
    }
}
