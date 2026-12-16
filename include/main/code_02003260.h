#pragma once

#include "types.h"
#include "fixed_vector_math_4.h"
#include "main/code_020b2bfc.h"
#include "main/code_020b6494.h"
#include "main/code_020dab14.h"
#include "main/code_020dac8c.h"
#include "main/code_020b6480.h"

class Unk02040018E;
struct Unk02002e6cA;

class Unk02003260I {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2(s32 a);
};

class Unk02003260H {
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
    virtual void vfunc_25();
    virtual void vfunc_26();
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
    virtual void vfunc_39();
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
    virtual s32 vfunc_51();
    virtual s32 vfunc_52();
};

struct Unk02003260L {
    /* 0x00 */ u8 mUnk_00[0xa4];
    /* 0xa4 */ u16 mUnk_a4;
    /* 0xa6 */ u16 mUnk_a6;
    /* 0xa8 */ u16 mUnk_a8;
    /* 0xaa */ u16 mUnk_aa;
    /* 0xac */ u16 mUnk_ac;
    /* 0xae */ u16 mUnk_ae;
    /* 0xb0 */ u8 mUnk_b0[0xe];
    /* 0xbe */ u16 mUnk_be;
    /* 0xc0 */ u8 mUnk_c0[4];
    /* 0xc4 */ u16 mUnk_c4;
};

struct Unk02003260C {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0c();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1c();
    virtual void vfunc_20();
    virtual void vfunc_24();
    virtual void vfunc_28();
    virtual void vfunc_2c();
    virtual void vfunc_30();
    virtual s32 vfunc_34(Vec3 *a);
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ u8 pad_0c[0x19e0];
    /* 0x19ec */ Vec3 mUnk_19ec;
    /* 0x19f8 */ Vec3 mUnk_19f8;
};

struct Unk02003260G {
    /* 0x0 */ struct Unk02003260A *mUnk_00;
    /* 0x4 */ u32 mUnk_04;
};

