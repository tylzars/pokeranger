#pragma once

#include "types.h"
#include "main/code_02017a30.h"
#include "main/code_020194b0.h"
#include "main/code_02095958.h"

struct Unk020f18ac;
struct MenuMgr;
class UnkStruct_02097f74;

extern char data_020e5098[];
extern char data_020e50ac[];
extern char data_020e50b8[];
extern char data_020e50cc[];
extern char data_020e51c4[];
extern char data_020e51dc[];
extern char data_020e51e8[];
extern char data_020e51f4[];
extern char data_020e5200[];
extern char data_020e5210[];
extern u32 data_020dd254[];

struct Unk02014c24B {
    /* 0x00 */ u16 mUnk_00[16];
};

struct Unk02014c24C {
    /* 0x000 */ u32 mUnk_00[0x100];
};

struct Unk02014c24D {
    /* 0x000 */ u32 mUnk_00[0x7b];
};

struct Unk02014c24E {
    /* 0x00 */ u8 mUnk_00[0x25];
};

struct Unk02014c24F {
    /* 0x00 */ u8 mUnk_00[0xd6];
};

struct Unk02014c24G {
    /* 0x00 */ u8 mUnk_00[0x90];
};

struct Unk02014c24H {
    /* 0x00 */ u32 mUnk_00[0x2b];
};

struct Unk02014c24I {
    /* 0x00 */ u32 mUnk_00[0x13];
};

struct Unk02014c24J {
    /* 0x00 */ u32 mUnk_00[0xd6];
};

struct Unk02014c24K {
    /* 0x00 */ u32 mUnk_00[0x1d];
};

struct Unk02014c24L {
    /* 0x00 */ u8 mUnk_00[0x31];
};

struct Unk02014c24M {
    union {
        u32 mUnk_raw[0x13f];
        struct {
            /* 0x000 */ u8 mUnk_000;
            /* 0x001 */ u8 pad_001[0x3];
            /* 0x004 */ Unk02014c24H mUnk_004;
            /* 0x0b0 */ Unk02014c24I mUnk_0b0;
            /* 0x0fc */ Unk02014c24J mUnk_0fc;
            /* 0x454 */ Unk02014c24K mUnk_454;
            /* 0x4c8 */ Unk02014c24L mUnk_4c8;
            /* 0x4f9 */ u8 pad_4f9[0x3];
        };
    };
};

struct Unk02014c24N {
    /* 0x0 */ u8 mUnk_00;
    /* 0x1 */ u8 mUnk_01;
    /* 0x2 */ u8 pad_2[0x2];
    /* 0x4 */ u32 mUnk_04;
};

struct Unk02014c24O {
    /* 0x000 */ Unk02014c24N mUnk_000[65];
};

struct Unk02014c24W {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x02 */ u8 pad_02[0x2];
    /* 0x04 */ union {
        s16 mUnk_04;
        s32 mUnk_04w;
    };
    /* 0x08 */ u32 mUnk_08;
    /* 0x0c */ u32 mUnk_0c;
    /* 0x10 */ union {
        u16 mUnk_10[6];
        Unk02017450B mUnk_10D;
    };
    /* 0x1c */ Unk02017450B mUnk_1c;
    /* 0x28 */ union {
        u32 mUnk_28;
        Unk02017a30I mUnk_28b;
    };
    /* 0x2c */ union {
        u32 mUnk_2c;
        Unk02017a30J mUnk_2cb;
    };
    /* 0x30 */ u32 mUnk_30;
    /* 0x34 */ u8 mUnk_34;
    /* 0x35 */ u8 mUnk_35;
    /* 0x36 */ u8 pad_36[0x2];
    /* 0x38 */ s16 mUnk_38;
    /* 0x3a */ u16 mUnk_3a;
    /* 0x3c */ u32 mUnk_3c;
};

