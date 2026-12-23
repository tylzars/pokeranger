#pragma once

#include "types.h"
#include "fixed_vector_math_4.h"
#include "main/code_02003260G.h"
#include "main/code_020071b0.h"

struct Unk02003260A;
class Map;

class UnkStruct_02053f40 {
public:
    UnkStruct_02053f40();
    ~UnkStruct_02053f40();
    void func_02053a20(Unk02003260A *a, s32 b);
    void func_02053a64(s32 a, s32 b);
    void func_02053aa0(s32 a, s32 b);
    void func_02053adc(Vec3 *a, s32 b);
    void func_02053b28(s32 a);
    void func_02053b44();
    s32 func_02053b5c(Map *a);
    void func_02053c00();
    void func_02053d2c(Map *a);
    void func_02053ea8();

    /* 00 */ ZSortCamera mUnk_00;
    /* 60 */ u8 mUnk_60;
    /* 61 */ u8 pad_61[0x3];
    /* 64 */ s32 mUnk_64;
    /* 68 */ s32 mUnk_68;
    /* 6c */ s32 mUnk_6c;
    /* 70 */ s32 mUnk_70;
    /* 74 */ s32 mUnk_74;
    /* 78 */ s32 mUnk_78;
    /* 7c */ s32 mUnk_7c;
    /* 80 */ s32 mUnk_80;
    /* 84 */ s32 mUnk_84;
    /* 88 */ s32 mUnk_88;
    /* 8c */ s32 mUnk_8c;
    /* 90 */ s32 mUnk_90;
    /* 94 */ s32 mUnk_94;
    /* 98 */ s32 mUnk_98;
    /* 9c */ s32 mUnk_9c;
    /* a0 */ s32 mUnk_a0;
    /* a4 */ s32 mUnk_a4;
    /* a8 */ s32 mUnk_a8;
    /* ac */ s32 mUnk_ac;
    /* b0 */ s32 mUnk_b0;
    /* b4 */ CharacterHandle mUnk_b4;
};
