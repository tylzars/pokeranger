#pragma once

#include "types.h"
#include "main/code_020346f0.h"
#include "main/code_0206a318.h"

EffectEmitter *SpawnEffect(void *managerPtr, u32 effectId, UnkStruct_020346f0 *owner, Vec3 *pos, Vec3 *direction,
                           Vec3 *offset, u16 duration, u16 targetMask, u16 strength, int endKind);
