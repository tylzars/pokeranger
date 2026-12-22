#pragma once

#include "types.h"
#include "main/code_0205399c.h"
#include "main/code_02003260.h"
#include "main/code_02065784.h"
#include "main/code_02058848.h"
#include "main/code_0206549c.h"
#include "main/code_020075cc.h"
#include "main/code_0206f078.h"
#include "main/code_0205f2c4.h"
#include "main/code_0205ff3c.h"
#include "main/code_0205f778.h"
#include "main/code_020b7ac8.h"

struct Unk0204efa8A;
struct Unk020655e0B;
struct Unk0206e77c;
class MapBg;
class MapSpecial;

struct Unk02048accH;
class Map;
class UnkStruct_020346f0;
class ZSortCamera;
struct Unk020346f0C;
struct CaptureLine;
struct Unk02059db8E;
struct Unk0205e7f4;

struct Unk020519ccV {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ Vec3 mUnk_08;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u16 mUnk_1a;
    /* 1c */ u32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ u8 mUnk_2c[0x10];
    /* 3c */ Unk02003260E mUnk_3c;
};

struct Unk0205dbd4B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

struct Unk0205dbd4C {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 pad_0a[0x2];
};

struct Unk0205dbd4A {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 pad_03[0x1];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ Unk0205dbd4C mUnk_20[4];
    /* 50 */ s16 mUnk_50;
    /* 52 */ u8 mUnk_52;
    /* 53 */ u8 pad_53[0x1];
    /* 54 */ Unk0205dbd4B mUnk_54[4];
};

struct Unk020519ccB {
    /* 0000 */ u8 pad_0000[0x14e0];
    /* 14e0 */ u8 mUnk_14e0;
    /* 14e1 */ u8 pad_14e1[0x3];
    /* 14e4 */ s32 mUnk_14e4;
    /* 14e8 */ s32 mUnk_14e8;
    /* 14ec */ s32 mUnk_14ec;
    /* 14f0 */ u8 mUnk_14f0;
    /* 14f1 */ u8 pad_14f1[0x3];
    /* 14f4 */ s32 mUnk_14f4;
    /* 14f8 */ s32 mUnk_14f8;
    /* 14fc */ u8 mUnk_14fc;
    /* 14fd */ u8 pad_14fd[0x3];
    /* 1500 */ s32 mUnk_1500;
    /* 1504 */ s32 mUnk_1504;
    /* 1508 */ s32 mUnk_1508;
    /* 150c */ u8 pad_150c[0x93c];
    /* 1e48 */ u8 mUnk_1e48;
    /* 1e49 */ u8 mUnk_1e49;
    /* 1e4a */ u8 pad_1e4a[0x2];
    /* 1e4c */ s32 mUnk_1e4c;
    /* 1e50 */ s32 mUnk_1e50;
    /* 1e54 */ u16 mUnk_1e54;
    /* 1e56 */ u8 pad_1e56[0x2];
    /* 1e58 */ s32 mUnk_1e58;
    /* 1e5c */ u32 mUnk_1e5c;
    /* 1e60 */ Unk020519ccV mUnk_1e60[64];
    /* 3060 */ Unk0205dbd4A mUnk_3060;
};

struct Unk020519ccI {
    /* 00 */ Unk020519ccI *mUnk_00;
    /* 04 */ Unk020519ccI *mUnk_04;
    /* 08 */ u8 pad_08[0xc];
};

struct Unk020519ccJ {
    /* 00 */ u16 mUnk_00;
    /* 02 */ s16 mUnk_02;
};

struct Unk020519ccT {
    /* 00 */ u8 pad_00[0x1c];
};

struct Unk020519ccS {
    /* 00 */ Unk020519ccT *mUnk_00;
    /* 04 */ u8 pad_04[0xc];
    /* 10 */ Unk020519ccT *mUnk_10;
};

struct Unk020519ccM {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 mUnk_0a;
    /* 0b */ u8 mUnk_0b;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ s32 mUnk_10;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u16 mUnk_1a;
};

