#pragma once

#include "types.h"
#include "main/code_020020d4.h"
#include "main/code_020021e8.h"
#include "main/code_02007048.h"

void AdvanceAnim(Unk020020d4 *player, Unk02007048B *data, u32 *velocity, u32 *accel, s32 stopAtEnd);
void ExecAnimCommands(Unk020020d4 *player, Unk02007048B *data, u32 *velocity, u32 *accel);
Unk020021e8C *RepeatAnimLoop(Unk020020d4 *player, Unk02007048B *data);
Unk020021e8C *StartAnimLoop(Unk020020d4 *player, Unk02007048B *data, Unk020021e8C *command);
