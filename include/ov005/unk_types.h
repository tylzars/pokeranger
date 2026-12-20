#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02007354.h"
#include "main/code_02053f40.h"
#include "main/code_02007340.h"
#include "main/code_020295fc.h"
#include "main/code_0202c330.h"
#include "main/code_0208eebc.h"
#include "main/code_02007048.h"
#include "main/code_02097f74.h"
#include "main/code_020b2760.h"
#include "main/code_02064648.h"
#include "main/code_02096248.h"
#include "main/code_020b2624.h"
#include "main/code_020b5214.h"
#include "main/code_02063534.h"
#include "main/code_0209892c.h"
#include "main/code_02098ad4.h"
#include "main/code_020b20e8.h"
#include "main/code_02097160.h"
#include "main/code_020b6714.h"

class UnkStruct_0209a610;

typedef struct Unk020fd690 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
} Unk020fd690;
extern Unk020fd690 data_ov005_020fd690;

class UnkStruct_020fd230;
class UnkStruct_020fd4a8;
class UnkStruct_020fca30;
class UnkStruct_020fd1fc;

class UnkStruct_020faa88B : public UnkStruct_020b4d5c {
public:
    UnkStruct_020faa88B() {
        func_02007340(&mUnk_44);
    }

    /* 44 */ u32 mUnk_44;
};

class UnkStruct_020fcf18 {
public:
    UnkStruct_020fcf18(s32 a);
    ~UnkStruct_020fcf18();
    void func_ov005_020fcea0(s32 a);

    /* 00 */ UnkStruct_020b7ac8 mUnk_00;
    /* 10 */ UnkStruct_020fca30 *mUnk_10;
    /* 14 */ UnkStruct_020fca30 *mUnk_14;
    /* 18 */ UnkStruct_020fca30 *mUnk_18;
    /* 1c */ void *mUnk_1c;
    /* 20 */ s8 mUnk_20;
    /* 21 */ s8 mUnk_21;
    /* 22 */ s8 mUnk_22;
    /* 23 */ u8 mUnk_23;
    /* 24 */ u8 mUnk_24;
    /* 25 */ u8 mUnk_25;
    /* 26 */ u8 pad_26[0x2];
};

class UnkStruct_020faa88 : public UnkStruct_02071058 {
public:
    UnkStruct_020faa88(const Unk020737c8D &a);
    virtual ~UnkStruct_020faa88();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(Unk020700dc *a);
    virtual s32 func_v9();
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();

    s32 func_ov005_020fa66c(s32 a, s32 b);
    void func_ov005_020fa6fc();

    /* 0042 */ u8 pad_0042[0x1002];
    /* 1044 */ void *mUnk_1044;
    /* 1048 */ void *mUnk_1048;
    /* 104c */ Unk0202c330 mUnk_104c;
    /* 1074 */ Unk0202c330 mUnk_1074;
    /* 109c */ UnkStruct_0209a610 *mUnk_109c;
    /* 10a0 */ UnkStruct_0208eebc mUnk_10a0;
    /* 1110 */ UnkStruct_020faa88B mUnk_1110;
    /* 1158 */ u8 pad_1158[0x18];
    /* 1170 */ UnkStruct_020fd4a8 *mUnk_1170;
    /* 1174 */ s32 mUnk_1174;
    /* 1178 */ u8 mUnk_1178;
};

class UnkStruct_020fb264 : public UnkStruct_02071058 {
public:
    UnkStruct_020fb264(const Unk020737c8D &a);
    virtual ~UnkStruct_020fb264();
    virtual s32 func_v2();
    virtual void func_v3();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(Unk020700dc *a);
    virtual s32 func_v9();
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();

    void func_ov005_020fadd4(s32 a);

