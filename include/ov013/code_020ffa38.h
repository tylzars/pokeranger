#pragma once

#include "types.h"

class ModeCommu;

struct Unk021075d0 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u8 pad_04[0x4];
};

extern Unk021075d0 data_ov013_021075d0[];
extern Unk021075d0 data_ov013_021075d4[];

void func_ov013_021000f4(ModeCommu *a, s32 b);
void func_ov013_020fff18(ModeCommu *a, s32 b, s32 c);
void func_ov013_020fff18(ModeCommu *a, s32 b, s32 c);
void func_ov013_020ffc40(ModeCommu *a, s32 b);
void func_ov013_020ffc40(ModeCommu *a, s32 b);
void func_ov013_020ffaec(ModeCommu *a);
void func_ov013_020ffaec(ModeCommu *a);
s32 func_ov013_020ffa98(ModeCommu *a, s32 b, s32 c);
s32 func_ov013_020ffa38(ModeCommu *a, s32 b, s32 c);
s32 func_ov013_020ffa38(ModeCommu *a, s32 b, s32 c);
