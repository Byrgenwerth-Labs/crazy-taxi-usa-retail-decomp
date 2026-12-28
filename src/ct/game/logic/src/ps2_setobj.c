// ps2_setobj.c -- puts right the addresses in the file that places the objects of the course

#include "common.h"

#define SETOBJ_DC_ADDR 0x0CE90000                           // our name: where the arcade board had this file in its memory
#define SETOBJ_SIZE 0x8000                                  // our name: bytes of the file's table

/*
================
Ps2_ConstructSetObj

Takes over a table of objects that has just been loaded: the links in its lists still have the addresses of the arcade board.
================
*/
void Ps2_ConstructSetObj(void *pData)
{
    DefPos *ptr;

    DefPosTbl = pData;
    DEF_POS_END = (DefPos *) ((u8 *) pData + SETOBJ_SIZE);

    ptr = pData;
    while (ptr < DEF_POS_END) {
        if (ptr->next) {
            ptr->next = (DefPos *) ((u8 *) DefPosTbl + ((u32) ptr->next - SETOBJ_DC_ADDR));
        }
        ptr++;
    }
}
