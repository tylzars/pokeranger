#pragma once

#include "types.h"
#include "main/code_02007bc4.h"
#include "main/code_02013eb4.h"
#include "main/code_02002970.h"

struct Unk0201233cE {
    UnkStruct_02002970 mUnk_00[2];
};

extern u8 data_020e4e20[];
extern u8 data_020e4fc4[];
extern u8 data_020e4fdc[];
extern u8 data_020e5004[];
extern u8 data_020e48a8[];
extern u8 data_020e5070[];

struct Unk0201233cB {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
};

struct Unk0201233cA {
    /* 0x00 */ u8 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ Unk0201233cB mUnk_0c;
    /* 0x14 */ u8 mUnk_14;
    /* 0x15 */ u8 mUnk_15;
    /* 0x18 */ Vec3 mUnk_18;
    /* 0x24 */ Vec3 mUnk_24;
    /* 0x30 */ Vec3 mUnk_30;
    /* 0x3c */ Unk0201233cB mUnk_3c;
    /* 0x44 */ s32 mUnk_44;
};

s32 func_0201233c(UnkStruct_02007bc4 *a);
void func_02012574(UnkStruct_02007bc4 *a);
void func_02012630(UnkStruct_02007bc4 *a, s32 b);
void func_020126c0(UnkStruct_02007bc4 *a);
void func_0201276c(UnkStruct_02007bc4 *a, s32 b);
void func_020127d0(UnkStruct_02007bc4 *a, s32 b);
s32 func_02012810(UnkStruct_02007bc4 *a, s32 b);
void func_02012a88(UnkStruct_02007bc4 *a, Vec3 *b);
s32 func_02012ac0(UnkStruct_02007bc4 *a);
void func_02012b58(UnkStruct_02007bc4 *a, s32 b);
s32 func_02012b9c(UnkStruct_02007bc4 *a);
void func_02012c44(UnkStruct_02007bc4 *a);
Unk02003260A *func_02012c6c(Unk02003260A *a);
Unk02003260A *func_02012db0(Unk02003260A *a);
void func_02012c50(UnkStruct_02007bc4 *a);
s32 func_02013f80(UnkStruct_02007bc4 *a);