struct Unk02003260A {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual s32 vfunc_08();
    virtual s32 vfunc_0c();
    virtual s32 vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual s32 vfunc_1c();
    virtual void vfunc_20();
    virtual void vfunc_24();
    virtual void vfunc_28();
    virtual void vfunc_2c();
    virtual void vfunc_30();
    virtual void vfunc_34();
    virtual void vfunc_38();
    virtual void vfunc_3c(s32 a);
    virtual void vfunc_40();
    virtual void vfunc_44();
    virtual void vfunc_48();
    virtual void vfunc_4c();
    virtual void vfunc_50();
    virtual void vfunc_54();
    virtual void vfunc_58();
    virtual void vfunc_5c();
    virtual void vfunc_60();
    virtual void vfunc_64();
    virtual void vfunc_68();
    virtual void vfunc_6c();
    virtual void vfunc_70();
    virtual void vfunc_74();
    virtual void vfunc_78();
    virtual void vfunc_7c();
    virtual void vfunc_80();
    virtual void vfunc_84();
    virtual void vfunc_88();
    virtual void vfunc_8c();
    virtual void vfunc_90();
    virtual void vfunc_94();
    virtual void vfunc_98(Vec3 *a, s32 *b);
    virtual void vfunc_9c();
    virtual void vfunc_a0();
    virtual void vfunc_a4();
    virtual void vfunc_a8();
    virtual void vfunc_ac();
    virtual void vfunc_b0();
    virtual void vfunc_b4();
    virtual void vfunc_b8();
    virtual void vfunc_bc();
    virtual void vfunc_c0();
    virtual void vfunc_c4();
    virtual void vfunc_c8();
    virtual void vfunc_cc();
    virtual void vfunc_d0();
    virtual void vfunc_d4();
    virtual void vfunc_d8();
    virtual s32 vfunc_dc();
    virtual void vfunc_e0();
    virtual void vfunc_e4();
    virtual void vfunc_e8();
    virtual void vfunc_ec();
    virtual void vfunc_f0();
    virtual void vfunc_f4();
    virtual void vfunc_f8();
    virtual void vfunc_fc();
    virtual void vfunc_100();
    virtual void vfunc_104();
    virtual void vfunc_108();
    virtual void vfunc_10c();
    virtual void vfunc_110();
    virtual void vfunc_114();
    virtual void vfunc_118();
    virtual void vfunc_11c();
    virtual void vfunc_120();
    virtual void vfunc_124();
    virtual void vfunc_128(Vec3 *a);
    virtual void vfunc_12c();
    virtual Vec3 *vfunc_130();
    /* 0x004 */ u32 mUnk_04;
    /* 0x008 */ u32 mUnk_08;
    /* 0x00c */ u8 mUnk_0c[0x2c];
    /* 0x038 */ u32 mUnk_38;
    /* 0x03c */ u8 mUnk_3c[0x28];
    /* 0x064 */ Unk02003260H *mUnk_64;
    /* 0x068 */ u8 mUnk_68[0x240];
    /* 0x2a8 */ u8 mUnk_2a8[0xf];
    /* 0x2b7 */ u8 mUnk_2b7;
    /* 0x2b8 */ u32 mUnk_2b8;
    /* 0x2bc */ u8 mUnk_2bc[0x3];
    /* 0x2bf */ u8 mUnk_2bf;
    /* 0x2c0 */ u8 mUnk_2c0[0x38];
    /* 0x2f8 */ Unk02040018E *mUnk_2f8;
    /* 0x2fc */ u8 mUnk_2fc;
    /* 0x2fd */ u8 mUnk_2fd[0x47];
    /* 0x344 */ u32 mUnk_344;
    /* 0x348 */ u8 mUnk_348[0x34];
    /* 0x37c */ Unk02003260A *mUnk_37c;
    /* 0x380 */ Unk02003260A *mUnk_380;
    /* 0x384 */ u8 mUnk_384[0x48];
    /* 0x3cc */ s32 mUnk_3cc;
    /* 0x3d0 */ u8 mUnk_3d0[0x20];
    /* 0x3f0 */ u8 mUnk_3f0;
    /* 0x3f1 */ u8 mUnk_3f1[3];
    /* 0x3f4 */ u32 mUnk_3f4;
    /* 0x3f8 */ u8 mUnk_3f8[0x20];
    /* 0x418 */ u32 mUnk_418;
    /* 0x41c */ u8 mUnk_41c[0x48];
    /* 0x464 */ Unk02002e6cA *mUnk_464;
    /* 0x468 */ Unk02003260A *mUnk_468;
    /* 0x46c */ u8 mUnk_46c[0xc];
    /* 0x478 */ u16 mUnk_478;
    /* 0x47a */ u8 mUnk_47a[0x12];
    /* 0x48c */ s32 mUnk_48c;
    /* 0x490 */ u8 mUnk_490[0x78];
    /* 0x508 */ Unk02003260I mUnk_508;
    /* 0x50c */ u8 mUnk_50c[0x4c];
    /* 0x558 */ s16 mUnk_558;
    /* 0x55a */ u8 mUnk_55a[0x96];
    /* 0x5f0 */ s32 mUnk_5f0;
    /* 0x5f4 */ u8 mUnk_5f4[0x1c];
    /* 0x610 */ u16 mUnk_610;
    /* 0x612 */ u8 mUnk_612[0x3];
    /* 0x615 */ u8 mUnk_615;
    /* 0x616 */ u8 mUnk_616;
    /* 0x617 */ u8 mUnk_617;
    /* 0x618 */ u16 mUnk_618;
    /* 0x61a */ u16 mUnk_61a;
    /* 0x61c */ u8 mUnk_61c[0x10];
    /* 0x62c */ Unk02003260L *mUnk_62c;
    /* 0x630 */ u8 mUnk_630[0x2c];
    /* 0x65c */ s32 mUnk_65c;
    /* 0x660 */ u8 mUnk_660[0x4];
    /* 0x664 */ s32 mUnk_664;
    /* 0x668 */ u8 mUnk_668[0x2c];
    /* 0x694 */ u8 mUnk_694;
    /* 0x695 */ u8 mUnk_695[0x13];
    /* 0x6a8 */ s32 mUnk_6a8;
    /* 0x6ac */ u8 mUnk_6ac[0x3c];
    /* 0x6e8 */ s32 mUnk_6e8;
    /* 0x6ec */ u8 mUnk_6ec[0x1c];
    /* 0x708 */ s32 mUnk_708;
    /* 0x70c */ s32 mUnk_70c;
    /* 0x710 */ s32 mUnk_710;
    /* 0x714 */ u8 mUnk_714[0x10];
    /* 0x724 */ s32 mUnk_724;
    /* 0x728 */ s32 mUnk_728;
    /* 0x72c */ s32 mUnk_72c;
    /* 0x730 */ u8 mUnk_730[0x20];
    /* 0x750 */ s32 mUnk_750;
    /* 0x754 */ Unk02003260G mUnk_754;
    /* 0x75c */ u8 mUnk_75c;
    /* 0x75d */ u8 mUnk_75d[0x1c3];
};

struct Unk02003260B {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0c();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual s32 vfunc_18();
    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 mUnk_05[0x6f];
};

struct UnkStruct_02003b30 {
    /* 0x0000 */ const void *mUnk_00;
    /* 0x0004 */ u32 mUnk_04;
    /* 0x0008 */ Unk02003260A *mUnk_08;
    /* 0x000c */ Unk02003260B *mUnk_0c;
    /* 0x0010 */ Unk02003260G *mUnk_10;
    /* 0x0014 */ Unk02003260G *mUnk_14;
    /* 0x0018 */ s32 mUnk_18;
    /* 0x001c */ Unk02003260A *mUnk_1c;
    /* 0x0020 */ Unk02003260A *mUnk_20;
    /* 0x0024 */ s32 mUnk_24;
    /* 0x0028 */ s32 mUnk_28;
    /* 0x002c */ u8 mUnk_2c[4];
    /* 0x0030 */ u8 mUnk_30[0x64];
    /* 0x0094 */ u8 mUnk_94[0x6e88];
};

