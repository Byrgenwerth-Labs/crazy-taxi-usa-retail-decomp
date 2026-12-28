// pfont_put.c -- texts, times and distances in the proportional font of pfont.c, centered

#include "common.h"

/*
================
pfTextPut
================
*/
void pfTextPut(int _x, int _y, char *_text)
{
    pfCleanString();
    pfLength(_text);
    pfLocate(_x, _y);
    pfPuts(_text);
}

/*
================
pfTextCenterPut
================
*/
void pfTextCenterPut(int center_x, int _y, char *_text)
{
    float len;

    pfCleanString();
    len = pfLength(_text);
    pfLocate(center_x - len * 0.5, _y);
    pfPuts(_text);
}

/*
================
pfCrazyBoxRecordTimePut

Writes a time of the Crazy Box as minutes, seconds and hundredths, 1'05"33, centered at center_x. _inter is in frames, 60 a second.
================
*/
void pfCrazyBoxRecordTimePut(int center_x, int _y, int _inter)
{
    float len;
    int _min;                                               // our name
    int _sec;                                               // our name
    int _msec;
    int tmp;

    _min = _inter / 3600;
    tmp = _min * 3600;
    _inter -= tmp;
    _sec = _inter / 60;
    _msec = nlRoundUp((float) (_inter % 60) * (100.0 / 60.0));
    if (_msec < 0) {
        _msec = 0;
    }

    pfCleanString();
    if (_min) {
        pfAddNumber(_min, 0);
        pfAddString("'");
    }
    if (_sec < 10) {
        pfAddString("0");
    }
    pfAddNumber(_sec, 0);
    pfAddString("\"");
    if (_msec < 10) {
        pfAddString("0");
    }
    pfAddNumber(_msec, 0);

    len = pfLength(PF_STRING);
    pfLocate(center_x - len * 0.5, _y);
    pfSize(1.0f, 1.8f);
    pfPuts(PF_STRING);
    pfSize(1.0f, 1.0f);
}

/*
================
pfCrazyBoxRecordDistPut

Writes a distance of the Crazy Box with two places behind the point, centered at center_x, and with " m" behind it if _flag is set, or "yd"
in English. The number itself stays the same
================
*/
void pfCrazyBoxRecordDistPut(int center_x, int _y, float _dist, int _flag)
{
    float len;
    int _sei;
    int _shou;

    _sei = _dist;
    _shou = nlFraction(_dist) * 100.0;
    pfCleanString();
    pfAddNumber(_sei, 0);
    pfAddString(".");
    if (_shou < 10) {
        pfAddString("0");
    }
    pfAddNumber(_shou, 0);
    if (_flag) {
        if (NowLanguage == _LANG_ENGLISH) {
            pfAddString("yd");
        } else {
            pfAddString(" m");
        }
    }

    len = pfLength(PF_STRING);
    pfLocate(center_x - len * 0.5, _y);
    pfSize(1.0f, 1.8f);
    pfPuts(PF_STRING);
    pfSize(1.0f, 1.0f);
}

/*
================
pfCrazyBoxRecordComboPut

Writes a number of combos of the Crazy Box, centered at center_x, and " combo" behind it if _flag is set.
================
*/
void pfCrazyBoxRecordComboPut(int center_x, int _y, int _combo, int _flag)
{
    float len;

    pfCleanString();
    pfAddNumber(_combo, 0);
    if (_flag) {
        pfAddString(" combo");
    }
    len = pfLength(PF_STRING);
    pfLocate(center_x - len * 0.5, _y);
    pfSize(1.0f, 1.8f);
    pfPuts(PF_STRING);
    pfSize(1.0f, 1.0f);
}
