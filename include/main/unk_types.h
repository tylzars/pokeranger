#pragma once

#include "types.h"
#include "touch_panel_sampling.h"
#include "code_020bc990.h"
#include "main/code_020295fc.h"
#include "main/code_0201d69c.h"
#include "main/code_0208fbf8.h"
#include "main/code_0208eebc.h"
#include "main/code_0208ddd4.h"
#include "main/code_02053f40.h"
#include "main/code_02053f70.h"
#include "main/code_02017a30.h"
#include "main/unk_c_types.h"
#include "main/code_02096248.h"
#include "main/code_020b5214.h"
#include "main/code_0201c9c4.h"
#include "main/code_0201cf54.h"
#include "main/code_02045a44.h"
#include "main/code_020b2690.h"
#include "main/code_020b567c.h"
#include "main/code_020651f8.h"
#include "main/code_020b63a0.h"
#include "main/code_0208fc40.h"
#include "main/code_0202b680.h"
#include "main/code_0202ba08.h"
#include "main/code_020b2624.h"
#include "main/code_020b20b0.h"
#include "main/code_02003260.h"
#include "main/code_020194b0.h"
#include "main/code_02006fb8.h"
#include "main/code_02007048.h"
#include "main/code_0202c330.h"
#include "main/code_0208e818.h"
#include "main/code_0208fbf8.h"
#include "main/code_02097f4c.h"
#include "main/code_020b5214.h"
#include "main/code_02099e88.h"

typedef struct Unk020f18b4C Unk020f18b4C;
typedef struct Unk020f18b4D Unk020f18b4D;
typedef struct Unk020f18b4E Unk020f18b4E;
struct Unk0201a654B;
struct Unk0203f27cB;
struct Unk0201a654C;

struct Unk02007354;
struct Unk0205ed84;
struct Unk0201d38c;
struct Unk020295fc;
struct Unk0206450cB;
typedef struct Unk0201d38c Unk020f18c4;

class UnkStruct_02064f60;
struct Unk020065d0A;

class UnkStruct_0209a610;
class UnkStruct_02096d18;
class UnkStruct_02097b48;
class UnkStruct_02097f74;
class UnkStruct_0208ddd4;
class UnkStruct_0209a850;
struct Unk02096248B;
Unk02096248B *func_020b2118(u32 a);
struct Unk0209a3a8;

typedef struct Unk020eab90 {
    /* 00 */ u8 pad_00[0x58];
    /* 58 */ void *mUnk_58;
    /* 5c */ u8 pad_5c[0x14];
    /* 70 */ s32 mUnk_70;
} Unk020eab90;
extern Unk020eab90 data_020eab90;

typedef struct Unk020f1864 {
    /* 00 */ void *mUnk_00;
    /* 04 */ void *mUnk_04;
    /* 08 */ u8 pad_08[0x14];
    /* 1c */ s32 mUnk_1c;
} Unk020f1864;
extern Unk020b2690B *data_020f1864;

typedef struct Unk020f1874B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 mUnk_06;
    /* 07 */ u8 pad_07;
    /* 08 */ TPData mUnk_08[5];
} Unk020f1874B;

class UnkStruct_020b28d8;

typedef struct Unk020f1874 {
    virtual void vfunc_0();

    /* 04 */ u8 pad_04[0xc];
    /* 10 */ u16 mUnk_10;
    /* 12 */ u8 pad_12[0x4];
    /* 16 */ u16 mUnk_16;
    /* 18 */ Unk020f1874B mUnk_18;
} Unk020f1874;
extern UnkStruct_020b28d8 *data_020f1874;

typedef struct Unk02001bbcB {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ char mUnk_0c[0x1c];
} Unk02001bbcB;

struct Unk020b3b5c;

typedef struct Unk020b392c {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
} Unk020b392c;

struct Unk020b4178 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ Unk020b3b5c *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ char mUnk_0c[8];
    /* 14 */ u8 pad_14[0x18];
    /* 2c */ char mUnk_2c[4];
    /* 30 */ u8 pad_30[0xc];
    /* 3c */ u8 mUnk_3c;
    /* 3d */ u8 mUnk_3d;
    /* 3e */ u8 pad_3e[0x2];
    /* 40 */ Unk020b392c mUnk_40;
};

typedef struct Unk020f187c {
    Unk020f187c();
    ~Unk020f187c();

    /* 00 */ Unk02001bbcB mUnk_00[3];
    /* 78 */ s32 mUnk_78;
    /* 7c */ Unk020b4178 mUnk_7c;
} Unk020f187c;
typedef Unk020f187c Unk020f1790;
extern Unk020f1790 data_020f1790;
extern Unk020f187c *data_020f187c;

typedef struct Unk020f1898 {
    /* 00 */ void *mUnk_00;
    /* 04 */ void *mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ s32 mUnk_0c;
} Unk020f1898;
extern Unk020f1898 *data_020f1898;

typedef struct Unk020f18acB {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u8 pad_04[0x2];
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ u32 mUnk_0c;
} Unk020f18acB;

typedef struct Unk020f18acC {
    /* 000 */ s8 mUnk_000;
    /* 001 */ u8 pad_001[0x4f];
    /* 050 */ u32 mUnk_050;
    /* 054 */ u32 mUnk_054;
    /* 058 */ u32 mUnk_058;
    /* 05c */ u8 pad_05c[0x4];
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
    /* 260c */ u8 pad_260c[0x30d4];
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
extern Unk020f18ac *data_020f18ac;

struct Unk02059db8B;

typedef struct Unk020f18b4B {
    /* 00 */ Unk020f18b4E *mUnk_00;
    /* 04 */ Unk0201a654C *mUnk_04;
    /* 08 */ Unk0201a654B *mUnk_08;
    /* 0c */ u8 pad_0c[0x8];
    /* 14 */ Unk020f18b4C *mUnk_14;
    /* 18 */ u8 mUnk_18[0x4];
    /* 1c */ Unk02059db8B *mUnk_1c;
    /* 20 */ u8 *mUnk_20;
    /* 24 */ u8 mUnk_24[0x6];
    /* 2a */ u16 mUnk_2a;
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u16 mUnk_2e;
} Unk020f18b4B;

typedef struct Unk020f18b4 {
    /* 000 */ s16 mUnk_000;
    /* 002 */ s16 mUnk_002;
    /* 004 */ u32 mUnk_004[1];
    /* 008 */ u8 pad_008[0x7c];
    /* 084 */ u32 mUnk_084[1][32];
    /* 104 */ u8 pad_104[0x30];
    /* 134 */ Unk020f18b4B *mUnk_134;
    /* 138 */ u8 pad_138[0xc];
    /* 144 */ u8 *mUnk_144;
    /* 148 */ u8 pad_148[0x4];
    /* 14c */ void *mUnk_14c;
    /* 150 */ void *mUnk_150;
    /* 154 */ void *mUnk_154;
    /* 158 */ void *mUnk_158;
    /* 15c */ void *mUnk_15c;
} Unk020f18b4;
extern Unk020f18b4 *data_020f18b4;

typedef struct Unk020f18bc {
    /* 000 */ s32 mUnk_000;
    /* 004 */ s32 mUnk_004;
    /* 008 */ s32 mUnk_008;
    /* 00c */ s32 mUnk_00c;
    /* 010 */ s32 mUnk_010;
    /* 014 */ s32 mUnk_014;
    /* 018 */ s32 mUnk_018;
    /* 01c */ s32 mUnk_01c;
    /* 020 */ u8 pad_020[0xa98];
    /* ab8 */ s32 mUnk_ab8;
} Unk020f18bc;
extern Unk0201c9c4 *data_020f18bc;

typedef struct Unk020f18c0 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ u8 pad_0c[0x4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 pad_1c[0xc];
    /* 28 */ void *mUnk_28;
} Unk020f18c0;
extern Unk0201cf54 *data_020f18c0;

typedef struct Unk020f194c {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0xc];
    /* 10 */ s16 mUnk_10;
    /* 12 */ s16 mUnk_12;
    /* 14 */ u8 pad_14[0x4];
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 pad_1c[0xc];
    /* 28 */ s16 mUnk_28;
    /* 2a */ s16 mUnk_2a;
} Unk020f194c;
extern Unk020f194c data_020f194c;

typedef struct Unk020f398cD {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
} Unk020f398cD;

typedef struct Unk020f398cE {
    /* 00 */ u8 pad_00[0xc];
    /* 0c */ u8 mUnk_0c;
} Unk020f398cE;

typedef struct Unk020f398cC {
    /* 00 */ u8 pad_00[0x2];
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 pad_03[0x1f];
    /* 22 */ u16 mUnk_22;
    /* 24 */ u8 pad_24[0x8];
    /* 2c */ Unk020f398cD *mUnk_2c;
    /* 30 */ Unk020f398cE *mUnk_30;
} Unk020f398cC;

typedef struct Unk020f398cB {
    /* 00 */ Unk020f398cC *mUnk_00;
    /* 04 */ u32 mUnk_04;
} Unk020f398cB;

typedef struct Unk020f398c {
    /* 00 */ Unk020f398cB *mUnk_00;
    /* 04 */ void *mUnk_04;
    /* 08 */ u8 *mUnk_08;
    /* 0c */ void *mUnk_0c;
} Unk020f398c;
extern Unk020f398c *data_020f398c;

typedef struct Unk020f44b4 {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ s32 mUnk_04;
} Unk020f44b4;
extern Unk02045a44A *data_020f44b4;

extern Unk020f44cc *data_020f44cc;

typedef struct Unk020f44d0 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 pad_08[0x4];
    /* 0c */ void *mUnk_0c;
    /* 10 */ s32 mUnk_10;
} Unk020f44d0;
extern Unk020f44d0 *data_020f44d0;

struct Unk020f4584;
extern Unk020f4584 *data_020f4584;

typedef struct Unk020f4584 {
    Unk020f4584() {
        mUnk_00 = 0;
        data_020f4584 = this;
    }
    ~Unk020f4584();

    /* 00 */ UnkStruct_02064f60 *mUnk_00;
} Unk020f4584;
extern Unk020f4584 *data_020f4584;

typedef struct Unk020f46b4A {
    /* 00 */ u8 mUnk_00[3];
    /* 03 */ u8 mUnk_03;
    /* 04 */ u8 pad_04[0x29];
    /* 2d */ u8 mUnk_2d;
    /* 2e */ u8 mUnk_2e;
    /* 2f */ u8 mUnk_2f;
    /* 30 */ s16 mUnk_30;
    /* 32 */ u16 mUnk_32;
    /* 34 */ u16 mUnk_34;
    /* 36 */ u16 mUnk_36;
    /* 38 */ u32 mUnk_38_0 : 11;
    /* 38 */ u32 mUnk_38_11 : 11;
    /* 38 */ u32 mUnk_38_22 : 10;
    /* 3c */ u16 mUnk_3c;
    /* 3e */ u8 pad_3e[2];
} Unk020f46b4A;

typedef struct Unk020f46b4B {
    /* 00 */ u8 mUnk_00[8];
    /* 08 */ u32 mUnk_8_0 : 7;
    /* 08 */ u32 mUnk_8_7 : 12;
    /* 08 */ u32 mUnk_8_19 : 13;
    /* 0c */ u32 mUnk_c_0 : 11;
    /* 0c */ u32 mUnk_c_11 : 10;
    /* 0c */ u32 mUnk_c_21 : 11;
    /* 10 */ u8 mUnk_10[3];
    /* 13 */ u8 mUnk_13_0 : 4;
    /* 13 */ u8 mUnk_13_4 : 4;
} Unk020f46b4B;

typedef struct Unk020f46b4 {
    /* 00 */ Unk020f46b4A *mUnk_00;
    /* 04 */ Unk020f46b4B *mUnk_04;
} Unk020f46b4;
extern Unk020f46b4 *data_020f46b4;

typedef struct Unk020f46b8 {
    Unk020f46b8() {
        mUnk_50 = 0;
    }
    /* 00 */ u16 mUnk_00;
    /* 02 */ u8 pad_02[0x4e];
    /* 50 */ s32 mUnk_50;
} Unk020f46b8;
extern Unk020f46b8 data_020f46b8;

struct Unk020700dc {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ signed char mUnk_1d;
    /* 1e */ u8 mUnk_1e;
    /* 1f */ u8 mUnk_1f;
    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 pad_23;
};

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
};

typedef struct Unk020f4724 {
    virtual void func_v0();
    virtual void func_v1();

    /* 004 */ u8 pad_004[0x98];
    /* 09c */ Unk020f4724B *mUnk_09c;
    /* 0a0 */ s32 mUnk_0a0;
    /* 0a4 */ s32 mUnk_0a4;
    /* 0a8 */ UnkStruct_0208ddd4 *mUnk_0a8;
    /* 0ac */ s32 mUnk_0ac;
    /* 0b0 */ s32 mUnk_0b0;
    /* 0b4 */ u8 mUnk_0b4;
    /* 0b5 */ u8 pad_0b5[0x57];
    /* 10c */ void *mUnk_10c;
    /* 110 */ u8 pad_110[0x14];
    /* 124 */ void *mUnk_124;
    /* 128 */ u8 pad_128[0x90];
    /* 1b8 */ s16 mUnk_1b8;
    /* 1ba */ u8 pad_1ba[0x3];
    /* 1bd */ u8 mUnk_1bd;
    /* 1be */ signed char mUnk_1be;
    /* 1bf */ u8 pad_1bf[0x15];
    /* 1d4 */ s32 mUnk_1d4;
    /* 1d8 */ s32 mUnk_1d8;
    /* 1dc */ u8 pad_1dc[0x8];
    /* 1e4 */ u16 mUnk_1e4;
    /* 1e6 */ u8 pad_1e6[0x1a];
    /* 200 */ u8 mUnk_200;
    /* 201 */ u8 mUnk_201;
    /* 202 */ u8 pad_202[0x2];
    /* 204 */ s32 mUnk_204;
    /* 208 */ u8 pad_208[0x60];
    /* 268 */ signed char mUnk_268;
    /* 269 */ u8 mUnk_269;
    /* 26a */ u8 pad_26a[0x6];
    /* 270 */ u32 mUnk_270[7];
    /* 28c */ u32 mUnk_28c[7];
    /* 2a8 */ u16 mUnk_2a8;
    /* 2aa */ u8 mUnk_2aa;
    /* 2ab */ u8 pad_2ab;
    /* 2ac */ s32 mUnk_2ac;
    /* 2b0 */ u16 mUnk_2b0;
    /* 2b2 */ u16 mUnk_2b2;
    /* 2b4 */ u16 mUnk_2b4;
    /* 2b6 */ s16 mUnk_2b6;
    /* 2b8 */ s32 mUnk_2b8;
    /* 2bc */ s32 mUnk_2bc;
    /* 2c0 */ s32 mUnk_2c0;
    /* 2c4 */ s32 mUnk_2c4;
    /* 2c8 */ u8 mUnk_2c8;
    /* 2c9 */ u8 mUnk_2c9;
    /* 2ca */ u8 mUnk_2ca;
    /* 2cb */ u8 mUnk_2cb;
    /* 2cc */ u8 mUnk_2cc;
    /* 2cd */ u8 mUnk_2cd;
    /* 2ce */ u8 mUnk_2ce;
    /* 2cf */ u8 pad_2cf;
    /* 2d0 */ u8 mUnk_2d0;
    /* 2d1 */ u8 pad_2d1[0x3];
    /* 2d4 */ s32 mUnk_2d4;
    /* 2d8 */ s32 mUnk_2d8;
    /* 2dc */ u8 mUnk_2dc;
    /* 2dd */ signed char mUnk_2dd;
} Unk020f4724;
extern Unk020f4724 *data_020f4724;

#include "main/code_020f4730.h"

typedef struct Unk020f4734D {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
} Unk020f4734D;

typedef struct Unk020f4734C {
    /* 00 */ s32 mUnk_00;
    /* 04 */ Unk020f4734D mUnk_04[4];
} Unk020f4734C;

typedef struct Unk020f4734E {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
} Unk020f4734E;

typedef struct Unk020f4734B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ void **mUnk_08;
    /* 0c */ u8 pad_0c[0x4];
    /* 10 */ void *mUnk_10;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ Unk020f4734C mUnk_20[4];
} Unk020f4734B;

typedef struct Unk020f4734 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ Unk020f4734B *mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ Unk020f4734E *mUnk_0c;
    /* 10 */ void *mUnk_10;
} Unk020f4734;
extern Unk020f4734 *data_020f4734;

typedef struct Unk020f4744 {
    /* 0000 */ u8 pad_0000[0x1110];
    /* 1110 */ s32 mUnk_1110;
    /* 1114 */ u8 pad_1114[0x24cc];
    /* 35e0 */ void *mUnk_35e0;
} Unk020f4744;
extern UnkStruct_02096d18 *data_020f4744;

extern UnkStruct_02097f74 *data_020f474c;

typedef struct Unk020f4754 : Unk02097f4c {
    /* 2c */ u16 *mUnk_2c;
    /* 30 */ u16 mUnk_30;
    /* 32 */ u8 pad_32[0x2];
    /* 34 */ UnkStruct_0209a610 *mUnk_34[8];
    /* 54 */ Unk020b5214B **mUnk_54;
    /* 58 */ Unk020b5214B **mUnk_58;
    /* 5c */ Unk020b5214B **mUnk_5c;
    /* 60 */ Unk020b5214B **mUnk_60;
    /* 64 */ void *mUnk_64;
    /* 68 */ void *mUnk_68;
} Unk020f4754;
extern Unk020f4754 *data_020f4754;

typedef struct Unk0209b054B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
} Unk0209b054B;

typedef struct Unk020f475c {
    /* 000 */ s32 mUnk_000;
    /* 004 */ u8 pad_004[0x4];
    /* 008 */ s32 mUnk_008;
    /* 00c */ u8 pad_00c[0x20];
    /* 02c */ s32 mUnk_02c;
    /* 030 */ Unk0209b054B mUnk_030[0x80];
    /* 430 */ s32 mUnk_430;
    /* 434 */ u8 pad_434[0x20];
    /* 454 */ s32 mUnk_454;
    /* 458 */ s32 mUnk_458;
    /* 45c */ s32 mUnk_45c;
    /* 460 */ s32 mUnk_460;
    /* 464 */ s32 mUnk_464;
    /* 468 */ s16 mUnk_468;
    /* 46a */ u8 mUnk_46a[0x2];
    /* 46c */ s32 mUnk_46c;
} Unk020f475c;
extern Unk020f475c *data_020f475c;

typedef struct Unk020f4fb0 {
    /* 00 */ u8 mUnk_00[0x1e];
    /* 1e */ u8 mUnk_1e[0x1e];
    /* 3c */ u32 mUnk_3c;
    /* 40 */ u32 mUnk_40;
    /* 44 */ u32 mUnk_44;
    /* 48 */ u32 mUnk_48;
    /* 4c */ u8 mUnk_4c;
    /* 4d */ u8 mUnk_4d;
} Unk020f4fb0;
extern Unk020f4fb0 *data_020f4fb0;

typedef struct Unk020f4fb4 {
    /* 00 */ void *mUnk_00;
    /* 04 */ struct NNSSndHeap *mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
} Unk020f4fb4;
extern Unk020f4fb4 *data_020f4fb4;

struct Unk020a7828C;

typedef struct Unk020f4fbcB {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ Unk020a7828C *mUnk_04;
    /* 08 */ u8 pad_08[0x2];
    /* 0a */ u16 mUnk_0a;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 pad_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 mUnk_12;
    /* 13 */ u8 pad_13[0x2];
    /* 15 */ u8 mUnk_15;
    /* 16 */ u8 pad_16;
    /* 17 */ u8 mUnk_17;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
} Unk020f4fbcB;

typedef struct Unk020f4fbcE {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
} Unk020f4fbcE;

typedef struct Unk020f4fbcD {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u8 pad_04[0x2];
    /* 06 */ u16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
} Unk020f4fbcD;

typedef struct Unk020f4fbcC {
    /* 0 */ Unk020f4fbcD *mUnk_00;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
} Unk020f4fbcC;

typedef struct Unk020f4fbc {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ Unk020f4fbcB *mUnk_0c;
    /* 10 */ Unk020f4fbcE *mUnk_10;
    /* 14 */ Unk020f4fbcC *mUnk_14;
} Unk020f4fbc;
extern Unk020f4fbc *data_020f4fbc;

typedef struct Unk020f4fc8D {
    /* 00 */ const u8 *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 pad_08[0x8];
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 mUnk_12;
    /* 13 */ u8 mUnk_13;
    /* 14 */ u8 mUnk_14;
} Unk020f4fc8D;

typedef struct Unk020f4fc8B {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ Unk020f4fc8D *mUnk_0c;
    /* 10 */ u8 pad_10[0x2];
    /* 12 */ u8 mUnk_12;
    /* 13 */ u8 mUnk_13;
    /* 14 */ u32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 pad_1c[0x4];
    /* 20 */ u16 mUnk_20;
    /* 22 */ u16 mUnk_22;
    /* 24 */ s32 mUnk_24;
    /* 28 */ u8 pad_28[0x4];
} Unk020f4fc8B;

typedef struct Unk020f4fc8C {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ u16 mUnk_04;
    /* 06 */ u8 pad_06[0x2];
} Unk020f4fc8C;

typedef struct Unk020f4fc8 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ Unk020f4fc8C *mUnk_0c;
    /* 10 */ Unk020f4fc8B *mUnk_10;
} Unk020f4fc8;
extern Unk020f4fc8 *data_020f4fc8;

typedef struct Unk020f4fd0 {
    Unk020f4fd0();
    ~Unk020f4fd0();
    /* 00 */ Unk02096248B *mUnk_00;
} Unk020f4fd0;
extern Unk020f4fd0 *data_020f4fd0;

typedef struct Unk020f4fd8 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ void (*mUnk_08)(void *, ...);
    /* 0c */ void *mUnk_0c;
} Unk020f4fd8;
extern Unk020f4fd8 *data_020f4fd8;

struct Unk020f4fdc : public Unk020b4178 {};
extern Unk020b4178 *data_020f4fdc;

typedef struct Unk020f5004 {
    /* 0000 */ void *mUnk_0000;
    /* 0004 */ void *mUnk_0004;
    /* 0008 */ void *mUnk_0008;
    /* 000c */ s32 mUnk_000c;
    /* 0010 */ u8 pad_0010[0x280c];
    /* 281c */ s32 mUnk_281c;
} Unk020f5004;
extern Unk020b567c *data_020f5004;

typedef struct Unk020f500c {
    /* 00 */ u8 pad_00[0x8c];
    /* 8c */ NNSSndHeap *mUnk_8c;
    /* 90 */ s32 mUnk_90;
    /* 94 */ NNSSndSeqPlayer *mUnk_94[2];
    /* 9c */ void *mUnk_9c;
    /* a0 */ u32 mUnk_a0;
    /* a4 */ s32 mUnk_a4;
} Unk020f500c;
extern Unk020f500c *data_020f500c;

typedef struct Unk020f5a18 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 pad_08[0x18];
    /* 20 */ void *mUnk_20;
    /* 24 */ void *mUnk_24;
    /* 28 */ void *mUnk_28;
    /* 2c */ void *mUnk_2c;
    /* 30 */ u8 pad_30[0x20];
    /* 50 */ s32 mUnk_50;
} Unk020f5a18;
extern Unk020f5a18 sCapParam;

typedef struct Unk020f6ca4 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
} Unk020f6ca4;
extern Unk020f6ca4 data_020f6ca4;

