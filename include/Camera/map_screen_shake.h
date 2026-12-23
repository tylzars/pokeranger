#pragma once

#include "types.h"
#include "Camera/shake_pattern_start.h"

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
