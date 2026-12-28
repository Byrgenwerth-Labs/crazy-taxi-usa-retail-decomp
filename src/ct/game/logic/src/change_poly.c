// change_poly.c -- changes to groups of loaded polygon objects, mostly empty here

#include "common.h"

/*
================
VtxColorOffsetZero

Does nothing here
================
*/
void VtxColorOffsetZero(int *objname)
{
}

/*
================
ResetObjCenter

Does nothing here
================
*/
void ResetObjCenter(int *objname)
{
}

/*
================
TggleObjShadow

Does nothing here
================
*/
void TggleObjShadow(int *objname)
{
}

/*
================
ChangeObjGroup

Calls func for every object in group grp_num of objtbls
================
*/
void ChangeObjGroup(int grp_num, void (*func)())
{
    int i;

    for (i = 0; i < num_objtbls[grp_num]; i++) {
        // BUG: the entries of a group are ObjNode structures, but this takes them for pointers
        func(((int **) objtbls[grp_num])[i]);
    }
}

/*
================
PatchPolygon

Called after loading the common objects at start-up; does nothing here
================
*/
void PatchPolygon(void)
{
}