typedef struct Unk020f8840 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
} Unk020f8840;
extern Unk020f8840 *SNDi_SharedWork;

extern Unk020f88cc data_020f88cc;

typedef struct Unk020f88f4 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0x4];
    /* 08 */ s32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 pad_14[0x8];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
} Unk020f88f4;
extern Unk020f88f4 fsi_arc_rom;

typedef struct Unk020f8948 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ void *mUnk_10;
    /* 14 */ u16 mUnk_14;
} Unk020f8948;
extern Unk020f8948 gTouchPanelState;

typedef struct Unk020f90a0 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
} Unk020f90a0;
extern Unk020f90a0 data_020f90a0;

typedef struct Unk020f92d0 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ void *mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ void *mUnk_0c;
    /* 10 */ void *mUnk_10;
} Unk020f92d0;
extern Unk020f92d0 data_020f92d0;

typedef struct Unk020f9d60 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
} Unk020f9d60;
extern Unk020f9d60 CTRDGi_Work;

typedef struct Unk0210a820 {
    /* 0000 */ u8 pad_0000[0xf00];
    /* 0f00 */ u8 mUnk_0f00[0xc0];
    /* 0fc0 */ u8 *mUnk_0fc0;
    /* 0fc4 */ u16 mUnk_0fc4;
    /* 0fc6 */ u16 mUnk_0fc6;
    union {
        /* 0fc8 */ u8 mUnk_0fc8[6];
        /* 0fc8 */ u16 mUnk_0fc8_h[3];
    };
    /* 0fce */ u8 pad_0fce[0x12];
    /* 0fe0 */ u8 mUnk_0fe0[0x68];
    /* 1048 */ s32 mUnk_1048;
    /* 104c */ u32 mUnk_104c;
    /* 1050 */ s32 mUnk_1050;
    /* 1054 */ u16 mUnk_1054;
    /* 1056 */ u16 mUnk_1056;
    /* 1058 */ u16 mUnk_1058;
    /* 105a */ u16 mUnk_105a;
    /* 105c */ u32 mUnk_105c;
    /* 1060 */ u32 mUnk_1060;
    /* 1064 */ s32 mUnk_1064;
    /* 1068 */ s32 mUnk_1068;
    /* 106c */ u8 mUnk_106c[6];
    /* 1072 */ u16 mUnk_1072;
    /* 1074 */ u8 *mUnk_1074;
    /* 1078 */ void (*mUnk_1078)(u32);
    /* 107c */ u8 mUnk_107c[0x284];
} Unk0210a820;
extern Unk0210a820 *data_ov015_0210a820;

class UnkStruct_02000dc8 {
public:
    UnkStruct_02000dc8();
    virtual ~UnkStruct_02000dc8();
};

struct Unk02000b88B;

struct Unk020b0e6cB {
    /* 00 */ void *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

class UnkStruct_02000f90 {
public:
    UnkStruct_02000f90();
    UnkStruct_02000f90(Unk02000b88B *a);
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    virtual ~UnkStruct_02000f90();
    virtual void func_02000fe0();
    void func_020b0d20();

    /* 04 */ Unk020b0e6cB mUnk_04[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ Unk020f4fd8 mUnk_24;
    /* 34 */ s32 mUnk_34;
};

class UnkStruct_0200103c {
public:
    UnkStruct_0200103c();
    virtual ~UnkStruct_0200103c();
    virtual s32 func_0200108c();
    virtual s32 func_02001094();
    virtual s32 func_0200109c();
    virtual s32 func_020010a4();
    virtual s32 func_020010ac(s32 a);
    virtual void func_020010b4(s32 a);
    virtual void func_020010b8();

    /* 04 */ void *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
};

class UnkStruct_02001184 {
public:
    UnkStruct_02001184();
    virtual ~UnkStruct_02001184();
    virtual void func_v2();
};

class UnkStruct_020011a4 : public UnkStruct_02001184 {
public:
    UnkStruct_020011a4();
    virtual ~UnkStruct_020011a4();
};

class UnkStruct_02002760 {
public:
    virtual ~UnkStruct_02002760();
    UnkStruct_02002760() {
        mUnk_04 = 1;
    }

    /* 04 */ u8 mUnk_04;
};

class UnkStruct_02003a7c {
public:
    UnkStruct_02003a7c();
    virtual ~UnkStruct_02003a7c();

    /* 04 */ void *mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ void *mUnk_0c;
    /* 10 */ void *mUnk_10;
    /* 14 */ void *mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

class UnkStruct_02005d5c {
public:
    virtual ~UnkStruct_02005d5c();

    /* 04 */ s32 mUnk_04;
};

class UnkStruct_020074ec {
public:
    UnkStruct_020074ec();
    virtual ~UnkStruct_020074ec();
    virtual s32 func_v2() = 0;
    virtual s32 func_v3();

    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 pad_0c[0x20];
    /* 2c */ u8 mUnk_2c;
};

class UnkStruct_0201d610 {
public:
    UnkStruct_0201d610();
    virtual ~UnkStruct_0201d610();
    virtual void func_v2();
    virtual void func_v3();

    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u16 mUnk_06;
    /* 08 */ s32 mUnk_08;
};

class UnkStruct_0201f518 {
public:
    virtual ~UnkStruct_0201f518();
    virtual void func_v2(s32 a, s32 b) = 0;
    virtual void func_v3(s32 a, s32 b) = 0;

    /* 0004 */ s32 mUnk_0004;
    /* 0008 */ u8 pad_0008[0x400];
    /* 0408 */ s32 mUnk_0408;
    /* 040c */ s32 mUnk_040c;
    /* 0410 */ s32 mUnk_0410;
    /* 0414 */ s32 mUnk_0414;
    /* 0418 */ u8 mUnk_0418;
    /* 0419 */ u8 pad_0419[0x381f];
    /* 3c38 */ u32 mUnk_3c38;
};

class UnkStruct_0201f628 {
public:
    virtual ~UnkStruct_0201f628();
};

class UnkStruct_020277a4 {
public:
    UnkStruct_020277a4();
    virtual void func_v0();
    virtual void func_v1();

    /* 0004 */ void *mUnk_0004;
    /* 0008 */ u8 pad_0008[0x2c];
    /* 0034 */ s32 mUnk_0034;
    /* 0038 */ s32 mUnk_0038;
    /* 003c */ s32 mUnk_003c;
    /* 0040 */ s32 mUnk_0040;
    /* 0044 */ s32 mUnk_0044;
    /* 0048 */ void *mUnk_0048;
    /* 004c */ u8 pad_004c[0x1ac];
    /* 01f8 */ s32 mUnk_01f8;
    /* 01fc */ s32 mUnk_01fc;
    /* 0200 */ u8 pad_0200[0xe00];
    /* 1000 */ void *mUnk_1000;
    /* 1004 */ s32 mUnk_1004;
    /* 1008 */ s32 mUnk_1008;
    /* 100c */ s32 mUnk_100c;
    /* 1010 */ s32 mUnk_1010;
    /* 1014 */ u8 pad_1014[0x3c64];
    /* 4c78 */ s32 mUnk_4c78;
    /* 4c7c */ s32 mUnk_4c7c;
    /* 4c80 */ u8 mUnk_4c80;
    /* 4c81 */ u8 mUnk_4c81;
    /* 4c82 */ u8 mUnk_4c82;
    /* 4c83 */ u8 mUnk_4c83;
    /* 4c84 */ u16 mUnk_4c84;
    /* 4c86 */ s16 mUnk_4c86;
    /* 4c88 */ s32 mUnk_4c88;
    /* 4c8c */ s32 mUnk_4c8c;
    /* 4c90 */ s32 mUnk_4c90;
    /* 4c94 */ s32 mUnk_4c94;
    /* 4c98 */ void *mUnk_4c98;
    /* 4c9c */ s32 mUnk_4c9c;
    /* 4ca0 */ u8 pad_4ca0[0x108];
    /* 4da8 */ u8 mUnk_4da8;
    /* 4da9 */ u8 pad_4da9[0x3];
    /* 4dac */ s32 mUnk_4dac;
    /* 4db0 */ s32 mUnk_4db0;
    /* 4db4 */ s32 mUnk_4db4;
    /* 4db8 */ s32 mUnk_4db8;
    /* 4dbc */ s32 mUnk_4dbc;
    /* 4dc0 */ u8 pad_4dc0[0x890];
    /* 5650 */ u16 mUnk_5650;
    /* 5652 */ u8 pad_5652[0x22a];
    /* 587c */ void *mUnk_587c;
    /* 5880 */ u8 pad_5880[0x8c];
    /* 590c */ u16 mUnk_590c;
    /* 590e */ u8 pad_590e[0x232];
    /* 5b40 */ void *mUnk_5b40;
    /* 5b44 */ s32 mUnk_5b44;
    /* 5b48 */ s32 mUnk_5b48;
    /* 5b4c */ s32 mUnk_5b4c;
    /* 5b50 */ u8 pad_5b50[0x8];
    /* 5b58 */ void *mUnk_5b58;
    /* 5b5c */ void *mUnk_5b5c;
    /* 5b60 */ void *mUnk_5b60;
    /* 5b64 */ u16 mUnk_5b64;
    /* 5b66 */ u16 mUnk_5b66;
    /* 5b68 */ u8 pad_5b68[0x81e0];
    /* dd48 */ s32 mUnk_dd48;
    /* dd4c */ s32 mUnk_dd4c;
    /* dd50 */ u8 pad_dd50[0xc];
    /* dd5c */ s32 mUnk_dd5c;
    /* dd60 */ u8 pad_dd60[0x70];
    /* ddd0 */ s32 mUnk_ddd0;
    /* ddd4 */ s32 mUnk_ddd4;
    /* ddd8 */ u8 pad_ddd8[0x3f0];
    /* e1c8 */ s32 mUnk_e1c8;
    /* e1cc */ s32 mUnk_e1cc;
    /* e1d0 */ s32 mUnk_e1d0;
    /* e1d4 */ s32 mUnk_e1d4;
    /* e1d8 */ s32 mUnk_e1d8;
    /* e1dc */ s32 mUnk_e1dc;
    /* e1e0 */ s32 mUnk_e1e0;
    /* e1e4 */ s32 mUnk_e1e4;
    /* e1e8 */ s32 mUnk_e1e8;
    /* e1ec */ s32 mUnk_e1ec;
    /* e1f0 */ s32 mUnk_e1f0;
    /* e1f4 */ s32 mUnk_e1f4;
    /* e1f8 */ u8 pad_e1f8[0xb0];
    /* e2a8 */ s32 mUnk_e2a8;
    /* e2ac */ u8 mUnk_e2ac;
    /* e2ad */ u8 pad_e2ad[0x3];
    /* e2b0 */ s32 mUnk_e2b0;
    /* e2b4 */ s32 mUnk_e2b4;
    /* e2b8 */ void *mUnk_e2b8;
    /* e2bc */ s32 mUnk_e2bc;
    /* e2c0 */ s32 mUnk_e2c0;
    /* e2c4 */ u8 pad_e2c4[0xec];
    /* e3b0 */ s32 mUnk_e3b0;
    /* e3b4 */ s32 mUnk_e3b4;
    /* e3b8 */ s32 mUnk_e3b8;
    /* e3bc */ s32 mUnk_e3bc;
    /* e3c0 */ s32 mUnk_e3c0;
    /* e3c4 */ s32 mUnk_e3c4;
    /* e3c8 */ s32 mUnk_e3c8;
    /* e3cc */ s32 mUnk_e3cc;
};

class UnkStruct_0202b5b0 {
public:
    UnkStruct_0202b5b0();
    virtual ~UnkStruct_0202b5b0();

    /* 04 */ s32 mUnk_04;
};

class UnkStruct_0202dbec {
public:
    virtual ~UnkStruct_0202dbec();
    virtual s32 func_v2();
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual void func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8();
    virtual s32 func_v9(s32 a);

    /* 04 */ void *mUnk_04;
    /* 08 */ void *mUnk_08;
};

class UnkStruct_02046b58 {
public:
    UnkStruct_02046b58();
    virtual ~UnkStruct_02046b58();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v6();
    virtual void func_v7();
    virtual void func_v8();
    virtual void func_v9();
    virtual void func_v10();
    virtual void func_v11();
    virtual s32 func_v12();
    virtual s32 func_v13();
    virtual s32 func_v14();

    /* 04 */ UnkStruct_02046b58 *mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 mUnk_0a;
    /* 0b */ u8 mUnk_0b;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 pad_0e[0xa];
    /* 18 */ s32 mUnk_18;
};

class UnkStruct_02046e18 {
public:
    UnkStruct_02046e18();
    virtual ~UnkStruct_02046e18();
    virtual void func_v2(s32 a);
    virtual s32 func_v3();
    virtual s32 func_v4(s32 a, s32 b);
    virtual void func_v5();
    virtual s32 func_v6(s32 a, s32 b);

    /* 04 */ UnkStruct_02046e18 *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 pad_0d[0x3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s16 mUnk_24;
    /* 26 */ s16 mUnk_26;
};

class UnkStruct_02048454 {
public:
    virtual ~UnkStruct_02048454();

    /* 0004 */ u8 pad_0004[0x6f30];
    /* 6f34 */ void *mUnk_6f34;
};

class UnkStruct_02048acc {
public:
    UnkStruct_02048acc();
    virtual ~UnkStruct_02048acc();

    /* 0004 */ s32 mUnk_0004;
    /* 0008 */ s32 mUnk_0008;
    /* 000c */ u8 pad_000c[0x6f0c];
    /* 6f18 */ s32 mUnk_6f18;
    /* 6f1c */ u8 pad_6f1c[0x10];
    /* 6f2c */ s32 mUnk_6f2c;
    /* 6f30 */ s32 mUnk_6f30;
    /* 6f34 */ void *mUnk_6f34;
    /* 6f38 */ s32 mUnk_6f38;
    /* 6f3c */ u8 pad_6f3c[0x480];
    /* 73bc */ s32 mUnk_73bc;
    /* 73c0 */ s32 mUnk_73c0;
    /* 73c4 */ s32 mUnk_73c4;
    /* 73c8 */ s32 mUnk_73c8;
    /* 73cc */ s32 mUnk_73cc;
};

class UnkStruct_020568fc {
public:
    UnkStruct_020568fc();
    virtual ~UnkStruct_020568fc();

    /* 004 */ s32 mUnk_004;
    /* 008 */ s32 mUnk_008;
    /* 00c */ s32 mUnk_00c;
    /* 010 */ u8 pad_010[0x300];
    /* 310 */ void *mUnk_310;
    /* 314 */ void *mUnk_314;
    /* 318 */ void *mUnk_318;
    /* 31c */ s32 mUnk_31c;
    /* 320 */ s32 mUnk_320;
    /* 324 */ u16 mUnk_324;
    /* 326 */ u16 mUnk_326;
    /* 328 */ s32 mUnk_328;
    /* 32c */ u16 mUnk_32c;
    /* 32e */ u8 pad_32e[0x2];
    /* 330 */ s32 mUnk_330;
    /* 334 */ s32 mUnk_334;
    /* 338 */ s32 mUnk_338;
    /* 33c */ u16 mUnk_33c;
    /* 33e */ u16 mUnk_33e;
    /* 340 */ s32 mUnk_340;
    /* 344 */ u16 mUnk_344;
    /* 346 */ u8 pad_346[0x2];
    /* 348 */ u16 mUnk_348;
    /* 34a */ u16 mUnk_34a;
    /* 34c */ u16 mUnk_34c;
    /* 34e */ u8 pad_34e[0x2];
    /* 350 */ void *mUnk_350;
    /* 354 */ s32 mUnk_354;
    /* 358 */ s32 mUnk_358;
    /* 35c */ s32 mUnk_35c;
    /* 360 */ s32 mUnk_360;
};

class UnkStruct_0205bf34 {
public:
    UnkStruct_0205bf34(Unk02040018E *a, s32 b);
    virtual ~UnkStruct_0205bf34();
};

class UnkStruct_0205e2d0;
class UnkStruct_02002970;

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

struct Unk0205dbd4E {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 mUnk_04[0x20];
};

class UnkStruct_0205dbd4 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    UnkStruct_0205dbd4();
    UnkStruct_0205dbd4(Unk02040018E *a);
    virtual ~UnkStruct_0205dbd4();
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v6(s32 a);
    virtual void func_v7(s32 a);
    virtual void func_v8(s32 a);
    virtual s32 func_v9(UnkStruct_02053f40 *a, s32 b);
    virtual Vec3 func_v10(Vec3 *a);
    virtual void func_v11(Vec3 *a);
    virtual void func_v12(s32 a);
    virtual Vec3 *func_v13();
    virtual s32 func_v14();
    virtual s32 func_v15();
    virtual s32 func_v16(s32 a);
    virtual void func_v17(s32 a, s32 b);
    virtual void func_v18(s32 a);
    virtual s32 func_v19(s32 a);
    virtual s32 func_v20(s32 a);
    virtual s32 func_v21(s32 a);
    virtual Vec3 func_v22(Vec3 *a);
    virtual s32 func_v23();
    virtual s32 func_v24();
    virtual s32 func_v25();
    virtual Unk02003260A *func_v26();
    virtual void func_v27(s32 a);
    virtual void func_v28(s32 a);
    virtual void func_v29(s32 a);
    virtual void func_v30(s32 a);
    virtual void func_v31(s32 a);
    virtual void func_v32(s32 a);
    void func_0205d9e0();
    void func_0205da40(s32 a, s32 b);
    void func_0205da78(s32 a);

    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 mUnk_06;
    /* 07 */ u8 pad_07[0x1];
    /* 08 */ Unk02040018E *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ UnkStruct_0205e2d0 *mUnk_14;
    /* 18 */ Unk0205dbd4E mUnk_18[1];
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ Unk0205dbd4C mUnk_50[4];
};

struct Unk0205e2d0A;
struct Unk0205e2d0B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ Unk02048accO mUnk_10;
};

class UnkStruct_0205e2d0 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    UnkStruct_0205e2d0(Unk02040018E *a, Unk0205e2d0B *b, s32 c);
    virtual ~UnkStruct_0205e2d0();
    void func_0205e140();
    void func_0205e2bc(s32 a);

    /* 04 */ Unk02040018E *mUnk_04;
    /* 08 */ UnkStruct_02002970 *mUnk_08;
    /* 0c */ Unk0205e2d0A *mUnk_0c;
    /* 10 */ s16 mUnk_10;
    /* 12 */ s16 mUnk_12;
};

class UnkStruct_02060f88 {
public:
    UnkStruct_02060f88();
    virtual ~UnkStruct_02060f88();
    virtual s32 func_v2();
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual void func_v5(s32 a);
    virtual void func_v6(s32 a);

    /* 04 */ u8 pad_04[0xc];
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 pad_11[0x1];
    /* 12 */ u16 mUnk_12;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u8 pad_1a[0x2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ void *mUnk_34;
    /* 38 */ u8 mUnk_38;
    /* 39 */ u8 mUnk_39;
    /* 3a */ u16 mUnk_3a;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ u8 mUnk_44;
    /* 45 */ u8 mUnk_45;
    /* 46 */ u8 mUnk_46;
    /* 47 */ u8 mUnk_47;
    /* 48 */ u8 mUnk_48;
    /* 49 */ u8 mUnk_49;
};

class UnkStruct_02064f60 {
public:
    UnkStruct_02064f60();
    virtual ~UnkStruct_02064f60();
    virtual void func_v2(UnkStruct_02064f60 *a);
    virtual s32 func_v3();
    virtual Vec3 *func_v4();
    virtual Vec3 *func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();

    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 mUnk_06;
    /* 07 */ u8 mUnk_07;
    /* 08 */ Unk020651f8 mUnk_08;
    /* 34 */ s32 mUnk_34;
    /* 38 */ UnkStruct_02064f60 *mUnk_38;
    /* 3c */ UnkStruct_02064f60 *mUnk_3c;
};

struct Unk02071058B {
    /* 00 */ u8 mUnk_00[0x24];
};

class UnkStruct_020711a0 {
public:
    UnkStruct_020711a0();
    virtual ~UnkStruct_020711a0();

    /* 004 */ u8 pad_004[0x20];
    /* 024 */ u8 mUnk_024;
    /* 025 */ u8 mUnk_025;
    /* 026 */ u8 mUnk_026;
    /* 027 */ u8 mUnk_027;
    /* 028 */ u8 pad_028[0x8];
    /* 030 */ s32 mUnk_030;
    /* 034 */ s32 mUnk_034;
    /* 038 */ void *mUnk_038;
    /* 03c */ u8 pad_03c[0x60];
    /* 09c */ void *mUnk_09c;
    /* 0a0 */ s32 mUnk_0a0;
    /* 0a4 */ s32 mUnk_0a4;
    /* 0a8 */ void *mUnk_0a8;
    /* 0ac */ s32 mUnk_0ac;
    /* 0b0 */ s32 mUnk_0b0;
    /* 0b4 */ u8 pad_0b4[0x38];
    /* 0ec */ s32 mUnk_0ec;
    /* 0f0 */ s32 mUnk_0f0;
    /* 0f4 */ void *mUnk_0f4;
    /* 0f8 */ s32 mUnk_0f8;
    /* 0fc */ void *mUnk_0fc;
    /* 100 */ void *mUnk_100;
    /* 104 */ void *mUnk_104;
    /* 108 */ void *mUnk_108;
    /* 10c */ u8 pad_10c[0xf8];
    /* 204 */ s32 mUnk_204;
    /* 208 */ u8 pad_208[0x3c];
    /* 244 */ void *mUnk_244;
    /* 248 */ s32 mUnk_248;
    /* 24c */ u8 pad_24c[0x60];
    /* 2ac */ s32 mUnk_2ac;
    /* 2b0 */ u16 mUnk_2b0;
    /* 2b2 */ u16 mUnk_2b2;
    /* 2b4 */ u16 mUnk_2b4;
    /* 2b6 */ u16 mUnk_2b6;
    /* 2b8 */ s32 mUnk_2b8;
    /* 2bc */ s32 mUnk_2bc;
    /* 2c0 */ s32 mUnk_2c0;
    /* 2c4 */ s32 mUnk_2c4;
    /* 2c8 */ u8 mUnk_2c8;
    /* 2c9 */ u8 pad_2c9[0x1];
    /* 2ca */ u8 mUnk_2ca;
    /* 2cb */ u8 mUnk_2cb;
    /* 2cc */ u8 mUnk_2cc;
    /* 2cd */ u8 mUnk_2cd;
    /* 2ce */ u8 mUnk_2ce;
    /* 2cf */ u8 pad_2cf[0x1];
    /* 2d0 */ u8 mUnk_2d0;
    /* 2d1 */ u8 pad_2d1[0x3];
    /* 2d4 */ s32 mUnk_2d4;
    /* 2d8 */ s32 mUnk_2d8;
    /* 2dc */ u8 mUnk_2dc;
    /* 2dd */ u8 mUnk_2dd;
};

class Unk0207890cB {
public:
    virtual ~Unk0207890cB();
};

class UnkStruct_0207890c {
public:
    UnkStruct_0207890c();
    UnkStruct_0207890c(s16 a, s16 b);
    virtual ~UnkStruct_0207890c();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();

    void func_020785e4(s32 a, s32 b, s32 c);
    void func_020785fc(const u8 *a);
    void func_020786c4(s32 a, s32 b);
    void func_020786ec(s32 a, s32 b, s32 c, u8 d);
    void func_02078718();

