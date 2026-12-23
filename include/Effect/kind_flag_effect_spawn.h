#pragma once

#include "types.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Pokemon/move_target_view_and_spawn.h"

void SpawnKindFlagOffsetEffect(EffectHandle *handle, Pokemon *owner, u32 effectId, Vec3 *position, Vec3 *direction,
                               Vec3 *offset, u16 duration);
void SpawnKindFlagEffect(EffectHandle *handle, Pokemon *owner, u32 effectId, Vec3 *position, Vec3 *direction,
                         u16 duration);
