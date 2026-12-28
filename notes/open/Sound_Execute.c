// Sound_Execute (ct/game/logic/src/rin_SoundMan.c, 292 bytes): 15 of 73 instructions differ, all of them the same matter
// The order of the statements and of the branches is right. The original works out the address of SndQueue at 158E60 and that of the queue i at 158E94, where they
// are needed, and has result in a2. Ours loads both before it looks at the result of nlsndSeqRequest (a1, a2), so that result goes to a3.
// So the original's compiler moved nothing from the loop's body in front of the test for -1, and ours does. Between lines 166 and 192 stood something that is gone.
// It is the scheduler's step between blocks: compiled with -fno-sched-interblock (or -fno-sched-spec) this source gives all 73 instructions of the original. No other
// option of 15 does. Something in the function kept the compiler from this step, probably on lines 167 to 191, and left no instruction. An `if (0)` with a print, a switch
// with a table, a label's address, assembly, setjmp or a loop, a nested function, and a switch on result don't do that (15, with a loop 32).
// Tried (about 190 forms): the distance as abs, ABS, two comparisons in both directions, an unsigned range, a
// local, divided by 72; `break`, `else`, `continue`, a goto, the call in the loop's condition; for and while; SndQueue[i], &SndQueue[i][0], SndQueue[0] + i * 72,
// *(SndQueue + i) in the test and in the assignment, in all pairs.

/*
================
Sound_Execute

Starts the queued sounds, the queue 0 first, until one can't be started. What is left in the last queue then is thrown away.
================
*/
void Sound_Execute(void)
{
    int i;
    int result = 0;

    for (i = 0; i < 3; i++) {
        while (numRegistry[i] > 0) {
            result = nlsndSeqRequest(*pQueueHead[i]);
            if (result == -1) {
                break;
            }

            *pQueueHead[i] = 0;
            numRegistry[i]--;
            pQueueHead[i]++;

            if (pQueueHead[i] - SndQueue[i] >= 72 || pQueueHead[i] - SndQueue[i] <= -72) {
                pQueueHead[i] = SndQueue[i];
            }
        }

        if (result == -1) {
            break;
        }
    }

    for (i = 71; i >= 0; i--) {
        SndQueue[2][i] = 0;
    }
}
