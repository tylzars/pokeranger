#pragma once

#include "types.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"

void SpawnKindFlagOffsetEffect(EffectHandle *handle, Pokemon *owner, u32 effectId, Vec3 *position, Vec3 *direction,
                               Vec3 *offset, u16 duration);
void SpawnKindFlagEffect(EffectHandle *handle, Pokemon *owner, u32 effectId, Vec3 *position, Vec3 *direction,
                         u16 duration);