    /* 04 */ Unk020295fc *mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ s16 mUnk_0e;
    /* 10 */ s16 mUnk_10;
    /* 12 */ s16 mUnk_12;
    /* 14 */ s16 mUnk_14;
    /* 16 */ s16 mUnk_16;
    /* 18 */ s16 mUnk_18;
    /* 1a */ s8 mUnk_1a;
};

class UnkStruct_020b7b10 {
public:
    UnkStruct_020b7b10();
    virtual ~UnkStruct_020b7b10();
    virtual void func_v2(s32 a);

    /* 04 */ u8 mUnk_04[0xc];
};

class UnkStruct_02020470 {
public:
    UnkStruct_02020470();
    virtual ~UnkStruct_02020470();
};

struct Unk0208a0b4B {
    /* 00 */ u32 mUnk_00[9];
};

class UnkStruct_0202025c : public UnkStruct_02020470 {
public:
    UnkStruct_0202025c(s32 *a) {
        *(Unk0208a0b4B *) ((u8 *) this + 0x14) = *(Unk0208a0b4B *) a;
        *(s32 *) ((u8 *) this + 0x38) = 0;
        *(s32 *) ((u8 *) this + 0x3c) = 0;
        *(u16 *) ((u8 *) this + 0x40) = 0;
    }
    s32 func_0202025c();
    s32 func_02020278();

    /* 04 */ UnkStruct_020b7b10 mUnk_04;
};

class UnkStruct_0208a0b4 : public UnkStruct_0202025c {
public:
    UnkStruct_0208a0b4(s32 *a);
    virtual ~UnkStruct_0208a0b4();

    /* 0014 */ u8 pad_0014[0x4];
    /* 0018 */ s16 mUnk_0018;
    /* 001a */ s16 mUnk_001a;
    /* 001c */ s16 mUnk_001c;
    /* 001e */ s16 mUnk_001e;
    /* 0020 */ u8 pad_0020[0x15];
    /* 0035 */ u8 mUnk_0035;
    /* 0036 */ u8 mUnk_0036;
    /* 0037 */ u8 pad_0037[0xd];
    /* 0044 */ u32 mUnk_0044[0x680];
    /* 1a44 */ u8 pad_1a44[0x3c0];
    /* 1e04 */ Unk02096248 mUnk_1e04;
    /* 1e28 */ u8 mUnk_1e28[0x1800];
    /* 3628 */ void *mUnk_3628;
    /* 362c */ void *mUnk_362c;
    /* 3630 */ Unk0202c330 mUnk_3630;
    /* 3658 */ Unk0202c330 mUnk_3658;
    /* 3680 */ void *mUnk_3680;
    /* 3684 */ void *mUnk_3684;
    /* 3688 */ void *mUnk_3688;
    /* 368c */ Unk020295fc *mUnk_368c[10];
    /* 36b4 */ Unk020295fc *mUnk_36b4;
    /* 36b8 */ Unk020295fc *mUnk_36b8;
    /* 36bc */ UnkStruct_0208e818 mUnk_36bc;
    /* 4514 */ u8 mUnk_4514;
    /* 4515 */ u8 mUnk_4515;
};

class UnkStruct_0208d038 {
public:
    UnkStruct_0208d038();
    virtual ~UnkStruct_0208d038();
    virtual void func_v2();

    /* 04 */ u8 pad_04[0x20];
    /* 24 */ u8 mUnk_24;
    /* 25 */ u8 mUnk_25;
    /* 26 */ u8 mUnk_26;
    /* 27 */ u8 mUnk_27;
    /* 28 */ u8 pad_28[0x8];
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ void *mUnk_38;
    /* 3c */ void *mUnk_3c;
    /* 40 */ u8 *mUnk_40;
    /* 44 */ Unk020295fc *mUnk_44[7];
    /* 60 */ signed char mUnk_60;
    /* 61 */ u8 mUnk_61;
    /* 62 */ s16 mUnk_62;
    /* 64 */ s16 mUnk_64;
};

class UnkStruct_0208d59c {
public:
    UnkStruct_0208d59c();
    virtual void func_v0();
    virtual void func_v1(s32 a);
    virtual void func_v2(s32 a, s32 b);
    virtual void func_v3();
    virtual s32 func_v4(s32 a, s32 b);
    virtual s32 func_v5(u32 a, u32 b);

    /* 04 */ u8 pad_04[0x10];
    /* 14 */ signed char mUnk_14;
    /* 15 */ signed char mUnk_15;
    /* 16 */ u8 mUnk_16;
    /* 17 */ u8 mUnk_17;
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
    /* 1c */ void *mUnk_1c;
    /* 20 */ void *mUnk_20;
    /* 24 */ Unk020295fc *mUnk_24[3];
    /* 30 */ s16 mUnk_30;
};

class UnkStruct_0208da60 {
public:
    UnkStruct_0208da60();
    virtual void func_v0();
    virtual void func_v1(s32 a);
    virtual void func_v2(s32 a, s32 b);
    virtual void func_v3();
    virtual s32 func_v4(s32 a, s32 b);
    virtual s32 func_v5(s32 a, s32 b);

    /* 04 */ u8 pad_04[0x10];
    /* 14 */ signed char mUnk_14;
    /* 15 */ signed char mUnk_15;
    /* 16 */ u8 mUnk_16;
    /* 17 */ u8 mUnk_17;
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
    /* 1c */ void *mUnk_1c;
    /* 20 */ void *mUnk_20;
    /* 24 */ Unk0208fc40 *mUnk_24[3];
    /* 30 */ s16 mUnk_30;
};

class UnkStruct_0208e3bc {
public:
    virtual ~UnkStruct_0208e3bc();

    /* 04 */ u8 pad_04[0x80];
    /* 84 */ void *mUnk_84;
};

class UnkStruct_020979b0 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    UnkStruct_020979b0();
    virtual ~UnkStruct_020979b0();
    virtual void func_v2();

    /* 004 */ UnkStruct_020979b0 *mUnk_004;
    /* 008 */ UnkStruct_020979b0 *mUnk_008;
    /* 00c */ u8 mUnk_00c;
    /* 00d */ u8 pad_00d[0x3];
    /* 010 */ u8 mUnk_010;
    /* 011 */ u8 mUnk_011;
    /* 012 */ u8 mUnk_012;
    /* 013 */ u8 mUnk_013;
    /* 014 */ u8 mUnk_014;
    /* 015 */ u8 mUnk_015;
    /* 016 */ u8 mUnk_016;
    /* 017 */ u8 mUnk_017;
    /* 018 */ u8 mUnk_018;
    /* 019 */ u8 pad_019[0x7];
    /* 020 */ s32 mUnk_020;
    /* 024 */ u16 mUnk_024[0x300];
    /* 624 */ Unk0201c9c4B *mUnk_624;
    /* 628 */ Unk02096248 mUnk_628;
    /* 64c */ u8 mUnk_64c;
    /* 64d */ u8 mUnk_64d;
    /* 64e */ u16 mUnk_64e[0x201];
    /* a50 */ s32 mUnk_a50;
    /* a54 */ u16 mUnk_a54;
    /* a56 */ u16 mUnk_a56;
    /* a58 */ u16 mUnk_a58;
    /* a5a */ u8 mUnk_a5a;
    /* a5b */ u8 pad_a5b[0x1];
    /* a5c */ u16 mUnk_a5c;
    /* a5e */ u8 mUnk_a5e;
    /* a5f */ u8 pad_a5f[0x1];
    /* a60 */ s32 mUnk_a60;
    /* a64 */ void (*mUnk_a64)(void *, s32, s32);
    /* a68 */ void (*mUnk_a68)(void *, s32, s32);
};

class UnkStruct_02097ef0 {
public:
    UnkStruct_02097ef0();
    virtual void func_v0();
    virtual s32 func_v1();
    ~UnkStruct_02097ef0();

    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ u8 *mUnk_0c;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 mUnk_12;
    /* 13 */ u8 mUnk_13;
    /* 14 */ u8 mUnk_14;
    /* 15 */ u8 pad_15[0x3];
    /* 18 */ Unk02096248B *mUnk_18;
};

class UnkStruct_020ac32c {
public:
    UnkStruct_020ac32c();
    virtual s32 func_v0(s32 a, s32 b);

    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ void *mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ void *mUnk_20;
    /* 24 */ void *mUnk_24;
};

class UnkStruct_020b28d8 {
public:
    UnkStruct_020b28d8();
    virtual void func_v0();
    void func_020b2800(u16 b);

    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ Unk020f1874B mUnk_18;
};

class UnkStruct_020b7ac8 {
public:
    UnkStruct_020b7ac8();
    virtual ~UnkStruct_020b7ac8();
    virtual s32 func_v2(s32 a, ...);
    virtual s32 func_v3(s32 a, ...);
    virtual void func_v4(s32 a, ...);
    virtual s32 func_v5(s32 a, ...);
    virtual s32 func_v6(...);
    virtual s32 func_v7(s32 a);
    virtual void func_v8(s32 a, ...);
    virtual void func_v9(s32 a, ...);
    virtual void func_v10(s32 a, ...);

    /* 04 */ u32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ NNSSndSeqPlayer *mUnk_0c;
};

struct Unk020737c8D {
    /* 00 */ u32 mUnk_00;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ u8 pad_0c[0x13];
    /* 1f */ u8 mUnk_1f;
    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 pad_21[0x1];
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 pad_23[0x1];
};

class UnkStruct_02071058 : public UnkStruct_02020470 {
public:
    UnkStruct_02071058(const Unk020737c8D &a) : mUnk_0014(a), mUnk_0038(0), mUnk_003c(0), mUnk_0040(0) {}
    virtual ~UnkStruct_02071058() {}

    /* 04 */ UnkStruct_020b7ac8 mUnk_0004;
    /* 14 */ Unk020737c8D mUnk_0014;
    /* 38 */ s32 mUnk_0038;
    /* 3c */ s32 mUnk_003c;
    /* 40 */ u16 mUnk_0040;
};

class UnkStruct_020db2ac {
public:
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    UnkStruct_020db2ac();
    virtual ~UnkStruct_020db2ac();
    /* 04 */ const u8 *mUnk_04;
};

struct Unk0201f3d0B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
};

class UnkStruct_0201f3d0 {
public:
    UnkStruct_0201f3d0(const UnkStruct_0201f3d0 &a);

    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ u16 mUnk_24;
    /* 26 */ u8 mUnk_26;
    /* 27 */ u8 mUnk_27;
    /* 28 */ u8 mUnk_28;
    /* 29 */ u8 mUnk_29;
    /* 2a */ u8 mUnk_2a;
    /* 2b */ u8 mUnk_2b;
    /* 2c */ u8 mUnk_2c;
    /* 2d */ u8 mUnk_2d;
    /* 2e */ u8 mUnk_2e;
    /* 2f */ u8 mUnk_2f;
    /* 30 */ Unk0201f3d0B mUnk_30[8];
};

class UnkStruct_020e5454 {
public:
    UnkStruct_020e5454();
    virtual s32 func_v0(s32 a, s32 b);
    virtual s32 func_v1(s32 a, s32 b);
    virtual s32 func_v2(s32 a, s32 b);
    virtual void func_v3();
    virtual void func_v4(s32 a, s32 b);
    virtual void func_v5(s32 a, s32 b);
    virtual s32 func_v6();
    virtual void func_v7();
    virtual void func_v8();
    virtual void func_v9();
    virtual void func_v10();
    virtual s32 func_v11(s32 a, s32 b, s32 c);
    virtual s32 func_v12(s32 a, s32 b);
    virtual s32 func_v13(s32 a, s32 b, s32 c);
    virtual s32 func_v14(s32 a, s32 b, s32 c);
    virtual s32 func_v15(s32 a, s32 b, s32 c);
    virtual s32 func_v16(s32 a, s32 b, s32 c, s32 d);
    virtual s32 func_v17(s32 a, s32 b, s32 c);
    virtual s32 func_v18(s32 a, s32 b, s32 c);
    virtual s32 func_v19(s32 a, s32 b);
    virtual s32 func_v20(s32 a);
    virtual s32 func_v21(s32 a);
    virtual s32 func_v22(s32 a, s32 b);
    virtual s32 func_v23(s32 a);
    virtual s32 func_v24(s32 a);
    virtual s32 func_v25(s32 a);
    virtual void func_v26(s32 a, s32 b);
    virtual s32 func_v27(s32 a);
    virtual s32 func_v28(s32 a);
    virtual void func_v29(s32 a, s32 b);
    virtual s32 func_v30(s32 a, s32 b, s32 c);
    virtual s32 func_v31(s32 a, s32 b, s32 c);
    virtual s32 func_v32(s32 a, s32 b, s32 c);
    virtual s32 func_v33(s32 a, s32 b);
    virtual s32 func_v34(s32 a, s32 b);
    virtual s32 func_v35(s32 a);
    virtual void func_v36(s32 a, s32 b);
    virtual s32 func_v37(s32 a);
    virtual s32 func_v38(s32 a, s32 b);
    virtual s32 func_v39(s32 a);
    virtual s32 func_v40(s32 a);
    virtual s32 func_v41(s32 a);
    virtual s32 func_v42(s32 a);
    virtual s32 func_v43(s32 a, s32 b);
    virtual s32 func_v44(s32 a, s32 b);
    virtual s32 func_v45(s32 a, s32 b);
    virtual s32 func_v46(s32 a);
    virtual s32 func_v47(s32 a);
    virtual s32 func_v48(s32 a);
    virtual s32 func_v49(s32 a);
    virtual UnkStruct_0201f3d0 func_v50(s32 a, s32 b);
    virtual s32 func_v51(s32 a, s32 b, s32 c);
    virtual s32 func_v52(s32 a, s32 b, s32 c);
    virtual s32 func_v53(s32 a);
    virtual s32 func_v54(s32 a);
    virtual s32 func_v55(s32 a);
    virtual s32 func_v56(s32 a);
    virtual s32 func_v57(s32 a);
    virtual void func_v58(s32 a, s32 b);
    virtual s32 func_v59(s32 a);
    virtual void func_v60(s32 a, s32 b);
    virtual void func_v61(s32 a, s32 b);
    virtual void func_v62(s32 a, s32 b);
    virtual s32 func_v63(s32 a);
    virtual s32 func_v64(s32 a);
    virtual s32 func_v65(s32 a);
    virtual s32 func_v66(s32 a, s32 b);
    virtual void func_v67(s32 a);
    virtual void func_v68(s32 a, s32 b, s32 c);
    virtual s32 func_v69(s32 a);
    virtual void func_v70(s32 a, s32 b, s32 c, u8 d);
    virtual s32 func_v71(s32 a);
    virtual void func_v72(s32 a, s32 b, s32 c);
    virtual s32 func_v73(s32 a);
    virtual void func_v74(s32 a, s32 b);
    virtual void func_v75(s32 a, s32 b);
    virtual s32 func_v76(s32 a, s32 b);
    virtual s32 func_v77(s32 a, s32 b, s32 c);
    virtual s32 func_v78(s32 a, s32 b);
    virtual s32 func_v79(s32 a);
    virtual void func_v80(s32 a);
    virtual void func_v81(s32 a);
    virtual void func_v82(s32 a, s32 b);
    virtual void func_v83(s32 a, s32 b);
    virtual void func_v84(s32 a, s32 b);
    virtual void func_v85(s32 a);
    virtual s32 func_v86();
    virtual s32 func_v87();
    virtual s32 func_v88(s32 a, s32 b);
    virtual s32 func_v89(s32 a);
    virtual s32 func_v90(s32 a);
    virtual s32 func_v91(s32 a, s32 b);
    virtual void func_v92(s32 a, s32 b);
    virtual s32 func_v93();
    virtual s32 func_v94(s32 a);
    virtual void func_v95(s32 a, s32 b);
    virtual s32 func_v96(s32 a, s32 b);
    virtual s32 func_v97();
    virtual void func_v98(s32 a);
    virtual void func_v99(s32 a);
    virtual void func_v100(s32 a);
    virtual void func_v101(s32 a);
    virtual void func_v102(s32 a);
    virtual void func_v103(s32 a);
    virtual void func_v104(s32 a);
    virtual void func_v105(s32 a);
    virtual void func_v106(s32 a);
    virtual s32 func_v107();
    virtual void func_v108(s32 a, s32 b, s32 c);
    virtual s32 func_v109(s32 a);
    virtual void func_v110(s32 a);
    virtual void func_v111(s32 a, s32 b);
    virtual void func_v112(s32 a, s32 b, s32 c);
    virtual s32 func_v113(s32 a, s32 b, s32 c, s32 d);
    virtual s32 func_v114(s32 a);
    virtual void func_v115(s32 a);
    virtual ~UnkStruct_020e5454();

    /* 04 */ s32 mUnk_04;
};

class UnkStruct_020f1154 {
public:
    virtual s32 func_v0();
    virtual s32 func_v1();

    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ void *mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ void *mUnk_30;
    /* 34 */ void *mUnk_34;
    /* 38 */ void *mUnk_38;
    /* 3c */ void *mUnk_3c;
    /* 40 */ s32 mUnk_40;
};

class UnkStruct_02000d88 : public UnkStruct_0200103c {
public:
    UnkStruct_02000d88();
    UnkStruct_02000d88(u32 *a, s32 b);
    virtual ~UnkStruct_02000d88();
    virtual s32 func_020010bc();
    virtual s32 func_020010cc(u32 a);
    virtual s32 func_020010dc(u32 a);
    virtual s32 func_020010ec(u32 a);
    virtual s32 func_020010fc();
    virtual s32 func_02001104();
    virtual s32 func_0200110c();

    /* 10 */ UnkStruct_02000dc8 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
};

struct Unk020b6714;

class UnkStruct_02000e64 : public UnkStruct_02000f90 {
public:
    UnkStruct_02000e64();
    UnkStruct_02000e64(Unk02000b88B *a);
    virtual ~UnkStruct_02000e64();
    virtual void func_02000fe0();
    void func_020b0c2c();
    void func_020b0c68();

    /* 38 */ void *mUnk_38;
    /* 3c */ void *mUnk_3c;
    /* 40 */ void *mUnk_40;
    /* 44 */ Unk020b6714 *mUnk_44;
    /* 48 */ u8 pad_48[0x4];
    /* 4c */ void *mUnk_4c;
};

class UnkStruct_02000e10B {
public:
    UnkStruct_02000e10B();
    ~UnkStruct_02000e10B();

    /* 00 */ s32 mUnk_00;
};

class UnkStruct_02000e10 : public UnkStruct_02000e10B {
public:
    UnkStruct_02000e10();
    ~UnkStruct_02000e10();

    /* 04 */ UnkStruct_02000d88 mUnk_04;
};

struct Unk02058848A;

class UnkStruct_02002970 : public UnkStruct_020b7ac8 {
public:
    UnkStruct_02002970();
    virtual ~UnkStruct_02002970();
    virtual s32 func_v2(s32 a, ...);
    virtual s32 func_v3(s32 a, ...);
    virtual void func_v8(s32 a, ...);

    /* 10 */ Unk02058848A *mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ void *mUnk_18;
    /* 1c */ s32 mUnk_1c;
};

class UnkStruct_02003c88 : public UnkStruct_02002760 {
public:
    virtual ~UnkStruct_02003c88();
    virtual void func_v2();
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual void func_v8();
    virtual void func_v9();
};

class Unk02040018E;

class UnkStruct_0200568c : public UnkStruct_02005d5c {
public:
    UnkStruct_0200568c();
    virtual ~UnkStruct_0200568c();
    virtual s32 func_02002290();
    virtual s32 func_02002294();
    virtual s32 func_020022a4();
    virtual void func_020022ac();
    virtual void func_020022bc();
    virtual s32 func_020022cc();
    virtual void func_020022d0();
    virtual s32 func_020022e0();
    virtual s32 func_020022e4(s32 a, s32 b, s32 c);
    virtual s32 func_020022ec();
    virtual s32 func_020022f0(s32 a, s32 b);
    virtual s32 func_020022f4();
    virtual void func_020022f8(s32 a);
    virtual s32 func_020022fc(s32 a);
    virtual s32 func_02003e88(s32 a);
    virtual s32 func_02002300(s32 a);
    virtual s32 func_02002304();
    virtual s32 func_02002308();
    virtual s32 func_0200230c(s32 a, s32 b);
    virtual s32 func_02002310();
    virtual s32 func_02002314();
    virtual s32 func_02002318();
    virtual s32 func_0200231c();
    virtual s32 func_02002320();
    virtual s32 func_02002324();
    virtual s32 func_02002328(s32 a, s32 b, s32 c);
    virtual s32 func_0200232c(s32 a, s32 b, s32 c);
    virtual s32 func_02002330();
    virtual s32 func_02002334();
    virtual s32 func_02002338(s32 a, s32 b);
    virtual s32 func_0200233c();
    virtual s32 func_02002340(s32 a);
    virtual s32 func_02002344();
    virtual s32 func_02002348();
    virtual s32 func_0200234c();
    virtual s32 func_020043f4(Vec3 *a, s32 b);
    virtual void func_02002350();
    virtual Vec3 func_02002354();
    virtual Vec3 func_02002374();
    virtual s32 func_02002394(s32 a, s32 b);
    virtual Vec3 func_02002398();
    virtual void func_020023b8();
    virtual s32 func_v42(s32 a);
    virtual s32 func_020023c0();
    virtual s32 func_020023c4();
    virtual void func_020023c8(s32 a);
    virtual void func_020023f4();
    virtual s32 func_020023f8(s32 a, s32 b, s32 c);
    virtual s32 func_020023fc();
    virtual void func_02002400();
    virtual void func_02002404();
    virtual s32 func_02002408();
    virtual void func_v52();
    virtual s32 func_0200240c();
    virtual s32 func_02002410();
    virtual void func_02002414(s32 a, s32 b, s32 c);
    virtual s32 func_02002418(s32 a, s32 b, s32 c);
    virtual void func_0200241c(s32 a, s32 b);
    virtual void func_02002420(s32 a, s32 b, s32 c);
    virtual void func_02002424();
    virtual void func_02002428();
    virtual void func_0200242c();
    virtual void func_02002430();
    virtual void func_v63(s32 a, s32 b);
    virtual void func_02004718();
    virtual void func_0200465c();
    virtual void func_020045c0();
    virtual void func_020045d4();
    virtual void func_0200455c();
    virtual void func_0200426c();
    virtual void func_v70();
    virtual Vec3 func_02002434();
    virtual void func_02002474(Vec3 *a);
    virtual void func_02002458(s32 a, s32 b, s32 c);
    virtual Vec3 *func_02002544();
    virtual void func_02002494(s32 a);
    virtual s32 func_020024a0();
    virtual s32 func_02002550();
    virtual s32 *func_02002590();
    virtual s32 *func_02002584();
    virtual void func_0200259c();
    virtual void func_020024ac();
    virtual void func_020024b0();
    virtual s32 func_020024b4(s32 a);
    virtual s32 func_020024b8(s32 a, s32 b);
    virtual s32 func_020024bc();
    virtual s32 func_020024c0();
    virtual s32 func_020024c4(s32 a);
    virtual s32 func_020024c8();
    virtual s32 func_020024cc();
    virtual s32 func_020024d0(s32 a);
    virtual s32 func_020024d4();
    virtual s32 func_020024d8();
    virtual s32 func_020024dc();
    virtual void func_020024e0(s32 a);
    virtual void func_020024e4();
    virtual void func_020024e8();
    virtual s32 func_020024ec();
    virtual void func_020024f8(s32 a);
    virtual Vec3 func_02002504();
    virtual s32 func_02002524();
    virtual s32 func_v101(s32 a, s32 b);
    virtual s32 func_v102();

