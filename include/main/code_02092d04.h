#pragma once

#include "types.h"
#include "main/code_02040018.h"
#include "main/code_02003260.h"
#include "main/code_02005450.h"
#include "main/code_02090a0c.h"
#include "main/code_02095a88.h"
#include "main/code_02095940.h"
#include "main/code_0206a318.h"
#include "main/code_02006fb8.h"
#include "main/code_02006fc8.h"
#include "main/code_020075cc.h"
#include "main/unk_types.h"
#include "main/code_0204307c.h"
#include "main/code_020438f4.h"
#include "main/code_02007048.h"
#include "main/code_0204fc00.h"
#include "main/code_0205a898.h"
#include "main/code_02044bd4.h"
#include "main/code_02065610.h"
#include "main/code_02095958.h"

struct Unk02092d04;

struct Unk02092d04D {
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2(Unk02092d04 *a);
};

struct Unk02092d04J {
    /* 00 */ const void *mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mUnk_0f;
    /* 10 */ u8 pad_10;
    /* 11 */ signed char mUnk_11;
    /* 12 */ signed char mUnk_12;
    /* 13 */ u8 mUnk_13;
    /* 14 */ signed char mUnk_14;
    /* 15 */ signed char mUnk_15;
    /* 16 */ u8 mUnk_16;
    /* 17 */ u8 mUnk_17;
    /* 18 */ u8 pad_18;
    /* 19 */ u8 mUnk_19;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 mUnk_1d;
    /* 1e */ u8 mUnk_1e;
};

struct Unk02092d04L {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 mUnk_18;
    /* 19 */ signed char mUnk_19;
    /* 1a */ signed char mUnk_1a;
    /* 1b */ signed char mUnk_1b;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d[2];
    /* 1f */ u8 mUnk_1f;
    /* 20 */ u8 pad_20[0x4];
    /* 24 */ s32 mUnk_24;
};

struct Unk02092d04I {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ Unk02092d04J *mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mUnk_14;
    /* 15 */ u8 pad_15;
    /* 16 */ s16 mUnk_16;
    /* 18 */ s16 mUnk_18;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
    /* 1c */ u32 *mUnk_1c;
    /* 20 */ u8 pad_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 mUnk_23;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ u8 pad_2c[2];
    /* 2e */ s16 mUnk_2e;
    /* 30 */ s16 mUnk_30;
    /* 32 */ s16 mUnk_32;
    /* 34 */ s16 mUnk_34;
    /* 36 */ u16 mUnk_36;
    /* 38 */ Unk02092d04L mUnk_38[4];
};

struct Unk02092d04N {
    /* 00 */ Unk02092d04I *mUnk_00;
    /* 04 */ s32 mUnk_04;
};

struct Unk02092d04K {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s16 mUnk_08;
};

struct Unk02092d04M {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u8 mUnk_0a;
    /* 0b */ u8 mUnk_0b;
    /* 0c */ u8 pad_0c[0x10];
};

struct Unk02092d04R {
    /* 00 */ s32 mUnk_00;
};

struct Unk02092d04Q {
    /* 00 */ u8 pad_00[0x65];
    /* 65 */ u8 mUnk_65;
};

