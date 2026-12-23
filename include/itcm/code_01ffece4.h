#pragma once

#include "types.h"
#include "main/code_02090a0c.h"

extern "C" {
void WriteShiftedBgOffset(s32 layer, s32 shiftX, s32 shiftY);
void DrawShadowQuad(Shadow *shadow);
}