    /* 008 */ Unk02006fb8 mUnk_008;
    /* 050 */ s32 mUnk_050;
    /* 054 */ Vec3 mUnk_054;
    /* 060 */ u8 pad_060[0x18];
    /* 078 */ s32 mUnk_078;
    /* 07c */ s32 mUnk_07c;
    /* 080 */ s32 mUnk_080;
    /* 084 */ u8 pad_084[0x8];
    /* 08c */ u16 mUnk_08c;
    /* 08e */ u8 pad_08e;
    /* 08f */ u8 mUnk_08f;
    /* 090 */ u8 pad_090[0x10];
    /* 0a0 */ u8 mUnk_0a0;
    /* 0a1 */ u8 pad_0a1;
    /* 0a2 */ u16 mUnk_0a2;
    /* 0a4 */ u16 mUnk_0a4;
    /* 0a6 */ u8 pad_0a6[0x212];
    /* 2b8 */ s32 mUnk_2b8;
    /* 2bc */ u8 pad_2bc;
    /* 2bd */ u8 mUnk_2bd;
    /* 2be */ u8 mUnk_2be;
    /* 2bf */ u8 mUnk_2bf;
    /* 2c0 */ u8 pad_2c0[0x38];
    /* 2f8 */ Unk02040018E *mUnk_2f8;
    /* 2fc */ u8 mUnk_2fc;
    /* 2fd */ u8 pad_2fd[0x3];
    /* 300 */ s32 mUnk_300;
    /* 304 */ s32 mUnk_304;
    /* 308 */ s32 mUnk_308;
    /* 30c */ s32 mUnk_30c;
    /* 310 */ u8 mUnk_310;
    /* 311 */ u8 mUnk_311;
    /* 312 */ u8 pad_312[0x26];
    /* 338 */ s32 mUnk_338;
    /* 33c */ s32 mUnk_33c;
    /* 340 */ s32 mUnk_340;
    /* 344 */ u32 mUnk_344;
    /* 348 */ u8 pad_348[0x8];
    /* 350 */ u8 mUnk_350;
    /* 351 */ u8 pad_351[0x3];
    /* 354 */ s32 mUnk_354;
    /* 358 */ s32 mUnk_358;
    /* 35c */ s32 mUnk_35c;
    /* 360 */ s32 mUnk_360;
    /* 364 */ s32 mUnk_364;
    /* 368 */ s32 mUnk_368;
    /* 36c */ s32 mUnk_36c;
    /* 370 */ u8 pad_370[0x4];
    /* 374 */ s32 mUnk_374;
    /* 378 */ s32 mUnk_378;
    /* 37c */ s32 mUnk_37c;
    /* 380 */ s32 mUnk_380;
    /* 384 */ Vec3 mUnk_384;
    /* 390 */ s32 mUnk_390;
    /* 394 */ s32 mUnk_394;
    /* 398 */ s32 mUnk_398;
    /* 39c */ s32 mUnk_39c;
    /* 3a0 */ s32 mUnk_3a0;
    /* 3a4 */ s32 mUnk_3a4;
    /* 3a8 */ s32 mUnk_3a8;
    /* 3ac */ s32 mUnk_3ac;
    /* 3b0 */ s32 mUnk_3b0;
    /* 3b4 */ s32 mUnk_3b4;
    /* 3b8 */ s32 mUnk_3b8;
    /* 3bc */ s32 mUnk_3bc;
    /* 3c0 */ s32 mUnk_3c0;
    /* 3c4 */ s32 mUnk_3c4;
    /* 3c8 */ s32 mUnk_3c8;
    /* 3cc */ s32 mUnk_3cc;
    /* 3d0 */ void *mUnk_3d0;
    /* 3d4 */ void *mUnk_3d4;
    /* 3d8 */ s32 mUnk_3d8;
    /* 3dc */ s32 mUnk_3dc;
    /* 3e0 */ void *mUnk_3e0;
    /* 3e4 */ s32 mUnk_3e4;
    /* 3e8 */ s32 mUnk_3e8;
    /* 3ec */ s32 mUnk_3ec;
    /* 3f0 */ u8 mUnk_3f0;
    /* 3f1 */ u8 pad_3f1[0x3];
    /* 3f4 */ u32 mUnk_3f4;
    /* 3f8 */ s32 mUnk_3f8;
    /* 3fc */ s32 mUnk_3fc;
    /* 400 */ s32 mUnk_400;
    /* 404 */ u32 mUnk_404;
    /* 408 */ s32 mUnk_408;
    /* 40c */ u16 mUnk_40c;
    /* 40e */ u16 mUnk_40e;
    /* 410 */ u16 mUnk_410;
    /* 412 */ u8 mUnk_412;
    /* 413 */ u8 pad_413[0x1];
    /* 414 */ s32 mUnk_414;
    /* 418 */ u32 mUnk_418;
    /* 41c */ u16 mUnk_41c;
    /* 41e */ u8 mUnk_41e;
    /* 41f */ u8 mUnk_41f;
    /* 420 */ u8 pad_420[0x4];
    /* 424 */ u16 mUnk_424;
    /* 426 */ u8 mUnk_426;
    /* 427 */ u8 pad_427[0x11];
    /* 438 */ u16 mUnk_438;
    /* 43a */ u8 mUnk_43a;
    /* 43b */ u8 pad_43b[0xd];
    /* 448 */ u8 mUnk_448;
    /* 449 */ u8 mUnk_449;
    /* 44a */ u8 mUnk_44a;
    /* 44b */ u8 mUnk_44b;
    /* 44c */ s32 mUnk_44c;
    /* 450 */ s32 mUnk_450;
    /* 454 */ s32 mUnk_454;
    /* 458 */ s32 mUnk_458;
    /* 45c */ s32 mUnk_45c;
    /* 460 */ u8 pad_460[0x4];
    /* 464 */ void *mUnk_464;
    /* 468 */ void *mUnk_468;
    /* 46c */ s32 mUnk_46c;
    /* 470 */ s32 mUnk_470;
    /* 474 */ void *mUnk_474;
    /* 478 */ u16 mUnk_478;
    /* 47a */ u8 pad_47a[0x2];
    /* 47c */ Unk020065d0A *mUnk_47c;
};

class UnkStruct_02005c68 : public UnkStruct_02046e18 {
public:
    virtual ~UnkStruct_02005c68();
    virtual void func_v2(s32 a);
    virtual s32 func_v3();

    /* 28 */ s32 mUnk_28;
};

class UnkStruct_02005c98 : public UnkStruct_02002760 {
public:
    virtual ~UnkStruct_02005c98();
    virtual void func_v2();
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual void func_v8();
    virtual void func_v9();
};

class UnkStruct_02005cd0 : public UnkStruct_02002760 {
public:
    virtual ~UnkStruct_02005cd0();
    virtual void func_v2();
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual void func_v8();
    virtual void func_v9();
};

class UnkStruct_02005fe8 : public UnkStruct_02002760 {
public:
    virtual ~UnkStruct_02005fe8();
    virtual void func_v2(s32 a);
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7(s32 a, s32 b);
    virtual void func_v8();
    virtual void func_v9();

    /* 05 */ u8 pad_05[0x3];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 mUnk_1d;
    /* 1e */ s16 mUnk_1e;
};

class UnkStruct_02013910 : public UnkStruct_020b7ac8 {
public:
    UnkStruct_02013910();
    virtual ~UnkStruct_02013910();

    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
};

typedef Vec3 Unk020067acB;

struct Unk020067acC {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 pad_01[0x3];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
};

class UnkStruct_020067ac : public UnkStruct_02002760 {
public:
    UnkStruct_020067ac();
    virtual ~UnkStruct_020067ac();
    virtual void func_v2(s32 a);
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7(s32 a, s32 b, s32 c);
    virtual s32 func_v8(Unk020067acC *a);
    virtual void func_v9(Unk020067acC *a);
    void func_0200673c(Unk02003260A *a);
    UnkStruct_020067ac(s32 a, s32 b) : mUnk_08(0), mUnk_0c(0), mUnk_10(b), mUnk_14(0), mUnk_24() {
        mUnk_44 = 0;
        mUnk_48.mUnk_00 = 0;
        mUnk_50 = 0;
        mUnk_51 = 0;
        mUnk_52 = 0;
        mUnk_53 = 0;
    }
    UnkStruct_020067ac(Unk020067acB *a, s32 b)
        : mUnk_08(0), mUnk_0c(0), mUnk_10(b), mUnk_14(0), mUnk_18(*a), mUnk_24() {
        mUnk_44 = 0;
        mUnk_48.mUnk_00 = 0;
        mUnk_50 = 0;
        mUnk_51 = 0;
        mUnk_52 = 0;
        mUnk_53 = 0;
    }

    /* 05 */ u8 pad_05[0x3];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ Unk020067acB mUnk_18;
    /* 24 */ UnkStruct_02013910 mUnk_24;
    /* 44 */ s32 mUnk_44;
    /* 48 */ Unk02003260G mUnk_48;
    /* 50 */ u8 mUnk_50;
    /* 51 */ u8 mUnk_51;
    /* 52 */ u8 mUnk_52;
    /* 53 */ u8 mUnk_53;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
};

class UnkStruct_02006d54 : public UnkStruct_020074ec {
public:
    UnkStruct_02006d54();
    virtual ~UnkStruct_02006d54();
    virtual s32 func_v2();
    virtual s32 func_v3();

    /* 02d */ u8 pad_02d[0x3];
    /* 030 */ void *mUnk_030;
    /* 034 */ u8 pad_034[0x50];
    /* 084 */ u16 mUnk_084;
    /* 086 */ u8 pad_086[0x22f];
    /* 2b5 */ u8 mUnk_2b5;
    /* 2b6 */ u8 mUnk_2b6;
    /* 2b7 */ u8 pad_2b7[0x5];
    /* 2bc */ s32 mUnk_2bc;
    /* 2c0 */ s32 mUnk_2c0;
    /* 2c4 */ signed char mUnk_2c4;
    /* 2c5 */ u8 mUnk_2c5;
    /* 2c6 */ u8 pad_2c6[0x2];
    /* 2c8 */ s32 mUnk_2c8;
    /* 2cc */ u8 pad_2cc[0x1];
    /* 2cd */ u8 mUnk_2cd;
    /* 2ce */ u8 pad_2ce[0x2];
    /* 2d0 */ s32 mUnk_2d0;
    /* 2d4 */ s32 mUnk_2d4;
    /* 2d8 */ s32 mUnk_2d8;
    /* 2dc */ s32 mUnk_2dc;
    /* 2e0 */ s32 mUnk_2e0;
    /* 2e4 */ s32 mUnk_2e4;
    /* 2e8 */ u8 pad_2e8[0x1];
    /* 2e9 */ u8 mUnk_2e9;
    /* 2ea */ u8 pad_2ea[0x2];
    /* 2ec */ s32 mUnk_2ec;
    /* 2f0 */ s32 mUnk_2f0;
    /* 2f4 */ s32 mUnk_2f4;
    /* 2f8 */ s32 mUnk_2f8;
    /* 2fc */ s32 mUnk_2fc;
    /* 300 */ u16 mUnk_300;
    /* 302 */ u16 mUnk_302;
    /* 304 */ u8 mUnk_304;
    /* 305 */ u8 mUnk_305;
};

class UnkStruct_020138ec : public UnkStruct_02002760 {
public:
    virtual ~UnkStruct_020138ec();
    virtual void func_v2(s32 a);
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual void func_v8();
    virtual void func_v9();

    /* 05 */ u8 pad_05[0x3];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 mUnk_19;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d[0x3];
    /* 20 */ s32 mUnk_20;
    /* 24 */ u16 mUnk_24;
    /* 26 */ u16 mUnk_26;
};

class UnkStruct_0201f360;

class UnkStruct_0201e8d0B {
public:
    virtual UnkStruct_0201f360 *func_v0();
    virtual s32 func_v1();
};

struct Unk0201e8d0C {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

class UnkStruct_0201ea2c : public UnkStruct_020e5454 {
public:
    UnkStruct_0201ea2c();
    virtual s32 func_v0(s32 a, s32 b);
    virtual s32 func_v2(s32 a, s32 b);
    virtual void func_v3();
    virtual void func_v4(s32 a, s32 b);
    virtual void func_v5(s32 a, s32 b);
    virtual s32 func_v6();
    virtual void func_v7();
    virtual void func_v8();
    virtual void func_v9();
    virtual void func_v10();
    virtual s32 func_v11(s32 a, s32 b, s32 c);
    virtual s32 func_v12(s32 a, s32 b);
    virtual s32 func_v13(s32 a, s32 b, s32 c);
    virtual s32 func_v14(s32 a, s32 b, s32 c);
    virtual s32 func_v15(s32 a, s32 b, s32 c);
    virtual s32 func_v16(s32 a, s32 b, s32 c, s32 d);
    virtual s32 func_v17(s32 a, s32 b, s32 c);
    virtual s32 func_v18(s32 a, s32 b, s32 c);
    virtual s32 func_v19(s32 a, s32 b);
    virtual s32 func_v20(s32 a);
    virtual s32 func_v21(s32 a);
    virtual s32 func_v22(s32 a, s32 b);
    virtual s32 func_v23(s32 a);
    virtual s32 func_v24(s32 a);
    virtual s32 func_v25(s32 a);
    virtual void func_v26(s32 a, s32 b);
    virtual s32 func_v27(s32 a);
    virtual s32 func_v28(s32 a);
    virtual void func_v29(s32 a, s32 b);
    virtual s32 func_v30(s32 a, s32 b, s32 c);
    virtual s32 func_v31(s32 a, s32 b, s32 c);
    virtual s32 func_v32(s32 a, s32 b, s32 c);
    virtual s32 func_v33(s32 a, s32 b);
    virtual s32 func_v34(s32 a, s32 b);
    virtual s32 func_v35(s32 a);
    virtual void func_v36(s32 a, s32 b);
    virtual s32 func_v37(s32 a);
    virtual s32 func_v38(s32 a, s32 b);
    virtual s32 func_v39(s32 a);
    virtual s32 func_v40(s32 a);
    virtual s32 func_v41(s32 a);
    virtual s32 func_v42(s32 a);
    virtual s32 func_v43(s32 a, s32 b);
    virtual s32 func_v44(s32 a, s32 b);
    virtual s32 func_v45(s32 a, s32 b);
    virtual s32 func_v46(s32 a);
    virtual s32 func_v47(s32 a);
    virtual s32 func_v48(s32 a);
    virtual s32 func_v49(s32 a);
    virtual UnkStruct_0201f3d0 func_v50(s32 a, s32 b);
    virtual s32 func_v51(s32 a, s32 b, s32 c);
    virtual s32 func_v52(s32 a, s32 b, s32 c);
    virtual s32 func_v53(s32 a);
    virtual s32 func_v54(s32 a);
    virtual s32 func_v55(s32 a);
    virtual s32 func_v56(s32 a);
    virtual s32 func_v57(s32 a);
    virtual void func_v58(s32 a, s32 b);
    virtual s32 func_v59(s32 a);
    virtual void func_v60(s32 a, s32 b);
    virtual void func_v61(s32 a, s32 b);
    virtual void func_v62(s32 a, s32 b);
    virtual s32 func_v63(s32 a);
    virtual s32 func_v64(s32 a);
    virtual s32 func_v65(s32 a);
    virtual s32 func_v66(s32 a, s32 b);
    virtual void func_v67(s32 a);
    virtual void func_v68(s32 a, s32 b, s32 c);
    virtual s32 func_v69(s32 a);
    virtual void func_v70(s32 a, s32 b, s32 c, u8 d);
    virtual s32 func_v71(s32 a);
    virtual void func_v72(s32 a, s32 b, s32 c);
    virtual s32 func_v73(s32 a);
    virtual void func_v74(s32 a, s32 b);
    virtual void func_v75(s32 a, s32 b);
    virtual s32 func_v76(s32 a, s32 b);
    virtual s32 func_v77(s32 a, s32 b, s32 c);
    virtual s32 func_v78(s32 a, s32 b);
    virtual s32 func_v79(s32 a);
    virtual void func_v80(s32 a);
    virtual void func_v81(s32 a);
    virtual void func_v82(s32 a, s32 b);
    virtual void func_v83(s32 a, s32 b);
    virtual void func_v84(s32 a, s32 b);
    virtual void func_v85(s32 a);
    virtual s32 func_v86();
    virtual s32 func_v87();
    virtual s32 func_v88(s32 a, s32 b);
    virtual s32 func_v89(s32 a);
    virtual s32 func_v90(s32 a);
    virtual s32 func_v91(s32 a, s32 b);
    virtual void func_v92(s32 a, s32 b);
    virtual s32 func_v93();
    virtual s32 func_v94(s32 a);
    virtual void func_v95(s32 a, s32 b);
    virtual s32 func_v96(s32 a, s32 b);
    virtual s32 func_v97();
    virtual void func_v98(s32 a);
    virtual void func_v99(s32 a);
    virtual void func_v100(s32 a);
    virtual void func_v101(s32 a);
    virtual void func_v102(s32 a);
    virtual void func_v103(s32 a);
    virtual void func_v104(s32 a);
    virtual void func_v105(s32 a);
    virtual void func_v106(s32 a);
    virtual s32 func_v107();
    virtual void func_v108(s32 a, s32 b, s32 c);
    virtual s32 func_v109(s32 a);
    virtual void func_v110(s32 a);
    virtual void func_v111(s32 a, s32 b);
    virtual void func_v112(s32 a, s32 b, s32 c);
    virtual s32 func_v113(s32 a, s32 b, s32 c, s32 d);
    virtual s32 func_v114(s32 a);
    virtual void func_v115(s32 a);
    virtual ~UnkStruct_0201ea2c();
    void func_0201e8d0();
    s32 func_0201e7f8(s32 a, s32 b);
    s32 func_0201e834(s32 a);
    s32 func_0201e868(s32 a, s32 b);

    /* 00008 */ u8 pad_00008[0x5c];
    /* 00064 */ UnkStruct_0201f360 *mUnk_00064;
    /* 00068 */ UnkStruct_0201e8d0B *mUnk_00068;
    /* 0006c */ UnkStruct_0201e8d0B *mUnk_0006c;
    /* 00070 */ u8 pad_00070[0xbb0];
    /* 00c20 */ s32 mUnk_00c20;
    /* 00c24 */ s32 mUnk_00c24;
    /* 00c28 */ s32 mUnk_00c28;
    /* 00c2c */ s32 mUnk_00c2c;
    /* 00c30 */ u8 pad_00c30[0x400];
    /* 01030 */ s32 mUnk_01030;
    /* 01034 */ s32 mUnk_01034;
    /* 01038 */ s32 mUnk_01038;
    /* 0103c */ s32 mUnk_0103c;
    /* 01040 */ s32 mUnk_01040;
    /* 01044 */ s32 mUnk_01044;
    /* 01048 */ s32 mUnk_01048;
    /* 0104c */ s32 mUnk_0104c;
    /* 01050 */ s32 mUnk_01050;
    /* 01054 */ s32 mUnk_01054;
    /* 01058 */ s32 mUnk_01058;
    /* 0105c */ s32 mUnk_0105c;
    /* 01060 */ u8 pad_01060[0x3f3c];
    /* 04f9c */ s32 mUnk_04f9c;
    /* 04fa0 */ u8 pad_04fa0[0x5a74];
    /* 0aa14 */ s32 mUnk_0aa14;
    /* 0aa18 */ u8 pad_0aa18[0x1e3c];
    /* 0c854 */ s32 mUnk_0c854;
    /* 0c858 */ void *mUnk_0c858;
    /* 0c85c */ u8 pad_0c85c[0x140];
    /* 0c99c */ s32 mUnk_0c99c;
    /* 0c9a0 */ u8 mUnk_0c9a0;
    /* 0c9a1 */ u8 pad_0c9a1[0x4fb];
    /* 0ce9c */ s32 mUnk_0ce9c;
    /* 0cea0 */ void *mUnk_0cea0;
    /* 0cea4 */ void *mUnk_0cea4;
    /* 0cea8 */ void *mUnk_0cea8;
    /* 0ceac */ Unk020f4734 mUnk_0ceac;
    /* 0cec0 */ s32 mUnk_0cec0;
    /* 0cec4 */ s32 mUnk_0cec4;
    /* 0cec8 */ void *mUnk_0cec8;
    /* 0cecc */ s32 mUnk_0cecc;
    /* 0ced0 */ s32 mUnk_0ced0;
    /* 0ced4 */ s32 mUnk_0ced4;
    /* 0ced8 */ void *mUnk_0ced8;
    /* 0cedc */ void *mUnk_0cedc;
    /* 0cee0 */ s32 mUnk_0cee0;
    /* 0cee4 */ void *mUnk_0cee4;
    /* 0cee8 */ void *mUnk_0cee8;
    /* 0ceec */ u8 pad_0ceec[0x64];
    /* 0cf50 */ s32 mUnk_0cf50;
    /* 0cf54 */ s32 mUnk_0cf54;
    /* 0cf58 */ s32 mUnk_0cf58;
    /* 0cf5c */ s32 mUnk_0cf5c;
    /* 0cf60 */ u8 mUnk_0cf60;
    /* 0cf61 */ u8 mUnk_0cf61;
    /* 0cf62 */ u8 pad_0cf62[0x2];
    /* 0cf64 */ u8 mUnk_0cf64;
    /* 0cf65 */ u8 mUnk_0cf65;
    /* 0cf66 */ u8 mUnk_0cf66;
    /* 0cf67 */ u8 mUnk_0cf67;
    /* 0cf68 */ u8 pad_0cf68[0x4];
    /* 0cf6c */ u8 mUnk_0cf6c;
    /* 0cf6d */ u8 pad_0cf6d[0x1];
    /* 0cf6e */ u16 mUnk_0cf6e;
    /* 0cf70 */ u8 pad_0cf70[0x4];
    /* 0cf74 */ s32 mUnk_0cf74;
    /* 0cf78 */ u8 pad_0cf78[0x56cc];
    /* 12644 */ u8 mUnk_12644;
    /* 12645 */ u8 mUnk_12645;
    /* 12646 */ u8 pad_12646[0xa];
    /* 12650 */ u8 mUnk_12650;
    /* 12651 */ u8 pad_12651[0x1];
    /* 12652 */ u16 mUnk_12652;
    /* 12654 */ u8 pad_12654[0x9d0];
    /* 13024 */ s32 mUnk_13024;
    /* 13028 */ u16 mUnk_13028;
    /* 1302a */ u16 mUnk_1302a;
    /* 1302c */ u8 pad_1302c[0x6];
    /* 13032 */ u16 mUnk_13032;
    /* 13034 */ u16 mUnk_13034;
    /* 13036 */ u16 mUnk_13036;
    /* 13038 */ u16 mUnk_13038;
    /* 1303a */ u16 mUnk_1303a;
    /* 1303c */ u16 mUnk_1303c;
    /* 1303e */ u16 mUnk_1303e;
    /* 13040 */ u8 pad_13040[0x1350];
    /* 14390 */ void *mUnk_14390;
    /* 14394 */ s32 mUnk_14394;
    /* 14398 */ s32 mUnk_14398;
    /* 1439c */ s32 mUnk_1439c;
    /* 143a0 */ s32 mUnk_143a0;
    /* 143a4 */ u8 mUnk_143a4;
    /* 143a5 */ u8 pad_143a5[0xf];
    /* 143b4 */ s32 mUnk_143b4;
    /* 143b8 */ s32 mUnk_143b8;
    /* 143bc */ s32 mUnk_143bc;
    /* 143c0 */ s32 mUnk_143c0;
    /* 143c4 */ s32 mUnk_143c4;
    /* 143c8 */ s32 mUnk_143c8;
    /* 143cc */ u8 mUnk_143cc;
    /* 143cd */ u8 pad_143cd[0x3];
    /* 143d0 */ s32 mUnk_143d0;
    /* 143d4 */ s32 mUnk_143d4;
    /* 143d8 */ s32 mUnk_143d8;
    /* 143dc */ s32 mUnk_143dc;
    /* 143e0 */ u16 mUnk_143e0;
    /* 143e2 */ u8 pad_143e2[0x136];
    /* 14518 */ void *mUnk_14518;
    /* 1451c */ void *mUnk_1451c;
    /* 14520 */ void *mUnk_14520;
    /* 14524 */ s32 mUnk_14524;
    /* 14528 */ s32 mUnk_14528;
    /* 1452c */ s32 mUnk_1452c;
    /* 14530 */ s32 mUnk_14530;
    /* 14534 */ s32 mUnk_14534;
    /* 14538 */ s32 mUnk_14538;
    /* 1453c */ s32 mUnk_1453c;
    /* 14540 */ s32 mUnk_14540;
    /* 14544 */ u8 pad_14544[0xc0];
    /* 14604 */ u8 mUnk_14604;
    /* 14605 */ u8 mUnk_14605;
    /* 14606 */ u8 mUnk_14606;
    /* 14607 */ u8 mUnk_14607;
    /* 14608 */ u8 mUnk_14608;
};

class UnkStruct_0201ee4c : public UnkStruct_0201f518 {
public:
    UnkStruct_0201ee4c();
    virtual ~UnkStruct_0201ee4c();
    virtual void func_v2(s32 a, s32 b);
    virtual void func_v3(s32 a, s32 b);

