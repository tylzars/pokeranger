#pragma once

#include "types.h"

struct Unk0202b990 {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 *mScreenMap;
};

u8 *GetBgWideScreenRow(Unk0202b990 *background, s32 row);
u8 *GetBgScreenRow(Unk0202b990 *background, s32 row);
