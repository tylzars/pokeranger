#pragma once

#include "types.h"
#include "main/code_0205f738.h"
#include "main/code_0205f2c4.h"
#include "main/code_020b63a0.h"

class Unk020519ccC;
class UnkStruct_020519cc;

struct Unk0205f778B {
    /* 00 */ u8 pad_00[0x11];
    /* 11 */ u8 mUnk_11;
    /* 12 */ u16 mUnk_12;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
};

struct Unk0205f778C {
    /* 00 */ UnkStruct_020519cc *mUnk_00;
    /* 04 */ Unk020b63a0 mUnk_04;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19;
    /* 1a */ s16 mUnk_1a;
    /* 1c */ s16 mUnk_1c;
    /* 1e */ u16 mUnk_1e;
    /* 20 */ u16 mUnk_20;
    /* 22 */ u8 pad_22[0x2];
};

struct Unk0205f778D {
    /* 00 */ UnkStruct_020519cc *mUnk_00;
    /* 04 */ Unk020b63a0 mUnk_04;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
};

extern u8 data_020e7c6c[];
extern u8 data_020e7c7c[];

// Declared here until the code that defines them is added.
void func_02061f70(Unk020519ccC *a, Unk020b63a0 *b, u8 *c, s32 d);
void func_02060a44(Unk0205f2c4F *a, s32 b);
void func_02060a60(Unk0205f2c4F *a, s32 b);
void func_02061694(Unk0205f2c4C *a, s32 b);
void func_020616b0(Unk0205f2c4C *a, s32 b);
void func_02061ef0(Unk0205f2c4B *a);
void func_02061f08(Unk0205f2c4B *a, UnkStruct_020519cc *b);
void func_020616d4(Unk0205f2c4C *a);
void func_020616e4(Unk0205f2c4C *a, UnkStruct_020519cc *b);
void func_02061b88(Unk0205f2c4E *a);
void func_02061b9c(Unk0205f2c4E *a, UnkStruct_020519cc *b, s32 c, s32 d, s32 e);
void func_02061b74(Unk0205f2c4D *a);
void func_02061700(Unk0205f2c4D *a, UnkStruct_020519cc *b);
void func_0206136c(Unk02061324 *a);
void func_0206137c(Unk02061324 *a, UnkStruct_020519cc *b);
void func_02060a7c(Unk0205f2c4F *a);
void func_02060a94(Unk0205f2c4F *a, UnkStruct_020519cc *b);
void func_020605a8(Unk0205f2c4G *a);
void func_020605b8(Unk0205f2c4G *a, UnkStruct_020519cc *b);
void func_02060c34(Unk0205f2c4H *a);
void func_02060c48(Unk0205f2c4H *a, UnkStruct_020519cc *b, s32 c);
void func_02060290(Unk0205f778B *a);
void func_020602a0(Unk0205f778B *a, UnkStruct_020519cc *b);

void func_0205f778(Unk0205f738 *a, s32 b, s32 c);
void func_0205f9e0(Unk0205f778C *a);
void func_0205f9e8(Unk0205f778C *a);
void func_0205fb54(Unk0205f778C *a);
void func_0205fb94(Unk0205f778C *a);
Unk0205f778C *func_0205fbb4(Unk0205f778C *a);
Unk0205f778C *func_0205fbc4(Unk0205f778C *a, UnkStruct_020519cc *b);
void func_0205fbe8(Unk0205f778D *a);
void func_0205fbf4(Unk0205f778D *a);
void func_0205fbfc(Unk0205f778D *a);
void func_0205fc04(Unk0205f778D *a);
void func_0205fe94(Unk0205f778D *a);
void func_0205fed4(Unk0205f778D *a);
Unk0205f778D *func_0205fee8(Unk0205f778D *a);
Unk0205f778D *func_0205fef8(Unk0205f778D *a, UnkStruct_020519cc *b);
s32 func_0205ff18(Unk0205f778B *a);
void func_0205ff30(Unk0205f778B *a);