struct Unk02014c24P {
    union {
        u32 mUnk_raw[0x187];
        struct {
            /* 0x000 */ u8 pad_rows[0x1c];
            /* 0x01c */ Unk02014c24W mUnk_rows[24];
        };
        struct {
            /* 0x000 */ u8 mUnk_000;
            /* 0x001 */ u8 pad_001[0x1];
            /* 0x002 */ u16 mUnk_002;
            /* 0x004 */ u32 mUnk_004[6];
            /* 0x01c */ u8 mUnk_01c;
            /* 0x01d */ u8 mUnk_01d;
            /* 0x01e */ u8 pad_01e[0x2];
            /* 0x020 */ u16 mUnk_020;
            /* 0x022 */ u8 pad_022[0x2];
            /* 0x024 */ u32 mUnk_024;
            /* 0x028 */ u32 mUnk_028;
            /* 0x02c */ u16 mUnk_02c;
            /* 0x02e */ u16 mUnk_02e;
            /* 0x030 */ u16 mUnk_030;
            /* 0x032 */ u16 mUnk_032;
            /* 0x034 */ u16 mUnk_034;
            /* 0x036 */ u16 mUnk_036;
            /* 0x038 */ u32 mUnk_038;
            /* 0x03c */ u32 mUnk_03c;
            /* 0x040 */ u32 mUnk_040;
            /* 0x044 */ u32 mUnk_044;
            /* 0x048 */ u32 mUnk_048;
            /* 0x04c */ u8 pad_04c[0x8];
            /* 0x054 */ u16 mUnk_054;
            /* 0x056 */ u16 mUnk_056;
            /* 0x058 */ u32 mUnk_058;
            /* 0x05c */ u8 mUnk_05c;
            /* 0x05d */ u8 mUnk_05d;
            /* 0x05e */ u8 pad_05e[0x2];
            /* 0x060 */ u32 mUnk_060;
            /* 0x064 */ u32 mUnk_064;
            /* 0x068 */ u32 mUnk_068;
            /* 0x06c */ u32 mUnk_06c;
            /* 0x070 */ u32 mUnk_070;
            /* 0x074 */ u32 mUnk_074;
            /* 0x078 */ u32 mUnk_078;
            /* 0x07c */ u32 mUnk_07c;
            /* 0x080 */ u32 mUnk_080;
            /* 0x084 */ s16 mUnk_084;
            /* 0x086 */ s16 mUnk_086;
            /* 0x088 */ u16 mUnk_088;
            /* 0x08a */ u8 pad_08a[0x2];
            /* 0x08c */ u32 mUnk_08c;
            /* 0x090 */ u8 mUnk_090;
            /* 0x091 */ u8 mUnk_091;
            /* 0x092 */ u8 pad_092[0x2];
            /* 0x094 */ u16 mUnk_094;
            /* 0x096 */ u16 mUnk_096;
            /* 0x098 */ u32 mUnk_098;
            /* 0x09c */ u8 pad_09c[0x580];
        };
    };
};

struct Unk02014c24Q {
    union {
        u32 mUnk_raw[0xb];
        struct {
            /* 0x00 */ u8 mUnk_00;
        };
    };
};

struct Unk02014c24R {
    union {
        u32 mUnk_raw[4];
        struct {
            /* 0x00 */ u8 mUnk_00;
            /* 0x01 */ u8 mUnk_01;
            /* 0x02 */ u8 pad_02[0x2];
            /* 0x04 */ s32 mUnk_04;
            /* 0x08 */ s32 mUnk_08;
            /* 0x0c */ s32 mUnk_0c;
        };
    };
};

struct Unk02014c24S {
    union {
        u32 mUnk_raw[0x4a];
        struct {
            /* 0x00 */ u8 mUnk_00;
            /* 0x01 */ u8 pad_01[0x3];
            /* 0x04 */ u32 mUnk_04;
            /* 0x08 */ u32 mUnk_08;
            /* 0x0c */ u32 mUnk_0c;
            /* 0x10 */ u8 mUnk_10;
            /* 0x11 */ u8 mUnk_11;
            /* 0x12 */ u8 pad_12[0x2];
            /* 0x14 */ u32 mUnk_14;
            /* 0x18 */ u32 mUnk_18;
            /* 0x1c */ u32 mUnk_1c;
            /* 0x20 */ u32 mUnk_20;
            /* 0x24 */ u32 mUnk_24;
            /* 0x28 */ u32 mUnk_28[32];
            /* 0xa8 */ u32 mUnk_a8[32];
        };
    };
};

struct Unk02014c24U {
    union {
        u32 mUnk_raw[0x201];
        struct {
            /* 0x000 */ u8 mUnk_000;
            /* 0x001 */ u8 pad_001[0x3];
            /* 0x004 */ CopiedMapObjectRecord mUnk_004[128];
        };
    };
};

struct Unk02014c24V {
    union {
        u32 mUnk_raw[0x4a3];
        struct {
            /* 0x0000 */ u8 mUnk_0000;
        };
    };
};

