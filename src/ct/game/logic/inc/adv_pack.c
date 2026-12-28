// adv_pack.c -- the parts of the course that the demonstration's replays need, loaded shortly before the camera gets there.
// goi_packs.c includes this file

// The numbers of the parts, up to -1. The first number in a name is that of the replay's scene. The A tables are parts of the first kind,
// the B tables of the second (gdc_CourseReq's type)
int chg_orgA6[] = { 35, 38, 39, 40, 41, 42, -1 };
int chg_orgB6[] = { 44, 45, 46, -1 };
int chg_orgA8P[] = { 44, 45, -1 };
int chg_orgB8P[] = { 49, -1 };
int chg_orgA9[] = { 51, 52, -1 };
int chg_orgB9[] = { 56, 57, -1 };
int chg_orgA10_1[] = { 73, 75, 76, 77, 78, 79, 79 };
int chg_orgB10_1[] = { 81, 82, 83, 84, 85, -1 };
int chg_orgA11_1[] = { 95, 96, 97, 100, 101, 102, 105, 106, -1 };
int chg_orgA11_2[] = { 98, 107, 113, -1 };
int chg_orgA12[] = { 120, -1 };
int chg_orgB12[] = { 109, 110, -1 };
int chg_orgA21[] = { 137, 138, 140, 141, -1 };
int chg_orgB21[] = { 121, -1 };
int chg_orgA22P[] = { 143, 144, 146, -1 };
int chg_orgA23[] = { 146, 148, -1 };
int chg_orgA24[] = { 150, 151, 152, 153, -1 };
int chg_orgA25[] = { 157, 158, 160, 161, -1 };
int chg_orgB25[] = { 123, 124, -1 };
int chg_orgA27[] = { 172, 173, 174, -1 };
int chg_orgB27[] = { 154, 159, 160, -1 };
int chg_orgA28[] = { 179, 180, -1 };

int chg_dcA4_1[] = { 103, -1 };
int chg_dcB4_1[] = { 45, 46, 48, -1 };
int chg_dcA4_2[] = { 117, 118, 221, 126, -1 };
int chg_dcB4_2[] = { 53, 63, 64, 67, -1 };
int chg_dcA7[] = { 130, 230, 231, -1 };
int chg_dcA8P[] = { 131, 132, -1 };
int chg_dcB8P[] = { 89, 90, 92, -1 };
int chg_dcA9[] = { 133, 134, 146, -1 };
int chg_dcB9[] = { 101, 102, 105, -1 };
int chg_dcA10[] = { 134, 135, -1 };
int chg_dcB10[] = { 106, 107, -1 };
int chg_dcA14[] = { 136, -1 };
int chg_dcB14[] = { 132, 133, 152, -1 };
int chg_dcA18[] = { 149, 150, 151, -1 };
int chg_dcB18[] = { 144, 145, 138, -1 };
int chg_dcA21[] = { 163, 164, -1 };
int chg_dcB21[] = { 95, 97, -1 };
int chg_dcA19[] = { 149, 198, -1 };
int chg_dcB19[] = { 118, 122, 123, 127, -1 };
int chg_dcA20[] = { 149, 198, 199, -1 };
int chg_dcB20[] = { 96, 97, 98, 121, 122, 128, -1 };
int chg_dcA30[] = { 98, 99, 121, -1 };
int chg_dcA25P[] = { 167, 207, -1 };
int chg_dcA31[] = { 93, 94, 41, 42, -1 };
int chg_dcB31[] = { 61, 62, -1 };

/*
================
gdc_CourseAdvLoadSub

Asks for all parts of the course that a table names
================
*/
void gdc_CourseAdvLoadSub(int *chg_tbl, int type)
{
    while (*chg_tbl != -1) {
        gdc_CourseReq(*chg_tbl, type, 0);    // BUG: called without a prototype, so the distance arrives as a whole number
        chg_tbl++;
    }
}

