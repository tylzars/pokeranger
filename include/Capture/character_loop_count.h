#pragma once

#include "types.h"
#include "Capture/capture_line_class.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Capture/capture_line_edges_and_touch.h"
#include "Sprite/capture_and_obj_draw.h"
#include "Pokemon/state_captured.h"

void AddRepeatLoops(CaptureLine *line, Pokemon *character, s32 loopCharacterCount);
void UpdateRepeatLoops(CaptureLine *line);
s32 GetLoopFgm(CaptureLine *line, s32 loopIndex, s32 neededIndex);
void AddCharacterLoop(CaptureLine *line, BOOL isDrawnLoop, Pokemon *character, s32 *loopFgm, s32 loopCharacterCount);
