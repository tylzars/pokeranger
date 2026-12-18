#pragma once

#include "types.h"
#include "main/code_0205f2c4.h"
#include "main/code_020b63a0.h"

class Unk020519ccC;

struct Unk020613ccB {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ u8 *mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
};

struct Unk020e7c0c {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
};

extern Unk020e7c0c data_020e7c0c[];
extern u8 data_020e7cf0[];
extern u8 data_020e7d04[];
extern u8 data_020e7d0c[];
extern u8 data_020e7d14[];
extern u8 data_020e7d1c[];

void func_020613cc(UnkStruct_020519cc *a, Unk020b63a0 *b, u32 c, s32 d, s32 e, s32 f, s32 g);
void func_0206159c(Unk0205f2c4C *a);
void func_02061604(Unk0205f2c4C *a);
void func_02061694(Unk0205f2c4C *a, s32 b);
void func_020616b0(Unk0205f2c4C *a, s32 b);
Unk0205f2c4C *func_020616d4(Unk0205f2c4C *a);
Unk0205f2c4C *func_020616e4(Unk0205f2c4C *a, UnkStruct_020519cc *b);
Unk0205f2c4D *func_02061700(Unk0205f2c4D *a, UnkStruct_020519cc *b);
void func_02061718(Unk0205f2c4D *a);
void func_02061b08(Unk0205f2c4D *a);
void func_02061b0c(Unk0205f2c4D *a);
Unk0205f2c4D *func_02061b74(Unk0205f2c4D *a);
Unk0205f2c4E *func_02061b88(Unk0205f2c4E *a);
Unk0205f2c4E *func_02061b9c(Unk0205f2c4E *a, UnkStruct_020519cc *b, s32 c, s32 d, s32 e);
Unk0205f2c4D *func_02061be8(Unk0205f2c4D *a, UnkStruct_020519cc *b, s32 c, s32 d, s32 e);
void func_02061c34(Unk0205f2c4B *a);
void func_02061e9c(Unk0205f2c4B *a);
void func_02061eec(Unk0205f2c4B *a);
Unk0205f2c4B *func_02061ef0(Unk0205f2c4B *a);
Unk0205f2c4B *func_02061f08(Unk0205f2c4B *a, UnkStruct_020519cc *b);
void func_02061f70(Unk020519ccC *a, Unk020b63a0 *b, u8 *c, s32 d);
void func_02062064(Unk020519ccC *a);
u8 *func_020620d0(Unk020519ccC *a, u8 *b, u32 c);