    /* 3c3c */ s32 mUnk_3c3c;
};

class UnkStruct_0201ee88 : public UnkStruct_0201f518 {
public:
    UnkStruct_0201ee88();
    virtual ~UnkStruct_0201ee88();
    virtual void func_v2(s32 a, s32 b);
    virtual void func_v3(s32 a, s32 b);

    /* 3c3c */ s32 mUnk_3c3c;
};

struct Unk0201f034 {
    Unk0201f034();
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
};

class UnkStruct_0201f360 : public Unk0201f034, public UnkStruct_020e5454 {
public:
    UnkStruct_0201f360();
    virtual ~UnkStruct_0201f360();
    virtual UnkStruct_0201e8d0B *func_v118() = 0;
    virtual void func_v119();
};

class UnkStruct_02027774 : public UnkStruct_020074ec {
public:
    virtual ~UnkStruct_02027774();
    virtual s32 func_v2();
    virtual s32 func_v3();
};

class UnkStruct_02029434 : public Unk020295fc {
public:
    UnkStruct_02029434(u16 a, const void *b);
    virtual ~UnkStruct_02029434();
    u8 *func_02029380(u8 *a);
    void func_02029390(const void *a);

    /* 4c */ Unk0206450cB *mUnk_4c;
};

typedef struct Unk020f3988B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ s32 mUnk_04;
} Unk020f3988B;

struct Unk0202b57cC {
    /* 00 */ u32 mUnk_00_0 : 3;
    /* 00 */ u32 mUnk_00_3 : 29;
};

union Unk0202b57cD {
    /* 00 */ u32 mUnk_00;
    /* 00 */ Unk0202b57cC mUnk_00C;
};

class UnkStruct_0202b57c : public UnkStruct_0202b5b0 {
public:
    UnkStruct_0202b57c();
    virtual ~UnkStruct_0202b57c();
    void func_0202ad0c();
    void func_0202aedc();
    void func_0202af4c();
    void func_0202afc4();
    void func_0202b000();
    void func_0202b040();
    void func_0202b07c();
    void func_0202b0bc();
    void func_0202b12c();
    void func_0202b19c();
    void func_0202b214();
    void func_0202b250();
    void func_0202b290();
    void func_0202b2cc();
    void func_0202b30c();

    /* 08 */ Unk020f3988B mUnk_08[8];
    /* 48 */ Unk0202b57cD mUnk_48;
    /* 4c */ Unk0202b57cD mUnk_4c;
};

class UnkStruct_02051358 : public UnkStruct_02048acc {
public:
    UnkStruct_02051358();
    virtual ~UnkStruct_02051358();
    virtual s32 func_v2();
    virtual s32 func_v3();
    virtual s32 func_v4();
    virtual void func_v5();
    virtual s32 func_v6();
    virtual void func_v7(s32 a);
    virtual s32 func_v8();
    virtual void func_v9();
    virtual s32 func_v10();
    virtual s32 func_v11();
    virtual void func_v12();
    virtual s32 func_v13(s32 a);
    virtual void func_v14(s32 a);
    virtual s32 func_v15();
    virtual void func_v16(s32 a);
    virtual s32 func_v17();
    virtual void func_v18();
    virtual void func_v19(s32 a);
    virtual void func_v20();
    virtual s32 func_v21(s32 a);
    virtual s32 func_v22();
    virtual s32 func_v23(s32 a, s32 b);
    virtual s32 func_v24();
    virtual s32 func_v25();
    virtual s32 func_v26(s32 a);
    virtual s32 func_v27(s32 a);
    virtual s32 func_v28();
    virtual s32 func_v29();
    virtual s32 func_v30();
    virtual s32 func_v31(s32 a);
    virtual s32 func_v32();
    virtual s32 func_v33();
    virtual s32 func_v34(s32 a);
    virtual void func_v35();
    virtual s32 func_v36();
    virtual void func_v37();
    virtual void func_v38();
    virtual s32 func_v39();
    virtual s32 func_v40();
    virtual s32 func_v41();
    virtual s32 func_v42();
    virtual void func_v43(s32 a);
    virtual s32 func_v44();
    virtual s32 func_v45(s32 a);
    virtual s32 func_v46(s32 a);
    virtual s32 func_v47(s32 a);
    virtual s32 func_v48(s32 a);
    virtual s32 func_v49(s32 a);
    virtual s32 func_v50(s32 a);
    virtual s32 func_v51();
    virtual s32 func_v52(s32 a);
    virtual s32 func_v53();
    virtual s32 func_v54(s32 a);
    virtual s32 func_v55();
    virtual s32 func_v56(s32 a);
    virtual s32 func_v57();
    virtual s32 func_v58();
    virtual s32 func_v59();
    virtual s32 func_v60();
    virtual void func_v61();
    virtual void func_v62(s32 a);
    virtual void func_v63();
    virtual s32 func_v64();
    virtual s32 func_v65();
    virtual s32 func_v66();
    virtual s32 func_v67(s32 a);
    virtual s32 func_v68();
    virtual s32 func_v69();
    virtual s32 func_v70(s32 a);
    virtual s32 func_v71(s32 a);
    virtual void func_v72(s32 a);
    virtual s32 func_v73();
    virtual s32 func_v74();
    virtual s32 func_v75();
    virtual s32 func_v76(s32 a);
    virtual s32 func_v77();
    virtual s32 func_v78();
    virtual void func_v79(s32 a, s32 b);
    virtual s32 func_v80(s32 a);
    virtual s32 func_v81(s32 a);
    virtual s32 func_v82();
    virtual s32 func_v83();
};

class UnkStruct_020519cc;

class UnkStruct_020553c0 : public UnkStruct_0201d610 {
public:
    UnkStruct_020553c0();
    virtual ~UnkStruct_020553c0();
    virtual void func_v2();
    virtual void func_v3();

    /* 0c */ void *mUnk_0c;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 pad_12[0x6];
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 pad_1c[0x4];
    /* 20 */ u16 mUnk_20;
    /* 22 */ u8 pad_22[0x2];
    /* 24 */ void *mUnk_24;
    /* 28 */ void *mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34;
    /* 36 */ s16 mUnk_36;
    /* 38 */ s16 mUnk_38;
    /* 3a */ u8 pad_3a[0x2];
    /* 3c */ void *mUnk_3c;
    /* 40 */ u8 mUnk_40;
    /* 41 */ u8 mUnk_41;
    /* 42 */ u8 mUnk_42;
    /* 43 */ u8 mUnk_43;
    /* 44 */ u8 mUnk_44;
    /* 45 */ u8 pad_45[0x1];
    /* 46 */ s16 mUnk_46;
    /* 48 */ u16 mUnk_48;
    /* 4a */ u16 mUnk_4a;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ u8 pad_50[0x8];
    /* 58 */ u16 mUnk_58;
    /* 5a */ u16 mUnk_5a;
    /* 5c */ u8 pad_5c[0x4];
    /* 60 */ void *mUnk_60;
    /* 64 */ void *mUnk_64;
    /* 68 */ void *mUnk_68;
    /* 6c */ s32 mUnk_6c;
    /* 70 */ s32 mUnk_70;
    /* 74 */ void *mUnk_74;
    /* 78 */ void *mUnk_78;
    /* 7c */ void *mUnk_7c;
    /* 80 */ void *mUnk_80;
    /* 84 */ u16 mUnk_84;
    /* 86 */ u16 mUnk_86;
    /* 88 */ s32 mUnk_88;
    /* 8c */ s32 mUnk_8c;
    /* 90 */ s32 mUnk_90;
    /* 94 */ s32 mUnk_94;
    /* 98 */ u8 pad_98[0x40];
    /* d8 */ u16 mUnk_d8;
    /* da */ u8 pad_da[0x2];
    /* dc */ void *mUnk_dc;
    /* e0 */ s32 mUnk_e0;
    /* e4 */ u8 pad_e4[0x4];
    /* e8 */ s16 mUnk_e8;
    /* ea */ s16 mUnk_ea;
    /* ec */ s16 mUnk_ec;
    /* ee */ s16 mUnk_ee;
    /* f0 */ s16 mUnk_f0;
    /* f2 */ s16 mUnk_f2;
    /* f4 */ s16 mUnk_f4;
    /* f6 */ s16 mUnk_f6;
};

struct Unk0205c1fcA {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

struct Unk0205d34cA {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
};

class UnkStruct_020346f0;

class UnkStruct_0205b6a0 : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205b6a0(Unk02040018E *a);
    virtual ~UnkStruct_0205b6a0();
    void func_0205c70c(s32 a, s32 b);
    UnkStruct_020346f0 *func_0205c7c8(UnkStruct_020346f0 *a, s32 b);
    s32 func_0205b6d4();
    s32 func_0205b6e4();
    s32 func_0205b6f4();
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();

    /* 80 */ s32 mUnk_80;
    /* 84 */ u8 mUnk_84;
    /* 85 */ u8 pad_85[0x3];
    /* 88 */ Unk0205dbd4B mUnk_88[4];
};

class UnkStruct_0205b704 : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205b704(Unk02040018E *a);
    virtual ~UnkStruct_0205b704();
    virtual Unk02003260A *func_v26();

    /* 80 */ Unk02003260G mUnk_80;
};

class UnkStruct_0205b738 : public UnkStruct_0205dbd4, public UnkStruct_0205bf34 {
public:
    UnkStruct_0205b738(Unk02040018E *a);
    virtual ~UnkStruct_0205b738();
    virtual void func_v4();
};

class UnkStruct_0205bc3c : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205bc3c(Unk02040018E *a, s32 b, s32 c);
    virtual ~UnkStruct_0205bc3c();
    void func_0205ba44();
    void func_0205bafc(s32 a);
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();
    virtual s32 func_v9(UnkStruct_02053f40 *a, s32 b);
    virtual void func_v27(s32 a);
    virtual void func_v28(s32 a);

    /* 80 */ u8 mUnk_80;
    /* 81 */ u8 pad_81[0x3];
    /* 84 */ s32 mUnk_84;
    /* 88 */ s32 mUnk_88;
    /* 8c */ s32 mUnk_8c;
    /* 90 */ s32 mUnk_90;
    /* 94 */ s32 mUnk_94;
    /* 98 */ Unk0205ed84 *mUnk_98;
};

class UnkStruct_0205c1fc : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205c1fc(Unk02040018E *a);
    virtual ~UnkStruct_0205c1fc();
    s32 func_0205c3f4(Vec3 *a);
    virtual void func_v4();
    virtual void func_v5();
    virtual Vec3 func_v22(Vec3 *a);
    virtual s32 func_v23();
    virtual s32 func_v24();
    virtual s32 func_v25();

    /* 80 */ Unk0205c1fcA *mUnk_80;
    /* 84 */ s32 mUnk_84;
    /* 88 */ s32 mUnk_88;
};

class UnkStruct_0205cb68 : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205cb68(Unk02040018E *a);
    virtual ~UnkStruct_0205cb68();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v31(s32 a);
    virtual void func_v32(s32 a);

    /* 80 */ s32 mUnk_80;
    /* 84 */ u16 mUnk_84;
    /* 86 */ u16 mUnk_86;
};

class UnkStruct_0205cdb0 : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205cdb0(Unk02040018E *a);
    virtual ~UnkStruct_0205cdb0();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v29(s32 a);
    virtual void func_v30(s32 a);

    /* 80 */ s32 mUnk_80;
    /* 84 */ u16 mUnk_84;
    /* 86 */ u16 mUnk_86;
};

struct Unk0205d0d4A {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
};

class UnkStruct_0205ceb0 : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205ceb0(Unk02040018E *a);
    virtual ~UnkStruct_0205ceb0();
    virtual void func_v4();
    virtual void func_v5();

    /* 80 */ Unk0205d0d4A *mUnk_80;
    /* 84 */ s32 mUnk_84;
};

class UnkStruct_0205d34c : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205d34c(Unk02040018E *a, Unk0205d34cA *b, s32 c);
    virtual ~UnkStruct_0205d34c();
    void func_0205d254(s32 a);
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();

    /* 80 */ s32 mUnk_80;
    /* 84 */ Unk0205d34cA *mUnk_84;
    /* 88 */ Unk02003260G *mUnk_88;
    /* 8c */ Unk0205dbd4B mUnk_8c[9];
};

class UnkStruct_0205d950 : public UnkStruct_0205dbd4 {
public:
    UnkStruct_0205d950(Unk02040018E *a);
    virtual ~UnkStruct_0205d950();
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();
    virtual Vec3 func_v10(Vec3 *a);
    void func_0205d9c4();

    /* 80 */ s32 mUnk_80;
    /* 84 */ u16 mUnk_84;
    /* 86 */ u16 mUnk_86;
    /* 88 */ s32 mUnk_88;
};

class UnkStruct_02060c18 : public UnkStruct_02060f88 {
public:
    UnkStruct_02060c18();
    virtual ~UnkStruct_02060c18();
    virtual s32 func_v2();

    /* 4a */ u8 mUnk_4a;
    /* 4b */ u8 mUnk_4b;
    /* 4c */ void *mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */ s32 mUnk_58;
};

class UnkStruct_02062e84 : public Unk020295fc {
public:
    virtual ~UnkStruct_02062e84();
};

class UnkStruct_02066b4c : public Unk02007048 {
public:
    UnkStruct_02066b4c();
    UnkStruct_02066b4c(const void *b, s32 c);
    UnkStruct_02066b4c(char *b);
    virtual ~UnkStruct_02066b4c();

    /* 2b0 */ Unk0206450cB *mUnk_2b0;
    /* 2b4 */ s8 mUnk_2b4;
    /* 2b5 */ u8 mUnk_2b5;
};

class UnkStruct_02066e28 : public UnkStruct_020074ec {
public:
    UnkStruct_02066e28();
    virtual ~UnkStruct_02066e28();
    virtual s32 func_v2();
    virtual s32 func_v3();

    /* 02d */ u8 pad_02d[0x3];
    /* 030 */ s32 mUnk_030;
    /* 034 */ u8 mUnk_034;
    /* 035 */ u8 mUnk_035;
    /* 036 */ u8 pad_036[0xfa];
    /* 130 */ s32 mUnk_130;
    /* 134 */ s32 mUnk_134;
    /* 138 */ s32 mUnk_138;
};

class UnkStruct_0206fd84 : public Unk020295fc {
public:
    virtual ~UnkStruct_0206fd84() {}
    virtual void func_v4();
};

class UnkStruct_0206fdb4 : public UnkStruct_0206fd84 {
public:
    UnkStruct_0206fdb4();
    virtual ~UnkStruct_0206fdb4();
    virtual s32 func_v2();

    /* 4c */ u8 pad_4c[0x20];
    /* 6c */ void *mUnk_6c;
    /* 70 */ s16 mUnk_70;
    /* 72 */ s16 mUnk_72;
    /* 74 */ s16 mUnk_74;
    /* 76 */ s16 mUnk_76;
    /* 78 */ s16 mUnk_78;
    /* 7a */ u8 mUnk_7a;
    /* 7b */ u8 mUnk_7b;
    /* 7c */ u8 mUnk_7c;
    /* 7d */ u8 pad_7d[0x3];
    /* 80 */ void *mUnk_80;
};

class UnkStruct_0206fdf4 : public Unk020295fc {
public:
    virtual ~UnkStruct_0206fdf4();
    virtual void func_v3();
    virtual void func_v4();

    /* 4c */ void *mUnk_4c;
};

class UnkStruct_0206fe3c : public UnkStruct_0206fd84 {
public:
    virtual ~UnkStruct_0206fe3c();
    virtual s32 func_v2();

    /* 4c */ u8 pad_4c[0x18];
    /* 64 */ signed char mUnk_64;
    /* 65 */ u8 pad_65[0x7];
    /* 6c */ void *mUnk_6c;
};

struct Unk020737c8B {
    /* 00 */ signed char mUnk_00;
    /* 01 */ signed char mUnk_01;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
};

class Unk020737c8C {
public:
    virtual void vfunc_0();
    virtual void vfunc_1(s32 a);
    virtual void vfunc_2(s32 a);
};

class UnkStruct_020737c8 : public UnkStruct_02071058, public UnkStruct_0201d69c {
public:
    s32 func_020717f8(u16 a, u16 b);
    UnkStruct_020737c8(const Unk020737c8D &a);
    virtual ~UnkStruct_020737c8();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9();
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();
    virtual void func_v26();
    virtual void func_v27();

    /* 0050 */ UnkStruct_020b7ac8 mUnk_0050;
    /* 0060 */ u8 pad_0060[0x4400];
    /* 4460 */ Unk02096248 mUnk_4460;
    /* 4484 */ u8 pad_4484[0x92];
    /* 4516 */ u8 pad_4516[0x176e];
    /* 5c84 */ u8 mUnk_5c84[0x1000];
    /* 6c84 */ u8 pad_6c84[0x800];
    /* 7484 */ void *mUnk_7484;
    /* 7488 */ void *mUnk_7488;
    /* 748c */ void *mUnk_748c;
    /* 7490 */ void *mUnk_7490;
    /* 7494 */ void *mUnk_7494;
    /* 7498 */ Unk0202ba08 mUnk_7498;
    /* 74c0 */ Unk0202ba08 mUnk_74c0;
    /* 74e8 */ Unk0202ba08 mUnk_74e8;
    /* 7510 */ Unk0202ba08 mUnk_7510;
    /* 7538 */ void *mUnk_7538;
    /* 753c */ void *mUnk_753c;
    /* 7540 */ void *mUnk_7540;
    /* 7544 */ void *mUnk_7544;
    /* 7548 */ void *mUnk_7548;
    /* 754c */ void *mUnk_754c;
    /* 7550 */ void *mUnk_7550;
    /* 7554 */ void *mUnk_7554;
    /* 7558 */ s32 mUnk_7558;
    /* 755c */ s32 mUnk_755c;
    /* 7560 */ void *mUnk_7560;
    /* 7564 */ s32 mUnk_7564;
    /* 7568 */ s32 mUnk_7568;
    /* 756c */ s32 mUnk_756c;
    /* 7570 */ Unk0208fc40 *mUnk_7570[6];
    /* 7588 */ Unk020295fc *mUnk_7588[6];
    /* 75a0 */ Unk0208fc40 *mUnk_75a0;
    /* 75a4 */ Unk0208fc40 *mUnk_75a4[2];
    /* 75ac */ Unk020295fc *mUnk_75ac;
    /* 75b0 */ Unk020295fc *mUnk_75b0;
    /* 75b4 */ void *mUnk_75b4;
    /* 75b8 */ u8 pad_75b8[0x11];
    /* 75c9 */ u8 mUnk_75c9;
    /* 75ca */ u8 pad_75ca[0x2];
    /* 75cc */ u8 mUnk_75cc;
    /* 75cd */ u8 pad_75cd[0x1b];
    /* 75e8 */ void *mUnk_75e8;
    /* 75ec */ Unk020737c8B *mUnk_75ec;
    /* 75f0 */ u8 mUnk_75f0[0x50];
    /* 7640 */ u8 mUnk_7640;
    /* 7641 */ u8 pad_7641[0x3];
    /* 7644 */ s32 mUnk_7644;
    /* 7648 */ s16 mUnk_7648;
    /* 764a */ u8 mUnk_764a;
    /* 764b */ u8 mUnk_764b;
    /* 764c */ u8 mUnk_764c;
    /* 764d */ u8 mUnk_764d;
    /* 764e */ u8 mUnk_764e;
};

class UnkStruct_02076100 : public UnkStruct_02071058 {
public:
    UnkStruct_02076100();
    virtual ~UnkStruct_02076100();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10(s32 a);
    virtual void func_v11(s32 a);
    virtual void func_v12(s32 a);
    virtual void func_v13(s32 a);
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual void func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25(s32 a);

    /* 0042 */ u8 pad_0042[0xac2];
    /* 0b04 */ Unk02096248 mUnk_0b04;
    /* 0b28 */ u8 pad_0b28[0x97c];
};

class UnkStruct_02077694 : public UnkStruct_02071058 {
public:
    UnkStruct_02077694();
    virtual ~UnkStruct_02077694();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10(s32 a);
    virtual void func_v11(s32 a);
    virtual void func_v12(s32 a);
    virtual void func_v13(s32 a);
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16(s32 a);
    virtual void func_v17(s32 a, s32 b);
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21(s32 a, s32 b);
    virtual void func_v22();
    virtual void func_v23(s32 *a);
    virtual void func_v24();
    virtual void func_v25();

    /* 0042 */ u8 pad_0042[0x1302];
    /* 1344 */ Unk02096248 mUnk_1344;
    /* 1368 */ u8 pad_1368[0x2a60];
};

class UnkStruct_020780b4 : public UnkStruct_0207890c {
public:
    UnkStruct_020780b4(s16 a, s16 b);
    virtual ~UnkStruct_020780b4();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();

    void func_02077f08(s32 a, s32 b, s32 c, s32 d, u8 e);
    void func_02077f80();

    /* 1b */ u8 pad_1b[0x1];
    /* 1c */ void *mUnk_1c;
    /* 20 */ Unk020295fc *mUnk_20;
    /* 24 */ void *mUnk_24;
    /* 28 */ void **mUnk_28;
    /* 2c */ s16 mUnk_2c;
};

class UnkStruct_02078384 : public UnkStruct_0207890c {
public:
    UnkStruct_02078384(s16 a, s16 b);
    virtual ~UnkStruct_02078384();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();

    void func_02078150(u32 a);
    void func_02078154();
    void func_02078238(s32 a, s32 b, s32 c, u32 d, u8 e);
    void func_020782a0();

