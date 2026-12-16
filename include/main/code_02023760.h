#pragma once

#include "types.h"
#include "main/code_02022808.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_020655e0.h"
#include "main/code_0206a318.h"

struct Unk0206ba70 {
    /* 000 */ u8 pad_000[0x334];
    /* 334 */ u16 mUnk_334;
};

void func_02027570(Vec3 *a, Unk02022808 *b);
Unk0206ba70 *func_0206ba70(void *a, s32 b, s32 c);
Unk0206ba70 *func_0206b9d8(void *a, s32 b, s32 c);
s32 func_0206b98c(void *a, s32 b);
void func_0206e1d4(Unk0206ba70 *a, Vec3 *b, u32 c);
s32 func_0206ea58(Unk020655e0C *a);
s32 func_0206e9e0(Unk020655e0C *a);
s32 func_0206e968(Unk020655e0C *a);
void func_0206ead0(Unk020655e0C *a, Vec3 *b);
Vec3 *func_0206ebb0(Unk020655e0C *a);

void func_02023760(Unk02022808 *a);
void func_02023c5c(Unk02022808 *a, s32 b, s32 c);
void func_02023d78(Unk02022808 *a);
void func_02023fc8(Unk02022808 *a);
void func_02024114(Unk02022808 *a);
void func_0202421c(Unk02022808 *a);
void func_02024244(Unk02022808 *a);
void func_02024278(Unk02022808 *a);
void func_020242a0(Unk02022808 *a);
void func_02024550(Unk02022808 *a);
void func_02024698(Unk02022808 *a);
void func_020247a8(Unk02022808 *a);
void func_020248b8(Unk02022808 *a, Unk02022808J *b, s32 c);
void func_020248fc(Unk0206a318C *a, Unk02022808 *b, s32 c, Vec3 *d, Unk02022808J *e, s32 f, Vec3 *g, u16 h);
