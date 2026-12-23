#pragma once

#include "types.h"
#include "Capture/capture_line_class.h"
#include "Pokemon/pokemon.h"
#include "Capture/capture_line_geometry.h"
#include "Sprite/loop_effect_spawn.h"
#include "Pokemon/pokemon_hit.h"
#include "Pokemon/pokemon_record.h"
#include "Pokemon/carry_and_condition_starts.h"

void AddRepeatLoops(CaptureLine *line, Pokemon *character, s32 loopCharacterCount);
void UpdateRepeatLoops(CaptureLine *line);
s32 GetLoopFgm(CaptureLine *line, s32 loopIndex, s32 neededIndex);
void AddCharacterLoop(CaptureLine *line, BOOL isDrawnLoop, Pokemon *character, s32 *loopFgm, s32 loopCharacterCount);
