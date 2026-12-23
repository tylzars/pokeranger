#pragma once

#include "types.h"
#include "Sprite/anim_player.h"
#include "Sprite/billboard.h"

void AdvanceAnim(AnimPlayer *player, ObjDescEntry *data, u32 *velocity, u32 *accel, BOOL stopAtEnd);
void ExecAnimCommands(AnimPlayer *player, ObjDescEntry *data, u32 *velocity, u32 *accel);
AnimCommand *RepeatAnimLoop(AnimPlayer *player, ObjDescEntry *data);
AnimCommand *StartAnimLoop(AnimPlayer *player, ObjDescEntry *data, AnimCommand *command);
