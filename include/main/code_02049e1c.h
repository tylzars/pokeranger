#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020346f0.h"
#include "main/code_02074ad4.h"
#include "main/code_02003260.h"
#include "main/code_020519cc.h"
#include "main/code_02028da8.h"

struct Unk0204efa8A;

struct Unk02049e1cC {
    /* 00 */ Unk02003260G mUnk_00;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 pad_0f;
};

struct Unk02049e1cD {
    /* 00 */ Unk02003260G mUnk_00;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
};

struct Unk02049e1cG {
    /* 00 */ UnkStruct_020346f0 *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

struct Unk02049e1cB {
    /* 00 */ UnkStruct_020346f0 *mUnk_00;
    /* 04 */ Vec3 mUnk_04;
    /* 10 */ s16 mUnk_10;
    /* 12 */ u8 mUnk_12;
    /* 13 */ u8 pad_13[0x1];
    /* 14 */ s32 mUnk_14;
};

class Unk02049e1cE {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2(s32 a);
};

class Unk02049e1cF {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual void vfunc_5();
    virtual void vfunc_6();
    virtual void vfunc_7();
    virtual void vfunc_8();
    virtual void vfunc_9();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual s32 vfunc_12();
};

class UnkStruct_02049e1c : public UnkStruct_020519cc {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    UnkStruct_02049e1c(Unk0204efa8A *a);
    virtual ~UnkStruct_02049e1c();
    virtual Unk020346f0C *vfunc_10();
    virtual void vfunc_70(s32 a);
    virtual void vfunc_72(s32 a);
    virtual void vfunc_73();
    virtual s32 vfunc_74();
    virtual s32 vfunc_75();
    virtual void vfunc_19(s32 a);
    virtual void vfunc_20();
    virtual void vfunc_18(u8 a);
    virtual void vfunc_33();
    virtual void vfunc_34(s32 a);
    virtual void vfunc_35();
    virtual s32 vfunc_36();
    virtual void vfunc_43(Unk0204efa8A *a);
    virtual void vfunc_44();
    virtual void vfunc_46(s32 a);
    virtual void vfunc_49(u8 a);
    virtual void vfunc_50(Unk02003260A *a);
    virtual void vfunc_51();
    virtual void vfunc_52(s32 a);
    virtual void vfunc_54(s32 a);
    virtual void vfunc_56(s32 a);
    virtual s32 vfunc_58();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62(UnkStruct_020346f0 *a);
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual s32 vfunc_66();
    virtual void vfunc_67(s16 a);
    virtual s32 vfunc_68();
    virtual s32 vfunc_80(void **a);
    virtual s32 vfunc_81(UnkStruct_020346f0 *a);
    virtual s32 vfunc_3();
    virtual void vfunc_6();
    virtual void vfunc_7(UnkStruct_02053f40 *a);
    int func_02049e1c(UnkStruct_020346f0 *a);
    int func_0204ac68();
    s32 *func_0204736c();
    s32 func_0204737c();
    void func_02047398(u8 a);
    void func_020473a4(u8 a);
    s32 func_020473b0();
    s32 func_020473d8();
    s32 func_020473e4();
    void func_02047420(s32 a);
    s32 func_02047434();
    void func_02047474(u8 a);
    void func_02047480();
    void func_02047490(s32 a);
    u16 func_020474a8();
    void func_020474b4(u8 a);
    void func_020474c0(u8 a);
    s64 func_020474cc();
    s32 *func_020474e4();
    Unk02003260A *func_020474f4(s32 a);
    void func_02047534(u8 a);
    void func_02047548();
    s32 func_0204755c();
    s32 func_02047574();
    s32 func_0204758c();
    void func_0204d028();
    void func_0204d040();
    int func_0204df44();
    int func_0204df5c();
    int func_0204df84();
    int func_0204dfac();
    int func_0204dff4();
    int func_0204e050();
    int func_0204e858();
    int func_0204e8bc();
    void func_0204e8d4();
    void func_0204e8e0();

