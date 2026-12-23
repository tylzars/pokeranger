#pragma once

#include "types.h"

typedef struct ScreenShake {
    /* 00 */ u8 mRandomShakeEnabled;
    /* 01 */ u8 mLoopPattern;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ s32 mRandomShakeTimer;
    /* 08 */ s32 mRandomExtent;
    /* 0c */ s32 mExtentPerFrame;
    /* 10 */ Vec3 mRandomOffset;
    /* 1c */ Vec3 mPrevRandomOffset;
    /* 28 */ s32 mPatternId;
    /* 2c */ u8 mPatternIndex;
    /* 2d */ u8 pad_2d;
    /* 2e */ s16 mPatternOffsetX;
    /* 30 */ s16 mPatternOffsetZ;
} ScreenShake;

void StartShakePattern(ScreenShake *shake, s32 patternId);

class MapScreenShake : public ScreenShake {
public:
    MapScreenShake();

    /* 0034 */ Vec3 mDriveOffset;
    /* 0040 */ Vec3 mDriveVelocity;
    /* 004c */ s32 mUnk_004c;
    /* 0050 */ s32 mDriveFrames;
    /* 0054 */ u8 mDriveEnabled;
    /* 0055 */ u8 pad_0055[0x3];
};

void StartShakePattern3(MapScreenShake *shake);
void StartShakePattern2(ScreenShake *shake);

struct ShakeStep {
    /* 00 */ s16 mX;
    /* 02 */ s16 mZ;
};

void UpdateScreenShake(MapScreenShake *shake);
void ResetScreenShake(MapScreenShake *shake);
