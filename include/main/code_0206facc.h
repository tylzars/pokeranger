#pragma once

#include "types.h"
#include "main/code_0206a318.h"
#include "main/code_020655e0.h"
#include "main/code_0206b4ac.h"

class UnkStruct_0206fb6c {
public:
    UnkStruct_0206fb6c();
    ~UnkStruct_0206fb6c();
    void func_0206fb58();
    void func_0206fb6c(void *a, Vec3 *b, Vec3 *c);
    BOOL func_0206fc5c();

    union {
        /* 00 */ Unk0206a318C mUnk_00;
        /* 00 */ Unk020655e0C mUnk_00_b;
    };
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 pad_1c[0x4];
    /* 20 */ void *mUnk_20;
    /* 24 */ Vec3 mUnk_24;
    /* 30 */ Vec3 mUnk_30;
    /* 3c */ u8 mUnk_3c;
    /* 3d */ u8 pad_3d[0x3];
};

// The eight flying effects and the count of arrivals not yet taken.
class FlyingEffectSet {
public:
    FlyingEffectSet();
    ~FlyingEffectSet();
    void func_0206facc(Vec3 *a, Vec3 *b);

    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mArrivedCount;
    /* 08 */ UnkStruct_0206fb6c mEffects[8];
};
