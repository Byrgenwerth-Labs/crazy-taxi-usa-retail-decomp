// set_obj_tbl.c -- collision shapes, models and break handlers for roadside props

#include "common.h"
#include "nlvect.h"

static void BreakSignboard(SetObj *obj);
static void BreakBoxs(SetObj *obj);
static void BreakDrumcans(SetObj *obj);
static void BreakTableParasol(SetObj *obj);
static void BreakTelBox(SetObj *obj);
static void BreakHotdog(SetObj *obj);
static void BreakBeach(SetObj *obj);
static void BreakPin(SetObj *obj);
static void BreakBeachFlag(SetObj *obj);

static const ColliFlag ColliFlagPoint[] = {
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f }
};
static const NLpoint3 ColliPointBox[] = {
    { 5.0f, 5.0f, 5.0f },
    { 5.0f, 5.0f, -5.0f },
    { 5.0f, -5.0f, 5.0f },
    { 5.0f, -5.0f, -5.0f },
    { -5.0f, 5.0f, 5.0f },
    { -5.0f, 5.0f, -5.0f },
    { -5.0f, -5.0f, 5.0f },
    { -5.0f, -5.0f, -5.0f }
};
static const NLpoint3 ColliPointChair[] = {
    { 2.5f, 5.5f, 2.3f },
    { 2.5f, 0.8f, -3.8f },
    { 2.5f, -3.7f, 1.3f },
    { 2.5f, -3.7f, -3.8f },
    { -2.5f, 5.5f, 2.3f },
    { -2.5f, 0.8f, -3.8f },
    { -2.5f, -3.7f, 1.3f },
    { -2.5f, -3.7f, -3.8f }
};
static const NLpoint3 ColliPointTable[] = {
    { 0.0f, 2.3f, 0.0f },
    { 0.0f, 2.3f, 0.0f },
    { 3.0f, -4.7f, 3.0f },
    { 3.0f, -4.7f, -3.0f },
    { -3.0f, -4.7f, 3.0f },
    { -3.0f, -4.7f, -3.0f }
};
static const ColliFlag ColliFlagTable[] = {
    { 1, -5.0f },
    { 2, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f }
};
static const NLpoint3 ColliPointBench[] = {
    { 9.0f, 5.0f, 2.5f },
    { 9.0f, 0.0f, -4.0f },
    { 9.0f, -4.0f, 1.5f },
    { 9.0f, -4.0f, -4.0f },
    { -9.0f, 5.0f, 2.5f },
    { -9.0f, 0.0f, -4.0f },
    { -9.0f, -4.0f, 1.5f },
    { -9.0f, -4.0f, -4.0f }
};
static const NLpoint3 ColliPointTravel[] = {
    { 3.5f, 6.5f, -3.5f },
    { -3.5f, 6.5f, -3.5f },
    { 3.5f, 6.5f, 2.0f },
    { -3.5f, 6.5f, 2.0f },
    { 3.0f, 3.0f, 3.0f },
    { -3.0f, 3.0f, 3.0f },
    { 3.0f, -4.0f, -3.0f },
    { -3.0f, -4.0f, -3.0f },
    { 3.0f, -4.0f, 3.0f },
    { -3.0f, -4.0f, 3.0f }
};
static const NLpoint3 ColliPointPost[] = {
    { 0.0f, 3.5f, -4.0f },
    { 0.0f, -3.5f, -4.0f },
    { 3.5f, 3.5f, 7.5f },
    { 3.5f, -3.5f, 7.5f },
    { -3.5f, 3.5f, 7.5f },
    { -3.5f, -3.5f, 7.5f }
};
static const ColliFlag ColliFlagPost[] = {
    { 1, -3.5f },
    { 1, -3.5f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f }
};
static const NLpoint3 ColliPointSignboard[] = {
    { 4.0f, 7.0f, 0.0f },
    { -4.0f, 7.0f, 0.0f },
    { 4.0f, -7.5f, 3.9f },
    { -4.0f, -7.5f, 3.9f },
    { 4.0f, -7.5f, -3.9f },
    { -4.0f, -7.5f, -3.9f }
};
static const NLpoint3 ColliPointBreakSign[] = {
    { 4.0f, 7.0f, -1.8f },
    { -4.0f, 7.0f, -1.8f },
    { 4.0f, -7.5f, 2.1f },
    { -4.0f, -7.5f, 2.1f }
};
static const ColliFlag ColliFlagBreakSign[] = {
    { 1, 0.1f },
    { 1, 0.1f },
    { 1, 0.1f },
    { 1, 0.1f }
};
static const NLpoint3 ColliPointParasol[] = {
    { 0.0f, 4.0f, 0.0f },
    { 0.0f, 2.0f, 0.0f },
    { 0.0f, -2.0f, 0.0f },
    { 0.0f, -16.0f, 0.0f }
};
static const ColliFlag ColliFlagParasol[] = {
    { 2, 0.2f },
    { 2, -8.0f },
    { 2, -14.0f },
    { 2, 0.2f }
};
static const NLpoint3 ColliPointBoxs[] = {
    { 5.0f, -10.0f, -5.0f },
    { -5.0f, -10.0f, -5.0f },
    { 5.0f, -10.0f, 5.0f },
    { -5.0f, -10.0f, 5.0f }
};
static const NLpoint3 ColliPointFence[] = {
    { 11.0f, 8.5f, 0.0f },
    { -11.0f, 8.5f, 0.0f },
    { 11.0f, -2.0f, 2.0f },
    { -11.0f, -2.0f, 2.0f },
    { 11.0f, -2.0f, -2.0f },
    { -11.0f, -2.0f, -2.0f }
};
static const NLpoint3 ColliPointTableP[] = {
    { 3.0f, -12.7f, 3.0f },
    { 3.0f, -12.7f, -3.0f },
    { -3.0f, -12.7f, 3.0f },
    { -3.0f, -12.7f, -3.0f }
};
static const NLpoint3 ColliPointTelbox[] = {
    { 6.0f, 13.75f, 6.0f },
    { -6.0f, 13.75f, 6.0f },
    { 6.0f, 13.75f, -6.0f },
    { -6.0f, 13.75f, -6.0f },
    { 6.0f, -13.0f, 6.0f },
    { -6.0f, -13.0f, 6.0f },
    { 6.0f, -13.0f, -6.0f },
    { -6.0f, -13.0f, -6.0f }
};
static const NLpoint3 ColliPointTelboxT[] = {
    { 5.4f, 1.75f, 5.4f },
    { -5.4f, 1.75f, 5.4f },
    { 5.4f, 1.75f, -5.4f },
    { -5.4f, 1.75f, -5.4f },
    { 5.4f, -1.0f, 5.4f },
    { -5.4f, -1.0f, 5.4f },
    { 5.4f, -1.0f, -5.4f },
    { -5.4f, -1.0f, -5.4f }
};
static const NLpoint3 ColliPointTelboxL[] = {
    { -11.0f, 10.1f, 2.47f },
    { -9.25f, 7.1f, -9.2f },
    { 2.55f, 11.1f, -7.95f },
    { 0.7f, 12.2f, 3.7f },
    { -4.5f, 9.45f, 5.3f },
    { -6.0f, -3.7f, 7.25f },
    { 6.0f, -2.3f, 6.0f },
    { 6.65f, -4.0f, -6.0f },
    { -6.0f, -13.0f, 6.0f },
    { 2.5f, -10.0f, 8.45f },
    { -4.5f, -12.7f, -5.0f },
    { 6.0f, -12.15f, 6.0f },
    { 5.7f, -13.0f, -6.0f }
};
static const NLpoint3 ColliPointTelboxR[] = {
    { -0.7f, 12.2f, 3.7f },
    { -2.55f, 11.1f, -7.95f },
    { 11.0f, 10.1f, 2.47f },
    { 9.25f, 7.1f, -9.2f },
    { -6.0f, -2.3f, 6.0f },
    { -6.65f, -4.0f, -6.0f },
    { 6.0f, -3.7f, 7.25f },
    { -1.2f, -7.7f, 9.15f },
    { 2.95f, -9.2f, 9.2f },
    { -6.0f, -12.15f, 6.0f },
    { -5.7f, -13.0f, -6.0f },
    { 6.0f, -13.0f, 6.0f },
    { 4.5f, -12.7f, -5.0f }
};
static const NLpoint3 ColliPointDustbox[] = {
    { 9.4f, 10.5f, -5.0f },
    { -9.4f, 10.5f, -5.0f },
    { 9.4f, 7.1f, 6.0f },
    { -9.4f, 7.1f, 6.0f },
    { 9.4f, -5.0f, 5.0f },
    { -9.4f, -5.0f, 5.0f },
    { 9.4f, -5.0f, -5.0f },
    { -9.4f, -5.0f, -5.0f }
};
static const NLpoint3 ColliPointDrumcan[] = {
    { 0.0f, 6.0f, 0.0f },
    { 0.0f, -6.0f, 0.0f },
    { 0.0f, 6.0f, 0.0f },
    { 0.0f, -6.0f, 0.0f }
};
static const ColliFlag ColliFlagDrumcan[] = {
    { 2, -4.0f },
    { 2, -4.0f },
    { 2, 0.0f },
    { 2, 0.0f }
};
static const NLpoint3 ColliPointDrumcans[] = {
    { -4.1f, -12.0f, 4.1f },
    { -4.1f, -12.0f, -4.1f },
    { -4.1f, -12.0f, 4.1f },
    { -4.1f, -12.0f, -4.1f }
};
static const NLpoint3 ColliPointHotdog[] = {
    { 10.0f, 11.0f, 0.0f },
    { -10.0f, 11.0f, 0.0f },
    { 10.0f, 8.5f, 5.0f },
    { -10.0f, 8.5f, 5.0f },
    { 10.0f, 8.5f, -5.0f },
    { -10.0f, 8.5f, -5.0f },
    { 10.0f, -13.0f, 5.0f },
    { -10.0f, -13.0f, 5.0f },
    { 10.0f, -13.0f, -5.0f },
    { -10.0f, -13.0f, -5.0f }
};
static const NLpoint3 ColliPointHotdogT[] = {
    { 10.0f, 3.0f, 0.0f },
    { -10.0f, 3.0f, 0.0f },
    { 10.0f, 0.5f, 5.0f },
    { -10.0f, 0.5f, 5.0f },
    { 10.0f, 0.5f, -5.0f },
    { -10.0f, 0.5f, -5.0f },
    { 10.0f, -2.0f, 5.0f },
    { -10.0f, -2.0f, 5.0f },
    { 10.0f, -2.0f, -5.0f },
    { -10.0f, -2.0f, -5.0f }
};
static const NLpoint3 ColliPointHotdogB[] = {
    { 10.0f, 7.0f, 5.0f },
    { -10.0f, 7.0f, 5.0f },
    { 10.0f, 7.0f, -5.0f },
    { -10.0f, 7.0f, -5.0f },
    { 10.0f, -5.0f, 5.0f },
    { -10.0f, -5.0f, 5.0f },
    { 10.0f, -5.0f, -5.0f },
    { -10.0f, -5.0f, -5.0f }
};
static const NLpoint3 ColliPointBeach[] = {
    { 19.5f, -12.5f, 13.5f },
    { -19.5f, 24.75f, 13.5f },
    { 19.5f, -12.5f, -13.5f },
    { -19.5f, 24.75f, -13.5f }
};
static const NLpoint3 ColliPointWood[] = {
    { 2.0f, 0.0f, -6.0f },
    { -2.0f, 0.0f, -10.0f },
    { 2.0f, 0.0f, 3.0f },
    { -2.0f, 0.0f, 8.0f }
};
static const NLpoint3 ColliPointPin[] = {
    { 0.0f, 10.4f, 0.0f },
    { 0.0f, -2.2f, 0.0f },
    { 0.0f, -8.0f, 0.0f },
    { 0.0f, -8.0f, 0.0f }
};
static const ColliFlag ColliFlagPin[] = {
    { 2, 1.5f },
    { 2, -3.12f },
    { 2, -1.72f },
    { 2, 0.0f }
};
static const NLpoint3 ColliPointSphere[] = { { 0.0f, 0.0f, 0.0f } };
static const ColliFlag ColliFlagSphere[] = { { 2, 5.0f } };
static const NLpoint3 ColliPointBeachFlag[] = {
    { -5.0f, 15.0f, 0.0f },
    { -5.0f, -25.0f, 0.0f },
    { 20.0f, 5.0f, 0.0f }
};
static const ColliFlag ColliFlagBeachFlag[] = {
    { 1, 2.0f },
    { 1, 2.0f },
    { 1, 0.0f }
};
static const NLpoint3 ColliPointSurfBoard[] = {
    { 0.0f, 11.1f, 0.33f },
    { 0.0f, 8.07f, 1.2f },
    { 1.29f, 8.13f, 0.88f },
    { 0.0f, 8.18f, 0.57f },
    { -1.29f, 8.13f, 0.88f },
    { 0.0f, 4.3f, 0.99f },
    { 2.15f, 4.37f, 0.6f },
    { 0.0f, 4.44f, 0.2f },
    { -2.15f, 4.37f, 0.6f },
    { 0.0f, 0.14f, 0.36f },
    { 2.4f, 0.21f, -0.04f },
    { 0.0f, 0.28f, -0.43f },
    { -2.42f, 0.21f, -0.04f },
    { 0.0f, -4.11f, -0.68f },
    { 2.07f, -4.06f, -1.0f },
    { 0.0f, -4.0f, -1.32f },
    { -2.07f, -4.06f, -1.0f },
    { 0.0f, -8.7f, -1.03f },
    { 1.1f, -8.74f, -2.34f },
    { -1.1f, -8.74f, -2.34f }
};
static const ColliFlag ColliFlagSurfBoard[] = {
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.0f },
    { 1, 0.1f },
    { 1, 0.1f }
};
SetObjPtr SetObjPtrTbl[] = {
    { ColliPointBox, ColliFlagPoint, 8, 0, NULL, 16777222, 30.0f, 0.0f, 0.0f },
    { ColliPointChair, ColliFlagPoint, 8, 0, NULL, 16777222, 20.0f, 0.0f, 0.0f },
    { ColliPointTable, ColliFlagTable, 6, 0, NULL, 16777222, 40.0f, 0.0f, 0.0f },
    { ColliPointBench, ColliFlagPoint, 8, 0, NULL, 16777222, 60.0f, 0.0f, 0.0f },
    { ColliPointTravel, ColliFlagPoint, 10, 0, NULL, 16777222, 60.0f, 0.0f, 0.0f },
    { ColliPointPost, ColliFlagPost, 6, 16384, NULL, 16777222, 200.0f, 0.0f, 0.0f },
    { ColliPointSignboard, ColliFlagPoint, 6, 0, BreakSignboard, 16777222, 60.0f, 0.0f, 0.0f },
    { ColliPointParasol, ColliFlagParasol, 4, 0, NULL, 16777222, 120.0f, 0.0f, 0.0f },
    { ColliPointBoxs, ColliFlagPoint, 4, 0, BreakBoxs, 16777222, 480.0f, 0.0f, 0.0f },
    { ColliPointFence, ColliFlagPoint, 6, 0, NULL, 16777222, 60.0f, 0.0f, 0.0f },
    { ColliPointTableP, ColliFlagPoint, 4, 0, BreakTableParasol, 16777222, 160.0f, 0.0f, 0.0f },
    { ColliPointTelbox, ColliFlagPoint, 8, 0, BreakTelBox, 16777221, 300.0f, 0.0f, 0.0f },
    { ColliPointDustbox, ColliFlagPoint, 8, 0, NULL, 16777222, 300.0f, 0.0f, 0.0f },
    { ColliPointDrumcan, ColliFlagDrumcan, 4, 0, NULL, 16777222, 100.0f, 0.0f, 0.0f },
    { ColliPointDrumcans, ColliFlagPoint, 4, 0, BreakDrumcans, 16777222, 600.0f, 0.0f, 0.0f },
    { ColliPointHotdog, ColliFlagPoint, 10, 0, BreakHotdog, 16777222, 300.0f, 0.0f, 0.0f },
    { ColliPointBeach, ColliFlagPoint, 4, 0, BreakBeach, 16777222, 1000.0f, 0.0f, 0.0f },
    { ColliPointPin, ColliFlagPin, 4, 0, BreakPin, 16777222, 30.0f, 0.0f, 0.0f },
    { ColliPointSphere, ColliFlagSphere, 1, 0, NULL, 16777222, 10.0f, 0.0f, 0.0f },
    { ColliPointBeachFlag, ColliFlagBeachFlag, 3, 0, BreakBeachFlag, 16777222, 400.0f, 0.0f, 0.0f },
    { ColliPointSurfBoard, ColliFlagSurfBoard, 20, 0, NULL, 16777222, 30.0f, 0.0f, 0.0f },
    { ColliPointBreakSign, ColliFlagBreakSign, 4, 0, NULL, 16777222, 50.0f, 0.0f, 0.0f },
    { ColliPointTelboxT, ColliFlagPoint, 8, 0, NULL, 16777222, 60.0f, 0.0f, 0.0f },
    { ColliPointTelboxL, ColliFlagPoint, 13, 0, NULL, 16777221, 300.0f, 0.0f, 0.0f },
    { ColliPointTelboxR, ColliFlagPoint, 13, 0, NULL, 16777221, 300.0f, 0.0f, 0.0f },
    { ColliPointHotdogT, ColliFlagPoint, 10, 0, NULL, 16777222, 100.0f, 0.0f, 0.0f },
    { ColliPointHotdogB, ColliFlagPoint, 8, 0, NULL, 16777222, 200.0f, 0.0f, 0.0f },
    { ColliPointWood, ColliFlagBreakSign, 4, 0, NULL, 16777222, 50.0f, 0.0f, 0.0f }
};
static int *SetObjObjTbl_0[] = { (int *) 0x5EA };
static int *SetObjObjTbl_1[] = { (int *) 0x5E9 };
static int *SetObjObjTbl_2[] = { (int *) 0x5EB };
static int *SetObjObjTbl_3[] = { (int *) 0x5E8 };
static int *SetObjObjTbl_4[] = { (int *) 0x614 };
static int *SetObjObjTbl_5[] = { (int *) 0x60C };
static int *SetObjObjTbl_6[] = {
    (int *) 0x5F6, (int *) 0x5F8, (int *) 0x5FA, (int *) 0x5FC, (int *) 0x5FE, (int *) 0x600, (int *) 0x602,
    (int *) 0x604, (int *) 0x606, (int *) 0x608
};
static int *SetObjObjTbl_7[] = { (int *) 0x60A };
static int *SetObjObjTbl_8[] = { (int *) 0x5ED, (int *) 0x5EE, (int *) 0x5EF, (int *) 0x5F0, (int *) 0x5F1 };
static int *SetObjObjTbl_9[] = { (int *) 0x5E1 };
static int *SetObjObjTbl_10[] = { (int *) 0x60B };
static int *SetObjObjTbl_11[] = { (int *) 0x615 };
static int *SetObjObjTbl_12[] = { (int *) 0x5F2 };
static int *SetObjObjTbl_13[] = { (int *) 0x5E3 };
static int *SetObjObjTbl_14[] = { (int *) 0x5E5, (int *) 0x5E6, (int *) 0x5E7 };
static int *SetObjObjTbl_15[] = { (int *) 0x5F3 };
static int *SetObjObjTbl_16[] = { (int *) 0x755 };
static int *SetObjObjTbl_17[] = {
    (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45,
    (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45,
    (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45,
    (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45,
    (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45,
    (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45,
    (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45,
    (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45,
    (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45,
    (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45, (int *) 0xA45,
    (int *) 0xA45, (int *) 0xA45
};
static int *SetObjObjTbl_18[] = { (int *) 0xACB };
static int *SetObjObjTbl_19[] = { (int *) 0xA44 };
static int *SetObjObjTbl_20[] =
        { (int *) 0x60D, (int *) 0x60E, (int *) 0x60F, (int *) 0x610, (int *) 0x611, (int *) 0x612, (int *) 0x613 };
static int *SetObjObjTbl_b0[] = {
    (int *) 0x5F7, (int *) 0x5F9, (int *) 0x5FB, (int *) 0x5FD, (int *) 0x5FF, (int *) 0x601, (int *) 0x603,
    (int *) 0x605, (int *) 0x607, (int *) 0x609
};
static int *SetObjObjTbl_b1[] = { (int *) 0x618 };
static int *SetObjObjTbl_b2[] = { (int *) 0x616 };
static int *SetObjObjTbl_b3[] = { (int *) 0x617 };
static int *SetObjObjTbl_b4[] = { (int *) 0x5F5 };
static int *SetObjObjTbl_b5[] = { (int *) 0x5F4 };
static int *SetObjObjTbl_b6[] = { (int *) 0x756 };
int **SetObjObjTbl[] = {
    SetObjObjTbl_0, SetObjObjTbl_1, SetObjObjTbl_2, SetObjObjTbl_3, SetObjObjTbl_4, SetObjObjTbl_5, SetObjObjTbl_6,
    SetObjObjTbl_7, SetObjObjTbl_8, SetObjObjTbl_9, SetObjObjTbl_10, SetObjObjTbl_11, SetObjObjTbl_12,
    SetObjObjTbl_13, SetObjObjTbl_14, SetObjObjTbl_15, SetObjObjTbl_16, SetObjObjTbl_17, SetObjObjTbl_18,
    SetObjObjTbl_19, SetObjObjTbl_20, SetObjObjTbl_b0, SetObjObjTbl_b1, SetObjObjTbl_b2, SetObjObjTbl_b3,
    SetObjObjTbl_b4, SetObjObjTbl_b5, SetObjObjTbl_b6
};
static SetObjBreak BoxBreakTbl[][8] = {
    {
        { { 2.19f, -5.0f, 5.58f }, 0 },
        { { -1.83f, -5.0f, -4.94f }, 1456 },
        { { -0.3f, 5.0f, 0.35f }, 6262 }
    },
    {
        { { 4.77f, 0.0f, 5.35f }, 0 },
        { { -6.76f, 0.0f, 6.24f }, 1147 },
        { { 0.75f, 0.0f, -5.18f }, 1460 }
    },
    {
        { { 3.78f, -5.0f, -0.026f }, 0 },
        { { -7.74f, -5.0f, 0.62f }, 1147 },
        { { 4.55f, 5.0f, 0.12f }, 1460 }
    },
    {
        { { 4.22f, 5.0f, -4.96f }, 64390 },
        { { 6.5f, 5.0f, 6.1f }, 1456 },
        { { -5.76f, -5.0f, 6.7f }, 1147 },
        { { -5.5f, 5.0f, 5.7f }, 3240 },
        { { -5.0f, -5.0f, -5.7f }, 1566 },
        { { 5.0f, -5.0f, -5.7f }, 947 },
        { { 5.8f, -5.0f, 5.7f }, 0 },
        { { 4.5f, 15.0f, -3.9f }, 2712 }
    },
    {
        { { -5.8f, -5.0f, 7.4f }, 1147 },
        { { 6.5f, 5.0f, 7.0f }, 1456 },
        { { 5.0f, 5.0f, 5.0f }, 947 },
        { { 5.8f, -5.0f, 6.3f }, 0 },
        { { -5.0f, -5.0f, -5.0f }, 1566 },
        { { 4.7f, 5.0f, 5.0f }, 837 },
        { { 5.7f, 5.0f, -4.7f }, 528 },
        { { -5.5f, 5.0f, 6.4f }, 728 }
    }
};
static SetObjBreak DrumBreakTbl[][8] = {
    {
        { { 4.1f, -6.0f, -4.1f }, 0 },
        { { 4.1f, -6.0f, 4.1f }, 0 },
        { { -4.1f, -6.0f, -4.1f }, 0 },
        { { -4.1f, -6.0f, 4.1f }, 0 }
    },
    {
        { { 0.0f, -6.0f, -4.1f }, 0 },
        { { 8.2f, -6.0f, -4.1f }, 0 },
        { { -8.2f, -6.0f, -4.1f }, 0 },
        { { 0.0f, -6.0f, 4.1f }, 0 },
        { { 8.2f, -6.0f, 4.1f }, 0 },
        { { -8.2f, -6.0f, 4.1f }, 0 }
    },
    {
        { { 4.1f, -6.0f, -4.1f }, 0 },
        { { 4.1f, -6.0f, 4.1f }, 0 },
        { { -4.1f, -6.0f, -4.1f }, 0 },
        { { -4.1f, -6.0f, 4.1f }, 0 },
        { { 4.1f, 6.0f, -4.1f }, 0 },
        { { 4.1f, 6.0f, 4.1f }, 0 },
        { { -4.1f, 6.0f, -4.1f }, 0 },
        { { -4.1f, 6.0f, 4.1f }, 0 }
    }
};
static SetObjBreak BeachBreakTbl[8] = {
    { { -14.5f, 14.25f, 0.0f }, 0 },
    { { -7.5f, 7.25f, 0.0f }, 0 },
    { { -0.5f, 0.75f, 0.0f }, 0 },
    { { 6.5f, -5.75f, 0.0f }, 0 },
    { { -10.5f, 11.25f, 14.0f }, 16384 },
    { { 5.5f, -4.25f, 14.0f }, 49153 },
    { { -10.5f, 11.25f, -12.0f }, 16384 },
    { { 5.5f, -4.25f, -12.0f }, 49153 }
};
char *setobj_name[22] = {
    "None", "Box", "Chair", "Table", "Bench", "Travel", "Post", "SBoard", "Parasol", "Boxs", "Fence", "TableP",
    "TelBox", "Trash", "Drumcan", "Drums", "Hotdog", "Beach", "Pin", "Sphere", "BeachFlag", "SurfBoard"
};
const int kind_max[22] = { 1, 1, 1, 1, 1, 1, 1, 10, 1, 5, 1, 1, 1, 1, 1, 3, 1, 1, 72, 1, 1, 7 };
int break_sboard_flag[10];
static int break_sboard_num;
int break_pin_flag[71];
static int break_pin_num;
static int break_beach_flag;

/*
================
SetObjFlyEv

Per-frame event for a broken prop piece: removes it once it is far from the player, otherwise updates its flight and drawing
================
*/
static void SetObjFlyEv(NL_EVENT *ev)
{
    SetObj *obj = (SetObj *) (ev + 1);

    if (obj->colliobj.distance > 1800.0f) {
        KillColliObj(&obj->colliobj);
        nlCloseEvent(ev);
    } else {
        SetObjFly(obj);
    }
}

/*
================
SetObjBreakSignboardEv

Per-frame event for a broken signboard half or beach plank: removes it when far away, disables its collision once at rest, and updates its flight
================
*/
static void SetObjBreakSignboardEv(NL_EVENT *ev)
{
    SetObj *obj = (SetObj *) (ev + 1);

    if (obj->colliobj.distance > 1800.0f) {
        KillColliObj(&obj->colliobj);
        nlCloseEvent(ev);
    } else {
        if (obj->flag == 5 && nlScalor(&obj->rotv.moment) < 0.02f) {
            ChangeColliObj(&obj->colliobj, COLLI_OBJ_ID_MAX);
        }
        SetObjFly(obj);
    }
}

/*
================
ResetSBoardFlag

Clears the broken-signboard flags and resets the remaining signboard count to 9
================
*/
void ResetSBoardFlag(void)
{
    int i;

    for (i = 9; i >= 0; i--) {
        break_sboard_flag[i] = 0;
    }
    break_sboard_num = 9;
}

/*
================
ReturnBreakSBoardNum

Returns how many signboards are left to break
================
*/
int ReturnBreakSBoardNum(void)
{
    return break_sboard_num;
}

/*
================
ReturnBreakSBoard

Returns whether signboard num has been broken
================
*/
int ReturnBreakSBoard(int num)
{
    return break_sboard_flag[num];
}

/*
================
BreakSignboard

Splits a signboard into two flying halves when hit hard enough, replacing the original prop
================
*/
static void BreakSignboard(SetObj *obj)
{
    if (nlLength(&obj->colliobj.vec, &obj->oldv) > 2.0f) {
        NL_EVENT *ev;
        SetObj *newobj;
        NLvector v;
        int i;

        obj->oldv = obj->colliobj.vec;
        for (i = 0; i < 2; i++) {
            ev = nlSetEvent(sizeof(NL_EVENT) + sizeof(SetObj), SetObjBreakSignboardEv);
            if (ev) {
                newobj = (SetObj *) (ev + 1);
                *newobj = *obj;
                if (i) {
                    nlScaleVector(&newobj->rotv.vz, &newobj->rotv.vz, -1.0f);
                }
                nlScaleVector(&v, &newobj->rotv.vz, 1.8f);
                nlAddVector(&newobj->colliobj.pos, &v);
                newobj->colliobj.etc = &newobj->rotv;
                newobj->ptr = &SetObjPtrTbl[21];
                newobj->obj = SetObjObjTbl[21][obj->num];
                SetColliObj(&newobj->colliobj, COLLI_OBJ_ID_ETC1);
            }
        }
        KillColliObj(&obj->colliobj);
        obj->flag = -2;
    } else {
        obj->oldv = obj->colliobj.vec;
    }
}

/*
================
BreakBoxs

Breaks a stack of boxes into 3 or 8 flying single boxes when hit
================
*/
static void BreakBoxs(SetObj *obj)
{
    if (obj->colliobj.flag) {
        NL_EVENT *ev;
        SetObj *newobj;
        int i;
        int num;

        if (obj->num <= 2) {
            num = 3;
        } else {
            num = 8;
        }
        nlPushUnitMatrix();
        nlTranslateV(&obj->colliobj.pos);
        MultiRot4Vec(&obj->rotv);
        nlPushMatrix(NULL);
        for (i = 0; i < num; i++) {
            ev = nlSetEvent(sizeof(NL_EVENT) + sizeof(SetObj), SetObjFlyEv);
            if (ev) {
                newobj = (SetObj *) (ev + 1);
                *newobj = *obj;
                nlGetPushedMatrix(NULL);
                nlTranslateV(&BoxBreakTbl[obj->num][i].pos);
                nlRotateAY(BoxBreakTbl[obj->num][i].ang);
                nlGetTranslate(&newobj->colliobj.pos);
                GetRotVec(&newobj->rotv);
                newobj->ptr = &SetObjPtrTbl[0];
                newobj->obj = SetObjObjTbl[0][0];
                SetColliObj(&newobj->colliobj, COLLI_OBJ_ID_ETC1);
            }
        }
        nlPopMatrix(2);
        KillColliObj(&obj->colliobj);
        obj->flag = -2;
    }
}

/*
================
BreakDrumcans

Breaks a stack of oil drums into 4, 6 or 8 flying single drums when hit
================
*/
static void BreakDrumcans(SetObj *obj)
{
    if (obj->colliobj.flag) {
        NL_EVENT *ev;
        SetObj *newobj;
        int i;
        int num[3] = { 4, 6, 8 };

        nlPushUnitMatrix();
        nlTranslateV(&obj->colliobj.pos);
        MultiRot4Vec(&obj->rotv);
        nlPushMatrix(NULL);
        for (i = 0; i < num[obj->num]; i++) {
            ev = nlSetEvent(sizeof(NL_EVENT) + sizeof(SetObj), SetObjFlyEv);
            if (ev) {
                newobj = (SetObj *) (ev + 1);
                *newobj = *obj;
                nlGetPushedMatrix(NULL);
                // BUG: the boxes' table instead of DrumBreakTbl
                nlTranslateV(&BoxBreakTbl[obj->num][i].pos);
                nlGetTranslate(&newobj->colliobj.pos);
                newobj->ptr = &SetObjPtrTbl[13];
                newobj->obj = SetObjObjTbl[13][0];
                SetColliObj(&newobj->colliobj, COLLI_OBJ_ID_ETC1);
            }
        }
        nlPopMatrix(2);
        KillColliObj(&obj->colliobj);
        obj->flag = -2;
    }
}

/*
================
BreakTableParasol

Separates a table with a parasol into a flying table and a flying parasol when hit hard enough or tipped over
================
*/
static void BreakTableParasol(SetObj *obj)
{
    if (nlLength(&obj->colliobj.vec, &obj->oldv) > 2.0f || obj->rotv.vy.y < 0.7f) {
        NL_EVENT *ev;

        obj->oldv = obj->colliobj.vec;
        ev = nlSetEvent(sizeof(NL_EVENT) + sizeof(SetObj), SetObjFlyEv);
        if (ev) {
            SetObj *newobj;
            NLvector v;

            newobj = (SetObj *) (ev + 1);
            *newobj = *obj;
            nlScaleVector(&v, &newobj->rotv.vy, -8.0f);
            nlAddVector(&newobj->colliobj.pos, &v);
            newobj->colliobj.etc = &newobj->rotv;
            newobj->ptr = &SetObjPtrTbl[2];
            newobj->obj = SetObjObjTbl[2][0];
            SetColliObj(&newobj->colliobj, COLLI_OBJ_ID_ETC1);

            nlScaleVector(&v, &obj->rotv.vy, 11.0f);
            nlAddVector(&obj->colliobj.pos, &v);
            obj->ptr = &SetObjPtrTbl[7];
            obj->obj = SetObjObjTbl[7][0];
        }
    } else {
        obj->oldv = obj->colliobj.vec;
    }
}

/*
================
BreakTelBox

Pops the roof off a telephone booth and bends its frame left or right depending on the direction of impact
================
*/
static void BreakTelBox(SetObj *obj)
{
    if (nlLength(&obj->colliobj.vec, &obj->oldv) > 2.0f) {
        NL_EVENT *ev;

        ev = nlSetEvent(sizeof(NL_EVENT) + sizeof(SetObj), SetObjFlyEv);
        if (ev) {
            SetObj *newobj;
            NLvector v;
            NLvector vx;

            newobj = (SetObj *) (ev + 1);
            *newobj = *obj;
            nlScaleVector(&v, &newobj->rotv.vy, 12.0f);
            nlAddVector(&newobj->colliobj.pos, &v);
            newobj->colliobj.etc = &newobj->rotv;
            newobj->ptr = &SetObjPtrTbl[22];
            newobj->obj = SetObjObjTbl[22][0];
            SetColliObj(&newobj->colliobj, COLLI_OBJ_ID_ETC1);

            nlSubVector3op(&v, &obj->colliobj.vec, &obj->oldv);
            nlOuterProduct(&obj->rotv.vy, &obj->rotv.vz, &vx);
            if (nlInnerProduct(&v, &vx) > 0.0f) {
                obj->ptr = &SetObjPtrTbl[23];
                obj->obj = SetObjObjTbl[23][0];
            } else {
                obj->ptr = &SetObjPtrTbl[24];
                obj->obj = SetObjObjTbl[24][0];
            }
        }
        obj->oldv = obj->colliobj.vec;
    }
}

/*
================
BreakHotdog

Splits a hotdog stand into a flying roof and base when hit hard enough
================
*/
static void BreakHotdog(SetObj *obj)
{
    if (nlLength(&obj->colliobj.vec, &obj->oldv) > 2.0f) {
        NL_EVENT *ev;

        ev = nlSetEvent(sizeof(NL_EVENT) + sizeof(SetObj), SetObjFlyEv);
        if (ev) {
            SetObj *newobj;
            NLvector v;
            NLvector vx;                                    // unused in the original as well

            newobj = (SetObj *) (ev + 1);
            *newobj = *obj;
            nlScaleVector(&v, &newobj->rotv.vy, 8.0f);
            nlAddVector(&newobj->colliobj.pos, &v);
            newobj->colliobj.etc = &newobj->rotv;
            newobj->ptr = &SetObjPtrTbl[25];
            newobj->obj = SetObjObjTbl[25][0];
            SetColliObj(&newobj->colliobj, COLLI_OBJ_ID_ETC1);

            nlScaleVector(&v, &newobj->rotv.vy, -8.0f);
            nlAddVector(&obj->colliobj.pos, &v);
            obj->ptr = &SetObjPtrTbl[26];
            obj->obj = SetObjObjTbl[26][0];
        }
        obj->oldv = obj->colliobj.vec;
    }
}

/*
================
BreakBeach

Shatters a wooden beach ramp into 8 flying planks with dust clouds when hit hard enough
================
*/
static void BreakBeach(SetObj *obj)
{
    if (nlLength(&obj->colliobj.vec, &obj->oldv) > 2.0f) {
        NL_EVENT *ev;
        SetObj *newobj;
        int i;

        nlPushUnitMatrix();
        nlTranslateV(&obj->colliobj.pos);
        MultiRot4Vec(&obj->rotv);
        nlPushMatrix(NULL);
        for (i = 0; i < 8; i++) {
            ev = nlSetEvent(sizeof(NL_EVENT) + sizeof(SetObj), SetObjBreakSignboardEv);
            if (ev) {
                newobj = (SetObj *) (ev + 1);
                *newobj = *obj;
                nlGetPushedMatrix(NULL);
                nlTranslateV(&BeachBreakTbl[i].pos);
                if (i >= 4) {
                    nlRotateAZ(57527);
                    nlRotateAY(BeachBreakTbl[i].ang);
                    GetRotVec(&newobj->rotv);
                }
                nlGetTranslate(&newobj->colliobj.pos);
                newobj->ptr = &SetObjPtrTbl[27];
                newobj->obj = SetObjObjTbl[27][0];
                newobj->colliobj.vec.x += nlRandom() - 0.5f;
                newobj->colliobj.vec.y += nlRandom() - 0.5f;
                newobj->colliobj.vec.z += nlRandom() - 0.5f;
                SetColliObj(&newobj->colliobj, COLLI_OBJ_ID_ETC1);
                if (nlRand() < 0x6000) {
                    SetEffect(&newobj->colliobj.pos, &newobj->colliobj.vec, 2);
                }
            }
        }
        nlPopMatrix(2);
        KillColliObj(&obj->colliobj);
        obj->flag = -2;
    }
}

/*
================
ResetPinFlag

Clears the knocked-down pin flags and resets the remaining pin count to 70
================
*/
void ResetPinFlag(void)
{
    int i;

    for (i = 70; i > 0; i--) {
        break_pin_flag[i] = 0;
    }
    break_pin_num = 70;
}

/*
================
ReturnBreakPinNum

Returns how many bowling pins are left standing
================
*/
int ReturnBreakPinNum(void)
{
    return break_pin_num;
}

/*
================
ReturnBreakPin

Returns whether bowling pin num has been knocked down
================
*/
int ReturnBreakPin(int num)
{
    return break_pin_flag[num];
}

/*
================
BreakPin

Marks a bowling pin as knocked down when hit hard enough or tipped over, updates the remaining count unless faulted, and plays a pin sound
================
*/
static void BreakPin(SetObj *obj)
{
    Float len;                                              // our name

    if (!break_pin_flag[obj->num]) {
        len = nlLength(&obj->colliobj.vec, &obj->oldv);
        if (len > 2.0f || obj->rotv.vy.y < 0.7f) {
            if (!fault_flag) {
                break_pin_flag[obj->num] = 1;
                break_pin_num--;
            }
            if (len > 5.0f) {
                Sound_Request(0x1000039, 0);
            } else {
                Sound_Request(0x100003C, 0);
            }
        } else {
            obj->oldv = obj->colliobj.vec;
        }
    }
}

/*
================
ResetBreakBeachFlag

Clears the knocked-down flag for the beach flag
================
*/
void ResetBreakBeachFlag(void)
{
    break_beach_flag = 0;
}

/*
================
ReturnBreakBeachFlag

Returns whether the beach flag has been knocked down
================
*/
int ReturnBreakBeachFlag(void)
{
    return break_beach_flag;
}

/*
================
BreakBeachFlag

Marks the beach flag as knocked down when hit hard enough or tipped over
================
*/
static void BreakBeachFlag(SetObj *obj)
{
    if (nlLength(&obj->colliobj.vec, &obj->oldv) > 2.0f || obj->rotv.vy.y < 0.7f) {
        break_beach_flag = 1;
    } else {
        obj->oldv = obj->colliobj.vec;
    }
}
