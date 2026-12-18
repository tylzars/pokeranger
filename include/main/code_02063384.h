#pragma once

#include "types.h"
#include "main/code_020295fc.h"
#include "main/code_0202a140.h"
#include "main/code_02063924.h"
#include "main/code_020b2624.h"
#include "main/code_020b2760.h"
#include "main/code_020b7ac8.h"

struct Unk02063384 : public UnkStruct_020b2760 {
    virtual void vfunc_18();
    virtual void vfunc_1c();
    virtual void vfunc_20();
    /* 020 */ u8 mUnk_020;
    /* 021 */ u8 mUnk_021;
    /* 022 */ u8 mUnk_022;
    /* 023 */ u8 mUnk_023;
    /* 024 */ Unk020b2624 mUnk_024;
    /* 02c */ void *mUnk_02c;
    /* 030 */ s32 mUnk_030;
    /* 034 */ void *mUnk_034;
    /* 038 */ s32 mUnk_038;
    /* 03c */ s32 mUnk_03c;
    /* 040 */ s32 mUnk_040;
    /* 044 */ s32 mUnk_044;
    /* 048 */ void *mUnk_048;
    /* 04c */ void *mUnk_04c;
    /* 050 */ void *mUnk_050;
    /* 054 */ void *mUnk_054;
    /* 058 */ Unk02063b84 *mUnk_058;
    /* 05c */ Unk02063b84 *mUnk_05c;
    /* 060 */ Unk020295fc *mUnk_060[2];
    /* 068 */ Unk020295fc *mUnk_068[2];
    /* 070 */ Unk02063b84 *mUnk_070;
    /* 074 */ Unk02063924 *mUnk_074[15];
    /* 0b0 */ Unk02063b84 *mUnk_0b0[15];
    /* 0ec */ Unk02063b84 *mUnk_0ec[5];
    /* 100 */ s16 mUnk_100;
    /* 102 */ s16 mUnk_102;
    /* 104 */ s16 mUnk_104;
    /* 106 */ s16 mUnk_106;
    /* 108 */ u8 mUnk_108;
    /* 109 */ u8 mUnk_109;
    /* 10a */ s8 mUnk_10a;
    /* 10b */ s8 mUnk_10b;
    /* 10c */ s8 mUnk_10c;
    /* 10d */ s8 mUnk_10d;
    /* 10e */ s16 mUnk_10e;
    /* 110 */ s16 mUnk_110;
    /* 112 */ u8 mUnk_112[5];
    /* 117 */ u8 pad_117[1];
    /* 118 */ s16 mUnk_118;
    /* 11a */ u16 mUnk_11a;
    /* 11c */ s16 mUnk_11c;
    /* 11e */ s16 mUnk_11e;
    /* 120 */ s32 mUnk_120;
    /* 124 */ s32 mUnk_124;
    /* 128 */ s32 mUnk_128;
    /* 12c */ s32 mUnk_12c;
    /* 130 */ u16 mUnk_130;
    /* 132 */ u8 pad_132[2];
    /* 134 */ UnkStruct_020b7ac8 mUnk_134[1];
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

void func_02063384(Unk02063384 *a);
