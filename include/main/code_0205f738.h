#pragma once

#include "types.h"
#include "main/code_0205f778.h"
#include "main/code_0205f2c4.h"

struct MapWeatherSetView {
    /* 000 */ u8 pad_000[0x42];
    /* 042 */ u8 mKiri3On;
    /* 043 */ u8 mKiriWhiteOn;
    /* 044 */ u8 mKiriBlackOn;
    /* 045 */ u8 mPulseKiriOn;
    /* 046 */ u8 pad_046[0x2];
    /* 048 */ u8 mKiriZentaiOn;
    /* 049 */ u8 pad_049[0x7];
    /* 050 */ MapWeatherKomorebi mKomorebi;
    /* 07c */ MapWeatherKiri3 mKiri3;
    /* 0a8 */ MapWeatherKiriWhite mKiriWhite;
    /* 0e0 */ MapWeatherKiri mKiriBlack;
    /* 118 */ PulseKiriView mPulseKiri;
};

void SetMapWeatherPulseKiri(MapWeatherSetView *view, int shown, int frames);
void SetMapWeatherKiriBlackLevel(MapWeatherSetView *view, s32 level);
void SetMapWeatherKiriBlackVisible(MapWeatherSetView *view, s32 shown);
void SetMapWeatherKiriWhiteLevel(MapWeatherSetView *view, s32 level);
void SetMapWeatherKiriWhiteVisible(MapWeatherSetView *view, s32 shown);
void SetMapWeatherKomorebiOffset(MapWeatherSetView *view, s32 offsetX, s32 offsetY);
void SetMapWeatherKomorebiLevel(MapWeatherSetView *view, s32 level);
