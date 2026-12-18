#pragma once

#include "types.h"
#include "main/code_020029a8.h"
#include "main/code_02002e90.h"
#include "main/code_020b132c.h"
#include "main/code_02003260.h"
#include "code_020c1750.h"
#include "main/unk_types.h"
#include "main/code_02002e00.h"
#include "main/code_02017b34.h"
#include "main/code_02040018.h"
#include "code_020c80ec.h"
#include "main/code_0209b054.h"
#include "code_020c1b28.h"
#include "main/code_0204fef8.h"
#include "main/code_02056854.h"

class UnkStruct_020a2fb4B {
public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual s32 vfunc_08();
    virtual void vfunc_0c();
    virtual s32 vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1c();
    virtual void vfunc_20();
    virtual void vfunc_24();
    virtual void vfunc_28();
    virtual void vfunc_2c();
    virtual void vfunc_30();
    virtual void vfunc_34();
    virtual void vfunc_38();
    virtual void vfunc_3c();
    virtual void vfunc_40();
    virtual void vfunc_44();
    virtual void vfunc_48();
    virtual void vfunc_4c(Unk02003260A *a, s32 b);
    virtual void vfunc_50();
    virtual void vfunc_54();
    virtual void vfunc_58();
    virtual void vfunc_5c();
    virtual s32 vfunc_60();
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
    virtual void vfunc_98();
    virtual void vfunc_9c();
    virtual void vfunc_a0();
    virtual void vfunc_a4();
    virtual void vfunc_a8();
    virtual void vfunc_ac();
    virtual s32 vfunc_b0();
    virtual void vfunc_b4();
    virtual void vfunc_b8();
    virtual void vfunc_bc(s32 a);
    virtual void vfunc_c0(s32 a);
    virtual void vfunc_c4();
    virtual void vfunc_c8();
    virtual void vfunc_cc();
    virtual void vfunc_d0();
    virtual s32 vfunc_d4();
    virtual void vfunc_d8();
    virtual void vfunc_dc();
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
    virtual Vec3 vfunc_124();
    virtual void vfunc_128(Vec3 *a);
    virtual void vfunc_12c();
    virtual Vec3 *vfunc_130();
    virtual void vfunc_134(s32 a);
    virtual s32 vfunc_138();
    /* 0x04 */ u8 mUnk_04[0x2bb];
    /* 0x2bf */ u8 mUnk_2bf;
    /* 0x2c0 */ u8 mUnk_2c0[0x38];
    /* 0x2f8 */ Unk02040018E *mUnk_2f8;
    /* 0x2fc */ u8 mUnk_2fc;
    /* 0x2fd */ u8 mUnk_2fd[0x11b];
    /* 0x418 */ u32 mUnk_418;
    /* 0x41c */ u8 mUnk_41c[0x50];
    /* 0x46c */ s32 mUnk_46c;
};

class Unk020a2fb4C {
public:
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2(s32 a);
    virtual void vfunc_3();
    virtual void vfunc_4(s32 a);
    /* 0x04 */ u8 mUnk_04[0x1c];
};

struct Unk0209b1a4;

struct UnkStruct_020a2fb4 {
    /* 0x00 */ u8 mUnk_00[0x8];
    /* 0x08 */ Unk0209b1a4 *mUnk_08;
    /* 0x0c */ u8 mUnk_0c[0x4];
    /* 0x10 */ s32 mUnk_10;
    /* 0x14 */ u8 *mUnk_14;
    /* 0x18 */ u8 mUnk_18[0x4];
    /* 0x1c */ u8 *mUnk_1c;
    /* 0x20 */ s32 mUnk_20;
    /* 0x24 */ s32 mUnk_24;
    /* 0x28 */ s32 mUnk_28;
    /* 0x2c */ u8 mUnk_2c[4];
    /* 0x30 */ s32 mUnk_30;
    /* 0x34 */ s32 mUnk_34[20];
    /* 0x84 */ s32 mUnk_84[30];
    /* 0xfc */ s32 mUnk_fc[16];
    /* 0x13c */ s32 mUnk_13c;
    /* 0x140 */ s32 mUnk_140[4];
    /* 0x150 */ s32 mUnk_150;
    /* 0x154 */ s32 mUnk_154;
    /* 0x158 */ u8 mUnk_158[8];
    /* 0x160 */ s32 mUnk_160;
    /* 0x164 */ s32 mUnk_164;
    /* 0x168 */ u8 mUnk_168[0x8];
    /* 0x170 */ Unk020a2fb4C mUnk_170;
    /* 0x190 */ UnkStruct_0209a610 *mUnk_190;
    /* 0x194 */ u8 mUnk_194;
    /* 0x195 */ u8 pad_195[0x3];
    /* 0x198 */ s32 mUnk_198;
    /* 0x19c */ s32 mUnk_19c;
    /* 0x1a0 */ u8 mUnk_1a0[0x294];
    /* 0x434 */ s32 mUnk_434[8];
    /* 0x454 */ s32 mUnk_454;
    /* 0x458 */ s32 mUnk_458;
    /* 0x45c */ s32 mUnk_45c;
    /* 0x460 */ s32 mUnk_460;
    /* 0x464 */ s32 mUnk_464;
    /* 0x468 */ s16 mUnk_468;
};

extern s16 data_020df688[];
extern s32 data_020df228[];
