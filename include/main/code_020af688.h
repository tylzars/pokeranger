#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02003260.h"
#include "main/code_020aef18.h"
#include "main/code_020519cc.h"
#include "main/code_020b0a74.h"
#include "main/code_02007bc4.h"
#include "main/code_02040018.h"
#include "main/code_020054e0.h"
#include "main/code_02005450.h"

struct Unk020af688A {
    /* 000 */ s32 mUnk_000;
    /* 004 */ u16 mUnk_004[400];
};

extern u8 data_020ef5b0[];
extern u8 data_020ef754[];
extern u8 data_020ef76c[];
extern u8 data_020ef794[];
extern const u8 data_020ef7b4[];
extern const u8 data_020ef7c4[];
extern const u8 data_020ef7d8[];
extern const u8 data_020ef7e4[];
extern const u8 data_020ef7ec[];
extern Unk020054e0B data_020df250[];
extern const u8 data_020f001c[];
extern const u8 data_020f003c[];
extern s32 data_020df260[];
extern const u8 *data_020df264[];

void func_020af688(Unk020af558A *a);
s32 func_020afa48(UnkStruct_020b0264 *a);
s32 func_020afa54(UnkStruct_020b0264 *a);
s32 func_020afa60(UnkStruct_020b0264 *a);
void func_020afa6c(UnkStruct_020b0264 *a);
Unk02005450B **func_020afa70(UnkStruct_020b0264 *a);
void func_020afa7c(Unk020519ccG *a);
void func_020afaa8(Unk020519ccG *a);
void func_020afacc(Unk020519ccG *a);
void func_020afaf4(Unk020519ccG *a);
void func_020afb60(UnkStruct_020b0264 *a, UnkStruct_02007bc4 *b);
void func_020afc34(UnkStruct_020b0264 *a, UnkStruct_02007bc4 *b);
void func_020afd14(UnkStruct_020b0264 *a);
s32 func_020afd70(UnkStruct_020b0264 *a, s32 b);
s32 func_020afdcc(UnkStruct_020b0264 *a);
void func_020afddc(UnkStruct_020b0264 *a, UnkStruct_B *b);
void func_020afdf0(UnkStruct_020b0264 *a);
void func_020b0018(UnkStruct_020b0264 *a);
void func_020b003c(UnkStruct_020b0264 *a);
s32 func_020b024c(UnkStruct_020b0264 *a);
UnkStruct_020b0264 *func_020b0264(UnkStruct_020b0264 *a);
UnkStruct_020b0264 *func_020b02e4(UnkStruct_020b0264 *a);
Unk02003260A *func_020b0364(Unk02003260A *a, Unk02040018R *b, Unk02003260C *c, Unk02003260A *d);
Unk020f4fc8 *func_020b0820(Unk020f4fc8 *a);
Unk020f4fc8 *func_020b0838(Unk020f4fc8 *a);
u8 *func_020b090c(UnkStruct_020b0a74 *a, s32 b, s32 c);
