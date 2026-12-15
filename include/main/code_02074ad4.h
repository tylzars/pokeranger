#pragma once

#include "types.h"
#include "main/code_020346f0.h"
#include "main/code_0202c330.h"

class UnkStruct_02074ad4;

struct UnkStruct_02074ad4B {
    /* 00 */ void **mUnk_00;
    /* 04 */ u8 mUnk_04[0x14];
};

class UnkStruct_0201d69c {
public:
    UnkStruct_0201d69c();
    virtual ~UnkStruct_0201d69c();
    /* 451c */ u8 mUnk_451c[0x2a08];
};

struct UnkStruct_02074ad4C {
    /* 0000 */ u8 mUnk_0000[0xe00];
    /* 0e00 */ u8 mUnk_0e00[0x4c];
    /* 0e4c */ s32 mUnk_0e4c;
    /* 0e50 */ u16 mUnk_0e50;
    /* 0e52 */ u16 mUnk_0e52;
    /* 0e54 */ u16 mUnk_0e54;
    /* 0e56 */ u16 mUnk_0e56;
};

struct UnkStruct_02074ad4D {
    /* 0000 */ u8 mUnk_0000[0xc24];
    /* 0c24 */ u8 mUnk_0c24[0x6c];
    /* 0c90 */ s32 mUnk_0c90;
    /* 0c94 */ s32 mUnk_0c94;
    /* 0c98 */ s32 mUnk_0c98;
    /* 0c9c */ u8 mUnk_0c9c;
    /* 0c9d */ u8 mUnk_0c9d[3];
    /* 0ca0 */ s32 mUnk_0ca0;
    /* 0ca4 */ s32 mUnk_0ca4;
    /* 0ca8 */ u16 mUnk_0ca8;
    /* 0caa */ u16 mUnk_0caa;
    /* 0cac */ s32 mUnk_0cac;
    /* 0cb0 */ s32 mUnk_0cb0;
    /* 0cb4 */ s32 mUnk_0cb4;
    /* 0cb8 */ u16 mUnk_0cb8;
    /* 0cba */ u16 mUnk_0cba;
    /* 0cbc */ u16 mUnk_0cbc;
    /* 0cbe */ u16 mUnk_0cbe;
    /* 0cc0 */ u8 mUnk_0cc0;
    /* 0cc1 */ u8 mUnk_0cc1;
    /* 0cc2 */ u8 mUnk_0cc2[2];
    /* 0cc4 */ s32 mUnk_0cc4;
};

struct UnkStruct_02074ad4E {
    /* 00 */ u8 mUnk_00[0x2d];
    /* 2d */ u8 mUnk_2d;
};

struct UnkStruct_02074ad4F {
    /* 00 */ u8 mUnk_00[0x64];
    /* 64 */ signed char mUnk_64;
    /* 65 */ u8 mUnk_65[0x16];
    /* 7b */ u8 mUnk_7b;
    /* 7c */ u8 mUnk_7c;
};

struct UnkStruct_02074ad4G {
    /* 00 */ u8 mUnk_00[0x15];
    /* 15 */ u8 mUnk_15;
    /* 16 */ u8 mUnk_16[2];
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19[0x1b];
};

struct UnkStruct_020f1878 {
    /* 00 */ u8 mUnk_00[0x1c];
    /* 1c */ u8 mUnk_1c[2];
    /* 1e */ u16 mUnk_1e;
    /* 20 */ u16 mUnk_20;
};

class UnkStruct_020f18c8B {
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
    virtual void vfunc_24();
    virtual u32 vfunc_25(int a);
    virtual void vfunc_26();
    virtual u32 vfunc_27(int a);
    virtual u32 vfunc_28(int a);
    virtual void vfunc_29(int a, int b);
};

class UnkStruct_0208a3b0 {
public:
    UnkStruct_0208a3b0();
    virtual ~UnkStruct_0208a3b0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual int vfunc_5();

