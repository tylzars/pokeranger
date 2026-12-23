#pragma once

#include "types.h"
#include "main/code_02022808.h"
#include "main/code_020346f0.h"
#include "itcm/code_01ff9ddc.h"
#include "itcm/code_01ffa148.h"
#include "main/code_02035760.h"

void AddRepeatLoops(CaptureLine *line, UnkStruct_020346f0 *character, s32 loopCharacterCount);
void UpdateRepeatLoops(CaptureLine *line);
s32 GetLoopFgm(CaptureLine *line, s32 loopIndex, s32 neededIndex);
void AddCharacterLoop(CaptureLine *line, s32 isDrawnLoop, UnkStruct_020346f0 *character, s32 *loopFgm,
                      s32 loopCharacterCount);
