#pragma once

#include "types.h"
#include "main/code_02045a44.h"
#include "main/code_02003260G.h"

void func_02046d9c(Unk02045a44B *a, int b);

class TPTarget {
public:
    TPTarget();
    virtual ~TPTarget();
    virtual void func_v2(s32 a);
    virtual s32 func_v3();
    virtual s32 func_v4(s32 a, s32 b);
    virtual void vfunc_14();
    virtual s32 func_v70(s32 a, s32 b);

    /* 04 */ TPTarget *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 pad_0d[0x3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    union {
        /* 24 */ s32 mUnk_24_w;
        struct {
            /* 24 */ s16 mUnk_24;
            /* 26 */ s16 mUnk_26;
        };
    };
};

#include "main/code_02053f40.h"

struct Unk020346f0D;
struct Unk02003260A;
struct Unk02045a44A;

class UnkStruct_02046c30 {
public:
    UnkStruct_02046c30();
    ~UnkStruct_02046c30();

    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 mUnk_03;
    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 mUnk_06[7];
    /* 0d */ u8 pad_0d[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mUnk_14;
    /* 15 */ u8 mUnk_15;
    /* 16 */ u8 mUnk_16;
    /* 17 */ u8 pad_17;
    /* 18 */ HSN::CameraStd mUnk_18;
    /* 5c */ Vec3 mUnk_5c;
    /* 68 */ Vec3 mUnk_68;
    /* 74 */ TPTarget *mUnk_74;
    /* 78 */ CharacterHandle mUnk_78;
    /* 80 */ s32 mUnk_80;
    /* 84 */ s32 mUnk_84;
    /* 88 */ u32 mUnk_88;
};

class TPTargetMgr {
public:
    TPTargetMgr();
    virtual ~TPTargetMgr();
    virtual void vfunc_2(s32 a);
    virtual void vfunc_3(s32 a, u8 b);
    virtual void vfunc_4(s32 a);
    virtual void vfunc_5(s32 a);
    virtual void vfunc_6(s32 a, u8 b);
    virtual void vfunc_7(s32 a, Vec3 *b);
    virtual void vfunc_8(s32 a, Vec3 *b);
    virtual void vfunc_9(s32 a);
    virtual void vfunc_10(s32 a);
    virtual void vfunc_11(s32 a, u8 b);
    virtual s32 vfunc_12(s32 a, Unk020346f0D *b, TPTarget *c);
    virtual s32 vfunc_13(s32 a, TPTarget *b);
    virtual s32 vfunc_14(s32 a, TPTarget *b);

    void func_02045bc0(s32 a);

    /* 04 */ TPTarget *mUnk_04;
    /* 08 */ UnkStruct_02046c30 mUnk_08[1];
};

int func_020460e4(TPTargetMgr *a, s32 b, Unk020346f0D *c, u32 d, u32 e, u32 f, u8 g, u8 h);
int func_02046518(TPTargetMgr *a, s32 b);
int func_020465b4(TPTargetMgr *a, s32 b);
int func_02046638(s32 a, Unk020346f0D *b, s32 c);
TPTarget *func_020468f0(TPTargetMgr *a, Unk020346f0D *b, s32 c, s32 d, u8 e, u8 f);
