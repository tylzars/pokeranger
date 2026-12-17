#pragma once

#include "types.h"
#include "main/code_0201d69c.h"
#include "main/code_020346f0.h"
#include "main/code_0202c330.h"
#include "main/code_0208fc40.h"
#include "main/code_020b6714.h"
#include "main/code_02096248.h"
#include "main/code_020295fc.h"
#include "main/code_0208e818.h"
#include "main/code_02029f5c.h"
#include "main/code_0208e6f4.h"
#include "main/code_0208fbf8.h"

class UnkStruct_02074ad4;
struct UnkStruct_02074ad4G;

struct UnkStruct_02074ad4B {
    /* 00 */ void **mUnk_00;
    /* 04 */ u8 mUnk_04[0x14];
};

struct UnkStruct_02074ad4E {
    /* 00 */ u8 mUnk_00[0x2d];
    /* 2d */ u8 mUnk_2d;
};

struct UnkStruct_02074ad4G {
    /* 00 */ void (**mUnk_00)(UnkStruct_02074ad4G *);
    /* 04 */ u8 pad_04[0x11];
    /* 15 */ u8 mUnk_15;
    /* 16 */ u8 mUnk_16[2];
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19[0x1b];
};

struct Unk02001af4 {
    /* 0x0 */ u8 mUnk_00;
    /* 0x1 */ u8 mUnk_01;
    /* 0x2 */ u16 mUnk_02;
    /* 0x4 */ u16 mUnk_04;
    /* 0x6 */ u16 mUnk_06;
    /* 0x8 */ u16 mUnk_08;
    /* 0xa */ u16 mUnk_0a;
    /* 0xc */ u16 mUnk_0c;
    /* 0xe */ u8 pad_0e[0x2];
    /* 0x10 */ s32 mUnk_10;
    /* 0x14 */ Unk020346f0D mUnk_14;
};

struct UnkStruct_020f1878 {
    /* 00 */ Unk02001af4 mUnk_00;
    /* 1c */ Unk02001af4 mUnk_1c;
    /* 38 */ Unk02001af4 mUnk_38;
    /* 54 */ Unk02001af4 mUnk_54;
    /* 70 */ Unk02001af4 mUnk_70[1];
    /* 8c */ Unk02001af4 mUnk_8c;
    /* a8 */ s32 mUnk_a8;
    /* ac */ s32 mUnk_ac;
    /* b0 */ u8 mUnk_b0;
    /* b1 */ u8 mUnk_b1;
    /* b2 */ u16 mUnk_b2[3];
    /* b8 */ void *mUnk_b8;
    /* bc */ void *mUnk_bc;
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
    /* 0020 */ u8 mUnk_20[0x12];
    /* 0032 */ u8 mUnk_32;
    /* 0033 */ u8 mUnk_33;
    /* 0034 */ u8 pad_34[2];
    /* 0036 */ u8 mUnk_36;
    /* 0037 */ u8 mUnk_37[0xaf1];
    /* 0b28 */ u32 mUnk_b28;
    /* 0b2c */ u8 mUnk_b2c[0x7fc];
    /* 1328 */ void *mUnk_1328;
    /* 132c */ Unk0202ba08 mUnk_132c;
    /* 1354 */ u8 mUnk_1354[0xe4];
    /* 1438 */ u32 mUnk_1438;
    /* 143c */ u32 mUnk_143c;
    /* 1440 */ Unk020295fc *mUnk_1440;
    /* 1444 */ Unk020295fc *mUnk_1444[5];
    /* 1458 */ Unk020295fc *mUnk_1458[3];
    /* 1464 */ Unk020295fc *mUnk_1464[7];
    /* 1480 */ Unk020295fc *mUnk_1480[4];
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

    /* 4524 */ u32 mUnk_4524;
    /* 4528 */ u8 pad_4528[0x2fc];
    /* 4824 */ u32 mUnk_4824;
    /* 4828 */ u8 pad_4828[0xfc];
    /* 4924 */ u32 mUnk_4924;
    /* 4928 */ u8 pad_4928[0x25fc];
    /* 6f24 */ Unk02096248 mUnk_6f24;
    /* 6f48 */ u8 mUnk_6f48[0x1800];
    /* 8748 */ void *mUnk_8748;
    /* 874c */ void *mUnk_874c;
    /* 8750 */ Unk0202c330 mUnk_8750;
    /* 8778 */ Unk0202c330 mUnk_8778;
    /* 87a0 */ UnkStruct_0208e818 mUnk_87a0;
    /* 95f8 */ UnkStruct_0208fbf8 mUnk_95f8;
    /* a2c0 */ void *mUnk_a2c0;
    /* a2c4 */ void *mUnk_a2c4;
    /* a2c8 */ Unk0208fc40 *mUnk_a2c8;
    /* a2cc */ Unk0208fc40 *mUnk_a2cc[4];
    /* a2dc */ UnkStruct_02074ad4G mUnk_a2dc;
    /* a310 */ u16 mUnk_a310;
    /* a312 */ u8 mUnk_a312;
    /* a313 */ u8 mUnk_a313;
    /* a314 */ u8 mUnk_a314;
    /* a315 */ u8 mUnk_a315;
};

extern UnkStruct_020f1878 *data_020f1878;
extern Unk020b6714 *data_020f5008;
extern u8 data_020ea48c[];
extern s32 data_020eaa10[];

int func_02020278(void *a);
int func_0202025c(void *a);
void func_0208cca4(void *a, int b, int c, int d, int e);
void func_0208cc78(UnkStruct_02074ad4 *a, int b);
void func_0208a04c(UnkStruct_02074ad4 *a);
void func_0208dc20(void *a, int b, int c);
void func_02073e00(UnkStruct_02074ad4 *a, int b);
void func_02073e3c(UnkStruct_02074ad4 *a);
void func_0208e020(void *a, int b);
s32 func_02029ef4(void *a);
void func_0208e468(void *a, s16 b, s16 c, int d, int e);
void func_0208df44(void *a, int b, int c, int d, int e, int f);
void func_0208e19c(void *a);
void func_020b20cc(void *a);
void func_020b20b0(void *a);
void func_0201d5a8(UnkStruct_0201d69c &a);
void func_0208da60(void *a);
void func_0208daa8(void *a, int b);
void func_0208fffc(void *a);
void func_0208a028(UnkStruct_02074ad4 *a);
void func_020899f4(UnkStruct_02074ad4 *a);
void func_0208e818(void *a, int b);
void func_02029f10(void *a, int b, int c);
void func_0202a148(void *a, int b);