struct UnkStruct_020f44bc_2;

struct Unk02003260F {
    /* 0x0000 */ u8 mUnk_00[0x4];
    /* 0x0004 */ Unk020b2bfc mUnk_04;
    /* 0x000c */ u8 pad_0c[0x6f10];
    /* 0x6f1c */ Unk02003260C *mUnk_6f1c[4];
    /* 0x6f2c */ UnkStruct_020f44bc_2 *mUnk_6f2c;
};

struct Unk02003260E {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u16 mUnk_02;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u16 mUnk_0a;
};

struct Unk02003260D {
    /* 0x00 */ s16 mUnk_00;
    /* 0x02 */ u8 mUnk_02[2];
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ Unk02003260E mUnk_0c;
    /* 0x18 */ Vec3 mUnk_18;
    /* 0x24 */ s32 mUnk_24;
    /* 0x28 */ u16 mUnk_28;
    /* 0x2a */ s16 mUnk_2a;
    /* 0x2c */ s32 mUnk_2c;
    /* 0x30 */ Unk02003260E mUnk_30;
};

extern UnkStruct_02003b30 *data_020f1884;
extern u16 data_020f1880;
extern Unk02003260F *data_020f44bc;
extern Unk02003260A *data_020f18b8;
extern u8 data_020e42d0[];
extern u8 data_020e4554[];
extern u8 data_020e45c4[];
extern u8 data_020e4768[];
extern u8 data_020e4780[];
extern u8 data_020e47a8[];
extern u8 data_020e48a8[];
extern u16 data_020dc6ac[][4];

s32 func_02003260(UnkStruct_02003b30 *a, u32 b, Vec3 *c, s32 d);
s32 func_0200345c(UnkStruct_02003b30 *a, u32 b);
s32 func_02003568(UnkStruct_02003b30 *a, u32 b);
s32 func_02003674(UnkStruct_02003b30 *a, u32 b, Vec3 *c);
Unk02003260A *func_02003758(UnkStruct_02003b30 *a, s32 b);
s32 func_02003810(UnkStruct_02003b30 *a, s32 b);
Unk02003260B *func_02003878(UnkStruct_02003b30 *a);
u8 func_020038ac(Unk02003260B *a);
Unk02003260A *func_020038b0(UnkStruct_02003b30 *a);
void func_020038c8(UnkStruct_02003b30 *a, u8 *b, s32 c);
void func_020039e0(UnkStruct_02003b30 *a, Unk02003260A *b);
void func_02003a20(UnkStruct_02003b30 *a, Unk02003260A *b);
void func_02003a4c(UnkStruct_02003b30 *a, Unk02003260A *b);
void func_02003a78(void *a);
UnkStruct_02003b30 *func_02003a7c(UnkStruct_02003b30 *a);
UnkStruct_02003b30 *func_02003ad8(UnkStruct_02003b30 *a);
UnkStruct_02003b30 *func_02003b30(UnkStruct_02003b30 *a, u32 b);
void func_02003c88(Unk02003260B *a);
void func_02003ca0(u32 *a);
Unk02003260A *func_02003ca8(Unk02003260A *a);
s32 func_02003ce0(Unk02003260A *a);
s32 func_02003d00(void);
s32 func_02003d04(Unk02003260A *a, u32 b, s32 c);
void func_02003d4c(Unk02003260A *a, s32 b);
s32 func_02003d78(Unk02003260A *a);
s32 func_02003e48(Unk02003260A *a);

// callees without a header yet
s32 func_02007818(void *a);
s32 func_020077fc(Unk02003260G *a);
u32 func_020077e0(Unk02003260G *a);
u32 func_020077ec(Unk02003260G *a);
Vec3 *func_020077c8(Unk02003260G *a);
void func_02007830(Unk02003260G *a, Unk02003260A *b);
Vec3 *func_020b141c(Vec3 *a, Vec3 *b);
void func_020b20b0(void *a);
void func_020b20cc(void *a);
void *func_020b20e8(u32 a);
Unk02003260A *func_02012ef4(Unk02003260A *a, Unk02003260D *b, Unk02003260C *c);
u32 func_0204ff5c(Unk02003260C *a, u32 b);
void func_020058f0(Unk02003260A *a, u32 b);
void func_0200568c(Unk02003260A *a);
Vec3 func_02053e88(u8 *a);
void func_020025a0(UnkStruct_02003b30 *a);
void func_02007590(void *a, u32 b, u32 c);
