#pragma once

#include "types.h"
#include "main/code_02003260G.h"
#include "main/code_02046e3c.h"
#include "main/code_02053f40.h"
#include "main/code_02096248.h"

struct Unk02003260A;
struct Unk02007048;
class UnkStruct_020b2690;

struct Unk020fb90c;
class UnkStruct_0204774c;
class UnkStruct_020519cc;

// Declared here until the code that defines them is added.
s32 func_ov002_02106d04(Unk020fb90c *a, s32 b);

extern u8 data_ov002_0210c884[];
extern u8 data_ov002_0210c894[];
extern u8 data_ov002_0210c870[];
extern u8 data_ov002_0210c550[];

struct Unk020fae10F {
    /* 00 */ const u8 *mUnk_00[3];
};

extern Unk020fae10F data_ov002_0210c4e4;

class UnkStruct_020fa8f8 : public UnkStruct_02046e18 {
public:
    UnkStruct_020fa8f8();
    virtual ~UnkStruct_020fa8f8();
    virtual s32 func_v4(s32 a, s32 b);
    virtual s32 func_v6(s32 a, s32 b);
};

struct Unk0210b9d8D {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 pad_02[0x2];
    /* 04 */ UnkStruct_020b2690 *mUnk_04;
    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 mUnk_09;
};

class Unk020fb560B {
public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(s32 a);
};

class UnkStruct_020fb560 : public Unk02003260G {
public:
    void func_ov002_020fb560();
    void func_ov002_020fb6f8(Unk02003260A *a, Vec3 *b, s16 c);

    /* 08 */ u8 mUnk_08;
    /* 09 */ u8 pad_09;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ Vec3 mUnk_10;
    /* 1c */ Vec3 mUnk_1c;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ Unk020fb560B mUnk_30;
};

class UnkStruct_020fb778 {
public:
    void func_ov002_020fb778();

    /* 00 */ u8 pad_00[0x15];
    /* 15 */ u8 mUnk_15;
};

class UnkStruct_020fb908 {
public:
    void func_ov002_020fb908();
};

class Unk020fae10D : public UnkStruct_020b4d5c {
public:
    Unk020fae10D() {}
    virtual s32 func_v0();
    virtual void func_v1();
};

struct Unk020fae10B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ UnkStruct_020519cc *mUnk_04;
    /* 08 */ UnkStruct_0204774c *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
};

class UnkStruct_020fae10 : public Unk020fae10B {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    UnkStruct_020fae10(Unk020fae10B *a);
    void func_ov002_020fa95c();
    void func_ov002_020faa4c();
    BOOL func_ov002_020fad88();
    UnkStruct_020fae10 *func_ov002_020fad98();

    /* 24 */ Unk02007048 *mUnk_24;
    /* 28 */ Unk02007048 *mUnk_28;
    /* 2c */ Unk02007048 *mUnk_2c;
    /* 30 */ Unk02007048 *mUnk_30;
    /* 34 */ u8 *mUnk_34;
    /* 38 */ u8 *mUnk_38;
    /* 3c */ Unk020fae10D mUnk_3c;
    /* 80 */ u32 mUnk_80[7];
    /* 9c */ s32 mUnk_9c;
    /* a0 */ u8 mUnk_a0;
};

class UnkStruct_020fa928 {
public:
    UnkStruct_020fa928();
    virtual ~UnkStruct_020fa928();

    /* 04 */ u8 pad_04[0x8];
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 pad_0d[0x3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
};
