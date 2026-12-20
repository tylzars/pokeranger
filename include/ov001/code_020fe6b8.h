#pragma once

#include "types.h"
#include "ov001/unk_types.h"

struct Unk020fe6b8B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

extern Unk020fe6b8B *data_ov001_020ff620;

void func_ov001_020fe6b8(Unk020fb59cC *a, s32 b, s32 c, s32 d, s32 e);
void func_ov001_020fe7d4(Unk020fb59cC *a, s32 b, s32 c, s32 d);
Unk020fb59cC *func_ov001_020fe8b8(Unk020fb59cC *a, s32 b, const u8 *c, s32 d, s32 e, const u8 *f, s32 g);
Unk020fb59cC *func_ov001_020fea0c(Unk020fb59cC *a, s32 b, const void *c, s32 d, s32 e, const void *f, s32 g);
s16 func_ov001_020feabc(s32 a);
s16 func_ov001_020fead4(s32 a);
