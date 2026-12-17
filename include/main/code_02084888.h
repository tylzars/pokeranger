#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020878ac.h"
#include "main/code_02077398.h"

struct UnkStruct_020e9c34 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 mUnk_06;
    /* 07 */ u8 mUnk_07;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 pad_09[0x3];
};

struct Unk02084e0cC {
    /* 00 */ u8 *mUnk_00;
};

struct Unk02084e0cB {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ Unk02084e0cC *mUnk_04;
    /* 08 */ Unk02084e0cC *mUnk_08;
};

struct Unk02084ec4B {
    /* 00 */ u8 pad_00[0x64];
    /* 64 */ s8 mUnk_64;
};

struct Unk02085324C {
    /* 0000 */ u8 pad_0000[0x20c4];
    /* 20c4 */ Unk02096248 mUnk_20c4;
    /* 20e8 */ u8 mUnk_20e8[0x1000];
    /* 30e8 */ u8 mUnk_30e8[0x800];
    /* 38e8 */ void *mUnk_38e8;
    /* 38ec */ void *mUnk_38ec;
    /* 38f0 */ Unk0202c330 mUnk_38f0;
    /* 3918 */ Unk0202c330 mUnk_3918;
    /* 3940 */ UnkStruct_0208e818 mUnk_3940;
    /* 4798 */ UnkStruct_0208eebc mUnk_4798;
    /* 4808 */ s32 mUnk_4808;
    /* 480c */ s32 mUnk_480c;
    /* 4810 */ u8 mUnk_4810;
    /* 4811 */ u8 mUnk_4811;
};

extern UnkStruct_020e9c34 data_020e9c34[];
extern void *data_020e9a6c[];
extern void *data_020e9bc8[];
extern void *data_020e9ae0[];
extern void *data_020e9b54[];
extern u8 data_020eb404[];
extern u8 data_020eb424[];
extern u8 data_020eb43c[];
extern u8 data_020eb45c[];
extern u8 data_020eb474[];
extern u8 data_020eb490[];
extern u8 data_020eb4a4[];
extern u8 data_020eb4c4[];

// callees without a header yet
void func_020845ac(UnkStruct_02085060 *a, s32 b, s32 c);
s32 func_02086aec(void *a, u16 b, u16 c);

Unk020f4724B *func_020855f0(Unk020f4724B *a, s32 *b);
Unk020f4724B *func_02085324(Unk020f4724B *a, s32 *b);