struct Unk02014c24 {
    /* 0x0000 */ u8 mUnk_0000;
    /* 0x0001 */ u8 mUnk_0001;
    /* 0x0002 */ u8 mUnk_0002;
    /* 0x0003 */ u8 mUnk_0003;
    /* 0x0004 */ u32 mUnk_0004;
    /* 0x0008 */ u32 mUnk_0008;
    /* 0x000c */ u8 mUnk_000c;
    /* 0x000d */ u8 pad_000d[0x1];
    /* 0x000e */ Unk02014c24B mUnk_000e;
    /* 0x002e */ u8 pad_002e[0x2];
    /* 0x0030 */ Unk02014c24C mUnk_0030;
    /* 0x0430 */ Unk02014c24D mUnk_0430;
    /* 0x061c */ Unk02014c24E mUnk_061c;
    /* 0x0641 */ u8 mUnk_0641;
    /* 0x0642 */ u8 mUnk_0642;
    /* 0x0643 */ u8 pad_0643[0x1];
    /* 0x0644 */ u16 mUnk_0644;
    /* 0x0646 */ u16 mUnk_0646;
    /* 0x0648 */ u8 mUnk_0648;
    /* 0x0649 */ u8 mUnk_0649;
    /* 0x064a */ u8 mUnk_064a;
    /* 0x064b */ u8 mUnk_064b;
    /* 0x064c */ u8 mUnk_064c;
    /* 0x064d */ u8 pad_064d[0x3];
    /* 0x0650 */ u32 mUnk_0650;
    /* 0x0654 */ Unk02014c24F mUnk_0654;
    /* 0x072a */ Unk02014c24G mUnk_072a;
    /* 0x07ba */ u8 pad_07ba[0x2];
    /* 0x07bc */ Unk02014c24M mUnk_07bc;
    /* 0x0cb8 */ u32 mUnk_0cb8;
    /* 0x0cbc */ Unk02014c24O mUnk_0cbc;
    /* 0x0ec4 */ Unk02014c24P mUnk_0ec4;
    /* 0x14e0 */ Unk02014c24Q mUnk_14e0;
    /* 0x150c */ Unk02014c24R mUnk_150c;
    /* 0x151c */ Unk02014c24S mUnk_151c;
    /* 0x1644 */ Unk02014c24U mUnk_1644;
    /* 0x1e48 */ Unk02014c24V mUnk_1e48;
};

struct Unk02014de0A {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ u32 mUnk_08;
    /* 0x0c */ u16 mUnk_0c[6];
};

struct Unk02014908 {
    /* 0x00 */ u8 pad_00[0x6];
    /* 0x06 */ u16 mUnk_06;
};

struct Unk020155c8 {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 mUnk_10;
    /* 0x14 */ u32 mUnk_14;
    /* 0x18 */ s32 mUnk_18;
};

struct Unk02003260L;

typedef struct Unk020f1898 {
    /* 00 */ void *mUnk_00;
    /* 04 */ void *mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ Unk02003260L *mUnk_0c;
} Unk020f1898;

Unk020f1898 *func_020147d4(Unk020f1898 *a);

typedef struct Unk020f18acB {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u8 pad_04[0x2];
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ u32 mUnk_0c;
} Unk020f18acB;

s32 func_02014908(Unk020f18acB *a);
Unk02017a30 *func_02014918(Unk02017a30 *a);
void func_02014938(void *a);
Unk02017a30 *func_02014b78(Unk02017a30 *a);
void func_02014bd0(void *a);
void func_02014bd4(Unk020f18ac *a);
void func_02014c18(Unk020f18ac *a);
void func_02014c24(Unk020f18ac *a, Unk02014c24 *b);
s32 func_02014dc0(u32 a);
s32 func_02015244(Unk020f18ac *a);
void func_02015254(Unk020f18ac *a);
s32 func_02015260(Unk020f18ac *a);
s32 func_02015270(Unk020f18ac *a);
s32 func_02015280(Unk020f18ac *a);
void func_02015294(Unk020f18ac *a);
void func_0201529c(Unk020f18ac *a);
void func_020152d4(Unk020f18ac *a);
void func_020152dc(Unk020f18ac *a, u32 *b, s32 *c, u32 *d, s32 *e);
void func_020152f4(Unk020f18ac *a, s32 b);
s32 func_0201530c(Unk020f18ac *a);
void func_02015320(Unk020f18ac *a, s32 b);
s32 func_02015338(Unk020f18ac *a);
u32 func_02015348(Unk020f18ac *a, s32 b);
u16 *func_02015380(Unk020f18ac *a, s32 b);
u16 *func_020153c4(Unk020f18ac *a, s32 b);
u16 *func_02015408(Unk020f18ac *a, s32 b);
void func_0201544c(Unk020f18ac *a, s32 b);
s32 func_02015480(Unk020f18ac *a, s32 b);
void func_020154bc(Unk020f18ac *a, s32 b, s32 c);
s32 func_02015500(Unk020f18ac *a, s32 b);
s32 func_02015550(Unk020f18ac *a, s32 b);
s32 func_020155c8(Unk020f18ac *a, Unk020155c8 *b);
void func_02015730(Unk020f18ac *a, Unk020f18ac *b);
void func_0201579c(Unk020f18ac *a, Unk020f18ac *b);
void func_020157b4(Unk020f18ac *a, Unk02014c24 *b);
void func_02015834(Unk02017a30 *a);
void func_0201592c(Unk02017a30 *a);
void func_02015a0c(Unk02017a30 *a);
void func_02015a90(Unk02017a30 *a, s32 b);
void func_02015b70(Unk02017a30 *a, s32 b);
s32 func_02015c08(Unk02017a30 *a);