struct Unk020519ccN {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 *mUnk_04;
};

class Unk020519ccL {
public:
    virtual ~Unk020519ccL();
    virtual void vfunc_2(u8 *a);
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual void vfunc_5();
    virtual void vfunc_6();
    virtual void vfunc_7();
    virtual void vfunc_8();
    virtual s32 vfunc_9(s32 a, s32 b);
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17(s32 a, s32 b);

    /* 04 */ u8 pad_04[0x10];
    /* 14 */ void *mUnk_14;
};

class MapData {
public:
    MapData(s32 a);
    virtual ~MapData();
    Unk020519ccM *func_020568dc(s32 a);

    /* 0004 */ s32 mUnk_04;
    /* 0008 */ s32 mUnk_0008;
    /* 000c */ s32 mUnk_000c;
    /* 0010 */ Unk02003260V mUnk_0010[32];
    /* 0310 */ void *mUnk_0310;
    /* 0314 */ Unk020b4f84 *mUnk_0314;
    /* 0318 */ s32 mUnk_0318;
    /* 031c */ s32 mUnk_031c;
    /* 0320 */ s32 mUnk_0320;
    /* 0324 */ u16 mUnk_0324;
    /* 0326 */ u16 mUnk_0326;
    /* 0328 */ s32 mUnk_0328;
    /* 032c */ u16 mUnk_032c;
    /* 032e */ u8 pad_032e[0x2];
    /* 0330 */ s32 mUnk_0330;
    /* 0334 */ s32 mUnk_0334;
    /* 0338 */ s32 mUnk_0338;
    /* 033c */ u16 mUnk_033c;
    /* 033e */ u16 mUnk_033e;
    /* 0340 */ s32 mUnk_0340;
    /* 0344 */ u16 mUnk_0344;
    /* 0346 */ u8 pad_0346[0x2];
    /* 0348 */ u16 mUnk_0348;
    /* 034a */ u16 mUnk_034a;
    /* 034c */ u16 mUnk_034c;
    /* 034e */ u8 pad_034e[0x2];
    /* 0350 */ Unk020519ccS *mUnk_0350;
    /* 0354 */ u8 *mUnk_0354;
    /* 0358 */ s32 mUnk_0358;
    /* 035c */ s32 mUnk_035c;
    /* 0360 */ s32 mUnk_0360;
    /* 0364 */ Unk0205e7f4 *mUnk_0364;
};

// Declared here until the code that defines them is added.
class Unk020519ccQ {
public:
    virtual ~Unk020519ccQ();
};

class Unk020519ccK {
public:
    Unk020519ccK(Unk020519ccQ *a) : mUnk_00(a) {}
    ~Unk020519ccK() {
        while (mUnk_00 != 0) {
            delete mUnk_00;
        }
    }

    /* 00 */ Unk020519ccQ *mUnk_00;
};

class Unk020519ccU : public Unk02058848A {
public:
    Unk020519ccU(Unk02058848B *a, s32 b) {
        mUnk_00 = a;
        mUnk_04 = b;
    }
    ~Unk020519ccU();
};

struct Unk020519ccO {
    /* 00 */ u8 *mUnk_00;
    /* 04 */ void *mUnk_04;
    /* 08 */ s32 mUnk_08;
};

struct Unk020519ccW {
    /* 00 */ u8 pad_00[0x60];
};

class Unk0205f808A {
public:
    inline Unk0205f808A(Map *a);
    inline ~Unk0205f808A();

    /* 0000 */ s32 mUnk_0000;
    /* 0004 */ Unk020519ccO mUnk_0004[5];
    /* 0040 */ u8 mUnk_0040;
    /* 0041 */ u8 mUnk_0041;
    /* 0042 */ u8 mUnk_0042;
    /* 0043 */ u8 mUnk_0043;
    /* 0044 */ u8 mUnk_0044;
    /* 0045 */ u8 mUnk_0045;
    /* 0046 */ u8 mUnk_0046;
    /* 0047 */ u8 mUnk_0047;
    /* 0048 */ u8 pad_0048[0x4];
    /* 004c */ Map *mUnk_004c;
    /* 0050 */ Unk0205f2c4B mUnk_0050;
    /* 007c */ Unk0205f2c4C mUnk_007c;
    /* 00a8 */ Unk0205f2c4E mUnk_00a8;
    /* 00e0 */ Unk0205f2c4D mUnk_00e0;
    /* 0118 */ Unk02061324B mUnk_0118;
    /* 014c */ Unk0205f2c4F mUnk_014c;
    /* 0208 */ Unk0205f2c4G mUnk_0208;
};