    /* 0042 */ u8 pad_0042[0x1002];
    /* 1044 */ void *mUnk_1044;
    /* 1048 */ void *mUnk_1048;
    /* 104c */ Unk0202c330 mUnk_104c;
    /* 1074 */ Unk0202c330 mUnk_1074;
    /* 109c */ UnkStruct_0209a610 *mUnk_109c;
    /* 10a0 */ UnkStruct_020fcf18 mUnk_10a0;
    /* 10c8 */ UnkStruct_020faa88B mUnk_10c8;
    /* 1110 */ u8 pad_1110[0x18];
    /* 1128 */ UnkStruct_020fd230 *mUnk_1128;
    /* 112c */ s16 mUnk_112c;
    /* 112e */ u16 mUnk_112e[16];
    /* 114e */ u8 mUnk_114e;
    /* 114f */ u8 mUnk_114f;
};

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

class UnkStruct_020fc9cc : public Unk02007354 {
public:
    virtual ~UnkStruct_020fc9cc();
};

class UnkStruct_020fd1fc : public Unk02007048 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    UnkStruct_020fd1fc(Unk02007048B *a);
    virtual ~UnkStruct_020fd1fc();
};

class UnkStruct_020fd230 : public Unk02007048 {
public:
    UnkStruct_020fd230(u8 a);
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    virtual ~UnkStruct_020fd230();

    /* 2b0 */ void *mUnk_2b0;
    /* 2b4 */ UnkStruct_020fd1fc *mUnk_2b4;
    /* 2b8 */ UnkStruct_020b7ac8 mUnk_2b8;
    /* 2c8 */ s32 mUnk_2c8;
    /* 2cc */ s8 mUnk_2cc;
    /* 2cd */ u8 mUnk_2cd;
    /* 2ce */ u8 pad_2ce[0x2];
    /* 2d0 */ Unk02007048B *mUnk_2d0[4];
};

class UnkStruct_020fd4a8 : public Unk02007048 {
public:
    UnkStruct_020fd4a8(u8 a);
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    virtual ~UnkStruct_020fd4a8();

    /* 2b0 */ void *mUnk_2b0;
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

class UnkStruct_020fa3a0 : public UnkStruct_020fba4c {
public:
    UnkStruct_020fa3a0(const Unk020737c8D &a) : UnkStruct_020fba4c(a), mUnk_1640(120), mUnk_1644(0) {}
    virtual ~UnkStruct_020fa3a0();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(Unk020700dc *a);
    virtual s32 func_v9();
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();
    virtual s32 func_v26();

    /* 1640 */ s32 mUnk_1640;
    /* 1644 */ u8 mUnk_1644;
};

class UnkStruct_020fa4b0 : public UnkStruct_020fba4c {
public:
    UnkStruct_020fa4b0(const Unk020737c8D &a);
    virtual ~UnkStruct_020fa4b0();
    virtual void func_v4();
    virtual s32 func_v5();
    virtual s32 func_v6();
    virtual s32 func_v7();
    virtual s32 func_v8(Unk020700dc *a);
    virtual s32 func_v9();
    virtual void func_v10();
    virtual void func_v11();
    virtual void func_v12();
    virtual void func_v13();
    virtual void func_v14();
    virtual void func_v15();
    virtual void func_v16();
    virtual void func_v17();
    virtual s32 func_v18();
    virtual s32 func_v19();
    virtual void func_v20();
    virtual void func_v21();
    virtual void func_v22();
    virtual void func_v23();
    virtual void func_v24();
    virtual void func_v25();
    virtual s32 func_v26();

    /* 1640 */ void *mUnk_1640;
    /* 1644 */ Unk020295fc *mUnk_1644;
    /* 1648 */ UnkStruct_020b7ac8 mUnk_1648;
    /* 1658 */ s32 mUnk_1658;
    /* 165c */ s32 mUnk_165c;
    /* 1660 */ u8 mUnk_1660;
};

class UnkStruct_020fc698 : public UnkStruct_0201f360 {
public:
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    UnkStruct_020fc698();
    virtual ~UnkStruct_020fc698();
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
