#pragma once

#include "types.h"
#include "main/code_02007048.h"
#include "main/code_0202c330.h"
#include "main/code_02064648.h"
#include "main/code_02097f74.h"
#include "main/code_020b2760.h"
#include "ov005/code_020fcac8.h"
#include "main/code_02063534.h"
#include "main/code_0209892c.h"
#include "main/code_02098ad4.h"
#include "main/code_02088c34.h"
#include "main/code_0207208c.h"
#include "main/code_0202ad04.h"
#include "main/code_02072d54.h"

struct Unk020700dc;

void func_ov005_020fc8d8();

class UnkStruct_020fba4c : public UnkStruct_02071058 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    UnkStruct_020fba4c(const Unk020737c8D &a);
    virtual ~UnkStruct_020fba4c();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4() = 0;
    virtual s32 func_v5() = 0;
    virtual s32 func_v6() = 0;
    virtual s32 func_v7() = 0;
    virtual s32 func_v8(Unk020700dc *a) = 0;
    virtual s32 func_v9() = 0;
    virtual void func_v10() = 0;
    virtual void func_v11() = 0;
    virtual void func_v12() = 0;
    virtual void func_v13() = 0;
    virtual void func_v14() = 0;
    virtual void func_v15() = 0;
    virtual void func_v16() = 0;
    virtual void func_v17() = 0;
    virtual s32 func_v18() = 0;
    virtual s32 func_v19() = 0;
    virtual void func_v20() = 0;
    virtual void func_v21() = 0;
    virtual void func_v22() = 0;
    virtual void func_v23() = 0;
    virtual void func_v24() = 0;
    virtual void func_v25() = 0;
    virtual s32 func_v26() = 0;

    void func_ov005_020fb75c();

    /* 0042 */ u8 pad_0042[0x2];
    /* 0044 */ u32 mUnk_0044[0x160];
    /* 05c4 */ Unk02096248 mUnk_05c4;
    /* 05e8 */ u8 mUnk_05e8[0x800];
    /* 0de8 */ u8 mUnk_0de8[0x800];
    /* 15e8 */ void *mUnk_15e8;
    /* 15ec */ void *mUnk_15ec;
    /* 15f0 */ Unk0202c330 mUnk_15f0;
    /* 1618 */ Unk0202c330 mUnk_1618;
};

class UnkStruct_020fca30 : public Unk02007048 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    UnkStruct_020fca30(Unk02007048B *b);
    virtual ~UnkStruct_020fca30();
    void func_ov005_020fc8f0(s8 a, s32 b, s32 c, s32 d, s8 e);
    void func_ov005_020fc968();
    void func_ov005_020fc9a4();

    /* 2b0 */ s8 mUnk_2b0;
    /* 2b1 */ s8 mUnk_2b1;
    /* 2b2 */ u8 mUnk_2b2;
};

struct Unk02097f4cB : public Unk02097f4c {
    Unk02097f4cB() {
        func_0209892c(this);
    }
};

struct Unk020f4754B : public Unk020f4754 {
    Unk020f4754B() {
        func_02098fac(this);
    }
    ~Unk020f4754B() {
        func_02098f18(this);
    }
};

class UnkStruct_020fbf4cB : public UnkStruct_020b2760 {
public:
    virtual void vfunc_18();
    virtual void vfunc_1c();
    virtual void vfunc_20();

    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 mUnk_23;
    /* 24 */ Unk020b2624 mUnk_24;
    /* 2c */ void *mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ void *mUnk_34;
};

struct UnkStruct_020fbf4cE {
    UnkStruct_020fbf4cE() {
        UnkStruct_020fbf4cE *a = this;
        a->mUnk_34 = func_020b20e8(0x3d000);
        void *b = a->mUnk_34;
        func_020b2760((UnkStruct_020b2760 *) a, (u32) b, 0x3d000);
        mUnk_00 = data_020e401c;
        a->mUnk_20 = 4;
        a->mUnk_21 = 0;
        a->mUnk_22 = 1;
        a->mUnk_23 = 0;
        mUnk_00 = data_020e3fa8;
        func_020b2624(&a->mUnk_24, (u32 *) b, 0x3d000);
        a->mUnk_2c = b;
        a->mUnk_30 = 0x3d000;
        mUnk_00 = data_020e7e2c;
    }
    ~UnkStruct_020fbf4cE() {
        mUnk_00 = data_020e7e2c;
        mUnk_00 = data_020e3fa8;
        mUnk_00 = data_020e401c;
        mUnk_00 = data_020e4094;
        mUnk_10 = data_020e40f8;
        mUnk_00 = data_020e4134;
        ((UnkStruct_020fbf4cB *) this)->vfunc_20();
        func_020b20cc(mUnk_34);
    }

    /* 00 */ void *mUnk_00;
    /* 04 */ u8 pad_04[0xc];
    /* 10 */ void *mUnk_10;
    /* 14 */ u8 pad_14[0xc];
    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 mUnk_23;
    /* 24 */ Unk020b2624 mUnk_24;
    /* 2c */ void *mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ void *mUnk_34;
};

class UnkStruct_020fbf4cC {
public:
    virtual ~UnkStruct_020fbf4cC();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(Unk020700dc *a);
};

class UnkStruct_020fbf4c : public UnkStruct_020fc698 {
public:
    UnkStruct_020fbf4c();
    virtual ~UnkStruct_020fbf4c();
    virtual UnkStruct_0201e8d0B * func_v118();
    virtual void func_v119();
    void func_ov005_020fbdbc(s32 a);

    /* 034 */ UnkStruct_02064648 mUnk_34;
    /* 03c */ UnkStruct_0202b57c mUnk_3c;
    /* 08c */ Unk020f4fd0 mUnk_8c;
    /* 090 */ Unk02097f4cB mUnk_90;
    /* 0bc */ UnkStruct_02097f74 mUnk_bc;
    /* 0ec */ Unk020f4754B mUnk_ec;
    /* 158 */ UnkStruct_020fbf4cE mUnk_158;
    /* 190 */ UnkStruct_020fbf4cC *mUnk_190;
    /* 194 */ u8 mUnk_194[0x1000];
    /* 1194 */ u8 *mUnk_1194;
    /* 1198 */ u8 *mUnk_1198;
    /* 119c */ Unk0202c330 mUnk_119c;
    /* 11c4 */ Unk0202c330 mUnk_11c4;
    /* 11ec */ u8 *mUnk_11ec;
    /* 11f0 */ Unk020295fc *mUnk_11f0;
    /* 11f4 */ u8 *mUnk_11f4;
    /* 11f8 */ Unk020295fc *mUnk_11f8;
};