    /* 1b */ u8 pad_1b[0x1];
    /* 1c */ void *mUnk_1c;
    /* 20 */ Unk020295fc *mUnk_20[5];
    /* 34 */ u32 mUnk_34;
};

class UnkStruct_02078580 : public UnkStruct_0207890c {
public:
    UnkStruct_02078580(s16 a, s16 b);
    virtual ~UnkStruct_02078580();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();

    void func_020784ec();

    /* 1b */ u8 pad_1b[0x1];
    /* 1c */ void *mUnk_1c;
    /* 20 */ void **mUnk_20;
    /* 24 */ s16 mUnk_24;
};

class Unk0208fc40;
struct Unk020295fc;

struct Unk0207e554H {
    /* 00 */ u8 pad_00[0x50];
    /* 50 */ u16 mUnk_50;
    /* 52 */ u16 mUnk_52;
};

struct Unk0207e554D {
    /* 00 */ void *mUnk_00;
    /* 04 */ u8 pad_04[0x64];
    /* 68 */ signed char mUnk_68;
    /* 69 */ u8 pad_69[0x7];
    /* 70 */ Unk020295fc *mUnk_70;
    /* 74 */ u8 pad_74[0xb];
    /* 7f */ u8 mUnk_7f;
    /* 80 */ u8 mUnk_80;
    /* 81 */ u8 pad_81[0x3];
    /* 84 */ Unk0208f8c8A *mUnk_84;
};

struct Unk0207e554C {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s16 mUnk_0c;
};

struct Unk0207e554B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
};

struct Unk0207e554F {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u16 mUnk_1a;
};

class Unk0207e554G {
public:
    virtual void func_v0();
    virtual void func_v1();
    virtual void func_v2(s32 a);
};

struct Unk02083c0c {
    Unk02083c0c() : mUnk_00(0), mUnk_04(0), mUnk_08(0), mUnk_0c(0), mUnk_10(0), mUnk_14(1) {}
    ~Unk02083c0c();

    /* 00 */ void *mUnk_00;
    /* 04 */ Unk0207e554C *mUnk_04;
    /* 08 */ Unk0207e554B *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mUnk_14;
};

class UnkStruct_0207e554 : public UnkStruct_02071058 {
public:
    void func_02078df0(u16 a);
    void func_0207932c(s32 a);
    void func_020789b4();
    void func_02078ac0();
    void func_02078b74();
    void func_02078c98(u8 a);
    void func_02078cdc();
    void func_02079d88();
    void func_02079dd8();
    s32 func_02079f04(s32 a);
    s32 func_02079f60(s32 a);
    s32 func_02079fbc(s32 a);
    s32 func_0207a018(s32 a);
    void func_0207a074();
    void func_0207a0e8(Unk0207e554F *a);
    void func_0207a148(Unk0207e554F *a);
    void func_0207a1a8();
    void func_0207a2e4(Unk0207e554F *a);
    void func_0207a350();
    void func_0207a3ac(Unk0207e554F *a);
    void func_0207a418();
    void func_0207a524();
    void func_0207a630();
    void func_0207a6c8(Unk0207e554F *a);
    void func_0207a728(Unk0207e554F *a);
    void func_0207a788(Unk0207e554F *a);
    void func_0207a7f4(Unk0207e554F *a);
    u16 func_0207a8c0(Unk0207e554F *a, u16 b);
    void func_0207a9a0();
    void func_0207ab7c(s32 a);
    void func_0207abcc(s32 a, s32 b, s32 c, s32 d, s32 e);
    void func_0207ac7c(s32 a);
    void func_0207acdc();
    void func_0207b038();
    void func_0207b554();
    void func_0207b724(s32 a);
    void func_0207b7c0(s32 a, s32 b);
    void func_0207ba68(s32 a);
    void func_0207babc();
    void func_0207bb48();
    void func_0207bc10();
    void func_0207bd4c();
    void func_0207be3c();
    void func_0207bf94();
    void func_0207bfe8();
    void func_0207c088();
    void func_0207c108();
    void func_0207c338();
    void func_0207c418();
    void func_0207c450();
    void func_0207c718();
    void func_0207c73c();
    void func_0207c77c();
    void func_0207c8a4();
    void func_0207c9e8();
    void func_0207ca44();
    void func_0207ca94();
    void func_0207cb08();
    void func_0207cb7c();
    void func_0207cc14();
    void func_0207cd5c();
    void func_0207ce64();
    void func_0207cf8c();
    void func_0207cfe8();
    void func_0207d128();
    void func_0207d198();
    void func_0207d270();
    void func_0207d670();
    void func_0207d7e8();
    void func_0207d860();
    void func_0207da4c();
    s32 func_0207e0a4();
    s32 func_0207e15c();
    void func_0207e20c();
    void func_0207dae0();
    UnkStruct_0207e554();
    virtual ~UnkStruct_0207e554();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual void func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();
    virtual void func_v26();
    virtual void func_v27();

    /* 0042 */ u8 pad_0042[0x2];
    /* 0044 */ u8 mUnk_0044;
    /* 0045 */ u8 pad_0045[0xb];
    /* 0050 */ u32 mUnk_0050;
    /* 0054 */ u8 pad_0054[0x117c];
    /* 11d0 */ u32 mUnk_11d0;
    /* 11d4 */ u8 pad_11d4[0x2dbc];
    /* 3f90 */ Unk02096248 mUnk_3f90;
    /* 3fb4 */ u32 mUnk_3fb4;
    /* 3fb8 */ u8 pad_3fb8[0x55e];
    /* 4516 */ u8 pad_4516[0x1a9e];
    /* 5fb4 */ u8 mUnk_5fb4[0x1000];
    /* 6fb4 */ void *mUnk_6fb4;
    /* 6fb8 */ void *mUnk_6fb8;
    /* 6fbc */ void *mUnk_6fbc;
    /* 6fc0 */ void *mUnk_6fc0;
    /* 6fc4 */ Unk0202ba08 mUnk_6fc4;
    /* 6fec */ u8 pad_6fec[0x28];
    /* 7014 */ Unk0202ba08 mUnk_7014;
    /* 703c */ Unk0202b680 mUnk_703c;
    /* 7048 */ u8 pad_7048[0x1c];
    /* 7064 */ void *mUnk_7064;
    /* 7068 */ void *mUnk_7068;
    /* 706c */ void *mUnk_706c;
    /* 7070 */ void *mUnk_7070;
    /* 7074 */ void *mUnk_7074;
    /* 7078 */ void *mUnk_7078;
    /* 707c */ Unk0208fc40 *mUnk_707c[3];
    /* 7088 */ Unk0207e554D *mUnk_7088[16];
    /* 70c8 */ Unk020295fc *mUnk_70c8[14];
    /* 7100 */ Unk020295fc *mUnk_7100[10];
    /* 7128 */ Unk020295fc *mUnk_7128[7];
    /* 7144 */ Unk020295fc *mUnk_7144[3];
    /* 7150 */ Unk02083c0c mUnk_7150;
    /* 7168 */ u8 pad_7168[0xe4c];
    /* 7fb4 */ s32 mUnk_7fb4;
    /* 7fb8 */ u16 mUnk_7fb8;
    /* 7fba */ u16 mUnk_7fba;
    /* 7fbc */ u16 mUnk_7fbc;
    /* 7fbe */ u16 mUnk_7fbe;
    /* 7fc0 */ void *mUnk_7fc0;
    /* 7fc4 */ u16 mUnk_7fc4;
    /* 7fc6 */ u16 mUnk_7fc6;
    /* 7fc8 */ u8 mUnk_7fc8;
    /* 7fc9 */ u8 pad_7fc9[0x1];
    /* 7fca */ u16 mUnk_7fca[214];
    /* 8176 */ u8 pad_8176[0x2];
    /* 8178 */ s32 mUnk_8178;
    /* 817c */ s32 mUnk_817c;
    /* 8180 */ s32 mUnk_8180;
    /* 8184 */ s32 mUnk_8184;
    /* 8188 */ s32 mUnk_8188;
    /* 818c */ s32 mUnk_818c;
    /* 8190 */ s32 mUnk_8190;
    /* 8194 */ s32 mUnk_8194;
    /* 8198 */ s32 mUnk_8198;
    /* 819c */ s32 mUnk_819c;
    /* 81a0 */ s16 mUnk_81a0;
    /* 81a2 */ s16 mUnk_81a2;
    /* 81a4 */ u8 mUnk_81a4;
    /* 81a5 */ u8 mUnk_81a5;
    /* 81a6 */ u8 mUnk_81a6;
    /* 81a7 */ u8 mUnk_81a7;
    /* 81a8 */ u8 mUnk_81a8;
    /* 81a9 */ u8 mUnk_81a9;
    /* 81aa */ u8 mUnk_81aa;
    /* 81ab */ u8 mUnk_81ab;
    /* 81ac */ u8 mUnk_81ac;
    /* 81ad */ u8 mUnk_81ad;
    /* 81ae */ u8 mUnk_81ae;
    /* 81af */ u8 mUnk_81af;
    /* 81b0 */ u8 mUnk_81b0;
};

class UnkStruct_020837b4 : public UnkStruct_02071058 {
public:
    UnkStruct_020837b4(const Unk020737c8D &a);
    virtual ~UnkStruct_020837b4();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6(s32 a, s32 b, s32 c);
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10(s32 a);
    virtual s32 func_v11(s32 a, s32 b, s32 c);
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20(s32 a, s32 b);
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();
    virtual s32 func_v26() = 0;
    virtual void func_v27() = 0;
    virtual void func_v28() = 0;
    virtual void func_v29() = 0;
    virtual void func_v30() = 0;
    virtual void func_v31() = 0;
    virtual void func_v32() = 0;

    /* 0042 */ u8 pad_0042[0x2];
    /* 0044 */ u32 mUnk_0044;
    /* 0048 */ u8 pad_0048[0x1188];
    /* 11d0 */ u32 mUnk_11d0;
    /* 11d4 */ u8 pad_11d4[0x1630];
    /* 2804 */ Unk02096248 mUnk_2804;
    /* 2828 */ u8 pad_2828[0x1cee];
    /* 4516 */ u8 pad_4516[0xb12];
    /* 5028 */ void *mUnk_5028;
    /* 502c */ void *mUnk_502c;
    /* 5030 */ void *mUnk_5030;
    /* 5034 */ void *mUnk_5034;
    /* 5038 */ Unk0202c330 mUnk_5038;
    /* 5060 */ Unk0202c330 mUnk_5060;
    /* 5088 */ Unk0202c330 mUnk_5088;
    /* 50b0 */ Unk0202c330 mUnk_50b0;
    /* 50d8 */ UnkStruct_0208eebc mUnk_50d8;
    /* 5148 */ s32 mUnk_5148;
    /* 514c */ Unk02083c0c mUnk_514c;
    /* 5164 */ UnkStruct_0208e818 mUnk_5164;
    /* 5fbc */ u8 mUnk_5fbc;
    /* 5fbd */ u8 mUnk_5fbd;
};

class UnkStruct_02085060 : public UnkStruct_0208a0b4 {
public:
    UnkStruct_02085060(s32 *a);
    virtual ~UnkStruct_02085060();
    void func_02084888();
    void func_02084af8();
    void func_02084df8(u8 a);
    void func_02084e0c();
    s32 func_02084ec4();
    void func_020845f4();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();
    virtual s32 func_v26() = 0;

    /* 4516 */ u8 pad_4516[0x2];
    /* 4518 */ u8 mUnk_4518[0x140];
    /* 4658 */ u8 pad_4658[0x2980];
    /* 6fd8 */ void *mUnk_6fd8;
    /* 6fdc */ void *mUnk_6fdc;
    /* 6fe0 */ Unk0202c330 mUnk_6fe0;
    /* 7008 */ Unk0202c330 mUnk_7008;
    /* 7030 */ void *mUnk_7030;
    /* 7034 */ s32 mUnk_7034;
    /* 7038 */ void *mUnk_7038;
    /* 703c */ void *mUnk_703c[2];
    /* 7044 */ Unk0208fc40 *mUnk_7044[5];
    /* 7058 */ u8 mUnk_7058;
    /* 7059 */ u8 mUnk_7059;
    /* 705a */ u8 mUnk_705a;
    /* 705b */ u8 mUnk_705b;
    /* 705c */ u8 mUnk_705c;
    /* 705d */ u8 pad_705d[0x3];
    /* 7060 */ s32 mUnk_7060;
};

class UnkStruct_02085adc : public UnkStruct_02071058 {
public:
    UnkStruct_02085adc();
    virtual ~UnkStruct_02085adc();
    s32 func_020858b8(u16 a, u16 b);
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();
    virtual void func_v26() = 0;
    virtual void func_v27() = 0;

    /* 0042 */ u8 pad_0042[0x2082];
    /* 20c4 */ Unk02096248 mUnk_20c4;
    /* 20e8 */ u8 pad_20e8[0x1800];
    /* 38e8 */ void *mUnk_38e8;
    /* 38ec */ void *mUnk_38ec;
    /* 38f0 */ u8 pad_38f0[0xc26];
    /* 4516 */ u8 pad_4516[0x276];
    /* 478c */ s32 mUnk_478c;
    /* 4790 */ u16 mUnk_4790;
    /* 4792 */ u16 mUnk_4792;
    /* 4794 */ u16 mUnk_4794;
    /* 4796 */ u16 mUnk_4796;
    /* 4798 */ u8 pad_4798[0x6c];
    /* 4804 */ s32 mUnk_4804;
    /* 4808 */ u8 pad_4808[0x4];
    /* 480c */ s32 mUnk_480c;
    /* 4810 */ u8 mUnk_4810;
    /* 4811 */ u8 mUnk_4811;
};

class UnkStruct_020873ec : public UnkStruct_02071058 {
public:
    UnkStruct_020873ec(const Unk020737c8D &a);
    virtual ~UnkStruct_020873ec();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();
    virtual s32 func_v26() = 0;
    virtual void func_v27(s32 a) = 0;
    virtual s32 func_v28() = 0;
    virtual void func_v29();
    s32 func_02086aec(u16 a, u16 b);
    void func_02086b78(s32 a);
    void func_02086ba4();
    void func_02086bd4();
    void func_02086cec();
    void func_020872ec(u16 *a, const u16 *b);

    /* 0042 */ u8 pad_0042[0x2082];
    /* 20c4 */ Unk02096248 mUnk_20c4;
    /* 20e8 */ u8 pad_20e8[0x1800];
    /* 38e8 */ void *mUnk_38e8;
    /* 38ec */ void *mUnk_38ec;
    /* 38f0 */ Unk0202c330 mUnk_38f0;
    /* 3918 */ Unk0202c330 mUnk_3918;
    /* 3940 */ UnkStruct_0208e818 mUnk_3940;
    /* 4798 */ UnkStruct_0208eebc mUnk_4798;
    /* 4808 */ UnkStruct_0208fbf8 mUnk_4808;
    /* 54d0 */ s32 mUnk_54d0;
    /* 54d4 */ s32 mUnk_54d4;
    /* 54d8 */ s32 mUnk_54d8;
    /* 54dc */ u8 mUnk_54dc;
    /* 54dd */ u8 mUnk_54dd;
    /* 54de */ u8 pad_54de[0x2];
    /* 54e0 */ void *mUnk_54e0;
    /* 54e4 */ Unk020295fc *mUnk_54e4[2];
    /* 54ec */ UnkStruct_0208ddd4 *mUnk_54ec;
    /* 54f0 */ u16 mUnk_54f0;
    /* 54f2 */ u16 mUnk_54f2;
    /* 54f4 */ u8 mUnk_54f4;
};

class UnkStruct_0208880c : public UnkStruct_0208a0b4 {
public:
    UnkStruct_0208880c(s32 *a);
    virtual ~UnkStruct_0208880c();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9();
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();

    /* 4516 */ u8 pad_4516[0x802];
    /* 4d18 */ void *mUnk_4d18;
    /* 4d1c */ Unk0202c330 mUnk_4d1c;
    /* 4d44 */ u8 mUnk_4d44;
};

class UnkStruct_02089174 : public UnkStruct_0208a0b4 {
public:
    UnkStruct_02089174(s32 *a);
    virtual ~UnkStruct_02089174();
    virtual s32 func_02088c34();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9();
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();

    /* 4516 */ u8 pad_4516[0x802];
    /* 4d18 */ void *mUnk_4d18;
    /* 4d1c */ Unk0202c330 mUnk_4d1c;
    /* 4d44 */ UnkStruct_02097b48 *mUnk_4d44;
    /* 4d48 */ UnkStruct_0209a610 *mUnk_4d48;
    /* 4d4c */ UnkStruct_0208eebc mUnk_4d4c;
    /* 4dbc */ u8 mUnk_4dbc;
    /* 4dbd */ u8 mUnk_4dbd;
};

class UnkStruct_0208bf1c : public UnkStruct_02071058 {
public:
    UnkStruct_0208bf1c(s32 *a);
    virtual ~UnkStruct_0208bf1c();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10(s32 a);
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19(s32 a, s32 b, s32 c);
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();
    virtual void func_v26() = 0;
    virtual void func_v27() = 0;
    virtual void func_v28() = 0;
    virtual s32 func_v29(s32 a) = 0;

    /* 0042 */ u8 pad_0042[0x2f42];
    /* 2f84 */ Unk02096248 mUnk_2f84;
    /* 2fa8 */ u8 pad_2fa8[0x156e];
    /* 4516 */ u8 pad_4516[0x1292];
    /* 57a8 */ void *mUnk_57a8;
    /* 57ac */ void *mUnk_57ac;
    /* 57b0 */ void *mUnk_57b0;
    /* 57b4 */ void *mUnk_57b4;
    /* 57b8 */ u8 pad_57b8[0x28];
    /* 57e0 */ Unk0202b680 mUnk_57e0;
    /* 57ec */ u8 pad_57ec[0x6c];
    /* 5858 */ void *mUnk_5858;
    /* 585c */ void *mUnk_585c;
    /* 5860 */ Unk020295fc *mUnk_5860[0x15];
    /* 58b4 */ Unk020295fc *mUnk_58b4[0x1e];
    /* 592c */ u8 pad_592c[0x40];
    /* 596c */ void *mUnk_596c;
    /* 5970 */ u8 pad_5970[0x28];
    /* 5998 */ s32 mUnk_5998;
    /* 599c */ s32 mUnk_599c;
    /* 59a0 */ s32 mUnk_59a0;
    /* 59a4 */ UnkStruct_0209a610 *mUnk_59a4;
    /* 59a8 */ s32 mUnk_59a8;
    /* 59ac */ s32 mUnk_59ac;
    /* 59b0 */ u8 mUnk_59b0;
    /* 59b1 */ u8 mUnk_59b1;
};

class UnkStruct_0208c8b4 : public UnkStruct_02071058 {
public:
    UnkStruct_0208c8b4();
    virtual ~UnkStruct_0208c8b4();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(s32 a);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10(s32 a);
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual void func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();

    /* 0042 */ u8 pad_0042[0x802];
    /* 0844 */ void *mUnk_0844;
    /* 0848 */ Unk0202c330 mUnk_0848;
    /* 0870 */ UnkStruct_0208eebc mUnk_0870;
    /* 08e0 */ s32 mUnk_08e0;
    /* 08e4 */ u8 mUnk_08e4;
};

class UnkStruct_0208e180 : public Unk020295fc {
public:
    virtual ~UnkStruct_0208e180();
    virtual s32 func_v2();

    /* 4c */ void *mUnk_4c;
    /* 50 */ s16 mUnk_50;
    /* 52 */ s16 mUnk_52;
};

struct Unk0209a610B {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
};

class UnkStruct_0209a610 : public UnkStruct_02097ef0 {
public:
    UnkStruct_0209a610(s32 b, s32 c, s32 d, s32 e, s32 f);
    UnkStruct_0209a610(Unk0209a3a8 *b);

    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    virtual void func_v0();
    virtual s32 func_v1();
    ~UnkStruct_0209a610();

    /* 1c */ Unk02097f4c mUnk_1c;
    /* 48 */ u16 *mUnk_48;
    /* 4c */ u8 mUnk_4c;
    /* 4d */ u8 mUnk_4d;
    /* 4e */ u8 mUnk_4e;
    /* 4f */ u8 mUnk_4f;
    /* 50 */ u8 mUnk_50;
    /* 51 */ u8 mUnk_51;
    /* 52 */ u8 mUnk_52;
    /* 53 */ u8 mUnk_53;
    /* 54 */ u8 mUnk_54;
    /* 55 */ u8 mUnk_55;
    /* 56 */ u8 mUnk_56;
    /* 57 */ u8 mUnk_57;
    /* 58 */ u8 mUnk_58;
    /* 59 */ u8 mUnk_59;
    /* 5a */ u8 mUnk_5a;
    /* 5b */ u8 mUnk_5b;
    /* 5c */ void *mUnk_5c;
    /* 60 */ u8 *mUnk_60;
    /* 64 */ Unk020b5214B **mUnk_64;
    /* 68 */ Unk020b5214B **mUnk_68;
    /* 6c */ void *mUnk_6c;
    /* 70 */ u32 mUnk_70;
    /* 74 */ void *mUnk_74;
    /* 78 */ void *mUnk_78;
    /* 7c */ void *mUnk_7c;
    /* 80 */ Unk020b5214B **mUnk_80;
    /* 84 */ Unk020b5214B **mUnk_84;
    /* 88 */ u16 *mUnk_88;
    /* 8c */ u16 mUnk_8c;
    /* 8e */ u16 mUnk_8e;
    /* 90 */ u16 mUnk_90;
    /* 92 */ u16 mUnk_92;
    /* 94 */ Unk0209a610B mUnk_94;
    /* a0 */ Unk0209a610B mUnk_a0;
    /* ac */ u16 mUnk_ac[0x16];
    /* d8 */ u16 mUnk_d8;
    /* da */ u8 mUnk_da;
    /* db */ u8 mUnk_db;
    /* dc */ u8 mUnk_dc;
    /* dd */ u8 mUnk_dd;
    /* de */ u8 pad_de[0x2];
    /* e0 */ s32 mUnk_e0;
    /* e4 */ s32 mUnk_e4;
    /* e8 */ UnkStruct_0209a850 *mUnk_e8;
    /* ec */ UnkStruct_0209a850 *mUnk_ec;
    /* f0 */ u8 mUnk_f0[0x4];
    /* f4 */ u16 mUnk_f4;
    /* f6 */ u16 mUnk_f6;
    /* f8 */ UnkStruct_020b7ac8 mUnk_f8;
};

class UnkStruct_0209a850 : public Unk020295fc {
public:
    UnkStruct_0209a850(Unk020295fc &a, s32 b, s32 c, s32 d);
    UnkStruct_0209a850(s32 b, s32 c, s32 d, u8 *e);
    virtual ~UnkStruct_0209a850();

    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }

    /* 4c */ UnkStruct_0209a850 *mUnk_4c;
    /* 50 */ s32 mUnk_50;
    /* 54 */ void *mUnk_54;
    /* 58 */ u8 mUnk_58;
    /* 59 */ u8 mUnk_59;
    /* 5a */ u8 pad_5a[0x2];
    /* 5c */ void *mUnk_5c;
};

class UnkStruct_020db208 : public UnkStruct_020db2ac {
public:
    UnkStruct_020db208();
    virtual ~UnkStruct_020db208();
};

