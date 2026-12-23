#pragma once

#include "types.h"
#include "main/code_020020d4.h"
#include "main/code_020021e8.h"
#include "main/code_02007048.h"

void AdvanceAnim(AnimPlayer *player, ObjDescEntry *data, u32 *velocity, u32 *accel, BOOL stopAtEnd);
void ExecAnimCommands(AnimPlayer *player, ObjDescEntry *data, u32 *velocity, u32 *accel);
AnimCommand *RepeatAnimLoop(AnimPlayer *player, ObjDescEntry *data);
AnimCommand *StartAnimLoop(AnimPlayer *player, ObjDescEntry *data, AnimCommand *command);