class Unk020519ccC : public Unk0205f808A {
public:
    Unk020519ccC(Map *a);
    ~Unk020519ccC();

    /* 0244 */ MapWeatherSmokeWhite mUnk_0244;
    /* 02a4 */ MapWeatherSmokeWhite mUnk_02a4;
    /* 0304 */ MapWeatherSmokeWhite mUnk_0304;
    /* 0364 */ MapWeatherSmokeWhite mUnk_0364;
    /* 03c4 */ Unk0205f778B mUnk_03c4;
    /* 03e4 */ Unk0205f778C mUnk_03e4;
    /* 0408 */ Unk0205f778D mUnk_0408;
};

class Unk020519ccD {
public:
    Unk020519ccD();

    /* 0000 */ Unk0206549cB mUnk_0000;
    /* 0004 */ Unk0206549cB mUnk_0004;
    /* 0008 */ Unk0206549c mUnk_0008[56];
};

class Unk020519ccE : public Unk02065784 {
public:
    Unk020519ccE();

    /* 0034 */ Vec3 mUnk_0034;
    /* 0040 */ Vec3 mUnk_0040;
    /* 004c */ s32 mUnk_004c;
    /* 0050 */ s32 mUnk_0050;
    /* 0054 */ u8 mUnk_0054;
    /* 0055 */ u8 pad_0055[0x3];
};

struct Yakumono;

class Unk020519ccF {
public:
    Unk020519ccF();
    ~Unk020519ccF();

    /* 0000 */ Yakumono *mUnk_0000;
};

class Unk020519ccG {
public:
    Unk020519ccG();
    ~Unk020519ccG();

    /* 0000 */ Unk02003260A *mUnk_0000;
    /* 0004 */ u16 mUnk_0004;
    /* 0006 */ u8 mUnk_0006;
    /* 0007 */ u8 pad_0007[0x1];
    /* 0008 */ s16 mUnk_0008;
    /* 000a */ u8 pad_000a[0x2];
};

class Unk020519ccH {
public:
    Unk020519ccH(s32 a, s32 b, s32 c, Unk020519ccD *d);
    ~Unk020519ccH();

    /* 0000 */ Unk020519ccD *mUnk_0000;
    /* 0004 */ Unk0206e77c *mUnk_0004;
    /* 0008 */ Unk020655e0B *mUnk_0008;
    /* 000c */ Unk020655e0B *mUnk_000c;
    /* 0010 */ Unk020655e0B *mUnk_0010;
    /* 0014 */ s32 mUnk_0014;
    /* 0018 */ u16 mUnk_0018;
    /* 001a */ u16 mUnk_001a;
    /* 001c */ u16 mUnk_001c;
    /* 001e */ u16 mUnk_001e;
    /* 0020 */ Unk02048accH *mUnk_0020;
    /* 0024 */ Unk0206f078 mUnk_0024;
};

