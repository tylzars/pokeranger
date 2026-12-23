#pragma once

#include "types.h"
#include "Graphics/shadow_settings.h"

extern "C" {
void WriteShiftedBgOffset(s32 layer, s32 shiftX, s32 shiftY);
void DrawShadowQuad(Shadow *shadow);
}
