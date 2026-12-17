#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020878ac.h"
#include "main/code_0202c330.h"
#include "main/code_02096248.h"

struct Unk02077980B {
    /* 00 */ s32 mUnk_00[9];
};

struct Unk02077694C {
    /* 0000 */ u8 pad_0000[0x1344];
    /* 1344 */ Unk02096248 mUnk_1344;
    /* 1368 */ u8 pad_1368[0x824 - sizeof(Unk02096248)];
    /* 1b68 */ u8 mUnk_1b68[0x800];
    /* 2368 */ u8 mUnk_2368[0x1000];
    /* 3368 */ u8 mUnk_3368[0x800];
    /* 3b68 */ void *mUnk_3b68;
    /* 3b6c */ void *mUnk_3b6c;
    /* 3b70 */ void *mUnk_3b70;
    /* 3b74 */ void *mUnk_3b74;
    /* 3b78 */ Unk0202c330 mUnk_3b78;
    /* 3ba0 */ Unk0202c330 mUnk_3ba0;
    /* 3bc8 */ Unk0202c330 mUnk_3bc8;
    /* 3bf0 */ Unk0202c330 mUnk_3bf0;
    /* 3c18 */ void *mUnk_3c18;
    /* 3c1c */ void *mUnk_3c1c;
    /* 3c20 */ void *mUnk_3c20;
    /* 3c24 */ Unk0202ba08B *mUnk_3c24;
    /* 3c28 */ void *mUnk_3c28;
    /* 3c2c */ u8 **mUnk_3c2c;
    /* 3c30 */ void *mUnk_3c30;
    /* 3c34 */ UnkStruct_02078580 mUnk_3c34;
    /* 3c5c */ UnkStruct_02078384 mUnk_3c5c;
    /* 3c94 */ UnkStruct_020780b4 mUnk_3c94;
    /* 3cc4 */ u16 mUnk_3cc4;
    /* 3cc6 */ u8 mUnk_3cc6;
    /* 3cc7 */ u8 mUnk_3cc7;
    /* 3cc8 */ u8 mUnk_3cc8;
    /* 3cc9 */ u8 mUnk_3cc9;
    /* 3cca */ u16 mUnk_3cca;
    /* 3ccc */ u16 mUnk_3ccc;
    /* 3cce */ u16 mUnk_3cce;
    /* 3cd0 */ u16 mUnk_3cd0;
    /* 3cd2 */ u16 mUnk_3cd2;
    /* 3cd4 */ u16 mUnk_3cd4;
    /* 3cd6 */ u16 mUnk_3cd6;
    /* 3cd8 */ UnkStruct_0208eebc mUnk_3cd8;
    /* 3d48 */ UnkStruct_0208eebc mUnk_3d48;
    /* 3db8 */ s32 mUnk_3db8;
    /* 3dbc */ s32 mUnk_3dbc;
    /* 3dc0 */ s32 mUnk_3dc0;
    /* 3dc4 */ u8 mUnk_3dc4;
    /* 3dc5 */ u8 mUnk_3dc5;
};

extern void *data_020e9608[];
extern void *data_020eb7b8[];
extern u8 data_020eb010[];
extern u8 data_020eb02c[];
extern u8 data_020eb040[];
extern u8 data_020eb05c[];
extern u8 data_020eb070[];
extern u8 data_020eb08c[];
extern u8 *data_020e8580;
extern u8 data_020eb0a0[];
extern u8 data_020eb0b8[];
extern u8 data_020eb0d0[];
extern u8 data_020eb0f0[];
extern u8 data_020eb108[];
extern u8 data_020eb120[];
extern u8 data_020eb138[];

void func_02076424(void *a);
void func_02076984(void *a);
void func_0207675c(void *a);
void func_02076adc(void *a);
void func_02076dd0(void *a, u16 b, u16 c, s32 d);
void func_020765e0(void *a, s32 b);
void func_02076508(void *a, s32 b);
Unk020f4724B *func_02077980(Unk020f4724B *a, s32 *b);
