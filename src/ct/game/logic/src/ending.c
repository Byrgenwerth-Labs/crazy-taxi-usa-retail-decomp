// ending.c -- the credits that roll over the picture at the end

#include "common.h"

static char *endroll[] = {
    "staff", "", "", "graphic design supervisor", " Mitsuhiko Kakita", "", "graphic designers", " Takeo Iwase",
    " Hiroyuki Izuno", " Shinichi Nakagawa", " Megumi Matsuda", " Masaki Takahashi", " Atsuko Ogawa", "",
    "arcade's graphic designers", " Seiichi Yamagata", " Mizuki Totori", " Shiho Miyaoka", " Akira Fujiki",
    " Katuya Taniguchi", " Yoshitsugu Sato", "", "chief programmer", " Masaaki Ito", "", "programmers",
    " Toshikazu Goi", " Masataka Noda", "", "support programmers", " Jin-ichiro Okuda", " Yoshimasa Hayashida", "",
    "sound supervisor", " Yuko Iseki", "", "music", " BAD RELIGION", "   \"Hear It\"", "   \"Ten In 2010\"",
    "   \"Them And Us\"", "   \"Inner Logic\"", "", "   appear courtesy of", "     Sony Music Entertainment",
    "               (Germany) GmbH", "     Just Talent", "", " OFFSPRING", "   \"All I Want\"",
    "   \"Way Down The Line\"", "   \"Change The World\"", "", "   appear courtesy of", "      Columbia Records,",
    "      by arrangement with", "      Sony Music New Media Licensing", "", "   URL address:",
    "   www.offspring.com", "", "cabbie voice", " Bryan Burton-Lewis (Axel)", " Darrell Harris (B.D.Joe)",
    " Marie Cochrane (Gena)", " Chris Peppler (Gus)", "", "customer voice", " Dave Fromm", " Marvin Dangerfield",
    " Lisle Wilkerson", "", "public relations", " Taku Sasahara", "", "assistant directors", " Takashi Takenouchi",
    "", "co-producer & director", " Kenji Kanno", "", "producer", " Hisao Oguchi", "", "", "ACCLAIM STUDIOS",
    "CONVERSION TEAM", "", "Studio Head", " Harvey Elliott", "", "Producer", " Paul Weaver", "", "Lead Programmer",
    " Paul Brain", "", "Programmers", " Mark Allen", " Jonathan Amor", " Richard Sykes", "", "Lead Artist",
    " Robert Osborne", "", "Artist", " Laura Murphy", "", "Audio", " Stuart Duffield", " Robin Stout", "",
    "Additional Programming", " Simon Clay", " Mario D'Onofrio", " David Hoskins", " Andrew McCabe", "",
    "Additional Artwork", " John Nash", "", "Thanks to", " David Collins", " Nick Harper", " Deborah Lennard",
    " Paul Stockley", "", "ACCLAIM ENTERTAINMENT", "", "QA Manager", " Brian Regan", "", "Supervisors",
    " Bill Handworth", " Matt Canonico", "", "Senior Lead Analysts", " Daren Chencinski", " Bonchi Martinez",
    " Martin Glantz", "", "Lead Analysts", " James Ackermann", " Jennifer Simone", "", "Project Leads",
    " Sean Stephen Sharp", " Charles Beck", "", "Testers", " Lee Lueken", " Diana Wu", " James Seetal",
    " Brian Alcazar", " Maurice Phillips", " Lloyd Thompson", " Christian Johnson", " Gary Yashian", "",
    "Marketing", " Ned Browning", " Jeremy Chubb", " Evan Stein", "", "Thanks to", " Kathleen Byrne",
    " Rod Cousens", " Rick Fox", " Shigekazu Hayashi", " Simon Hosken", " Johnny Ma", "", "special thanks to:",
    " FILA", " Kentucky Fried Chicken", " Levi Strauss & Co.", " Pizza Hut", " Tower Records(MTS Inc.)", "",
    " Kaori Fukano", " Naoyuki Machida", " Satoru Higashi", "", " &, of course, you", "", " Presented by",
    " | SEGA CORPORATION, LTD., 1999,2000", " Acclaim Entertainment Inc.", "", " SEGA"
};
static int end_count;
static int end_fade_flag;

/*
================
InitEndRoll

Starts the music of the credits and sets their counters back.
================
*/
void InitEndRoll(void)
{
    nlSetBackColor(0, 0, 0);

    pfSetFont(0);
    pfSize(1.0f, 1.0f);

    gdc_PlayStreamSong(3);
    gdc_VolStreamSong(110);

    end_count = 0;
    end_fade_flag = 2;
}

/*
================
ExecEndRoll

One frame of the credits: the replay goes on in the left half, in brown, and in the black right half the list moves up, with Sega's logo at its end.
Near the end a voice speaks, then the music fades out. The start button skips the rest. Behind it comes the name entry, if a game by the arcade
version's rules made it into the ranking.
================
*/
void ExecEndRoll(void)
{
    static VOICEENTRY voice[2] = { { 175, 0, 2147483647 } };
    int y;
    int i;

    ps2_MoveScreen();
    ps2_BlurInPreviousFrame(0x736640);
    ps2_DrawRect(320, 0, 640, 512, 0);

    end_count = IntrCounter * 1.3f;
    for (i = 0; i < sizeof(endroll) / sizeof(endroll[0]) - 1; i++) {
        y = i * 24 + 650 - end_count;
        if (y <= -24 || y >= 480) {
            continue;
        }

        pfLocate(330.0f, y);
        if (endroll[i][0] == ' ') {                         // a name; the headings are yellow
            pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
        } else {
            pfColor(0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00);
        }

        if (i == 186) {                                     // Sega's copyright, which would be too wide
            pfSize(0.9f, 1.0f);
        } else {
            pfSize(1.0f, 1.0f);
        }
        pfPuts(endroll[i]);
    }

    y = 5178 - end_count;                                   // where the last line, " SEGA", would come
    pfLocate(330.0f, y);
    pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
    if (end_count > 4100) {
        pfPutSEGALogo();
    }

    if (end_count >= 4550 && end_fade_flag == 2) {
        Voice_ShutUp(0);
        Voice_Request(voice, 0, 127, 0);
        end_fade_flag = 1;
    }
    if (end_count >= 4810 && end_fade_flag) {
        gdc_FadeStopStreamSong(0, 260);
        end_fade_flag = 0;
    }

    if (TaxiSW[0].On & PDD_DGT_ST) {
        end_count = 10000;
    }

    if (end_count >= 5100) {
        EndingFlag = 0;
        if (!GetMenuMode(1) && PlayerRank < 21 && !ReverseMode) {
            SubMode = 14;                                   // the name entry
        } else {
            SubMode = 2;                                    // over
        }
    }
    gdc_FadeManStreamSong();
}
