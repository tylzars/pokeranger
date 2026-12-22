#pragma once

#include "types.h"

#include "main/code_0206549c.h"
#include "main/code_0206f484.h"
#include "main/code_020020d4.h"
#include "main/code_0206e77c.h"
#include "main/code_020b20e8.h"
#include "main/code_020b2bfc.h"

struct Unk020655e0;
class Unk020519ccH;

struct Unk020655e0D {
    /* 00 */ Unk0206549cB *mUnk_00;
    /* 04 */ u8 pad_04[0x1c];
    /* 20 */ Unk020b2bfc *mUnk_20;
};

struct Unk020655e0B;

struct Unk020655e0F {
    /* 00 */ void *mUnk_00;
    /* 04 */ void (*mUnk_04)(struct Unk020655e0B *);
    /* 08 */ Vec3 *(*mUnk_08)(struct Unk020655e0B *);
};

typedef struct Unk020655e0B {
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    Unk020655e0B(Unk020519ccH *a);
    ~Unk020655e0B();
    union {
        /* 000 */ u16 mUnk_00;
        /* 000 */ Unk020655e0F *mUnk_00_v;
    };
    /* 004 */ s32 mUnk_04;
    /* 008 */ s32 mUnk_08;
    /* 00c */ s32 mUnk_0c;
    /* 010 */ Vec3 mUnk_10;
    /* 01c */ Vec3 mUnk_1c;
    /* 028 */ u16 mUnk_28;
    /* 02a */ s16 mUnk_2a;
    /* 02c */ u8 pad_02c[0x4];
    /* 030 */ s32 mUnk_30;
    /* 034 */ s16 mUnk_34;
    /* 036 */ s16 mUnk_36;
    /* 038 */ s16 mUnk_38;
    /* 03a */ u8 pad_03a[0x3];
    /* 03d */ u8 mUnk_3d_0 : 7;
    /* 03d */ u8 mUnk_3d_7 : 1;
    /* 03e */ u8 mUnk_3e_0 : 5;
    /* 03e */ u8 mUnk_3e_5 : 3;
    /* 03f */ u8 pad_03f[0xd];
    /* 04c */ s32 mUnk_4c;
    /* 050 */ s32 mUnk_50;
    /* 054 */ u8 pad_054[0x4];
    union {
        /* 058 */ struct Unk020655e0 *mUnk_58;
        /* 058 */ Unk020698d4 *mUnk_58_p;
    };
    /* 05c */ u8 pad_05c[0x14];
    /* 070 */ s32 mUnk_70;
    /* 074 */ s32 mUnk_74;
    /* 078 */ s32 mUnk_78;
    /* 07c */ u8 pad_07c[0x4];
    /* 080 */ u16 mUnk_80;
    /* 082 */ u8 pad_082[0x2];
    /* 084 */ u16 mUnk_84;
    /* 086 */ u8 pad_086[0x2a0 - 0x86];
    /* 2a0 */ Unk020020d4 mUnk_2a0;
    /* 2b0 */ u8 pad_2b0[0x6];
    /* 2b6 */ u16 mUnk_2b6;
    /* 2b8 */ u16 mUnk_2b8;
    /* 2ba */ u16 mUnk_2ba;
    /* 2bc */ s16 mUnk_2bc;
    /* 2be */ u8 pad_2be[0x2];
    /* 2c0 */ s32 mUnk_2c0;
    /* 2c4 */ s32 mUnk_2c4;
    /* 2c8 */ s32 mUnk_2c8;
    /* 2cc */ s32 mUnk_2cc;
    /* 2d0 */ s32 mUnk_2d0;
    /* 2d4 */ s32 mUnk_2d4;
    /* 2d8 */ Vec3 mUnk_2d8;
    /* 2e4 */ s32 mUnk_2e4;
    /* 2e8 */ s16 mUnk_2e8;
    /* 2ea */ s16 mUnk_2ea;
    /* 2ec */ s16 mUnk_2ec;
    /* 2ee */ s16 mUnk_2ee;
    /* 2f0 */ u16 mUnk_2f0_0 : 5;
    /* 2f0 */ u16 mUnk_2f0_5 : 11;
    /* 2f2 */ u16 mUnk_2f2_0 : 5;
    /* 2f2 */ u16 mUnk_2f2_5 : 11;
    /* 2f4 */ u16 mUnk_2f4_0 : 5;
    /* 2f4 */ u16 mUnk_2f4_5 : 11;
    /* 2f6 */ u16 mUnk_2f6_0 : 4;
    /* 2f6 */ u16 mUnk_2f6_4 : 6;
    /* 2f6 */ u16 mUnk_2f6_10 : 6;
    /* 2f8 */ s32 mUnk_2f8;
    /* 2fc */ u16 mUnk_2fc;
    /* 2fe */ u16 mUnk_2fe;
    /* 300 */ u16 mUnk_300;
    /* 302 */ u16 mUnk_302;
    /* 304 */ s32 mUnk_304;
    /* 308 */ s16 mUnk_308;
    /* 30a */ s16 mUnk_30a;
    /* 30c */ s32 mUnk_30c;
    /* 310 */ s32 mUnk_310;
    /* 314 */ s32 mUnk_314;
    /* 318 */ Vec3 mUnk_318;
    /* 324 */ s32 mUnk_324;
    /* 328 */ s16 mUnk_328;
    /* 32a */ s16 mUnk_32a;
    /* 32c */ s32 mUnk_32c;
    /* 330 */ u16 mUnk_330;
    /* 332 */ u16 mUnk_332;
    /* 334 */ u16 mUnk_334;
    /* 336 */ u8 mUnk_336;
    /* 337 */ u8 mUnk_337_0 : 4;
    /* 337 */ u8 mUnk_337_4 : 4;
    /* 338 */ u8 mUnk_338_0 : 4;
    /* 338 */ u8 mUnk_338_4 : 4;
    /* 339 */ u8 mUnk_339_0 : 3;
    /* 339 */ u8 mUnk_339_3 : 3;
    /* 339 */ u8 mUnk_339_6 : 2;
    /* 33a */ u8 mUnk_33a_0 : 3;
    /* 33a */ u8 mUnk_33a_3 : 3;
    /* 33a */ u8 mUnk_33a_6 : 1;
    /* 33a */ u8 mUnk_33a_7 : 1;
    /* 33b */ u8 mUnk_33b_0 : 3;
    /* 33b */ u8 mUnk_33b_3 : 1;
    /* 33b */ u8 mUnk_33b_4 : 1;
    /* 33b */ u8 mUnk_33b_5 : 1;
    /* 33b */ u8 mUnk_33b_6 : 1;
    /* 33b */ u8 mUnk_33b_7 : 1;
    /* 33c */ u8 mUnk_33c;
    /* 33d */ u8 mUnk_33d;
    /* 33e */ u8 mUnk_33e;
    /* 33f */ u8 mUnk_33f_0 : 7;
    /* 33f */ u8 mUnk_33f_7 : 1;
    /* 340 */ s32 mUnk_340;
    /* 344 */ s32 mUnk_344;
    /* 348 */ s32 mUnk_348;
    /* 34c */ s32 mUnk_34c;
    /* 350 */ s32 mUnk_350;
    /* 354 */ s32 mUnk_354;
    /* 358 */ Unk0206f484 *mUnk_358;
    /* 35c */ struct Unk020655e0B *mUnk_35c;
    /* 360 */ struct Unk020655e0B *mUnk_360;
    /* 364 */ Unk020655e0D *mUnk_364;
} Unk020655e0B;

typedef struct Unk020655e0 {
    /* 00 */ Vec3 mUnk_00;
    /* 0c */ Unk020655e0B *mUnk_0c;
    /* 10 */ u8 pad_10[0x34 - 0x10];
    /* 34 */ Unk020655e0B *mUnk_34;
    /* 38 */ u8 mUnk_38[0xe];
    /* 46 */ u8 mUnk_46;
} Unk020655e0;

typedef struct Unk020655e0C {
    /* 00 */ struct Unk020655e0B *mUnk_00;
    /* 04 */ s32 mUnk_04;
} Unk020655e0C;

u8 func_020655e0(Unk020655e0 *p);
u32 func_020655f4(Unk020655e0 *p);