class UnkStruct_02000ef0 : public UnkStruct_02000d88 {
public:
    UnkStruct_02000ef0(u32 *a, s32 b);
    virtual ~UnkStruct_02000ef0();
};

class UnkStruct_020028f4 : public UnkStruct_020067ac {
public:
    UnkStruct_020028f4();
    virtual ~UnkStruct_020028f4();
    virtual void func_v2(s32 a);
    UnkStruct_020028f4(Unk020067acB *a, s32 b);
};

class UnkStruct_02003ca8 : public UnkStruct_0200568c {
public:
    virtual ~UnkStruct_02003ca8();
};

class UnkStruct_02006020 : public UnkStruct_02005fe8 {
public:
    virtual ~UnkStruct_02006020();
    virtual void func_v2(s32 a);

    /* 20 */ Unk02003260G mUnk_20;
    /* 28 */ u8 mUnk_28;
};

class UnkStruct_02006098 : public UnkStruct_020067ac {
public:
    UnkStruct_02006098();
    virtual ~UnkStruct_02006098();
    virtual void func_v2(s32 a);

    /* 5c */ s32 mUnk_5c;
    /* 60 */ s32 mUnk_60;
};

class UnkStruct_020060c8 : public UnkStruct_020067ac {
public:
    virtual ~UnkStruct_020060c8();
    virtual void func_v2(s32 a);

    /* 5c */ s32 mUnk_5c;
};

class UnkStruct_020060f8 : public UnkStruct_020067ac {
public:
    UnkStruct_020060f8();
    virtual ~UnkStruct_020060f8();
    virtual void func_v2(s32 a);

    /* 5c */ s32 mUnk_5c;
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 mUnk_64;
};

class UnkStruct_02006128 : public UnkStruct_02005fe8 {
public:
    virtual ~UnkStruct_02006128();
    virtual void func_v2(s32 a);

    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
};

class UnkStruct_02012c6c : public UnkStruct_0200568c {
public:
    UnkStruct_02012c6c();
    virtual ~UnkStruct_02012c6c();
    virtual s32 func_02002290();
    virtual s32 func_020022a4(s32 a, s32 b, s32 c);
    virtual s32 func_020022cc();
    virtual s32 func_020022e0();
    virtual s32 func_020022e4(s32 a, s32 b, s32 c);
    virtual s32 func_020022f0(s32 a, s32 b);
    virtual s32 func_020022f4();
    virtual void func_020022f8(s32 a);
    virtual s32 func_020022fc(s32 a);
    virtual void func_020045d4();
    virtual void func_v70();
    virtual void func_02002474(Vec3 *a);
    virtual void func_02002458(s32 a, s32 b, s32 c);
    virtual void func_020024b0();
    virtual s32 func_020024b8(s32 a, s32 b);
    virtual s32 func_020024c0();
    virtual s32 func_020024c4(s32 a);
    virtual s32 func_020024c8();
    virtual s32 func_020024cc();
    virtual s32 func_020024d4();
    virtual void func_020024f8(s32 a);
    virtual s32 func_02002524();
    virtual s32 func_v102();

    /* 480 */ void *mUnk_480;
    /* 484 */ void *mUnk_484;
    /* 488 */ void *mUnk_488;
    /* 48c */ void *mUnk_48c;
    /* 490 */ u8 pad_490[0x4];
    /* 494 */ u8 mUnk_494;
    /* 495 */ u8 pad_495[0x3];
    /* 498 */ s32 mUnk_498;
    /* 49c */ s32 mUnk_49c;
    /* 4a0 */ s32 mUnk_4a0;
    /* 4a4 */ s32 mUnk_4a4;
    /* 4a8 */ u8 mUnk_4a8;
    /* 4a9 */ u8 mUnk_4a9;
    /* 4aa */ u8 pad_4aa[0x1];
    /* 4ab */ u8 mUnk_4ab;
    /* 4ac */ u8 mUnk_4ac;
    /* 4ad */ u8 pad_4ad[0x3];
    /* 4b0 */ s32 mUnk_4b0;
    /* 4b4 */ u16 mUnk_4b4;
    /* 4b6 */ u16 mUnk_4b6;
    /* 4b8 */ u8 mUnk_4b8;
    /* 4b9 */ u8 mUnk_4b9;
    /* 4ba */ u8 mUnk_4ba;
    /* 4bb */ u8 mUnk_4bb;
    /* 4bc */ u8 mUnk_4bc;
    /* 4bd */ u8 mUnk_4bd;
    /* 4be */ u8 pad_4be[0x2];
    /* 4c0 */ s32 mUnk_4c0;
    /* 4c4 */ s32 mUnk_4c4;
    /* 4c8 */ s32 mUnk_4c8;
    /* 4cc */ s32 mUnk_4cc;
    /* 4d0 */ s32 mUnk_4d0;
    /* 4d4 */ u8 pad_4d4[0x31];
    /* 505 */ u8 mUnk_505;
    /* 506 */ u8 pad_506[0x1];
    /* 507 */ u8 mUnk_507;
    /* 508 */ u8 pad_508[0x40];
    /* 548 */ void *mUnk_548;
    /* 54c */ s32 mUnk_54c;
    /* 550 */ void *mUnk_550;
    /* 554 */ void *mUnk_554;
    /* 558 */ s16 mUnk_558;
    /* 55a */ u8 pad_55a[0x2];
    /* 55c */ s16 mUnk_55c;
    /* 55e */ u16 mUnk_55e;
    /* 560 */ void *mUnk_560;
    /* 564 */ u8 mUnk_564;
    /* 565 */ u8 mUnk_565;
    /* 566 */ u8 mUnk_566;
    /* 567 */ u8 pad_567[0x89];
    /* 5f0 */ void *mUnk_5f0;
    /* 5f4 */ u16 mUnk_5f4;
    /* 5f6 */ u16 mUnk_5f6;
    /* 5f8 */ u16 mUnk_5f8;
    /* 5fa */ u16 mUnk_5fa;
    /* 5fc */ u16 mUnk_5fc;
    /* 5fe */ u16 mUnk_5fe;
    /* 600 */ u8 mUnk_600;
    /* 601 */ u8 mUnk_601;
    /* 602 */ u8 pad_602[0x2];
    /* 604 */ s32 mUnk_604;
    /* 608 */ u16 mUnk_608;
    /* 60a */ s16 mUnk_60a;
    /* 60c */ u8 mUnk_60c;
    /* 60d */ u8 mUnk_60d;
    /* 60e */ u8 mUnk_60e;
    /* 60f */ u8 pad_60f[0x1];
    /* 610 */ u16 mUnk_610;
    /* 612 */ u8 mUnk_612;
    /* 613 */ u8 mUnk_613;
    /* 614 */ u8 mUnk_614;
    /* 615 */ u8 mUnk_615;
    /* 616 */ u8 mUnk_616;
    /* 617 */ u8 mUnk_617;
    /* 618 */ u16 mUnk_618;
    /* 61a */ u16 mUnk_61a;
    /* 61c */ s32 mUnk_61c;
    /* 620 */ s32 mUnk_620;
    /* 624 */ void *mUnk_624;
    /* 628 */ s32 mUnk_628;
    /* 62c */ void *mUnk_62c;
    /* 630 */ s32 mUnk_630;
    /* 634 */ s32 mUnk_634;
    /* 638 */ s32 mUnk_638;
    /* 63c */ s32 mUnk_63c;
    /* 640 */ void *mUnk_640;
    /* 644 */ s32 mUnk_644;
    /* 648 */ s32 mUnk_648;
    /* 64c */ s32 mUnk_64c;
    /* 650 */ s32 mUnk_650;
    /* 654 */ void *mUnk_654;
    /* 658 */ void *mUnk_658;
    /* 65c */ s32 mUnk_65c;
    /* 660 */ void *mUnk_660;
    /* 664 */ void *mUnk_664;
    /* 668 */ u8 mUnk_668;
    /* 669 */ u8 pad_669[0x3];
    /* 66c */ void *mUnk_66c;
    /* 670 */ s32 mUnk_670;
    /* 674 */ s32 mUnk_674;
    /* 678 */ void *mUnk_678;
    /* 67c */ void *mUnk_67c;
    /* 680 */ u16 mUnk_680;
    /* 682 */ u8 pad_682[0x2];
    /* 684 */ s32 mUnk_684;
    /* 688 */ u16 mUnk_688;
    /* 68a */ u8 pad_68a[0x2];
    /* 68c */ s32 mUnk_68c;
    /* 690 */ s32 mUnk_690;
    /* 694 */ u8 pad_694[0x2];
    /* 696 */ s16 mUnk_696;
    /* 698 */ u8 pad_698[0x2];
    /* 69a */ s16 mUnk_69a;
    /* 69c */ s16 mUnk_69c;
    /* 69e */ u8 pad_69e[0x2];
    /* 6a0 */ s32 mUnk_6a0;
    /* 6a4 */ u8 pad_6a4[0x10];
    /* 6b4 */ s32 mUnk_6b4;
    /* 6b8 */ s32 mUnk_6b8;
    /* 6bc */ u8 pad_6bc[0x10];
    /* 6cc */ s32 mUnk_6cc;
    /* 6d0 */ u8 pad_6d0[0x10];
    /* 6e0 */ void *mUnk_6e0;
    /* 6e4 */ u16 mUnk_6e4;
    /* 6e6 */ u16 mUnk_6e6;
    /* 6e8 */ u8 pad_6e8[0x8];
    /* 6f0 */ s32 mUnk_6f0;
    /* 6f4 */ s32 mUnk_6f4;
    /* 6f8 */ s32 mUnk_6f8;
    /* 6fc */ u16 mUnk_6fc;
    /* 6fe */ u16 mUnk_6fe;
    /* 700 */ u16 mUnk_700;
    /* 702 */ u8 mUnk_702;
    /* 703 */ u8 mUnk_703;
    /* 704 */ u8 mUnk_704;
    /* 705 */ u8 pad_705[0x3];
    /* 708 */ void *mUnk_708;
    /* 70c */ void *mUnk_70c;
    /* 710 */ void *mUnk_710;
    /* 714 */ void *mUnk_714;
    /* 718 */ s32 mUnk_718;
    /* 71c */ s32 mUnk_71c;
    /* 720 */ void *mUnk_720;
    /* 724 */ s32 mUnk_724;
    /* 728 */ s32 mUnk_728;
    /* 72c */ void *mUnk_72c;
    /* 730 */ s32 mUnk_730;
    /* 734 */ s32 mUnk_734;
    /* 738 */ s32 mUnk_738;
    /* 73c */ s32 mUnk_73c;
    /* 740 */ void *mUnk_740;
    /* 744 */ s32 mUnk_744;
    /* 748 */ s32 mUnk_748;
    /* 74c */ s32 mUnk_74c;
    /* 750 */ s32 mUnk_750;
    /* 754 */ s32 mUnk_754;
    /* 758 */ u8 pad_758[0x8];
    /* 760 */ void *mUnk_760;
    /* 764 */ u8 pad_764[0x84];
    /* 7e8 */ s32 mUnk_7e8;
    /* 7ec */ s32 mUnk_7ec;
    /* 7f0 */ s32 mUnk_7f0;
    /* 7f4 */ s32 mUnk_7f4;
    /* 7f8 */ void *mUnk_7f8;
    /* 7fc */ u8 mUnk_7fc;
};

class UnkStruct_02027f94 : public UnkStruct_02066b4c {
public:
    virtual ~UnkStruct_02027f94();
};

class UnkStruct_02027fa8 : public UnkStruct_02066b4c {
public:
    virtual ~UnkStruct_02027fa8();
};

class UnkStruct_0202d034 : public UnkStruct_0200568c {
public:
    UnkStruct_0202d034();
    virtual ~UnkStruct_0202d034();
    virtual s32 func_02002290();
    virtual s32 func_020022a4(s32 a, s32 b, s32 c);
    virtual void func_020022ac();
    virtual s32 func_020022cc();
    virtual s32 func_020022e4(s32 a, s32 b, s32 c);
    virtual s32 func_020022ec();
    virtual s32 func_020022f0(s32 a, s32 b);
    virtual s32 func_020022f4();
    virtual s32 func_02002300(s32 a);
    virtual s32 func_02002304();
    virtual s32 func_02002308();
    virtual s32 func_0200230c(s32 a, s32 b);
    virtual s32 func_02002310();
    virtual s32 func_02002314();
    virtual s32 func_02002320();
    virtual s32 func_02002330();
    virtual s32 func_02002334();
    virtual s32 func_02002338(s32 a, s32 b);
    virtual s32 func_02002344();
    virtual s32 func_02002348();
    virtual s32 func_0200234c();
    virtual void func_02002350();
    virtual void func_02002404();
    virtual s32 func_02002408();
    virtual void func_v52();
    virtual s32 func_0200240c();
    virtual void func_02002414(s32 a, s32 b, s32 c);
    virtual s32 func_02002418(s32 a, s32 b, s32 c);
    virtual void func_0200241c(s32 a, s32 b);
    virtual void func_02002420(s32 a, s32 b, s32 c);
    virtual void func_02002424();
    virtual void func_02002428();
    virtual void func_0200242c();
    virtual void func_v63(s32 a, s32 b);
    virtual void func_v70();
    virtual void func_020024b0();
    virtual s32 func_020024b4(s32 a);
    virtual s32 func_02003e88(s32 a);
    virtual s32 func_020023fc();
    virtual void func_02002494(s32 a);
    virtual s32 func_020024a0();
    virtual void func_0200465c();

    /* 480 */ u8 pad_480[0x4];
    /* 484 */ s32 mUnk_484;
    /* 488 */ s32 mUnk_488;
    /* 48c */ void *mUnk_48c;
    /* 490 */ void *mUnk_490;
    /* 494 */ void *mUnk_494;
    /* 498 */ void *mUnk_498;
    /* 49c */ s32 mUnk_49c;
    /* 4a0 */ s32 mUnk_4a0;
    /* 4a4 */ u8 pad_4a4[0x4];
    /* 4a8 */ s32 mUnk_4a8;
    /* 4ac */ s16 mUnk_4ac;
    /* 4ae */ s16 mUnk_4ae;
    /* 4b0 */ u8 mUnk_4b0;
    /* 4b1 */ u8 pad_4b1[0x3];
    /* 4b4 */ void *mUnk_4b4;
    /* 4b8 */ struct Unk0203f27cB *mUnk_4b8;
    /* 4bc */ u8 mUnk_4bc[0x28];
    /* 4e4 */ s32 mUnk_4e4;
    /* 4e8 */ u8 pad_4e8[0x14];
    /* 4fc */ void *mUnk_4fc;
    /* 500 */ u8 pad_500[0x53];
    /* 553 */ u8 mUnk_553;
    /* 554 */ s32 mUnk_554;
    /* 558 */ s32 mUnk_558;
    /* 55c */ s32 mUnk_55c;
    /* 560 */ s32 mUnk_560;
    /* 564 */ s32 mUnk_564;
    /* 568 */ s32 mUnk_568;
    /* 56c */ s32 mUnk_56c;
    /* 570 */ s32 mUnk_570;
    /* 574 */ u8 pad_574[0xa4];
    /* 618 */ u16 mUnk_618;
    /* 61a */ u16 mUnk_61a;
    /* 61c */ u8 pad_61c[0x6];
    /* 622 */ u8 mUnk_622;
    /* 623 */ u8 mUnk_623;
    /* 624 */ u8 mUnk_624;
    /* 625 */ u8 pad_625[0x1];
    /* 626 */ u8 mUnk_626;
    /* 627 */ u8 mUnk_627;
    /* 628 */ u8 pad_628[0x3];
    /* 62b */ u8 mUnk_62b;
    /* 62c */ u8 mUnk_62c;
    /* 62d */ u8 pad_62d[0x8];
    /* 635 */ u8 mUnk_635;
    /* 636 */ u8 pad_636[0xb];
    /* 641 */ u8 mUnk_641;
    /* 642 */ u8 mUnk_642;
    /* 643 */ u8 mUnk_643;
    /* 644 */ u8 mUnk_644;
    /* 645 */ u8 mUnk_645;
    /* 646 */ u8 pad_646[0xa];
    /* 650 */ u8 mUnk_650;
    /* 651 */ u8 pad_651[0x1];
    /* 652 */ u8 mUnk_652;
    /* 653 */ u8 mUnk_653;
    /* 654 */ u8 pad_654[0x9];
    /* 65d */ u8 mUnk_65d;
    /* 65e */ u8 pad_65e[0x24];
    /* 682 */ u16 mUnk_682;
    /* 684 */ u8 pad_684[0x4];
    /* 688 */ s32 mUnk_688;
    /* 68c */ s32 mUnk_68c;
    /* 690 */ s32 mUnk_690;
    /* 694 */ u8 pad_694[0xc];
    /* 6a0 */ s32 mUnk_6a0;
    /* 6a4 */ s32 mUnk_6a4;
    /* 6a8 */ s32 mUnk_6a8;
    /* 6ac */ s32 mUnk_6ac;
    /* 6b0 */ u8 pad_6b0[0xc];
    /* 6bc */ s32 mUnk_6bc;
    /* 6c0 */ u8 pad_6c0[0x4];
    /* 6c4 */ s32 mUnk_6c4;
    /* 6c8 */ u8 pad_6c8[0x30];
    /* 6f8 */ s32 mUnk_6f8;
};

class UnkStruct_0205b798 : public UnkStruct_0205bc3c {
public:
    UnkStruct_0205b798(Unk02040018E *a, s32 b, s32 c, u8 d);
    virtual ~UnkStruct_0205b798();
    virtual void func_v2(Unk0205dbd4A *a);
    virtual void func_v3(Unk0205dbd4A *a);
    virtual void func_v4();
    virtual void func_v5();

    /* 9c */ u8 mUnk_9c;
    /* 9d */ u8 pad_9d[0x3];
    /* a0 */ s32 mUnk_a0;
    /* a4 */ s32 mUnk_a4;
};

class UnkStruct_0205bd04 : public UnkStruct_0205b704, public UnkStruct_0205bf34 {
public:
    UnkStruct_0205bd04(Unk02040018E *a);
    virtual ~UnkStruct_0205bd04();
};

class UnkStruct_0206e34c : public UnkStruct_02066b4c {
public:
    UnkStruct_0206e34c();
    virtual ~UnkStruct_0206e34c();

    /* 2b6 */ u16 mUnk_2b6;
    /* 2b8 */ u16 mUnk_2b8;
    /* 2ba */ u8 pad_2ba[0x7f];
    /* 339 */ u8 mUnk_339;
    /* 33a */ u8 pad_33a[0x12];
    /* 34c */ s32 mUnk_34c;
    /* 350 */ u8 pad_350[0x4];
    /* 354 */ s32 mUnk_354;
    /* 358 */ s32 mUnk_358;
    /* 35c */ s32 mUnk_35c;
};

class UnkStruct_0206fefc : public UnkStruct_020873ec {
public:
    UnkStruct_0206fefc(s32 *a);
    virtual ~UnkStruct_0206fefc();
    virtual s32 func_v6();
    virtual s32 func_v26();
    virtual void func_v27(s32 a);
    virtual s32 func_v28();
    virtual void func_v29();
};

class UnkStruct_0206ff30 : public UnkStruct_020873ec {
public:
    UnkStruct_0206ff30(s32 *a);
    virtual ~UnkStruct_0206ff30();
    virtual s32 func_v6();
    virtual s32 func_v26();
    virtual void func_v27(s32 a);
    virtual s32 func_v28();
};

class UnkStruct_0206ff74 : public UnkStruct_02085adc {
public:
    UnkStruct_0206ff74();
    virtual ~UnkStruct_0206ff74();
    virtual s32 func_v6();
    virtual void func_v26();
};

class UnkStruct_0206ffa8 : public UnkStruct_02085adc {
public:
    UnkStruct_0206ffa8();
    virtual ~UnkStruct_0206ffa8();
    virtual s32 func_v6();
    virtual void func_v26();
};

class UnkStruct_0206ffec : public UnkStruct_02085060 {
public:
    UnkStruct_0206ffec(s32 *a);
    virtual ~UnkStruct_0206ffec();
    void func_02083e1c();
    virtual s32 func_v26();
};

class UnkStruct_0207fbd0 : public UnkStruct_020837b4 {
public:
    UnkStruct_0207fbd0(const Unk020737c8D &a);
    virtual ~UnkStruct_0207fbd0();
    virtual s32 func_v6(s32 a, s32 b, s32 c);
    virtual s32 func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual void func_v29();
    virtual void func_v30();
    virtual void func_v31();
    virtual void func_v32();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mUnk_5fc0;
    /* 5fc4 */ Unk020295fc *mUnk_5fc4[12];
};

class UnkStruct_020806b0 : public UnkStruct_020837b4 {
public:
    UnkStruct_020806b0(const Unk020737c8D &a);
    virtual ~UnkStruct_020806b0();
    virtual s32 func_v6(s32 a, s32 b, s32 c);
    virtual s32 func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual void func_v29();
    virtual void func_v30();
    virtual void func_v31();
    virtual void func_v32();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mUnk_5fc0;
    /* 5fc4 */ Unk020295fc *mUnk_5fc4[3];
};

class UnkStruct_02081964 : public UnkStruct_020837b4 {
public:
    UnkStruct_02081964(const Unk020737c8D &a, s32 b);
    virtual ~UnkStruct_02081964();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6(s32 a, s32 b, s32 c);
    virtual void func_v10(s32 a);
    virtual s32 func_v11(s32 a, s32 b, s32 c);
    virtual s32 func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual void func_v29();
    virtual void func_v30();
    virtual void func_v31();
    virtual void func_v32();
    virtual void func_v33();
    virtual void func_v34();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mUnk_5fc0;
    /* 5fc4 */ void *mUnk_5fc4;
    /* 5fc8 */ Unk020295fc *mUnk_5fc8;
    /* 5fcc */ Unk020295fc *mUnk_5fcc[3];
    /* 5fd8 */ s32 mUnk_5fd8;
    /* 5fdc */ s32 mUnk_5fdc;
    /* 5fe0 */ s32 mUnk_5fe0;
    /* 5fe4 */ u8 mUnk_5fe4;
};

class UnkStruct_0208339c : public UnkStruct_020837b4 {
public:
    UnkStruct_0208339c(const Unk020737c8D &a, s32 b, s32 c);
    virtual ~UnkStruct_0208339c();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6(s32 a, s32 b, s32 c);
    virtual s32 func_v9(s32 a, s32 b);
    virtual void func_v10(s32 a);
    virtual s32 func_v11(s32 a, s32 b, s32 c);
    virtual void func_v20(s32 a, s32 b);
    virtual s32 func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual void func_v29();
    virtual void func_v30();
    virtual void func_v31();
    virtual void func_v32();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mUnk_5fc0;
    /* 5fc4 */ void *mUnk_5fc4;
    /* 5fc8 */ Unk020295fc *mUnk_5fc8[5];
    /* 5fdc */ Unk020295fc *mUnk_5fdc[3];
    /* 5fe8 */ s32 mUnk_5fe8;
    /* 5fec */ s32 mUnk_5fec;
    /* 5ff0 */ UnkStruct_0208eebc mUnk_5ff0;
    /* 6060 */ UnkStruct_0208eebc mUnk_6060;
    /* 60d0 */ s32 mUnk_60d0;
    /* 60d4 */ s32 mUnk_60d4;
    /* 60d8 */ s32 mUnk_60d8;
    /* 60dc */ s32 mUnk_60dc;
    /* 60e0 */ s32 mUnk_60e0;
    /* 60e4 */ s32 mUnk_60e4;
    /* 60e8 */ s32 mUnk_60e8;
    /* 60ec */ u8 mUnk_60ec;
    /* 60ed */ u8 mUnk_60ed;
};