/*
================
gdc_CourseAdvLoadReq

Loads what the next scene of the replay shows, up to three seconds before scene chgNo ends.
It also sets CREQ_flag, which says how the parts around the taxi are loaded
================
*/
void gdc_CourseAdvLoadReq(REC_CAR_DATA *recCarDataAdv, REPLAY_CHANGE_DATA *chgdata, int chgNo)
{
    NLpoint3 pos;    // unused in the original as well

    CREQ_flag = 1;

    if (CourseMode == COURSE_ID_COURSE4) {
        switch (chgNo) {
        case 6:
            if (IntrCounter >= chgdata->replayNo - 120) {
                gdc_CourseAdvLoadSub(chg_orgA6, 0);
            }
            if (IntrCounter >= chgdata->replayNo - 60) {
                CREQ_flag = -1;
                gdc_CourseAdvLoadSub(chg_orgB6, 1);
            }
            break;

        case 8:
            if (IntrCounter >= chgdata->replayNo - 30) {
                gdc_CourseAdvLoadSub(chg_orgA8P, 0);
                gdc_CourseAdvLoadSub(chg_orgB8P, 1);
            }
            break;

        case 9:
            if (IntrCounter >= chgdata->replayNo - 120) {
                gdc_CourseAdvLoadSub(chg_orgA9, 0);
                gdc_CourseAdvLoadSub(chg_orgB9, 1);
            }
            break;

        case 10:
            if (IntrCounter >= chgdata->replayNo - 195) {
                CREQ_flag = -1;
                gdc_CourseAdvLoadSub(chg_orgA10_1, 0);
                gdc_CourseAdvLoadSub(chg_orgB10_1, 1);
            }
            break;

        case 11:
            if (IntrCounter >= chgdata->replayNo - 160) {
                CREQ_flag = -1;
                gdc_CourseAdvLoadSub(chg_orgA11_1, 0);
            }
            if (IntrCounter >= chgdata->replayNo - 90) {
                gdc_CourseAdvLoadSub(chg_orgA11_2, 0);
            }
            break;

        case 12:
            if (IntrCounter < chgdata->replayNo - 150) {
                CREQ_flag = 2;
            }
            if (IntrCounter >= chgdata->replayNo - 60) {
                gdc_CourseAdvLoadSub(chg_orgA12, 0);
                gdc_CourseAdvLoadSub(chg_orgB12, 1);
            }
            break;

        case 21:
            if (IntrCounter >= chgdata->replayNo - 120) {
                gdc_CourseAdvLoadSub(chg_orgA21, 0);
                gdc_CourseAdvLoadSub(chg_orgB21, 1);
            }
            break;

        case 22:
            if (SystemFlag.DisplayMode == NLA_DISPLAY_15K_PAL50) {
                if (IntrCounter >= chgdata->replayNo - 60) {
                    gdc_CourseAdvLoadSub(chg_orgA22P, 0);
                }
            }
            break;

        case 23:
            if (IntrCounter >= chgdata->replayNo - 60) {
                gdc_CourseAdvLoadSub(chg_orgA23, 0);
            }
            break;

        case 24:
            if (IntrCounter >= chgdata->replayNo - 60) {
                gdc_CourseAdvLoadSub(chg_orgA24, 0);
            }
            break;

        case 25:
            if (IntrCounter >= chgdata->replayNo - 60) {
                gdc_CourseAdvLoadSub(chg_orgA25, 0);
                gdc_CourseAdvLoadSub(chg_orgB25, 1);
            }
            break;

        case 27:
            if (IntrCounter >= chgdata->replayNo - 60) {
                gdc_CourseAdvLoadSub(chg_orgA27, 0);
                gdc_CourseAdvLoadSub(chg_orgB27, 1);
            }
            break;

        case 28:
            if (IntrCounter >= chgdata->replayNo - 120) {
                gdc_CourseAdvLoadSub(chg_orgA28, 0);
            }
            break;
        }
    } else if (CourseMode == COURSE_ID_DC3) {
        switch (chgNo) {
        case 4:
            if (IntrCounter >= chgdata->replayNo - 180) {
                CREQ_flag = -1;
                gdc_CourseAdvLoadSub(chg_dcA4_1, 0);
                gdc_CourseAdvLoadSub(chg_dcB4_1, 1);
            }
            if (IntrCounter >= chgdata->replayNo - 120) {
                gdc_CourseAdvLoadSub(chg_dcA4_2, 0);
                gdc_CourseAdvLoadSub(chg_dcB4_2, 1);
            }
            break;

        case 5:
            if (IntrCounter >= chgdata->replayNo - 40) {
                CREQ_flag = -1;
            }
            break;

        case 7:
            if (IntrCounter >= chgdata->replayNo - 60) {
                gdc_CourseAdvLoadSub(chg_dcA7, 0);
            }
            break;

        case 8:
            if (SystemFlag.DisplayMode == NLA_DISPLAY_15K_PAL50) {
                if (IntrCounter >= chgdata->replayNo - 60) {
                    gdc_CourseAdvLoadSub(chg_dcA8P, 0);
                }
                if (IntrCounter >= chgdata->replayNo - 30) {
                    gdc_CourseAdvLoadSub(chg_dcB8P, 1);
                }
            }
            break;

        case 9:
            if (IntrCounter >= chgdata->replayNo - 60) {
                gdc_CourseAdvLoadSub(chg_dcA9, 0);
                gdc_CourseAdvLoadSub(chg_dcB9, 1);
            }
            break;

        case 10:
            if (IntrCounter >= chgdata->replayNo - 40) {
                gdc_CourseAdvLoadSub(chg_dcA10, 0);
                gdc_CourseAdvLoadSub(chg_dcB10, 1);
            }
            break;

        case 14:
            if (IntrCounter >= chgdata->replayNo - 60) {
                gdc_CourseAdvLoadSub(chg_dcA14, 0);
                gdc_CourseAdvLoadSub(chg_dcB14, 1);
            }
            break;

        case 18:
            if (IntrCounter >= chgdata->replayNo - 60) {
                gdc_CourseAdvLoadSub(chg_dcA18, 0);
                gdc_CourseAdvLoadSub(chg_dcB18, 1);
            }
            break;

        case 19:
            if (IntrCounter >= chgdata->replayNo - 120) {
                gdc_CourseAdvLoadSub(chg_dcA19, 0);
                gdc_CourseAdvLoadSub(chg_dcB19, 1);
            }
            if (IntrCounter >= chgdata->replayNo - 60) {
                gdc_CourseAdvLoadSub(chg_dcA20, 0);
            }
            break;

        case 20:
            if (IntrCounter >= chgdata->replayNo - 120) {
                gdc_CourseAdvLoadSub(chg_dcA20, 0);
            }
            if (IntrCounter >= chgdata->replayNo - 60) {
                CREQ_flag = -1;
                gdc_CourseAdvLoadSub(chg_dcB20, 1);
            }
            break;

        case 21:
            if (IntrCounter >= chgdata->replayNo - 60) {
                CREQ_flag = -1;
                gdc_CourseAdvLoadSub(chg_dcA21, 0);
                gdc_CourseAdvLoadSub(chg_dcB21, 1);
            }
            break;

        case 25:
            if (IntrCounter >= chgdata->replayNo - 60) {
                gdc_CourseAdvLoadSub(chg_dcA25P, 0);
            }
            // goes on with the next one

        case 30:
            if (IntrCounter >= chgdata->replayNo - 90) {
                gdc_CourseAdvLoadSub(chg_dcA30, 0);
            }
            break;

        case 31:
            if (IntrCounter >= chgdata->replayNo - 60) {
                gdc_CourseAdvLoadSub(chg_dcA31, 0);
                gdc_CourseAdvLoadSub(chg_dcB31, 1);
            }
            break;
        }
    }
}
