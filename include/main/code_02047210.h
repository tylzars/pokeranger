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

#include "main/code_02003260.h"
#include "main/code_02065784.h"
#include "main/code_02058848.h"
#include "main/code_0206549c.h"
#include "main/code_020075cc.h"
#include "main/code_0206f078.h"
#include "main/code_0205f2c4.h"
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
class UnkStruct_02053f40;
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
    inline void func_020569d0_inline3(const u8 *q, const u8 *w, const u8 *r);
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
    virtual void vfunc_7(UnkStruct_02053f40 *a);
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
    s32 func_020475a4(UnkStruct_02053f40 *a, s32 b);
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

Unk0204efa8A func_020479ac(s16 a, Map *b, Vec3 *c);
void func_02047960(MapMgr *a);
s32 func_0204790c(MapMgr *a, s32 b, s32 c);
void func_02047900(MapMgr *a, u8 *b);
Unk02003260C *func_02047814(MapMgr *a, Unk0204efa8A *b, Unk020519ccB *c);
Unk02003260C *func_0204774c(MapMgr *a, Unk0204efa8A *b);
void func_020476d4(MapMgr *a, Unk02003260C *b);
s32 func_0204769c(MapMgr *a, s32 b, Map *c);

#include "main/code_020649b8.h"

struct Unk020f4584;
extern Unk020f4584 *data_020f4584;

typedef struct Unk020f4584 : public Unk020649b8 {
    Unk020f4584() {
        mUnk_00 = 0;
        data_020f4584 = this;
    }
    ~Unk020f4584();
} Unk020f4584;

extern Unk020f4584 data_020f44b8;

#include "main/code_02053f70.h"

struct Unk02050244A {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ s8 mUnk_08;
    /* 09 */ s8 mUnk_09;
};

struct Unk0204fef8A {
    /* 00 */ u8 pad_00[0xa];
    /* 0a */ u8 mUnk_0a;
};

void func_0204fef8(MapSnatch *a, u8 b);
u16 func_0204ff1c(MapSnatch *a);
void func_0204ff28(MapSnatch *a, u32 b, u32 c);
u16 func_0204ff50(MapSnatch *a);
u32 func_0204ff5c(Unk02003260C *a, u32 b);
s32 func_0204ff84(void *a, u32 b);
s32 func_02050008(void *a, u32 b);
s32 func_0205008c(void *a, u32 b);
s32 func_02050110(void *a, u32 b);
s32 func_0205017c(void *a, u32 b);
s32 func_020501e4(void *a, s32 b);
Vec3 func_02050244(void *a, s32 b);
s32 func_020502bc(Unk02040018E *a, s32 b);
void func_02050318(Unk02040018E *a, s32 b, s32 c);
Vec3 func_0205032c(Unk02040018E *a, s32 b);
void func_020503b4(Map *a, s32 b);

// Declared here until the code that defines them is added.

#include "main/code_02040018.h"

struct Unk020dd9cc {
    /* 00 */ u16 mUnk_00[21];
};

extern Unk020dd9cc data_020dd9cc[];
extern Unk020dd9cc data_020dd9ce[];
extern Unk020dd9cc data_020dd9e2[];

s32 func_0204f568(s32 a);
void func_0204f5b4(Map *a);
s32 func_0204f5ec(Unk02040018E *a, Unk02003260A *b);
void func_0204f6b0(Map *a, s32 b);
void func_0204f760(Map *a, s32 b);
s32 func_0204f810(Unk02040018E *a, s32 b);
void func_0204f818(Map *a, Unk02003260A *b);
void func_0204f8cc(Unk02040018E *a, s32 b);
void func_0204f90c(Map *a, s32 b);
void func_0204f930(Unk02040018E *a, s32 b, s32 c);
void func_0204f9b8(Map *a, s32 b, s32 c);
void func_0204fa44(Map *a, s32 b, s32 c);
void func_0204fad4(Map *a, s32 b, s32 c, s32 d);
void func_0204fb34(Map *a, s32 b, s32 c, s32 d);
void func_0204fbb4(Map *a, Unk020519ccI *b);

// Declared here until the code that defines them is added.

struct Unk0200db4cA;

struct Unk0204fc68A {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ s32 mUnk_08[4];
};

s32 func_0204fc68(Unk02040018E *a, s32 b);
u16 func_0204fca8(void *a, u32 b);
Unk0200db4cA func_0204fcc8(Unk02040018E *a, s32 b);
s32 func_0204fd08(Map *a, s32 b);
Unk0204fc68A *func_0204fd28(void *a, u32 b);
Vec3 func_0204fd64(Unk02040018E *a);

#include "main/code_02058450.h"

class Unk02040018E;

struct Unk0204fc00B {
    /* 00 */ Unk0204fc00B *mUnk_00;
    /* 04 */ Unk0204fc00B *mUnk_04;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ Unk02058450D *mUnk_0c;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u8 pad_12[2];
};

Unk0204fc00B *func_0204fc00(Unk02040018E *a, int b);

struct Unk0204fe90 {
    /* 0000 */ u8 pad_0000[0x1a04];
    /* 1a04 */ s32 mUnk_1a04;
    /* 1a08 */ s32 mUnk_1a08;
    /* 1a0c */ s32 mUnk_1a0c;
};

int func_0204fe90(Unk0204fe90 *a, Vec3 *b, int c, int d);

int func_0204fe18(Unk0204fe90 *a, Vec3 *b, Vec3 *c);