class Map : public MapBase, public MapData {
public:
    virtual ~Map();
    virtual s32 vfunc_2();
    virtual s32 vfunc_3();
    virtual s32 vfunc_4();
    virtual void vfunc_5();
    virtual void vfunc_6();
    virtual void vfunc_7(ZSortCamera *a);
    virtual void vfunc_8();
    virtual void vfunc_9();
    virtual Unk020346f0C *vfunc_10();
    virtual void vfunc_11();
    virtual s32 vfunc_12(void *a, s32 b);
    virtual s32 vfunc_13(Vec3 *a);
    virtual void vfunc_14();
    virtual Vec3 *vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18(u8 a);
    virtual void vfunc_19(s32 a);
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual s32 vfunc_23();
    virtual s32 vfunc_24();
    virtual s32 vfunc_25();
    virtual void vfunc_26(s32 a);
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual s32 vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34(s32 a);
    virtual void vfunc_35();
    virtual s32 vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual s32 vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43(Unk0204efa8A *a);
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46(s32 a);
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49(u8 a);
    virtual void vfunc_50(Unk02003260A *a);
    virtual void vfunc_51();
    virtual void vfunc_52(s32 a);
    virtual void vfunc_53();
    virtual void vfunc_54(s32 a);
    virtual void vfunc_55();
    virtual void vfunc_56(s32 a);
    virtual void vfunc_57();
    virtual s32 vfunc_58();
    virtual s32 vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62(UnkStruct_020346f0 *a);
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual s32 vfunc_66();
    virtual void vfunc_67(s16 a);
    virtual s32 vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70(s32 a);
    virtual void vfunc_71();
    virtual void vfunc_72(s32 a);
    virtual void vfunc_73();
    virtual s32 vfunc_74();
    virtual s32 vfunc_75();
    virtual void vfunc_76();
    virtual s32 vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual s32 vfunc_80(void **a);
    virtual s32 vfunc_81(UnkStruct_020346f0 *a);
    virtual s32 vfunc_82();
    virtual void vfunc_83();

    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    Map(Unk0204efa8A *a, Unk020519ccB *b, s32 c, s32 d, s32 e);
    void func_02050888();
    void func_0205088c(s32 a, s32 b);
    void func_0205094c(s32 a, s32 b);
    s32 func_02050970();
    void func_02050a8c();
    s32 func_02050bc4();
    s32 func_020510f8();
    void func_02051100();
    void func_02051260(Unk020519ccB *a);
    s32 func_02047210();
    s32 func_0204723c();
    s32 func_02047248();
    s32 func_02047250();
    s32 func_02047258();
    s32 func_02047268();
    s32 func_02047270();
    s32 func_0204727c();
    s32 func_02047290();
    s32 func_02047298();
    s32 func_020472a0();
    s32 func_020472a8();
    s32 func_020472d0();
    s32 func_020472dc();
    s32 func_020472e8();
    s32 func_020472f0();
    s32 func_020472f8();
    s32 func_02047304();
    s32 func_02047310();
    s32 func_02047324();
    s32 func_02047334();
    s32 func_0204733c();
    s32 func_02047348();
    s32 func_02047350();
    s32 func_0204735c();
    s32 func_02047364();
    s32 func_020475a4(ZSortCamera *a, s32 b);
    s32 func_020475d4();
    void func_02047234();
    void func_02047238();
    void func_02047244();
    void func_02047260();
    void func_02047264();
    void func_02047278();
    void func_02047284();
    void func_02047288();
    void func_0204728c();
    void func_020472b0();
    void func_020472b4();
    void func_020472b8();
    void func_020472bc();
    void func_020472c0();
    void func_020472c4();
    void func_020472c8();
    void func_020472cc();
    void func_020472d8();
    void func_020472e4();
    void func_02047300();
    void func_0204730c();
    void func_0204732c();
    void func_02047330();
    void func_02047344();
    void func_02047358();
    Vec3 *func_02047218();
    s64 func_02047318();
    void func_020475dc(Vec3 *a);
    Vec3 *func_02047634();
    void func_02047644(Vec3 *a);
    Unk020519ccG *func_ov002_02105fd0();
    Unk020519ccK *func_ov002_02106028();
    u8 func_ov002_0210605c();
    void func_ov002_02106164(s32 b);
    void func_ov002_02106180(s32 b);
    Unk020519ccF *func_ov002_021061b8();
    Unk020519ccH *func_ov002_021061c4();