struct Unk02092d04C {
    /* 00 */ Unk0206a318B *mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

struct Unk02092d04B {
    /* 00 */ Unk02095940 mUnk_00[2];
    /* 18 */ u8 mUnk_18;
    /* 19 */ u8 pad_19[3];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ signed char mUnk_20;
    /* 21 */ u8 pad_21[3];
    /* 24 */ Unk02092d04C mUnk_24[3];
    /* 48 */ s16 mUnk_48;
    /* 4a */ s16 mUnk_4a;
    /* 4c */ s16 mUnk_4c;
    /* 4e */ s16 mUnk_4e;
    /* 50 */ s16 mUnk_50;
    /* 52 */ u8 pad_52[2];
    /* 54 */ Unk020075cc mUnk_54;
    /* 68 */ Unk020075cc mUnk_68;
    /* 7c */ u8 mUnk_7c;
    /* 7d */ u8 mUnk_7d;
    /* 7e */ u8 mUnk_7e;
    /* 7f */ u8 pad_7f;
    /* 80 */ s16 mUnk_80;
    /* 82 */ s16 mUnk_82;
    /* 84 */ s32 mUnk_84;
    /* 88 */ s16 mUnk_88;
    /* 8a */ s16 mUnk_8a;
    /* 8c */ s16 mUnk_8c;
    /* 8e */ s16 mUnk_8e;
    /* 90 */ s16 mUnk_90;
    /* 92 */ s16 mUnk_92;
    /* 94 */ s16 mUnk_94;
    /* 96 */ u8 pad_96[2];
};

struct Unk02092d04F {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ Unk02003260G mUnk_0c;
};

struct Unk02092d04E {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    union {
        /* 04 */ u8 pad_04[0x2];
        /* 04 */ s16 mUnk_04;
    };
    /* 06 */ s16 mUnk_06;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s16 mUnk_24;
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
    /* 30 */ Unk02092d04F mUnk_30[7];
};

struct Unk02092d04 {
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual s32 vfunc_2();
    virtual s32 vfunc_3();
    virtual s32 vfunc_4();
    virtual void vfunc_5();
    virtual s32 vfunc_6();
    virtual s32 vfunc_7();
    virtual s32 vfunc_8();
    virtual void vfunc_9();
    virtual s32 vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual s32 vfunc_16(s32 a);
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual s32 vfunc_22();
    virtual int vfunc_23();
    virtual s32 vfunc_24();
    virtual void vfunc_25();
    virtual s32 vfunc_26(s32 a, u32 b, s32 c);
    virtual s32 vfunc_27(s32 a, s32 b, s32 c);
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual s32 vfunc_32(s32 a);
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual Vec3 vfunc_39(s32 a);
    virtual Vec3 vfunc_40(s32 a);
    virtual void vfunc_41();
    virtual Vec3 vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual Unk02005450B **vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual s32 vfunc_54();
    virtual s32 vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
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
    virtual s32 vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74(Vec3 *a);
    virtual void vfunc_75();
    virtual Vec3 *vfunc_76();
    virtual void vfunc_77(s32 a);
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83(Unk0206549c *a);
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual void vfunc_87();
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual void vfunc_91();
    virtual void vfunc_92();
    virtual void vfunc_93();
    virtual void vfunc_94();
    virtual void vfunc_95();
    virtual void vfunc_96();
    virtual void vfunc_97();
    virtual void vfunc_98();
    virtual void vfunc_99();
    virtual void vfunc_100();
    virtual Vec3 vfunc_101(s32 a);
    /* 04 */ u8 pad_04[0x4];
    /* 08 */ void *mUnk_08;
    /* 0c */ u8 pad_0c[0x2c];
    /* 38 */ void *mUnk_38;
    /* 3c */ u8 pad_3c[0x3c];
    /* 78 */ Vec3 mUnk_78;
    /* 84 */ u8 pad_84[0x4];
    /* 88 */ s16 mUnk_88;
    /* 8a */ s16 mUnk_8a;
    /* 8c */ u16 mUnk_8c;
    /* 8e */ u8 pad_8e[0x1];
    /* 8f */ u8 mUnk_8f;
    /* 90 */ u8 pad_90[0x10];
    /* a0 */ u8 mUnk_a0;
    /* a1 */ u8 pad_a1;
    /* a2 */ u16 mUnk_a2;
    /* a4 */ u16 mUnk_a4;
    /* a6 */ u8 pad_a6[0x202];
    /* 2a8 */ u8 mUnk_2a8;
    /* 2a9 */ u8 pad_2a9[0xe];
    /* 2b7 */ u8 mUnk_2b7;
    /* 2b8 */ void *mUnk_2b8;
    /* 2bc */ u8 pad_2bc[0x1];
    /* 2bd */ u8 mUnk_2bd;
    /* 2be */ u8 pad_2be[0x1];
    /* 2bf */ u8 mUnk_2bf;
    /* 2c0 */ u8 mUnk_2c0;
    /* 2c1 */ u8 pad_2c1[0x37];
    /* 2f8 */ Unk02040018E *mUnk_2f8;
    /* 2fc */ u8 mUnk_2fc;
    /* 2fd */ u8 pad_2fd[0x47];
    /* 344 */ Unk02092d04D mUnk_344;
    /* 348 */ u8 pad_348[0x8];
    /* 350 */ u8 mUnk_350;
    /* 351 */ u8 pad_351[0x3];
    /* 354 */ s32 mUnk_354;
    /* 358 */ s32 mUnk_358;
    /* 35c */ s32 mUnk_35c;
    /* 360 */ s32 mUnk_360;
    /* 364 */ s32 mUnk_364;
    /* 368 */ s16 mUnk_368;
    /* 36a */ s16 mUnk_36a;
    /* 36c */ u8 pad_36c[0x18];
    /* 384 */ Vec3 mUnk_384;
    /* 390 */ Vec3 mUnk_390;
    /* 39c */ u8 pad_39c[0x40];
    /* 3dc */ s32 mUnk_3dc;
    /* 3e0 */ u8 pad_3e0[0x4];
    /* 3e4 */ s32 mUnk_3e4;
    /* 3e8 */ s32 mUnk_3e8;
    /* 3ec */ u8 pad_3ec[0xc];
    /* 3f8 */ s32 mUnk_3f8;
    /* 3fc */ s32 mUnk_3fc;
    /* 400 */ s32 mUnk_400;
    /* 404 */ s32 mUnk_404;
    /* 408 */ s32 mUnk_408;
    /* 40c */ u16 mUnk_40c;
    /* 40e */ u16 mUnk_40e;
    /* 410 */ u16 mUnk_410;
    /* 412 */ u8 mUnk_412;
    /* 413 */ u8 pad_413[0x5];
    /* 418 */ u32 mUnk_418;
    /* 41c */ u8 pad_41c[0x3];
    /* 41f */ u8 mUnk_41f;
    /* 420 */ u8 pad_420[0x3c];
    /* 45c */ u8 mUnk_45c;
    /* 45d */ u8 pad_45d[0x7];
    /* 464 */ void *mUnk_464;
    /* 468 */ u8 pad_468[0x10];
    /* 478 */ u16 mUnk_478;
    /* 47a */ u8 pad_47a[0x6];
    /* 480 */ Unk02092d04 **mUnk_480;
    /* 484 */ Unk02092d04 *mUnk_484;
    /* 488 */ Unk02092d04 *mUnk_488;
    /* 48c */ s32 mUnk_48c;
    /* 490 */ Unk020f4734B *mUnk_490;
    /* 494 */ Unk02092d04I *mUnk_494;
    /* 498 */ Unk02092d04J *mUnk_498;
    /* 49c */ Unk02090a0c mUnk_49c;
    /* 4d0 */ void *mUnk_4d0;
    /* 4d4 */ u8 pad_4d4[0xc];
    /* 4e0 */ s32 mUnk_4e0;
    /* 4e4 */ s32 mUnk_4e4;
    /* 4e8 */ s32 mUnk_4e8;
    /* 4ec */ s32 mUnk_4ec;
    /* 4f0 */ u8 mUnk_4f0;
    /* 4f1 */ u8 mUnk_4f1;
    /* 4f2 */ u8 mUnk_4f2;
    /* 4f3 */ u8 mUnk_4f3;
    /* 4f4 */ u8 mUnk_4f4;
    /* 4f5 */ u8 pad_4f5[0x3];
    /* 4f8 */ Unk02044bd4 *mUnk_4f8;
    /* 4fc */ s32 mUnk_4fc;
    /* 500 */ s32 mUnk_500;
    /* 504 */ s32 mUnk_504;
    /* 508 */ u32 mUnk_508;
    /* 50c */ s32 mUnk_50c;
    /* 510 */ Unk02092d04K *mUnk_510;
    /* 514 */ s16 mUnk_514;
    /* 516 */ s16 mUnk_516;
    /* 518 */ u16 mUnk_518;
    /* 51a */ s16 mUnk_51a;
    /* 51c */ Unk02092d04L *mUnk_51c;
    /* 520 */ Unk02092d04B mUnk_520;
    /* 5b8 */ s32 mUnk_5b8;
    /* 5bc */ s32 mUnk_5bc;
    /* 5c0 */ Unk02007048 *mUnk_5c0;
    /* 5c4 */ s32 mUnk_5c4[3];
    /* 5d0 */ u16 mUnk_5d0;
    /* 5d2 */ u8 pad_5d2[0x12];
    /* 5e4 */ Unk02092d04M mUnk_5e4[3];
    /* 638 */ u8 pad_638[0xc];
    /* 644 */ Unk0204fc00B *mUnk_644;
    /* 648 */ Unk02058450D mUnk_648;
    /* 650 */ Unk02007048B *mUnk_650[19];
    /* 69c */ s32 mUnk_69c;
    /* 6a0 */ Unk02007048B *mUnk_6a0[19];
};

void func_020452a0();
