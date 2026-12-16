#pragma once

#include "types.h"

struct Unk0201a5c8 {
    /* 0x000 */ u64 mUnk_00;
    /* 0x008 */ u32 mUnk_08[1];
    /* 0x00c */ u8 pad_00c[0x70];
    /* 0x07c */ u64 mUnk_7c[2];
    /* 0x08c */ s64 mUnk_8c[1];
    /* 0x094 */ u8 pad_094[0x18];
    /* 0x0ac */ u32 mUnk_ac[1];
    /* 0x0b0 */ u8 pad_0b0[0x48];
    /* 0x0f8 */ u32 mUnk_f8[1];
    /* 0x0fc */ u8 pad_0fc[0x354];
    /* 0x450 */ u32 mUnk_450[1];
    /* 0x454 */ u8 mUnk_454[0x70];
    /* 0x4c4 */ u8 mUnk_4c4[1];
};

u32 func_0201a5c8(Unk0201a5c8 *a, u32 b, u32 c);
u32 func_0201a62c(Unk0201a5c8 *a, u32 b);