    /* 0004 */ UnkStruct_02074ad4B mUnk_04;
    /* 001c */ u16 mUnk_1c;
    /* 001e */ s16 mUnk_1e;
    /* 0020 */ u8 mUnk_20[0x16];
    /* 0036 */ u8 mUnk_36;
    /* 0037 */ u8 mUnk_37[0x140d];
    /* 1444 */ UnkStruct_02074ad4E *mUnk_1444[5];
    /* 1458 */ UnkStruct_02074ad4E *mUnk_1458[3];
    /* 1464 */ void *mUnk_1464[7];
    /* 1480 */ void *mUnk_1480[4];
    /* 1490 */ u32 mUnk_1490;
    /* 1494 */ u32 mUnk_1494;
    /* 1498 */ u32 mUnk_1498;
    /* 149c */ s32 mUnk_149c;
    /* 14a0 */ u8 mUnk_14a0[0x3078];
};

class UnkStruct_02074ad4 : public UnkStruct_0208a3b0, public UnkStruct_0201d69c {
public:
    UnkStruct_02074ad4();
    virtual ~UnkStruct_02074ad4();

    int func_02074ad4(int a, int b);
    int func_02074b44();
    void func_02074b64();
    int func_02074b84();
    void func_020753f0();
    void func_0207548c();
    void func_02075528();

    /* 6f24 */ u8 mUnk_6f24[0x1824];
    /* 8748 */ void *mUnk_8748;
    /* 874c */ void *mUnk_874c;
    /* 8750 */ Unk0202c330 mUnk_8750;
    /* 8778 */ Unk0202c330 mUnk_8778;
    /* 87a0 */ UnkStruct_02074ad4C mUnk_87a0;
    /* 95f8 */ UnkStruct_02074ad4D mUnk_95f8;
    /* a2c0 */ void *mUnk_a2c0;
    /* a2c4 */ void *mUnk_a2c4;
    /* a2c8 */ UnkStruct_02074ad4F *mUnk_a2c8;
    /* a2cc */ UnkStruct_02074ad4F *mUnk_a2cc[4];
    /* a2dc */ UnkStruct_02074ad4G mUnk_a2dc;
    /* a310 */ u16 mUnk_a310;
    /* a312 */ u8 mUnk_a312;
    /* a313 */ u8 mUnk_a313;
    /* a314 */ u8 mUnk_a314;
    /* a315 */ u8 mUnk_a315;
};

extern UnkStruct_020f1878 *data_020f1878;
extern void *data_020f5008;
extern u8 data_020ea48c[];
extern s32 data_020eaa10[];

u32 func_02001af4(void *a);
int func_0208fd3c(void *a, int b, int c);
int func_02020278(UnkStruct_02074ad4 *a);
int func_0202025c(UnkStruct_02074ad4 *a);
void func_0208cca4(UnkStruct_02074ad4 *a, int b, int c, int d, int e);
void func_0208cc78(UnkStruct_02074ad4 *a, int b);
void func_0208e6f4(void *a);
void func_0208a04c(UnkStruct_02074ad4 *a);
void func_020745ec(UnkStruct_02074ad4 *a);
void func_020746f8(UnkStruct_02074ad4 *a);
void func_0208dc20(void *a, int b, int c);
void func_02073eb8(UnkStruct_02074ad4 *a, int b, signed char c);
void func_02073e00(UnkStruct_02074ad4 *a, int b);
void func_02073e3c(UnkStruct_02074ad4 *a);
void func_0208e020(void *a, int b);
s32 func_02029ef4(void *a);
void func_0208e140(void *a, s32 b, int c);
void func_0208e468(void *a, s16 b, s16 c, int d, int e);
void func_0208df44(void *a, int b, int c, int d, int e, int f);
void func_0208e19c(void *a);
void func_020b20cc(void *a);
void func_020b20b0(void *a);
void func_0201d5a8(UnkStruct_0201d69c &a);
void func_0201d5e0(UnkStruct_0201d69c &a, int b);
void func_020b6714(void *a, int b, int c);
void func_0208da60(void *a);
void func_0208daa8(void *a, int b);
void func_0208fbf8(void *a);
void func_0208fffc(void *a);
void func_0202a2b8(void *a);
void func_0202a830(void *a, int b);
void func_0202c23c(void *a);
void func_02096640(void *a);
void func_02096654(void *a);
void func_0208a028(UnkStruct_02074ad4 *a);
void func_020899f4(UnkStruct_02074ad4 *a);
void func_0208e818(void *a, int b);
void func_02029f10(void *a, int b, int c);
void func_02029f5c(void *a, int b);
void func_0202a148(void *a, int b);
