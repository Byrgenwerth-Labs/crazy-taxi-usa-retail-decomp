// Result_Passenger_Put (ct/game/logic/src/nd_result.c, 920 bytes): 3 of 230 instructions differ, all at the call for the last digit
// The original loads the address of spr_ResStd anew there (`lui a0; addiu a0` at 13C974, line 777), where all other digits take it from s1, as ours does here, too.
// The last digit is one piece of code for numbers with three and with two digits (lines 764 to 766 and 774 to 777), so the two calls were probably not quite alike.
// Lines 770 and 775 of the original, between `sprno` and `x` in the branch with two digits, are not used here.
// None of 16 optimiser options, switched off one by one, gives the second `lui` alone (without -fgcse there are three).
// Tried: the three cases as separate `if`s, turned round, with both conditions; a block, a `do`, an `if` around the last digit; Nin_100 or Nin_10 set to 0 on line 775; 560 and 544
// without `f`; zm_x and zm_y set in one statement; `> 0` for `!= 0`; an early return; a local pointer to spr_ResStd for one or both of the two calls, set at four places; one call
// for both cases behind an inner `if` (33).
/*
================
Result_Passenger_Put

Counts up to the number of passengers, faster and faster, and shows it with the word PASSENGERS. For one passenger the S at its end is left out.
================
*/
static void Result_Passenger_Put(void)
{
    int Nin_100;
    int Nin_10;
    int Nin_1;

    if (Passenger_Count != Num_Rideoff_Passenger) {
        Passenger_Count_Wait++;
    }

    if (Result_Global_Time >= 43) {
        if (Passenger_Count != Num_Rideoff_Passenger && Result_Skip == 0) {
            if (Passenger_Count < 15) {
                if (Passenger_Count_Wait >= 16 - Passenger_Count) {
                    Passenger_Count++;
                    Passenger_Count_Wait = 0;
                }
            } else {
                if (Passenger_Count_Wait > 0) {
                    if (Passenger_Count <= 50) {
                        Passenger_Count++;
                    } else {
                        Passenger_Count += 3;
                        if (Passenger_Count > Num_Rideoff_Passenger) {
                            Passenger_Count = Num_Rideoff_Passenger;
                        }
                    }
                    Passenger_Count_Wait = 0;
                }
            }

            Nin_100 = Passenger_Count / 100;
            Nin_10 = (Passenger_Count / 10) % 10;
            Nin_1 = Passenger_Count % 10;
        } else {
            Nin_100 = Num_Rideoff_Passenger / 100;
            Nin_10 = (Num_Rideoff_Passenger / 10) % 10;
            Nin_1 = Num_Rideoff_Passenger % 10;
        }

        spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
        spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
        spr_ResStd.v0 = 0.0f;
        spr_ResStd.v1 = 1.0f;
        spr_ResStd.ang = 0;

        if (Nin_100 != 0) {
            spr_ResStd.sprno = Result_Number[Nin_100];
            spr_ResStd.x = 496.0f;
            spr_ResStd.y = Result_Swing_Y + 54;
            nlSprPut(&spr_ResStd);

            spr_ResStd.sprno = Result_Number[Nin_10];
            spr_ResStd.x = 528.0f;
            nlSprPut(&spr_ResStd);

            spr_ResStd.sprno = Result_Number[Nin_1];
            spr_ResStd.x = 560.0f;
            nlSprPut(&spr_ResStd);
        } else if (Nin_10 != 0) {
            spr_ResStd.sprno = Result_Number[Nin_10];
            spr_ResStd.x = 512.0f;
            spr_ResStd.y = Result_Swing_Y + 54;
            nlSprPut(&spr_ResStd);

            spr_ResStd.sprno = Result_Number[Nin_1];
            spr_ResStd.x = 544.0f;
            nlSprPut(&spr_ResStd);
        } else {
            spr_ResStd.sprno = Result_Number[Nin_1];
            spr_ResStd.x = 528.0f;
            spr_ResStd.y = Result_Swing_Y + 54;
            nlSprPut(&spr_ResStd);
        }

        spr_ResStd.sprno = txn_ST_R_Ascii_Costomer;
        spr_ResStd.y = Result_Swing_Y + 82;
        spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
        spr_ResStd.ang = 0;
        spr_ResStd.v0 = 0.0f;
        spr_ResStd.v1 = 1.0f;

        if (Passenger_Count >= 2) {
            // Draw the trailing "S" slice from the PASSENGER sprite for plural counts
            spr_ResStd.x = 588.0f;
            spr_ResStd.u0 = 0.268f;
            spr_ResStd.u1 = 0.376f;
            spr_ResStd.zm_x = Result_Swing_Z + 0.104f;
            nlSprPut(&spr_ResStd);

            spr_ResStd.u0 = 0.0f;
            spr_ResStd.u1 = 1.0f;
            spr_ResStd.x = 520.0f;
            spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
        } else {
            spr_ResStd.x = 528.0f;
            spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
        }
        nlSprPut(&spr_ResStd);
    }
}
