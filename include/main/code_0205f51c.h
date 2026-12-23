#pragma once

#include "types.h"

class SmokeVirtualView {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual void StartFadeIn(int a);

    /* 04 */ u8 mUnk_04[0x34];
};

class Map;

struct MapWeatherSmokeView {
    /* 000 */ u8 pad_000[0x4c];
    /* 04c */ Map *mMap;
    /* 050 */ u8 pad_050[0x1f4];
    /* 244 */ SmokeVirtualView mWhiteSmoke;
    /* 27c */ u8 mWhiteSmokePulses;
    /* 27d */ u8 pad_27d[0x11];
    /* 28e */ u8 mWhiteSmokeHasPosition;
    /* 28f */ u8 mWhiteSmokeAutoFadeOut;
    /* 290 */ s32 mWhiteSmokeHoldTimer;
    /* 294 */ s32 mWhiteSmokeX;
    /* 298 */ s32 mWhiteSmokeY;
    /* 29c */ s32 mWhiteSmokeZ;
    /* 2a0 */ u8 pad_2a0[4];
    /* 2a4 */ SmokeVirtualView mDarkGraySmoke;
    /* 2dc */ u8 mDarkGraySmokePulses;
    /* 2dd */ u8 mDarkGraySmokeDrawsTint;
    /* 2de */ u8 pad_2de[0x10];
    /* 2ee */ u8 mDarkGraySmokeHasPosition;
    /* 2ef */ u8 mDarkGraySmokeAutoFadeOut;
    /* 2f0 */ s32 mDarkGraySmokeHoldTimer;
    /* 2f4 */ s32 mDarkGraySmokeX;
    /* 2f8 */ s32 mDarkGraySmokeY;
    /* 2fc */ s32 mDarkGraySmokeZ;
    /* 300 */ u8 pad_300[4];
    /* 304 */ SmokeVirtualView mMagentaSmoke;
    /* 33c */ u8 mMagentaSmokePulses;
    /* 33d */ u8 pad_33d[0x11];
    /* 34e */ u8 mMagentaSmokeHasPosition;
    /* 34f */ u8 mMagentaSmokeAutoFadeOut;
    /* 350 */ s32 mMagentaSmokeHoldTimer;
    /* 354 */ s32 mMagentaSmokeX;
    /* 358 */ s32 mMagentaSmokeY;
    /* 35c */ s32 mMagentaSmokeZ;
    /* 360 */ u8 pad_360[4];
    /* 364 */ SmokeVirtualView mGraySmoke;
    /* 39c */ u8 mGraySmokePulses;
    /* 39d */ u8 pad_39d[0x11];
    /* 3ae */ u8 mGraySmokeHasPosition;
    /* 3af */ u8 mGraySmokeAutoFadeOut;
    /* 3b0 */ s32 mGraySmokeHoldTimer;
    /* 3b4 */ s32 mGraySmokeX;
    /* 3b8 */ s32 mGraySmokeY;
    /* 3bc */ s32 mGraySmokeZ;
};

void StartGraySmoke(MapWeatherSmokeView *view, Vec3 *position);
void StartMagentaSmoke(MapWeatherSmokeView *view, Vec3 *position);
void StartDarkGraySmoke(MapWeatherSmokeView *view, Vec3 *position);
void StartWhiteSmoke(MapWeatherSmokeView *view, Vec3 *position);
