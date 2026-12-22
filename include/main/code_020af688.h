#pragma once

#include "types.h"

struct Unk02003260A;
struct Unk02003260C;
struct Unk02005450B;
struct Unk020054e0B;
struct Unk02040018R;
class Unk020519ccG;
struct Unk020af558A;
struct Unk020f4fc8;
class UnkStruct_02007bc4;
class UnkStruct_020b0264;
class UnkStruct_020b0a74;
class UnkStruct_B;

struct Unk020af688A {
    /* 000 */ s32 mUnk_000;
    /* 004 */ u16 mUnk_004[400];
};

extern u8 data_020ef5b0[];
extern u8 data_020ef754[];
extern u8 data_020ef76c[];
extern u8 data_020ef794[];
extern const char data_020ef7b4[];
extern const char data_020ef7c4[];
extern const char data_020ef7d8[];
extern const char data_020ef7e4[];
extern const char data_020ef7ec[];
extern Unk020054e0B data_020df250[];
extern const u8 data_020f001c[];
extern const u8 data_020f003c[];
extern s32 data_020df260[];
extern const char *data_020df264[];

void func_020af688(Unk020af558A *a);
void func_020afa7c(Unk020519ccG *a);
void func_020afaa8(Unk020519ccG *a);
void func_020afacc(Unk020519ccG *a);
void func_020afaf4(Unk020519ccG *a);
void func_020afb60(UnkStruct_020b0264 *a, UnkStruct_02007bc4 *b);
void func_020afc34(UnkStruct_020b0264 *a, UnkStruct_02007bc4 *b);
s32 func_020b024c(UnkStruct_020b0264 *a);
Unk02003260A *func_020b0364(Unk02003260A *a, Unk02040018R *b, Unk02003260C *c, Unk02003260A *d);
Unk020f4fc8 *func_020b0820(Unk020f4fc8 *a);
Unk020f4fc8 *func_020b0838(Unk020f4fc8 *a);
u8 *func_020b090c(UnkStruct_020b0a74 *a, s32 b, s32 c);

typedef struct Unk020f4fc8D {
    /* 00 */ const char *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 pad_08[0x8];
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 mUnk_12;
    /* 13 */ u8 mUnk_13;
    /* 14 */ u8 mUnk_14;
} Unk020f4fc8D;
