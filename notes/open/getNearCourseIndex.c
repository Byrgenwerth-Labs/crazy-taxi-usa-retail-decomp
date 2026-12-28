// getNearCourseIndex (ct/game/logic/src/goi_packs.c, 860 bytes): 8 of 215 instructions differ, all of them the same matter. At the end of the first loop (177320) the original
// loads the address in CourseTable into a2, where the loop needs it. Ours loads it into v0 and copies it, one `move` more, and a nop before the second loop goes for that.
//
// What decides it: the compiler keeps one register for the loads of CourseTable that it can save, and loads into that one at once if it is used again further down. In the
// second loop it is, as soon as the load behind the choice between the two branches isn't joined with the one in front of it. `csNo = (csNo = ...next[select]) ? csNo :
// ...next[++select & 1];` does that: the first loop is right then, but the choice has two moves more (7 differ). So that line was probably written in another way.
// Tried for it, in one or in both places: `if` with the assignment inside or in front, with else, with an empty arm, twice, with `<= 0`, `&&`, `||`; `?:` with the assignment,
// without it, in both directions, without a middle; while, for, do, goto; ++select on its own, `% 2`, `select ^= 1` (7 to 54).
// Tried before, all with 8: csNoBK instead of csNo in the first lookup; the assignment inside the test; `while (1)` with a test and a break; the index from
// *CourseTable[csNo].num instead of maxIndex. The other order of the first assignment, maxIndexBase = maxIndex = ..., gives 18, and so do two statements.

/*
================
getNearCourseIndex

Updates the course number and point index for a traffic car and returns
the distance to the point. Local searches follow links at the ends of a
course, with select choosing the forward branch. SEARCH_ALL stays on one course
================
*/
float getNearCourseIndex(int how, int select, int *courseNo, int *nowIndex, NLpoint3 *nowPoint)
{
    NLpoint3 *line;
    int maxIndex;
    int csNo;
    int csNoBK;
    int index;
    float range;
    float minRange;
    int maxIndexBase;
    int indexBase;

    line = CourseTable[*courseNo].csTbl;
    maxIndex = maxIndexBase = *CourseTable[*courseNo].num;
    indexBase = *nowIndex;
    minRange = getNearLineIndex(how, line, maxIndex, nowIndex, nowPoint);
    csNo = *courseNo;
    index = *nowIndex;

    switch (how) {
    case SEARCH_FIRST_FR:
        while (index == 0) {
            csNoBK = csNo;
            csNo = CourseTable[csNo].csCtrl->prev;
            if (csNo == csNoBK) {
                break;
            }

            line = CourseTable[csNo].csTbl;
            maxIndex = *CourseTable[csNo].num;
            index = maxIndex - 1;
            range = getNearLineIndex(how, line, maxIndex, &index, nowPoint);
            if (range < minRange) {
                minRange = range;
                *courseNo = csNo;
                *nowIndex = index;
            }
        }
        // Fall through to check the forward link at the last point
    case SEARCH_FIRST_F:
        while (index == maxIndex - 1) {
            csNoBK = csNo;
            if ((csNo = CourseTable[csNo].csCtrl->next[select]) == 0) {
                csNo = CourseTable[csNoBK].csCtrl->next[++select & 1];
            }
            if (csNo == csNoBK) {
                break;
            }

            line = CourseTable[csNo].csTbl;
            maxIndex = *CourseTable[csNo].num;
            index = 0;
            range = getNearLineIndex(how, line, maxIndex, &index, nowPoint);
            if (range < minRange) {
                minRange = range;
                *courseNo = csNo;
                *nowIndex = index;
            }
        }
        break;
    case SEARCH_AREA_FR:
        if (indexBase < 7) {
            csNoBK = csNo;
            csNo = CourseTable[csNo].csCtrl->prev;
            if (csNo == csNoBK) {
                break;
            }

            line = CourseTable[csNo].csTbl;
            maxIndex = *CourseTable[csNo].num;
            index = maxIndex - 1;
            range = getNearLineIndex(how, line, maxIndex, &index, nowPoint);
            if (range < minRange) {
                minRange = range;
                *courseNo = csNo;
                *nowIndex = index;
            }
        }
        // Fall through using the starting index and course length
    case SEARCH_AREA_F:
        if (indexBase > maxIndexBase - 8) {
            csNoBK = csNo;
            if ((csNo = CourseTable[csNo].csCtrl->next[select]) == 0) {
                csNo = CourseTable[csNoBK].csCtrl->next[++select & 1];
            }

            line = CourseTable[csNo].csTbl;
            maxIndex = *CourseTable[csNo].num;
            index = 0;
            range = getNearLineIndex(how, line, maxIndex, &index, nowPoint);
            if (range < minRange) {
                minRange = range;
                *courseNo = csNo;
                *nowIndex = index;
            }
        }
        break;
    case SEARCH_ALL:
    default:
        break;
    }
    return minRange;
}