class UnkStruct_02084328 : public UnkStruct_02085060, public UnkStruct_0201d69c {
public:
    UnkStruct_02084328(s32 *a);
    virtual ~UnkStruct_02084328();
    void func_0208405c();
    virtual s32 func_v26();
    virtual void func_v27();
    virtual void func_v28();

    /* 7070 */ UnkStruct_0208fbf8 mUnk_7070;
};

class UnkStruct_02086828 : public UnkStruct_020873ec {
public:
    UnkStruct_02086828(s32 *a);
    virtual ~UnkStruct_02086828();
    virtual s32 func_v6();
    virtual s32 func_v26();
    virtual void func_v27(s32 a);
    virtual s32 func_v28();

    /* 54f5 */ u8 pad_54f5[0x3];
    /* 54f8 */ UnkStruct_0209a610 *mUnk_54f8;
    /* 54fc */ u8 mUnk_54fc;
};

class UnkStruct_0208ab34 : public UnkStruct_0208bf1c {
public:
    UnkStruct_0208ab34(s32 *a);
    virtual ~UnkStruct_0208ab34();
    virtual void func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual s32 func_v29(s32 a);
};

class UnkStruct_0208b4d8 : public UnkStruct_0208bf1c {
public:
    UnkStruct_0208b4d8(s32 *a);
    virtual ~UnkStruct_0208b4d8();
    virtual void func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual s32 func_v29(s32 a);
    void func_0208ab90();
    void func_0208abc8(s32 a);

    /* 59b2 */ u8 pad_59b2[0x2];
    /* 59b4 */ void *mUnk_59b4;
    /* 59b8 */ Unk020295fc *mUnk_59b8;
    /* 59bc */ u8 mUnk_59bc;
};

class UnkStruct_02094528 : public UnkStruct_0200568c {
public:
    UnkStruct_02094528();
    virtual ~UnkStruct_02094528();
    virtual s32 func_02002290();
    virtual s32 func_02002294();
    virtual s32 func_020022a4(s32 a, s32 b, s32 c);
    virtual void func_020022bc();
    virtual s32 func_020022cc();
    virtual void func_020022d0();
    virtual s32 func_020022e4(s32 a, s32 b, s32 c);
    virtual s32 func_020022f0(s32 a, s32 b);
    virtual s32 func_02002318();
    virtual s32 func_0200231c();
    virtual s32 func_02002328(s32 a, s32 b, s32 c);
    virtual s32 func_02002354(s32 a, s32 b);
    virtual s32 func_02002394(s32 a, s32 b);
    virtual Vec3 func_02002398();
    virtual void func_020023b8();
    virtual s32 func_v42(s32 a);
    virtual s32 func_020023fc();
    virtual void func_0200426c();
    virtual void func_v70();
    virtual Vec3 func_02002434();
    virtual s32 func_v101(s32 a, s32 b);

    /* 480 */ void *mUnk_480;
    /* 484 */ void *mUnk_484;
    /* 488 */ void *mUnk_488;
    /* 48c */ s32 mUnk_48c;
    /* 490 */ void *mUnk_490;
    /* 494 */ void *mUnk_494;
    /* 498 */ void *mUnk_498;
    /* 49c */ u8 pad_49c[0x33];
    /* 4cf */ u8 mUnk_4cf;
    /* 4d0 */ u8 pad_4d0[0x10];
    /* 4e0 */ s32 mUnk_4e0;
    /* 4e4 */ s32 mUnk_4e4;
    /* 4e8 */ s32 mUnk_4e8;
    /* 4ec */ s32 mUnk_4ec;
    /* 4f0 */ u8 pad_4f0[0x1];
    /* 4f1 */ u8 mUnk_4f1;
    /* 4f2 */ u8 mUnk_4f2;
    /* 4f3 */ u8 mUnk_4f3;
    /* 4f4 */ u8 mUnk_4f4;
    /* 4f5 */ u8 pad_4f5[0x3];
    /* 4f8 */ void *mUnk_4f8;
    /* 4fc */ s32 mUnk_4fc;
    /* 500 */ s32 mUnk_500;
    /* 504 */ s32 mUnk_504;
    /* 508 */ s32 mUnk_508;
    /* 50c */ void *mUnk_50c;
    /* 510 */ void *mUnk_510;
    /* 514 */ s16 mUnk_514;
    /* 516 */ s16 mUnk_516;
    /* 518 */ u16 mUnk_518;
    /* 51a */ s16 mUnk_51a;
    /* 51c */ void *mUnk_51c;
    /* 520 */ u8 pad_520[0xc];
    /* 52c */ void *mUnk_52c;
    /* 530 */ u8 pad_530[0x6];
    /* 536 */ s16 mUnk_536;
    /* 538 */ u8 mUnk_538;
    /* 539 */ u8 pad_539[0x3];
    /* 53c */ void *mUnk_53c;
    /* 540 */ u8 mUnk_540;
    /* 541 */ u8 pad_541[0x27];
    /* 568 */ s16 mUnk_568;
    /* 56a */ s16 mUnk_56a;
    /* 56c */ s16 mUnk_56c;
    /* 56e */ u16 mUnk_56e;
    /* 570 */ s16 mUnk_570;
    /* 572 */ u8 pad_572[0x2];
    /* 574 */ u16 mUnk_574;
    /* 576 */ u8 pad_576[0x12];
    /* 588 */ u16 mUnk_588;
    /* 58a */ u8 pad_58a[0x12];
    /* 59c */ u8 mUnk_59c;
    /* 59d */ u8 mUnk_59d;
    /* 59e */ u8 mUnk_59e;
    /* 59f */ u8 pad_59f[0x1];
    /* 5a0 */ s16 mUnk_5a0;
    /* 5a2 */ s16 mUnk_5a2;
    /* 5a4 */ void *mUnk_5a4;
    /* 5a8 */ s16 mUnk_5a8;
    /* 5aa */ s16 mUnk_5aa;
    /* 5ac */ s16 mUnk_5ac;
    /* 5ae */ s16 mUnk_5ae;
    /* 5b0 */ s16 mUnk_5b0;
    /* 5b2 */ s16 mUnk_5b2;
    /* 5b4 */ s16 mUnk_5b4;
    /* 5b6 */ u8 pad_5b6[0x2];
    /* 5b8 */ s32 mUnk_5b8;
    /* 5bc */ s32 mUnk_5bc;
    /* 5c0 */ void *mUnk_5c0;
    /* 5c4 */ u8 pad_5c4[0xc];
    /* 5d0 */ u16 mUnk_5d0;
    /* 5d2 */ u8 pad_5d2[0x72];
    /* 644 */ void *mUnk_644;
    /* 648 */ u8 pad_648[0x8];
    /* 650 */ void *mUnk_650;
    /* 654 */ u8 pad_654[0x48];
    /* 69c */ s32 mUnk_69c;
};

class UnkStruct_02096c74 : public UnkStruct_02029434 {
public:
    UnkStruct_02096c74();
    virtual ~UnkStruct_02096c74();
    virtual void vfunc_08();
    virtual void vfunc_10();

    /* 50 */ s32 mUnk_50;
    /* 54 */ u8 mUnk_54;
    /* 55 */ u8 pad_55[0x3];
    /* 58 */ Vec3 mUnk_58;
    /* 64 */ Vec3 mUnk_64;
    /* 70 */ s32 mUnk_70;
    /* 74 */ s32 mUnk_74;
    /* 78 */ s32 mUnk_78;
    /* 7c */ s32 mUnk_7c;
    /* 80 */ s32 mUnk_80;
    /* 84 */ s32 mUnk_84;
};

class UnkStruct_02096674 {
public:
    UnkStruct_02096674();
    ~UnkStruct_02096674();

    /* 0000 */ UnkStruct_020979b0 *mUnk_0000;
    /* 0004 */ u8 pad_0004[0x2000];
    /* 2004 */ u16 mUnk_2004[0x1fe];
    /* 2400 */ u8 pad_2400[0x4];
    /* 2404 */ s32 mUnk_2404;
    /* 2408 */ s32 mUnk_2408;
    /* 240c */ u16 mUnk_240c;
    /* 240e */ u16 mUnk_240e;
    /* 2410 */ u16 mUnk_2410;
    /* 2412 */ u8 pad_2412[0xe];
    /* 2420 */ u8 mUnk_2420;
    /* 2421 */ u8 mUnk_2421;
    /* 2422 */ u8 mUnk_2422;
    /* 2423 */ u8 mUnk_2423;
    /* 2424 */ s32 mUnk_2424;
    /* 2428 */ u8 mUnk_2428;
    /* 2429 */ u8 mUnk_2429;
    /* 242a */ u8 pad_242a[0x2];
    /* 242c */ s32 mUnk_242c;
    /* 2430 */ UnkStruct_020b7ac8 mUnk_2430;
    /* 2440 */ UnkStruct_02096c74 mUnk_2440;
};

class UnkStruct_020972e8 : public UnkStruct_02029434 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    UnkStruct_020972e8();
    virtual ~UnkStruct_020972e8();

    /* 50 */ s32 mUnk_50;
};

class UnkStruct_020a5584 : public UnkStruct_02005fe8 {
public:
    virtual ~UnkStruct_020a5584();
    virtual void func_v2(s32 a);
    virtual s32 func_v7(s32 a, s32 b);

    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 pad_21[0x3];
    /* 24 */ s32 mUnk_24;
};

class UnkStruct_020a90fc : public UnkStruct_02066b4c {
public:
    UnkStruct_020a90fc(char *a);
    virtual ~UnkStruct_020a90fc();

    /* 2b8 */ Unk02007048B *mUnk_2b8;
};

class UnkStruct_020aeccc : public UnkStruct_02029434 {
public:
    UnkStruct_020aeccc();
    virtual ~UnkStruct_020aeccc();

    /* 50 */ void *mUnk_50;
};

class Unk020519ccG;
struct Unk02005450B;

class UnkStruct_020b0264 : public UnkStruct_0200568c {
public:
    UnkStruct_020b0264();
    virtual ~UnkStruct_020b0264();
    virtual s32 func_02002290();
    virtual s32 func_020022a4();
    virtual s32 func_020022cc();
    virtual s32 func_020022e4(s32 a, s32 b, s32 c);
    virtual s32 func_020022f0(s32 a, s32 b);
    virtual void func_v70();

    /* 480 */ Unk020519ccG *mUnk_480;
    /* 484 */ Unk02003260A *mUnk_484;
    /* 488 */ Unk02003260A *mUnk_488;
    /* 48c */ s32 mUnk_48c;
    /* 490 */ s32 mUnk_490;
    /* 494 */ Unk020f4fc8B *mUnk_494;
    /* 498 */ Unk020f4fc8D *mUnk_498;
    /* 49c */ u16 mUnk_49c;
    /* 49e */ s16 mUnk_49e;
    /* 4a0 */ s16 mUnk_4a0;
    /* 4a2 */ u8 mUnk_4a2;
    /* 4a3 */ u8 mUnk_4a3;
    /* 4a4 */ Unk02003260G mUnk_4a4;
    /* 4ac */ s32 mUnk_4ac;
    /* 4b0 */ s32 mUnk_4b0;
    /* 4b4 */ Unk02005450B *mUnk_4b4[2];
};

class UnkStruct_020db178 : public UnkStruct_020db208 {
public:
    virtual ~UnkStruct_020db178();
};

class UnkStruct_020db1c0 : public UnkStruct_020db208 {
public:
    virtual ~UnkStruct_020db1c0();
};

class UnkStruct_02000dd8 : public UnkStruct_02000ef0 {
public:
    UnkStruct_02000dd8(u32 *a, s32 b);
    virtual ~UnkStruct_02000dd8();
    virtual s32 func_020010bc();
    virtual s32 func_020010cc(u32 a);
    virtual s32 func_020010dc(u32 a);
    virtual s32 func_020010ec(u32 a);
    virtual s32 func_020010fc();
    virtual s32 func_02001104();
    virtual s32 func_0200110c();
    virtual s32 func_0200111c();
    virtual u32 *func_02001130(s32 a);
    virtual void func_02001164(u32 *a);
    virtual s32 func_02001174();

    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 mUnk_23;
    /* 24 */ Unk020b2624 mUnk_24;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

class UnkStruct_020a55cc : public UnkStruct_02006020 {
public:
    virtual ~UnkStruct_020a55cc();
    virtual void func_v2(s32 a);
    virtual s32 func_v7(s32 a, s32 b);

    /* 29 */ u8 mUnk_29;
    /* 2a */ u8 mUnk_2a;
};

class UnkStruct_020a5624 : public UnkStruct_020028f4 {
public:
    static void *operator new(unsigned long a);
    UnkStruct_020a5624(Unk020067acB *a);
    virtual ~UnkStruct_020a5624();
    virtual void func_v2(s32 a);
    virtual s32 func_v7(s32 a, s32 b, s32 c);
    virtual s32 func_v8(Unk020067acC *a);
    virtual void func_v9(Unk020067acC *a);

    /* 5c */ u8 mUnk_5c;
    /* 5d */ u8 pad_5d[0x3];
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 mUnk_64;
    /* 68 */ s32 mUnk_68;
    /* 6c */ s32 mUnk_6c;
};

class UnkStruct_020636ac : public UnkStruct_02000dd8 {
public:
    UnkStruct_020636ac();
    virtual ~UnkStruct_020636ac();

    /* 034 */ void *mUnk_034;
    /* 038 */ s32 mUnk_038;
    /* 03c */ s32 mUnk_03c;
    /* 040 */ s32 mUnk_040;
    /* 044 */ s32 mUnk_044;
    /* 048 */ void *mUnk_048;
    /* 04c */ void *mUnk_04c;
    /* 050 */ void *mUnk_050;
    /* 054 */ void *mUnk_054;
    /* 058 */ s32 mUnk_058;
    /* 05c */ s32 mUnk_05c;
    /* 060 */ u8 pad_060[0x10];
    /* 070 */ s32 mUnk_070;
    /* 074 */ u8 pad_074[0x8c];
    /* 100 */ u16 mUnk_100;
    /* 102 */ u16 mUnk_102;
    /* 104 */ u16 mUnk_104;
    /* 106 */ u16 mUnk_106;
    /* 108 */ u8 mUnk_108;
    /* 109 */ u8 mUnk_109;
    /* 10a */ u8 mUnk_10a;
    /* 10b */ u8 mUnk_10b;
    /* 10c */ u8 mUnk_10c;
    /* 10d */ u8 mUnk_10d;
    /* 10e */ u16 mUnk_10e;
    /* 110 */ u16 mUnk_110;
    /* 112 */ u8 pad_112[0x6];
    /* 118 */ u16 mUnk_118;
    /* 11a */ u16 mUnk_11a;
    /* 11c */ u16 mUnk_11c;
    /* 11e */ u16 mUnk_11e;
    /* 120 */ s32 mUnk_120;
    /* 124 */ s32 mUnk_124;
    /* 128 */ s32 mUnk_128;
    /* 12c */ s32 mUnk_12c;
    /* 130 */ u16 mUnk_130;
    /* 132 */ u8 pad_132[0x12];
    /* 144 */ s32 mUnk_144;
    /* 148 */ u8 mUnk_148;
    /* 149 */ u8 mUnk_149;
    /* 14a */ u8 mUnk_14a;
    /* 14b */ u8 mUnk_14b;
    /* 14c */ u8 mUnk_14c;
    /* 14d */ u8 mUnk_14d;
    /* 14e */ u8 mUnk_14e;
    /* 14f */ u8 mUnk_14f;
};

extern s32 data_020e50e0;

extern s16 data_020e61b8;

extern s16 data_020e61bc;

extern s32 data_020e7b6c;

extern s32 data_020e7b70;

extern s32 data_020e7b74;

extern s32 data_020e7b78;

extern s32 data_020e7b7c;

extern s32 data_020e7b80;

extern u16 gDispOn;

extern s32 data_020f11e8;

extern s32 data_020f1860;

extern UnkStruct_02000f90 *data_020f1868;

extern s32 *data_020f186c;

extern Unk020b0e6cB *data_020f1870;

extern s32 data_020f188c;

extern struct Unk02007354 *data_020f1894;

extern s32 data_020f18d0;

extern UnkStruct_0201e8d0B *data_020f18e4;

extern s32 data_020f18f0;

extern u8 data_020f1900;

extern u8 data_020f1904;

extern u8 data_020f1908;

extern s32 data_020f190c;

extern s32 data_020f4580;

extern u16 data_020f4728;

extern u16 data_020f472c;

extern s32 *data_020f473c;

extern s32 *data_020f4740;

extern s32 data_020f4750;

extern s32 data_020f4fc4;

class UnkStruct_020b0a74;
extern UnkStruct_020b0a74 *data_020f4fcc;

extern void (*data_020f4fd4)();

extern s32 data_020f4fec;

extern s32 data_020f5000;

extern void *(*data_020f5010)(u32 a);

extern void (*data_020f5014)(void *a);

extern s32 sCaptureLock;

extern s32 sAlarmLock;

extern u16 gVramLockId;

extern u16 gSavedDispMode;

extern s32 gObjExtPaletteLoadBase;

extern s32 gBgExtPaletteLoadBaseOffset;

extern s32 gBgExtPaletteLoadBase;

extern s32 sTexLCDCBlk1;

extern s32 sTexLCDCBlk2;

extern void (*data_020f6c0c)(struct Unk020b4998 *a);

extern s32 OSi_UserExceptionHandlerArg;

extern s32 OSi_NeedResetTimer;

extern s32 data_020f6cd4;

extern s32 sReserveListEnd;

extern s32 arc_list;

extern s32 is_init;

extern s32 fsi_card_lock_id;

extern s32 PMi_LCDCount;

extern s32 data_020f8a24;

extern s32 data_020f9080;

extern s32 gRemovalCallback;

extern u16 wmInitialized;

extern s32 data_020f9d6c;

extern UnkStruct_02000e64 data_020f1740;

typedef struct Unk020e826c Unk020e826c;
extern s32 data_020e826c;

typedef struct Unk020f1888 Unk020f1888;
extern u32 *data_020f1888;

typedef struct Unk020f1890 Unk020f1890;
extern s32 data_020f1890;

typedef struct Unk020f18cc Unk020f18cc;
extern Unk020f18cc *data_020f18cc;

typedef struct Unk020f18d4 Unk020f18d4;
extern Unk020f18d4 *data_020f18d4;

class Unk020f18d8 : public UnkStruct_0201e8d0B {};
extern Unk020f18d8 *data_020f18d8;

typedef struct Unk020f18dc Unk020f18dc;
extern Unk020f18dc *data_020f18dc;

typedef struct Unk020f18e0 Unk020f18e0;
extern Unk020f18e0 *data_020f18e0;

typedef struct Unk020f18e8 Unk020f18e8;
extern Unk020f18e8 *data_020f18e8;

typedef struct Unk020f18ec Unk020f18ec;
extern Unk020f18ec *data_020f18ec;

typedef struct Unk020f18f4 Unk020f18f4;
extern Unk020f18f4 *data_020f18f4;

class Unk020f18f8 : public UnkStruct_0201e8d0B {};
extern Unk020f18f8 *data_020f18f8;

extern UnkStruct_0201e8d0B *data_020f18fc;

typedef struct Unk020f1984 Unk020f1984;
extern Unk020f1984 *data_020f1984;

class UnkStruct_0202b57c;
extern UnkStruct_0202b57c *data_020f3988;

extern s32 data_020f3990;

extern s32 data_020f4588;

typedef struct Unk020f458c {
    /* 00 */ u32 mUnk_00[8];
    /* 20 */ s32 mUnk_20;
    /* 24 */ u8 mUnk_24;
} Unk020f458c;
extern Unk020f458c *data_020f458c;

typedef struct Unk020f4738 Unk020f4738;
extern Unk020f4738 *data_020f4738;

typedef struct Unk020f68f4 Unk020f68f4;
extern Unk020f68f4 *sOBJExtPltt;

typedef struct Unk020f6900 Unk020f6900;
extern Unk020f6900 *sBGExtPltt;

typedef struct Unk020f6908 Unk020f6908;
extern Unk020f6908 *gClearImageLoadBankMask;

typedef struct Unk020f6918 Unk020f6918;
extern Unk020f6918 *gClearImageLoadBase;

typedef struct Unk020f691c Unk020f691c;
extern Unk020f691c *gTextureLoadBankMask;

typedef struct Unk020f6920 Unk020f6920;
extern Unk020f6920 *sTex;

typedef struct Unk020f6be4 Unk020f6be4;
extern Unk020f6be4 *OSi_MainExArenaEnabled;

typedef struct Unk020f6c14 Unk020f6c14;
extern Unk020f6c14 *data_020f6c14;

typedef struct Unk020f6d08 Unk020f6d08;
extern Unk020f6d08 *sFinishedTag;

typedef struct Unk020f6d0c Unk020f6d0c;
extern Unk020f6d0c *sReserveList;

typedef struct Unk020f6d18 Unk020f6d18;
extern Unk020f6d18 *sWaitingCommandListQueue;

typedef struct Unk020f6d1c Unk020f6d1c;
extern Unk020f6d1c *sWaitingCommandListQueueWrite;

typedef struct Unk020f6d20 Unk020f6d20;
extern Unk020f6d20 *sWaitingCommandListCount;

typedef struct Unk020f6d24 Unk020f6d24;
extern Unk020f6d24 *sCurrentTag;

typedef struct Unk020f88e0 Unk020f88e0;
extern Unk020f88e0 *fsi_default_dma_no;

typedef struct Unk020f9e4c Unk020f9e4c;

typedef struct Unk020f18b4C {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
} Unk020f18b4C;

typedef struct Unk020f18b4D {
    /* 00 */ u8 pad_00[0xc];
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
} Unk020f18b4D;

struct Unk020f18b4E {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c[5];
};

typedef struct Unk020f1984B {
    union {
        /* 0x0 */ u8 mUnk_00;
        /* 0x0 */ u32 mUnk_00_w;
        struct {
            /* 0x0 */ u16 mUnk_00_0;
            /* 0x2 */ u16 mUnk_00_2;
        };
    };
    /* 0x4 */ u16 mUnk_04;
    /* 0x6 */ s16 mUnk_06;
} Unk020f1984B;

typedef struct Unk020f1984C {
    /* 0x00 */ Unk020f1984B mUnk_00[4];
} Unk020f1984C;

typedef struct Unk020f1984 {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0c(void *a, u32 b);
    /* 0x0004 */ u32 mUnk_04;
    /* 0x0008 */ Unk020f1984C mUnk_08[32];
    /* 0x0408 */ Unk020295fc *mUnk_408;
    /* 0x040c */ Unk020295fc *mUnk_40c;
    /* 0x0410 */ Unk020295fc *mUnk_410;
    /* 0x0414 */ Unk020295fc *mUnk_414;
    /* 0x0418 */ u8 pad_0418[0x4];
    /* 0x041c */ s32 mUnk_041c;
    /* 0x0420 */ void *mUnk_0420;
    /* 0x0424 */ u8 pad_0424[0x3814];
    /* 0x3c38 */ u32 mUnk_3c38;
} Unk020f1984;

extern Unk020f18c4 *data_020f18c4;

extern s32 data_020f1910;

extern Unk020f1984 *data_020f197c;

extern u32 data_020dd784[];
