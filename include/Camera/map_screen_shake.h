#pragma once

#include "types.h"
#include "Map/map.h"
#include "Camera/shake_pattern_start.h"

void StartShakePattern3(MapScreenShake *shake);
void StartShakePattern2(ScreenShake *shake);

struct ShakeStep {
    /* 00 */ s16 mX;
    /* 02 */ s16 mZ;
};

void UpdateScreenShake(MapScreenShake *shake);
void ResetScreenShake(MapScreenShake *shake);
