#pragma once

#include "types.h"
#include "main/code_02058450.h"

extern "C" {
s32 GetWallOverlapSides(Unk02058450E *probe, s32 *pos, s32 *bounds, s32 *cell, s32 radius);
s32 GetProbePushSides(Unk02058450E *probe, s32 *pos, s32 *bounds, s32 *cell);
}