typedef struct Unk020f18acC {
    /* 000 */ s8 mUnk_000;
    /* 001 */ u8 pad_001[0x4f];
    /* 050 */ u32 mUnk_050;
    /* 054 */ u32 mUnk_054;
    /* 058 */ u32 mUnk_058;
    /* 05c */ u16 mUnk_05c;
    /* 05e */ u8 pad_05e[0x2];
    /* 060 */ u32 mUnk_060;
    /* 064 */ u16 mUnk_064;
    /* 066 */ u16 mUnk_066;
    /* 068 */ u16 mUnk_068;
    /* 06a */ u8 pad_06a[0x2];
    /* 06c */ u16 mUnk_06c[0x280];
} Unk020f18acC;

typedef struct Unk020f18acD {
    /* 0000 */ Unk020f18acC mUnk_00[7];
} Unk020f18acD;

typedef struct Unk020f18ac {
    s32 func_020148d4();
    Unk020f18ac *func_0201493c();
    Unk020f18ac *func_02014974();
    void func_02014be4();
    void func_02014de0(s32 b);
    void func_02015588(s32 b);
    void func_02019de8();
    /* 0000 */ u8 mUnk_0000;
    /* 0001 */ u8 mUnk_0001;
    /* 0002 */ s8 mUnk_0002;
    /* 0003 */ u8 mUnk_0003;
    /* 0004 */ s32 mUnk_0004;
    /* 0008 */ u8 mUnk_0008;
    /* 0009 */ u8 mUnk_0009;
    /* 000a */ u16 mUnk_000a;
    /* 000c */ u8 mUnk_000c;
    /* 000d */ u8 mUnk_000d;
    /* 000e */ u8 mUnk_000e;
    /* 000f */ u8 mUnk_000f;
    /* 0010 */ u32 mUnk_0010;
    /* 0014 */ s32 mUnk_0014;
    /* 0018 */ Unk020f18acD mUnk_0018;
    /* 260c */ Unk02014c24 mUnk_260c;
    /* 56e0 */ u8 mUnk_56e0;
    /* 56e1 */ u8 mUnk_56e1;
    /* 56e2 */ u16 mUnk_56e2;
    /* 56e4 */ u16 mUnk_56e4;
    /* 56e6 */ u16 mUnk_56e6[1];
    /* 56e8 */ u16 mUnk_56e8;
    /* 56ea */ u8 pad_56ea[0x2];
    /* 56ec */ Unk020194b0 mUnk_56ec[1];
    /* 60dc */ Unk02017a30 mUnk_60dc[1];
    /* 741c */ s32 mUnk_741c;
    /* 7420 */ s32 mUnk_7420;
    /* 7424 */ s32 mUnk_7424;
    /* 7428 */ u8 mUnk_7428;
    /* 7429 */ u8 mUnk_7429;
    /* 742a */ u8 pad_742a[0x2];
    /* 742c */ void *mUnk_742c;
    /* 7430 */ u8 *mUnk_7430;
    /* 7434 */ s32 mUnk_7434;
    /* 7438 */ Unk020f18acB *mUnk_7438;
    /* 743c */ s32 mUnk_743c;
    /* 7440 */ u8 mUnk_7440;
    /* 7441 */ u8 pad_7441[0x3];
    /* 7444 */ u32 mUnk_7444;
    /* 7448 */ s32 mUnk_7448;
    /* 744c */ s32 mUnk_744c;
    /* 7450 */ u8 mUnk_7450[0x10];
    /* 7460 */ s32 mUnk_7460;
    /* 7464 */ s32 mUnk_7464;
    /* 7468 */ u8 mUnk_7468;
    /* 7469 */ u8 pad_7469[0x7];
    /* 7470 */ s32 mUnk_7470;
    /* 7474 */ u8 pad_7474[0x4];
    /* 7478 */ s32 mUnk_7478;
} Unk020f18ac;

extern UnkStruct_02097f74 *data_020f474c;