    /* 1aec */ s32 mUnk_1aec;
    /* 1af0 */ s16 mUnk_1af0;
    /* 1af2 */ u16 mUnk_1af2;
    /* 1af4 */ s32 mUnk_1af4;
    /* 1af8 */ u8 mUnk_1af8;
    /* 1af9 */ u8 mUnk_1af9;
    /* 1afa */ u8 mUnk_1afa;
    /* 1afb */ u8 mUnk_1afb;
    /* 1afc */ u8 mUnk_1afc;
    /* 1afd */ u8 mUnk_1afd;
    /* 1afe */ u8 mUnk_1afe;
    /* 1aff */ u8 mUnk_1aff;
    /* 1b00 */ u8 mUnk_1b00;
    /* 1b01 */ u8 mUnk_1b01;
    /* 1b02 */ u8 mUnk_1b02;
    /* 1b03 */ u8 mUnk_1b03;
    /* 1b04 */ u8 mUnk_1b04;
    /* 1b05 */ u8 mUnk_1b05;
    /* 1b06 */ u8 mUnk_1b06;
    /* 1b07 */ u8 mUnk_1b07;
    /* 1b08 */ u8 mUnk_1b08;
    /* 1b09 */ u8 mUnk_1b09;
    /* 1b0a */ u8 mUnk_1b0a;
    /* 1b0b */ u8 mUnk_1b0b;
    /* 1b0c */ u8 mUnk_1b0c;
    /* 1b0d */ u8 mUnk_1b0d;
    /* 1b0e */ u8 mUnk_1b0e;
    /* 1b0f */ u8 mUnk_1b0f;
    /* 1b10 */ u8 mUnk_1b10;
    /* 1b11 */ u8 mUnk_1b11;
    /* 1b12 */ u8 mUnk_1b12;
    /* 1b13 */ u8 mUnk_1b13;
    /* 1b14 */ s32 mUnk_1b14;
    /* 1b18 */ u32 mUnk_1b18;
    /* 1b1c */ s32 mUnk_1b1c;
    /* 1b20 */ s16 mUnk_1b20;
    /* 1b22 */ u8 mUnk_1b22;
    /* 1b23 */ u8 mUnk_1b23;
    /* 1b24 */ s32 mUnk_1b24;
    /* 1b28 */ s32 mUnk_1b28;
    /* 1b2c */ u8 mUnk_1b2c;
    /* 1b2d */ u8 mUnk_1b2d;
    /* 1b2e */ u8 mUnk_1b2e;
    /* 1b2f */ u8 mUnk_1b2f;
    /* 1b30 */ u16 mUnk_1b30;
    /* 1b32 */ u16 mUnk_1b32;
    /* 1b34 */ u16 mUnk_1b34;
    /* 1b36 */ u8 pad_1b36[0x2];
    /* 1b38 */ u8 mUnk_1b38[0x10];
    /* 1b48 */ UnkStruct_02028da8 *mUnk_1b48;
    /* 1b4c */ s32 mUnk_1b4c;
    /* 1b50 */ s32 mUnk_1b50;
    /* 1b54 */ s32 mUnk_1b54;
    /* 1b58 */ u8 mUnk_1b58;
    /* 1b59 */ u8 pad_1b59[0x3];
    /* 1b5c */ s32 mUnk_1b5c;
    /* 1b60 */ s32 mUnk_1b60;
    /* 1b64 */ s32 mUnk_1b64;
    /* 1b68 */ s32 mUnk_1b68;
    /* 1b6c */ s32 mUnk_1b6c;
    /* 1b70 */ Unk02049e1cF *mUnk_1b70;
    /* 1b74 */ u8 mUnk_1b74;
    /* 1b75 */ u8 mUnk_1b75;
    /* 1b76 */ u8 mUnk_1b76;
    /* 1b77 */ u8 mUnk_1b77;
    /* 1b78 */ u8 mUnk_1b78;
    /* 1b79 */ u8 mUnk_1b79;
    /* 1b7a */ u8 pad_1b7a[0x6];
    /* 1b80 */ s16 mUnk_1b80;
    /* 1b82 */ s16 mUnk_1b82;
    /* 1b84 */ s16 mUnk_1b84;
    /* 1b86 */ u8 pad_1b86[0x2];
    /* 1b88 */ s32 mUnk_1b88;
    /* 1b8c */ s32 mUnk_1b8c;
    /* 1b90 */ s32 mUnk_1b90;
    /* 1b94 */ s32 mUnk_1b94;
    /* 1b98 */ s32 mUnk_1b98;
    /* 1b9c */ s32 mUnk_1b9c;
    /* 1ba0 */ s16 mUnk_1ba0;
    /* 1ba2 */ s16 mUnk_1ba2;
    /* 1ba4 */ s32 mUnk_1ba4;
    /* 1ba8 */ s32 mUnk_1ba8;
    /* 1bac */ s32 mUnk_1bac;
    /* 1bb0 */ u32 mUnk_1bb0;
    /* 1bb4 */ s32 mUnk_1bb4;
    /* 1bb8 */ s32 mUnk_1bb8;
    /* 1bbc */ s32 mUnk_1bbc;
    /* 1bc0 */ s32 mUnk_1bc0;
    /* 1bc4 */ s32 mUnk_1bc4;
    /* 1bc8 */ Unk02049e1cC mUnk_1bc8[8];
    /* 1c48 */ Unk02049e1cD mUnk_1c48[8];
    /* 1ca8 */ s32 mUnk_1ca8;
    /* 1cac */ u8 pad_1cac[0x4];
    /* 1cb0 */ s16 mUnk_1cb0;
    /* 1cb2 */ u8 pad_1cb2[0x2];
    /* 1cb4 */ s32 mUnk_1cb4;
    /* 1cb8 */ s32 mUnk_1cb8;
    /* 1cbc */ Unk02049e1cB mUnk_1cbc[1];
    /* 1cd4 */ u8 pad_1cd4[0x2e8];
    /* 1fbc */ s32 mUnk_1fbc;
    /* 1fc0 */ Unk02049e1cG mUnk_1fc0[8];
    /* 2020 */ u8 mUnk_2020;
    /* 2021 */ u8 mUnk_2021;
    /* 2022 */ u8 mUnk_2022;
    /* 2023 */ u8 pad_2023;
    /* 2024 */ s32 mUnk_2024;
    /* 2028 */ s32 mUnk_2028;
    /* 202c */ s32 mUnk_202c;
    /* 2030 */ s32 mUnk_2030;
};
