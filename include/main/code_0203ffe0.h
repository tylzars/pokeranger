#pragma once

#include "types.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"

void SpawnKindFlagOffsetEffect(Unk0206a318C *handle, UnkStruct_020346f0 *owner, u32 effectId, Vec3 *position, Vec3 *d,
                               Vec3 *offset, u16 duration);
void SpawnKindFlagEffect(Unk0206a318C *handle, UnkStruct_020346f0 *owner, u32 effectId, Vec3 *position, Vec3 *d,
                         u16 duration);
