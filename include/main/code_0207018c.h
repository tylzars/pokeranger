#pragma once

#include "types.h"

struct Unk020295fc;
class Unk020f4724B;
class UnkStruct_0208ddd4;

struct Unk0207018c {
    /* 0x00 */ u8 pad_00[0xa8];
    /* 0xa8 */ Unk020295fc *mUnk_a8;
};

typedef struct Unk020f4724 {
    virtual void func_v0();
    virtual void func_v1();

    /* 004 */ u8 pad_004[0x98];
    /* 09c */ Unk020f4724B *mUnk_09c;
    /* 0a0 */ s32 mUnk_0a0;
    /* 0a4 */ s32 mUnk_0a4;
    /* 0a8 */ UnkStruct_0208ddd4 *mUnk_0a8;
    /* 0ac */ s32 mUnk_0ac;
    /* 0b0 */ s32 mUnk_0b0;
    /* 0b4 */ u8 mUnk_0b4;
    /* 0b5 */ u8 pad_0b5[0x57];
    /* 10c */ void *mUnk_10c;
    /* 110 */ u8 pad_110[0x14];
    /* 124 */ void *mUnk_124;
    /* 128 */ u8 pad_128[0x90];
    /* 1b8 */ s16 mUnk_1b8;
    /* 1ba */ u8 pad_1ba[0x3];
    /* 1bd */ u8 mUnk_1bd;
    /* 1be */ signed char mUnk_1be;
    /* 1bf */ u8 pad_1bf[0x15];
    /* 1d4 */ s32 mUnk_1d4;
    /* 1d8 */ s32 mUnk_1d8;
    /* 1dc */ u8 pad_1dc[0x8];
    /* 1e4 */ u16 mUnk_1e4;
    /* 1e6 */ u8 pad_1e6[0x1a];
    /* 200 */ u8 mUnk_200;
    /* 201 */ u8 mUnk_201;
    /* 202 */ u8 pad_202[0x2];
    /* 204 */ s32 mUnk_204;
    /* 208 */ u8 pad_208[0x60];
    /* 268 */ signed char mUnk_268;
    /* 269 */ u8 mUnk_269;
    /* 26a */ u8 pad_26a[0x6];
    /* 270 */ u32 mUnk_270[7];
    /* 28c */ u32 mUnk_28c[7];
    /* 2a8 */ u16 mUnk_2a8;
    /* 2aa */ u8 mUnk_2aa;
    /* 2ab */ u8 pad_2ab;
    /* 2ac */ s32 mUnk_2ac;
    /* 2b0 */ u16 mUnk_2b0;
    /* 2b2 */ u16 mUnk_2b2;
    /* 2b4 */ u16 mUnk_2b4;
    /* 2b6 */ s16 mUnk_2b6;
    /* 2b8 */ s32 mUnk_2b8;
    /* 2bc */ s32 mUnk_2bc;
    /* 2c0 */ s32 mUnk_2c0;
    /* 2c4 */ s32 mUnk_2c4;
    /* 2c8 */ u8 mUnk_2c8;
    /* 2c9 */ u8 mUnk_2c9;
    /* 2ca */ u8 mUnk_2ca;
    /* 2cb */ u8 mUnk_2cb;
    /* 2cc */ u8 mUnk_2cc;
    /* 2cd */ u8 mUnk_2cd;
    /* 2ce */ u8 mUnk_2ce;
    /* 2cf */ u8 pad_2cf;
    /* 2d0 */ u8 mUnk_2d0;
    /* 2d1 */ u8 pad_2d1[0x3];
    /* 2d4 */ s32 mUnk_2d4;
    /* 2d8 */ s32 mUnk_2d8;
    /* 2dc */ u8 mUnk_2dc;
    /* 2dd */ signed char mUnk_2dd;
} Unk020f4724;

void func_0207018c(Unk020f4724 *a, s32 b);
