#pragma once

#include "types.h"

struct Unk02044bd4 {
    /* 00 */ u8 pad_00[0x64];
    /* 64 */ u8 mUnk_64;
    /* 65 */ u8 mUnk_65;
    /* 66 */ u8 pad_66[0x2e];
    /* 94 */ Vec3 mUnk_94[32];
};

Vec3 *func_02044bd4(Unk02044bd4 *a);
Vec3 *func_02044bf0(Unk02044bd4 *a, u32 b);
void func_02044c10(Unk02044bd4 *a, Vec3 *b);
void func_02044c54(Unk02044bd4 *a, Vec3 *b);
void func_02044c94(Unk02044bd4 *a, Vec3 *b);
