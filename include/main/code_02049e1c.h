#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020346f0.h"
#include "main/code_02074ad4.h"
#include "main/code_02003260.h"

struct Unk0204efa8A;

struct Unk0204ea54A {
    /* 0000 */ u8 pad_0000[0x1010];
    /* 1010 */ s32 mUnk_1010;
    /* 1014 */ u8 pad_1014[0x3d94];
    /* 4da8 */ u8 mUnk_4da8;
};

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
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0x8];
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

class UnkStruct_02049e1c {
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
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual s32 vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26(s32 a);
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual s32 vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52(s32 a);
    virtual void vfunc_53();
    virtual void vfunc_54(s32 a);
    virtual void vfunc_55();
    virtual void vfunc_56(s32 a);
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual s32 vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();

    UnkStruct_02049e1c(Unk0204efa8A *a);
    int func_02049e1c(UnkStruct_020346f0 *a);
    int func_0204ac68();

    /* 0004 */ u8 pad_0004[0x370];
    /* 0374 */ u8 mUnk_0374;
    /* 0375 */ u8 pad_0375[0x1663];
    /* 19d8 */ s32 mUnk_19d8;
    /* 19dc */ u8 pad_19dc[0xc];
    /* 19e8 */ Unk0204ea54A *mUnk_19e8;
    /* 19ec */ Vec3 mUnk_19ec;
    /* 19f8 */ u8 pad_19f8[0xc];
    /* 1a04 */ s32 mUnk_1a04;
    /* 1a08 */ s32 mUnk_1a08;
    /* 1a0c */ s32 mUnk_1a0c;
    /* 1a10 */ u8 pad_1a10[0xc];
    /* 1a1c */ s32 mUnk_1a1c;
    /* 1a20 */ s16 mUnk_1a20;
    /* 1a22 */ u8 pad_1a22[0x9];
    /* 1a2b */ u8 mUnk_1a2b;
    /* 1a2c */ u8 pad_1a2c[0x5];
    /* 1a31 */ u8 mUnk_1a31;
    /* 1a32 */ u8 pad_1a32[0xba];
    /* 1aec */ s32 mUnk_1aec;
    /* 1af0 */ s16 mUnk_1af0;
    /* 1af2 */ s16 mUnk_1af2;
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
    /* 1b18 */ s32 mUnk_1b18;
    /* 1b1c */ s32 mUnk_1b1c;
    /* 1b20 */ s16 mUnk_1b20;
    /* 1b22 */ u8 mUnk_1b22;
    /* 1b23 */ u8 mUnk_1b23;
    /* 1b24 */ s32 mUnk_1b24;
    /* 1b28 */ u8 pad_1b28[0x4];
    /* 1b2c */ u8 mUnk_1b2c;
    /* 1b2d */ u8 mUnk_1b2d;
    /* 1b2e */ u8 mUnk_1b2e;
    /* 1b2f */ u8 mUnk_1b2f;
    /* 1b30 */ s16 mUnk_1b30;
    /* 1b32 */ u8 pad_1b32[0x2];
    /* 1b34 */ s16 mUnk_1b34;
    /* 1b36 */ u8 pad_1b36[0x2];
    /* 1b38 */ u8 mUnk_1b38[0x10];
    /* 1b48 */ Unk02096248B *mUnk_1b48;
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
    /* 1b7a */ u8 pad_1b7a[0x8];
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
    /* 1bb0 */ u8 pad_1bb0[0x4];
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
    /* 1fc0 */ u8 pad_1fc0[0x64];
    /* 2024 */ s32 mUnk_2024;
};
