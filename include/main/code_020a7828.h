#pragma once

#include "types.h"
#include "main/code_020b2bfc.h"
#include "main/code_02003260G.h"
#include "main/code_020a8bb4.h"
#include "main/code_020b7ac8.h"

struct Unk02003260A;
struct Unk020f4fbcC;
class UnkStruct_020346f0;

struct Unk020a7828B;

struct Unk020a7828C {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
};

struct Unk020a7828J {
    s32 mUnk_00[4];
};

struct Unk020a7828D {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

struct Unk020a7828E {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u16 mUnk_18;
    /* 1a */ u16 mUnk_1a;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d[0x3];
};

struct Unk020a7828F {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 mUnk_04;
    /* 5 */ u8 pad_5;
    /* 6 */ s16 mUnk_06;
};

struct Unk020a7828B {
    /* 000 */ s32 mUnk_000;
    /* 004 */ s32 mUnk_004;
    /* 008 */ s32 mUnk_008;
    /* 00c */ u8 mUnk_00c[4];
    /* 010 */ u8 pad_010[0x4];
    /* 014 */ u16 mUnk_014;
    /* 016 */ u8 pad_016[0x2];
    /* 018 */ s32 mUnk_018;
    /* 01c */ s32 mUnk_01c;
    /* 020 */ u8 mUnk_020[14];
    /* 02e */ u16 mUnk_02e;
    /* 030 */ u16 mUnk_030;
    /* 032 */ u8 pad_032[0x2];
    /* 034 */ Unk020a7828E mUnk_034[8];
    /* 134 */ Unk020a7828F mUnk_134[32];
};

class UnkStruct_0204774c {
public:
    virtual void func_v0();
    virtual void func_v1();
    virtual void func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual void func_v5();
    virtual void func_v6();
    virtual void func_v7();
    virtual void func_v8();
    virtual void func_v9();
    virtual Unk02003260A **func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual void func_v18();
    virtual void func_v19(s32 a);
    virtual void func_v20();
    virtual s32 func_v21(s32 a);
    virtual s32 func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();
    virtual void func_v26(s32 a);
    virtual void func_v27(s32 a);
    virtual void func_v28();
    virtual s32 func_v29();
    virtual void func_v30();
    virtual void func_v31(s32 a);
    virtual void func_v32();
    virtual void func_v33();
    virtual void func_v34();
    virtual void func_v35();
    virtual void func_v36();
    virtual void func_v37();
    virtual void func_v38();
    virtual void func_v39();
    virtual s32 func_v40();
    virtual s32 func_v41();
    virtual void func_v42();
    virtual void func_v43(Unk020a7828B *a);
    virtual void func_v44();
    virtual void func_v45(s32 a);
    virtual void func_v46(s32 a);
    virtual void func_v47(s32 a);
    virtual void func_v48();
    virtual void func_v49(s32 a);
    virtual void func_v50();
    virtual void func_v51();
    virtual void func_v52(s32 a);
    virtual void func_v53();
    virtual void func_v54(s32 a);
    virtual void func_v55();
    virtual void func_v56();
    virtual void func_v57();
    virtual void func_v58();
    virtual void func_v59();
    virtual void func_v60();
    virtual void func_v61();
    virtual void func_v62();
    virtual void func_v63();
    virtual void func_v64();
    virtual void func_v65();
    virtual s32 func_v66();
    virtual void func_v67(s32 a);
    virtual s32 func_v68();
    virtual u64 func_v69();
    virtual void func_v70();
    virtual void func_v71();
    virtual void func_v72(s32 a);
    virtual void func_v73();
    virtual void func_v74();
    virtual void func_v75();
    virtual void func_v76(s32 a);
    virtual s32 func_v77();
    virtual s32 func_v78();
    virtual void func_v79();
    virtual void func_v80();
    virtual void func_v81(Unk02003260A *a);

    /* 0004 */ u8 pad_0004[0x199c];
    /* 19a0 */ UnkStruct_020346f0 *mUnk_19a0;
    /* 19a4 */ u8 pad_19a4[0x48];
    /* 19ec */ Vec3 mUnk_19ec;
    /* 19f8 */ u8 pad_19f8[0x24];
    /* 1a1c */ s32 mUnk_1a1c;
    /* 1a20 */ u16 mUnk_1a20;
    /* 1a22 */ u8 mUnk_1a22[0xf];
    /* 1a31 */ u8 mUnk_1a31;
};

struct Unk020a7828G {
    /* 00 */ Unk02003260G mUnk_00;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
};

struct Unk020fb90cD {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
};

struct Unk020fb90cC {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
    /* 0a */ u8 mUnk_0a;
    /* 0c */ Unk020fb90cD mUnk_0c;
};

struct Unk020a7828H {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ s32 mUnk_04;
    /* 08 */ Unk020a7828C mUnk_08;
};

struct Unk020a7828I {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 pad_09[0x3];
};

struct UnkStruct_020a7828 {
    UnkStruct_020a7828(Unk020fb90cC *a);
    ~UnkStruct_020a7828();

