#pragma once

#include "types.h"

Vec3 func_02047acc(int a, u32 b);

typedef struct Unk020f18b4C {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
} Unk020f18b4C;

void func_02047be0(void *a, s32 b);
void func_02047c34(void *a, s32 b, u32 c);

#include "code_020c7d94.h"
#include "main/code_02048acc.h"
#include "main/code_0200a0d8.h"

class Unk02040018E;
struct Unk020700dc;

class MapSnatch;

inline Unk02048accH::Unk02048accH() {
    u32 t = OS_GetTick() | 1;
    mUnk_00 = t;
    mUnk_04 = t;
}

inline Unk02048accA::Unk02048accA() {
    s32 i;
    for (i = 0; i < 2; i++) {
        mUnk_00[i] = 0;
    }
    data_020f1888 = mUnk_00;
}

inline Unk02048accA::~Unk02048accA() {
    data_020f1888 = 0;
}

struct Unk02048fd0A {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ u32 mUnk_08;
};

extern Unk02048fd0A data_020dd990[];

void func_02047c6c(void *a, s32 b, Unk02040018E *c, s32 d);
void func_02047ce8(void *a, s32 b, s32 c, Unk02040018E *d);
void func_02048ca8(MapSnatch *a);
void func_02048d0c(MapSnatch *a);
void func_02048e28(MapSnatch *a);
void func_02048fa8(MapSnatch *a);
int func_02049090(MapSnatch *a);
int func_020490d8(MapSnatch *a);
int func_020490f4(MapSnatch *a);
s32 func_020510f8(Unk02003260C *a);

class Unk020f4724B {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual s32 vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual s32 vfunc_5();
    virtual s32 vfunc_6();
    virtual s32 vfunc_7();
    virtual void vfunc_8(Unk020700dc *a);
    virtual s32 vfunc_9(s32 a, s32 b);
    virtual void vfunc_10(s32 a);
    virtual void vfunc_11(s32 a);
    virtual void vfunc_12(s32 a);
    virtual void vfunc_13(s32 a);
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16(s32 a);
    virtual void vfunc_17(s32 a, s32 b);
    virtual s32 vfunc_18();
    virtual s32 vfunc_19();
    virtual void vfunc_20(s32 a, s32 b);
    virtual void vfunc_21(s32 a, s32 b);
    virtual void vfunc_22();
};

#include "main/code_020519cc.h"
#include "main/code_020b7ac8.h"

struct Unk020346f0C;
class UnkStruct_02028da8;
class UnkStruct_020346f0;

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

