#pragma once

#include "types.h"
#include "main/code_020020d4.h"
#include "main/code_020021e8.h"
#include "main/code_02007048.h"

void AdvanceAnim(AnimPlayer *player, Unk02007048B *data, u32 *velocity, u32 *accel, s32 stopAtEnd);
void ExecAnimCommands(AnimPlayer *player, Unk02007048B *data, u32 *velocity, u32 *accel);
AnimCommand *RepeatAnimLoop(AnimPlayer *player, Unk02007048B *data);
AnimCommand *StartAnimLoop(AnimPlayer *player, Unk02007048B *data, AnimCommand *command);
