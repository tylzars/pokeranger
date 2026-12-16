#pragma once

#include "types.h"
#include "main/code_02017a30.h"
#include "main/unk_types.h"
#include "main/code_0201a5c8.h"
#include "main/code_020346f0.h"
#include "main/code_02018000.h"
#include "main/code_020147d4.h"
#include "main/code_02017a30.h"

struct Unk0201802cA {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ s32 mUnk_10;
    /* 0x14 */ s32 mUnk_14;
    /* 0x18 */ u8 mUnk_18;
    /* 0x1c */ s32 mUnk_1c;
    /* 0x20 */ s32 mUnk_20;
    /* 0x24 */ s32 mUnk_24;
    /* 0x28 */ s32 mUnk_28;
};

struct Unk0201800cB {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ Unk02017450B mUnk_10;
    /* 0x1c */ s32 mUnk_1c;
    /* 0x20 */ s32 mUnk_20;
    /* 0x24 */ s32 mUnk_24;
    /* 0x28 */ s16 mUnk_28;
    /* 0x2a */ s16 mUnk_2a;
    /* 0x2c */ s16 mUnk_2c;
    /* 0x2e */ u8 mUnk_2e;
    /* 0x30 */ s32 mUnk_30;
    /* 0x34 */ u8 mUnk_34;
    /* 0x35 */ u8 mUnk_35;
    /* 0x36 */ s16 mUnk_36;
    /* 0x38 */ s16 mUnk_38;
    /* 0x3a */ u16 mUnk_3a;
    /* 0x3c */ s32 mUnk_3c;
};

struct Unk0201800cC {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x02 */ u8 pad_02[0x2];
    /* 0x04 */ s16 mUnk_04;
    /* 0x06 */ u8 pad_06[0x2];
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ Unk020175a8B mUnk_10;
    /* 0x1c */ Unk02017450B mUnk_1c;
    /* 0x28 */ s32 mUnk_28;
    /* 0x2c */ Unk020175a8C mUnk_2c;
    /* 0x34 */ u8 pad_34[0xc];
};

struct Unk0201800cE {
    /* 0x000 */ u8 pad_000[0xec4];
    /* 0xec4 */ u8 mUnk_ec4;
    /* 0xec5 */ u8 pad_ec5;
    /* 0xec6 */ u16 mUnk_ec6;
    /* 0xec8 */ Vec3 mUnk_ec8;
    /* 0xed4 */ Vec3 mUnk_ed4;
    union {
        /* 0xee0 */ Unk0201800cB mUnk_ee0[24];
        /* 0xee0 */ Unk0201800cC mUnk_ee0B[24];
    };
};

struct Unk0201800cD {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 mUnk_05;
};

void func_0201800c(Unk020f18ac *a);
void func_0201802c(u8 *a);
void func_02018058(Unk020f18ac *a);
void func_020180f0(Unk020f18ac *a);
void func_02018188(Unk020f18ac *a);
void func_02018260(Unk02017a30 *a);
void func_02018280(Unk02017a30 *a);
void func_020182c8(Unk02017a30 *a, Unk02014c24 *b);

// Declared here until the code that defines them is added.
void func_0201947c(u8 *a, s32 b);
void func_020186dc(Unk02017a30 *a, s32 b);
void func_0201e754(u8 *a);
void func_0201e590(u8 *a, s32 b);
void func_0201e584(u8 *a, s32 b);
void func_0201e578(u8 *a, s32 b);
void func_0201a1b4(Unk0201a5c8 *a, s32 b, s32 c);