    /* 000 */ s32 mUnk_000;
    /* 004 */ Unk020b2bfc mUnk_004;
    /* 00c */ s32 mUnk_00c;
    /* 010 */ s32 mUnk_010;
    /* 014 */ Unk020a7828C *mUnk_014;
    /* 018 */ Unk020a7828C *mUnk_018;
    /* 01c */ DemoArrow mUnk_01c;
    /* 2d8 */ s32 mUnk_2d8;
    /* 2dc */ s32 mUnk_2dc;
    /* 2e0 */ s32 mUnk_2e0;
    /* 2e4 */ u8 mUnk_2e4;
    /* 2e5 */ u8 mUnk_2e5;
    /* 2e6 */ u8 mUnk_2e6;
    /* 2e7 */ u8 mUnk_2e7;
    /* 2e8 */ u8 mUnk_2e8;
    /* 2e9 */ u8 mUnk_2e9;
    /* 2ea */ u8 mUnk_2ea;
    /* 2eb */ u8 mUnk_2eb;
    /* 2ec */ u8 mUnk_2ec;
    /* 2ed */ u8 mUnk_2ed;
    /* 2ee */ u8 mUnk_2ee;
    /* 2ef */ u8 mUnk_2ef;
    /* 2f0 */ u8 mUnk_2f0;
    /* 2f1 */ u8 mUnk_2f1;
    /* 2f2 */ u8 mUnk_2f2;
    /* 2f3 */ u8 mUnk_2f3;
    /* 2f4 */ u8 mUnk_2f4;
    /* 2f5 */ u8 mUnk_2f5;
    /* 2f6 */ u8 mUnk_2f6;
    /* 2f7 */ u8 mUnk_2f7;
    /* 2f8 */ u8 mUnk_2f8;
    /* 2f9 */ u8 pad_2f9[0x3];
    /* 2fc */ s32 mUnk_2fc;
    /* 300 */ s32 mUnk_300;
    /* 304 */ s32 mUnk_304;
    /* 308 */ s32 mUnk_308;
    /* 30c */ s16 mUnk_30c;
    /* 30e */ s16 mUnk_30e;
    /* 310 */ s32 mUnk_310;
    /* 314 */ s32 mUnk_314;
    /* 318 */ UnkStruct_0204774c *mUnk_318;
    /* 31c */ u8 pad_31c[0x8];
    /* 324 */ u16 mUnk_324;
    /* 326 */ u16 mUnk_326;
    /* 328 */ u16 mUnk_328;
    /* 32a */ u8 pad_32a[0x2];
    /* 32c */ s32 mUnk_32c;
    /* 330 */ u16 mUnk_330;
    /* 332 */ u8 mUnk_332;
    /* 333 */ u8 mUnk_333;
    /* 334 */ u16 mUnk_334;
    /* 336 */ u16 mUnk_336;
    /* 338 */ u16 mUnk_338;
    /* 33a */ u8 pad_33a[0x2];
    /* 33c */ Unk020f4fbcC *mUnk_33c;
    /* 340 */ u16 mUnk_340;
    /* 342 */ u16 mUnk_342;
    /* 344 */ u16 mUnk_344;
    /* 346 */ u16 mUnk_346;
    /* 348 */ u16 mUnk_348;
    /* 34a */ s16 mUnk_34a;
    /* 34c */ u8 mUnk_34c;
    /* 34d */ u8 mUnk_34d;
    /* 34e */ u8 pad_34e[0x2];
    /* 350 */ UnkStruct_020b7ac8 mUnk_350;
    /* 360 */ Unk020f4fbcC *mUnk_360;
    /* 364 */ u16 mUnk_364;
    /* 366 */ u16 mUnk_366;
    /* 368 */ u32 mUnk_368;
    /* 36c */ s32 mUnk_36c;
    /* 370 */ u32 mUnk_370;
    /* 374 */ s32 mUnk_374;
    /* 378 */ Unk020a7828G mUnk_378[8];
    /* 418 */ Unk020f4fbcC *mUnk_418;
    /* 41c */ u8 mUnk_41c[16];
    /* 42c */ Unk020a7828H mUnk_42c[16];
    /* 5ac */ s32 mUnk_5ac;
    /* 5b0 */ Unk020a7828I mUnk_5b0[32];
};

void func_020a7828(UnkStruct_020a7828 *a);
