#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_0206a318.h"
#include "main/code_020655e0.h"
#include "main/code_0206b4ac.h"
#include "main/code_0207018c.h"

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
        /* 00 */ Unk0206b4acB mUnk_00_c;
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

class UnkStruct_0206facc {
public:
    UnkStruct_0206facc();
    ~UnkStruct_0206facc();
    void func_0206facc(Vec3 *a, Vec3 *b);

    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ UnkStruct_0206fb6c mUnk_08[8];
};

struct Unk020700dcB {
    /* 00 */ u8 pad_00[0x14];
    /* 14 */ s32 mUnk_14;
    /* 18 */ s16 mUnk_18;
    /* 1a */ s16 mUnk_1a;
    /* 1c */ s16 mUnk_1c;
    /* 1e */ s16 mUnk_1e;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ u8 mUnk_30;
    /* 31 */ signed char mUnk_31;
    /* 32 */ u8 mUnk_32;
    /* 33 */ u8 mUnk_33;
    /* 34 */ u8 mUnk_34;
    /* 35 */ u8 mUnk_35;
    /* 36 */ u8 mUnk_36;
};

void func_020700dc(Unk020700dcB *a, Unk020700dc *b);

BOOL func_0206fe98(void *a);
BOOL func_0206fec0(void *a);
s32 func_0206fed0(void *a);
s32 func_0206feec(void *a);
s32 func_0206fef0(void *a);
void func_0206fef4(void *a);
s32 func_02070024(void *a);
s32 func_02070028(void *a);
s32 func_02070034(void *a);
void func_02070070(void *a);
void func_02070074(void *a);
void func_02070078(void *a);
BOOL func_02070084(void *a);
s32 func_02070094(void *a);
BOOL func_020700ac(void *a);
s32 func_020700bc(void *a);
void func_020700c8(void *a);
s32 func_020700cc(void *a);
s32 func_020700d8(void *a);
s32 func_02070148(void *a);
void func_02070150(void *a);
void func_02070154(void *a);
s32 func_02070158(void *a);
void func_0207015c(void *a);
void func_02070160(void *a);
void func_02070164(void *a);
void func_02070168(void *a);
void func_0207016c(void *a);
void func_02070170(void *a);
s32 func_02070174(Unk0207018c *a);
