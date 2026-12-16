#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020194b0.h"
#include "main/code_0201a5c8.h"

struct Unk02014c24;

extern s32 data_020f18a8;
extern u8 data_020e50d8;
extern u8 data_020e50dc;
extern u8 data_020f18a4;
extern u8 data_020f18a0;
extern u8 data_020f189c;

struct Unk020dd284 {
    /* 0x0 */ u32 mUnk_00;
    /* 0x4 */ s32 mUnk_04;
};

extern Unk020dd284 data_020dd284[13];
struct Unk020dd264 {
    /* 0x00 */ const u8 *mUnk_00[8];
};

extern Unk020dd264 data_020dd264;

void func_0201950c(Unk020194b0 *a);
void func_02019520(Unk020194b0 *a);
void func_02019550(Unk020194b0 *a);
Unk020f18acB *func_02019664(Unk020194b0 *a);
void func_020196dc(Unk020194b0 *a, u32 b);
u32 func_02019754(Unk020194b0 *a);
u32 func_0201979c(Unk020194b0 *a);
u8 func_020197e8(Unk020194b0 *a);
u32 func_02019824(Unk020194b0 *a);
u32 func_0201984c(Unk020194b0 *a);
void func_020198a0(Unk020194b0 *a, s32 b);
void func_020198ec(Unk020194b0 *a, s32 b);
void func_02019920(Unk020194b0 *a, s32 b);
void func_02019940(Unk020194b0 *a, s32 b);
void func_02019960(Unk020194b0 *a, Unk02014c24 *b);
void func_02019af4(Unk020194b0 *a, Unk02014c24 *b);
u32 func_02019ce8(Unk020194b0 *a);
void func_02019cf8(Unk020f18ac *a);
Unk02014c24 *func_02019d08(Unk020f18ac *a);
void func_02019d14(Unk020f18ac *a, Unk02014c24 *b);
void func_02019de8(Unk020f18ac *a);
void func_02019e10(Unk02014c24 *a);
void func_02019fcc(Unk020f18ac *a);
void func_02019ff8();
void func_0201a08c(Unk0201a5c8 *a);
