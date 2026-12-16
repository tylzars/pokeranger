#pragma once

#include "types.h"
#include "main/code_02003260.h"

struct Unk020140ac {
    /* 0x000 */ u8 pad_000[0x3cc];
    /* 0x3cc */ s32 mUnk_3cc;
    /* 0x3d0 */ u8 pad_3d0[0x48];
    /* 0x418 */ u32 mUnk_418;
    /* 0x41c */ u8 pad_41c[0x278];
    /* 0x694 */ u8 mUnk_694;
    /* 0x695 */ u8 pad_695[0x13];
    /* 0x6a8 */ s32 mUnk_6a8;
};

void func_020140ac(Unk02003260A *a, s32 b);