class MapSnatch : public Map {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    MapSnatch(Unk0204efa8A *a);
    virtual ~MapSnatch();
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
    virtual void vfunc_7(ZSortCamera *a);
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
    void func_ov002_020fe204();
    void func_ov002_020fe244();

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
    /* 1b38 */ UnkStruct_020b7ac8 mUnk_1b38;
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

void func_020494d0(MapSnatch *a);
void func_020494e8(MapSnatch *a, s32 b);
void func_02049ba0(MapSnatch *a);
void func_02049bf4(MapSnatch *a);

int func_0204a378(MapSnatch *a, s32 b);
s32 func_0204a7fc(MapSnatch *a);
s32 func_0204a85c(MapSnatch *a);
void func_0204a874(MapSnatch *a);
void func_0204a894(MapSnatch *a, s32 b);

class MapSnatch;

int func_0204ac28(MapSnatch *a);

class MapSnatch;

s32 func_0204ccf4();
int func_0204ccfc(MapSnatch *a);
void func_0204cd5c(MapSnatch *a);
void func_0204cdc8(MapSnatch *a);
int func_0204ce20(MapSnatch *a);
void func_0204ce38(MapSnatch *a);
void func_0204cf80(MapSnatch *a);
void func_0204cff8(MapSnatch *a);
void func_0204d010(MapSnatch *a);
void func_0204d058(MapSnatch *a);
void func_0204d38c();
void func_0204d390();
void func_0204d394(MapSnatch *a);
void func_0204d3f4(MapSnatch *a);
void func_0204d5e0(MapSnatch *a);
void func_0204d618(MapSnatch *a);
void func_0204d690(MapSnatch *a);
void func_0204d6e0(MapSnatch *a);
void func_0204d780(MapSnatch *a);
void func_0204d7cc(MapSnatch *a);
void func_0204d8e0(MapSnatch *a);
void func_0204d968(MapSnatch *a);
void func_0204dab4(MapSnatch *a);
void func_0204dbd8(MapSnatch *a);
void func_0204dd20(MapSnatch *a);
void func_0204dda8(MapSnatch *a);
void func_0204dee8(MapSnatch *a);

struct Unk0204e0a4A {
    /* 00 */ UnkStruct_020346f0 *mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
};

struct Unk0204e0a4B {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u8 mUnk_06;
    /* 07 */ u8 mUnk_07;
};

void func_0204e0a4(MapSnatch *a);

#include "main/code_02027860.h"

struct CaptureLine;

Unk02003260A *func_0204e954(MapSnatch *a, s32 b, Vec3 *c, Unk02003260A *d);
CaptureLine *func_0204ea54(MapSnatch *a);
void func_0204ea7c(MapSnatch *a);
void func_0204ea98(MapSnatch *a, s32 b, s32 c);
void func_0204eac0(MapSnatch *a, s32 b, s32 c);
void func_0204eae8(MapSnatch *a, s32 b, s32 c, s32 d, s32 e);
void func_0204eb14(MapSnatch *a, s32 b, s32 c, s32 d, s32 e);
int func_0204eb40(MapSnatch *a);
void func_0204eb6c(MapSnatch *a);
void func_0204eb94(MapSnatch *a);

// Declared here until the code that defines them is added.

struct Unk0204efa8D {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s16 mUnk_18;
    /* 1a */ s16 mUnk_1a;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d[0x3];
};

struct Unk0204efa8C {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 pad_05;
    /* 06 */ s16 mUnk_06;
};

struct Unk0204efa8E {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s16 mUnk_04;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mUnk_0f;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 pad_11[0x3];
};

struct Unk0204efa8A {
    /* 000 */ s32 mUnk_00;
    /* 004 */ s16 mUnk_04;
    /* 006 */ u8 pad_006[0x2];
    /* 008 */ s32 mUnk_08;
    /* 00c */ u8 mUnk_0c;
    /* 00d */ u8 mUnk_0d;
    /* 00e */ u8 mUnk_0e;
    /* 00f */ u8 mUnk_0f;
    /* 010 */ u8 mUnk_10;
    /* 011 */ u8 pad_011[0x3];
    /* 014 */ u16 mUnk_14;
    /* 016 */ u8 pad_016[0x2];
    /* 018 */ s32 mUnk_18;
    /* 01c */ s32 mUnk_1c;
    /* 020 */ u8 mUnk_20;
    /* 021 */ u8 mUnk_21;
    /* 022 */ u8 mUnk_22;
    /* 023 */ u8 mUnk_23;
    /* 024 */ u8 mUnk_24;
    /* 025 */ u8 mUnk_25;
    /* 026 */ u8 mUnk_26;
    /* 027 */ u8 mUnk_27;
    /* 028 */ u8 mUnk_28;
    /* 029 */ u8 mUnk_29;
    /* 02a */ u8 mUnk_2a;
    /* 02b */ u8 mUnk_2b;
    /* 02c */ u8 mUnk_2c;
    /* 02d */ u8 mUnk_2d;
    /* 02e */ u16 mUnk_2e;
    /* 030 */ u16 mUnk_30;
    /* 032 */ u8 pad_032[0x2];
    /* 034 */ Unk0204efa8D mUnk_34[8];
    /* 134 */ Unk0204efa8C mUnk_134[32];
};

#include "main/code_02003260.h"

Unk0204efa8A func_020479ac(s16 a, Map *b, Vec3 *c);
void func_02047960(MapMgr *a);
s32 func_0204790c(MapMgr *a, s32 b, s32 c);
void func_02047900(MapMgr *a, u8 *b);
Unk02003260C *func_02047814(MapMgr *a, Unk0204efa8A *b, Unk020519ccB *c);
Unk02003260C *func_0204774c(MapMgr *a, Unk0204efa8A *b);
void func_020476d4(MapMgr *a, Unk02003260C *b);
s32 func_0204769c(MapMgr *a, s32 b, Map *c);
