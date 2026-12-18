#pragma once

#include "types.h"
#include "main/unk_types.h"

struct Unk020b27dc {
    /* 00 */ u8 pad_00[4];
    /* 04 */ u16 mUnk_04;
};

u16 func_020b27dc(Unk020b27dc *a, u16 b, ...);
u16 func_020b27f8(Unk020b27dc *a);
void func_020b2914(Unk020b27dc *a);
u16 func_020b2940(Unk020f1874B *a);
u16 func_020b2948(Unk020f1874B *a);
s32 func_020b2950(Unk020f1874B *a);
void func_020b2964(Unk020f1874B *a);
Unk020f1874B *func_020b2aec(Unk020f1874B *a, u32 b, ...);
