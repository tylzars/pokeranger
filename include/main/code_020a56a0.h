#pragma once

#include "types.h"

struct Unk020a5c54;
struct Unk020f4fb0;

struct Unk020a5938 {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ Vec3 mUnk_04;
};

s32 func_020a5938(Vec3 *a, s32 b);
u8 func_020a59ac(Unk020f4fb0 *a, u8 *b, s32 c);
void func_020a59d4(Unk020f4fb0 *a);
s32 func_020a5a10(Unk020f4fb0 *a, u32 b);
void func_020a5a50(Unk020f4fb0 *a);
Unk020f4fb0 *func_020a5b24(Unk020f4fb0 *a);
Unk020f4fb0 *func_020a5b44(Unk020f4fb0 *a);
void func_020a5b90(u32 a);
void func_020a5c0c(Unk020a5c54 *a, s32 b);

extern Unk020f4fb0 *data_020f4fb0;
