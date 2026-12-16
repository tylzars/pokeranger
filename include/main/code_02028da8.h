#pragma once

#include "types.h"
#include "main/code_02007048.h"
#include "main/code_020b20e8.h"

extern u8 data_020e6450[];

class UnkStruct_0202914c {
public:
    UnkStruct_0202914c();
    ~UnkStruct_0202914c();
    void func_020291a4(s32 a, s32 b, s32 c);
    void func_020291b4(s16 a);
    s32 func_020291c0();
    void func_020291e0(s32 a);
    void func_02029200(Unk02007048B *a);
    void func_02029214(Vec3 *a);
    void func_02029228();
    void func_0202924c();
    void func_02029268();

    /* 00 */ Unk02007048 *mUnk_00;
};

class UnkStruct_02028ee4 {
public:
    UnkStruct_02028ee4();
    ~UnkStruct_02028ee4();
    void func_02028ee4();
    void func_02028f04();
    void func_02028f20(Vec3 *a, s32 b);
    void func_0202902c(Unk02007048B *a);
    void func_0202904c();
    void func_02029078();

    /* 00 */ UnkStruct_0202914c mUnk_00[3];
    /* 0c */ Unk02007048B *mUnk_0c;
    /* 10 */ Vec3 mUnk_10;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ u16 mUnk_28;
    /* 2a */ u8 mUnk_2a;
    /* 2b */ u8 mUnk_2b;
    /* 2c */ u8 mUnk_2c;
};

class UnkStruct_02028da8 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    UnkStruct_02028da8();
    ~UnkStruct_02028da8();
    void func_02028da8(Vec3 *a, s32 b);

    /* 00 */ UnkStruct_02028ee4 mUnk_00[4];
    /* c0 */ void *mUnk_c0;
    /* c4 */ Unk02007048B *mUnk_c4;
    /* c8 */ s32 mUnk_c8;
};
