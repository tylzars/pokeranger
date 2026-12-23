#pragma once

#include "types.h"
#include "main/code_02047210.h"
#include "main/code_02065784.h"
#include "main/code_0206576c.h"

struct ShakeStep {
    /* 00 */ s16 mX;
    /* 02 */ s16 mZ;
};

void UpdateScreenShake(MapScreenShake *shake);
void ResetScreenShake(MapScreenShake *shake);