    /* 036c */ Unk020519ccU mUnk_036c;
    /* 0374 */ Unk020519ccC mUnk_0374;
    /* 0798 */ Unk020519ccD mUnk_0798;
    /* 1920 */ Unk020519ccK mUnk_1920;
    /* 1924 */ Unk020519ccK mUnk_1924;
    /* 1928 */ s32 mUnk_1928;
    /* 192c */ s32 mUnk_192c;
    /* 1930 */ u8 mUnk_1930;
    /* 1931 */ u8 pad_1931[0x3];
    /* 1934 */ s32 mUnk_1934;
    /* 1938 */ s32 mUnk_1938;
    /* 193c */ s32 mUnk_193c;
    /* 1940 */ s32 mUnk_1940;
    /* 1944 */ s32 mUnk_1944;
    /* 1948 */ Unk020519ccE mUnk_1948;
    /* 19a0 */ Unk020519ccF mUnk_19a0;
    /* 19a4 */ Unk020519ccG mUnk_19a4;
    /* 19b0 */ Unk020519ccH mUnk_19b0;
    /* 19dc */ MapBg *mUnk_19dc;
    /* 19e0 */ MapBg *mUnk_19e0;
    /* 19e4 */ Unk02059db8E *mUnk_19e4;
    /* 19e8 */ CaptureLine *mUnk_19e8;
    /* 19ec */ Vec3 mUnk_19ec;
    /* 19f8 */ Vec3 mUnk_19f8;
    /* 1a04 */ Vec3 mUnk_1a04;
    /* 1a10 */ Vec3 mUnk_1a10;
    /* 1a1c */ s32 mUnk_1a1c;
    /* 1a20 */ s16 mUnk_1a20;
    /* 1a22 */ s16 mUnk_1a22;
    /* 1a24 */ s32 mUnk_1a24;
    /* 1a28 */ u8 mUnk_1a28;
    /* 1a29 */ u8 mUnk_1a29;
    /* 1a2a */ u8 mUnk_1a2a;
    /* 1a2b */ u8 mUnk_1a2b;
    /* 1a2c */ u8 mUnk_1a2c;
    /* 1a2d */ u8 mUnk_1a2d;
    /* 1a2e */ u8 mUnk_1a2e;
    /* 1a2f */ u8 mUnk_1a2f;
    /* 1a30 */ u8 mUnk_1a30;
    /* 1a31 */ u8 mUnk_1a31;
    /* 1a32 */ u8 mUnk_1a32;
    /* 1a33 */ u8 mUnk_1a33;
    /* 1a34 */ u8 *mUnk_1a34;
    /* 1a38 */ u8 *mUnk_1a38;
    /* 1a3c */ u8 mUnk_1a3c;
    /* 1a3d */ u8 pad_1a3d[0x3];
    /* 1a40 */ UnkStruct_020b7ac8 mUnk_1a40;
    /* 1a50 */ Unk020519ccJ mUnk_1a50[5];
    /* 1a64 */ s32 mUnk_1a64;
    /* 1a68 */ Unk02003260P *mUnk_1a68;
    /* 1a6c */ s32 mUnk_1a6c;
    /* 1a70 */ Unk02003260Q *mUnk_1a70;
    /* 1a74 */ s32 mUnk_1a74;
    /* 1a78 */ Unk02003260R *mUnk_1a78;
    /* 1a7c */ Unk020075cc mUnk_1a7c[5];
    /* 1ae0 */ MapSpecial *mUnk_1ae0;
    /* 1ae4 */ Unk020519ccI *mUnk_1ae4;
    /* 1ae8 */ Unk020519ccI *mUnk_1ae8;
};

extern Unk020519ccU *data_020f44d4;
extern char data_020e6efc[];
extern char data_020e6f0c[];
extern char data_020e6f14[];
extern char data_020e6f24[];
extern char data_020e6f30[];
extern char data_020e6f3c[];
extern char data_020e6f48[];
extern char data_020e6f54[];
extern char data_020e6f60[];
extern char data_020e6f6c[];
extern char data_020e6f78[];
extern char data_020e6f84[];
extern char data_020e6f90[];
extern char data_020e6f9c[];
extern char data_020e6fa8[];
extern char data_020e6fb0[];
