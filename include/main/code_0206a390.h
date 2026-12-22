#pragma once

#include "types.h"
#include "main/code_020346f0.h"
#include "main/code_0206a318.h"

struct Unk0206a390 {
    /* 0x00 */ u8 pad_00[0x1c];
    /* 0x1c */ u16 mSpawnRequestCount;
    /* 0x1e */ u16 mFreeCount;
};

Unk0206a318B *func_0206a390(void *managerPtr, u32 effectId, UnkStruct_020346f0 *owner, Vec3 *pos, Vec3 *direction,
                            Vec3 *offset, u16 duration, u16 targetMask, u16 strength, int endKind);
