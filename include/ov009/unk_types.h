#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_0208eebc.h"
#include "main/code_02097160.h"
#include "main/code_02097f74.h"
#include "main/code_02098a8c.h"
#include "main/code_0209abc0.h"
#include "main/code_02099b40.h"
#include "main/code_0208eb20.h"
#include "main/code_020b20b0.h"

struct Unk020fb044B {
    /* 00 */ u32 pad_00[0x983];
};

struct Unk020fb044C {
    /* 00 */ u32 pad_00[0xc35];
};

struct Unk020fa3a0 {
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    void func_reset(UnkStruct_0209a610 *a) {
        UnkStruct_0209a610 *b = a;
        UnkStruct_0209a610 *o = mUnk_00;
        if (o != a) {
            if (o != 0) {
                o->~UnkStruct_0209a610();
                func_020b20cc(o);
            }
            mUnk_00 = b;
        }
    }
    ~Unk020fa3a0() {
        func_02098ab4((Unk02098a8c *) data_020f4754, (Unk02098a8cB *) mUnk_00);
        UnkStruct_0209a610 *p = mUnk_00;
        if (p != 0) {
            p->~UnkStruct_0209a610();
            func_020b20cc(p);
        }
    }

    /* 00 */ UnkStruct_0209a610 *mUnk_00;
};

struct Unk020fa3a0D {
    Unk020fa3a0D(UnkStruct_0209a610 *a) : mUnk_00(a) {}
    ~Unk020fa3a0D() {
        UnkStruct_0209a610 *p = mUnk_00;
        if (p != 0) {
            p->~UnkStruct_0209a610();
            func_020b20cc(p);
        }
    }
    UnkStruct_0209a610 *func_release() {
        UnkStruct_0209a610 *r = mUnk_00;
        mUnk_00 = 0;
        return r;
    }

    /* 00 */ UnkStruct_0209a610 *mUnk_00;
};

struct Unk020fa3a0B {
    Unk020fa3a0B(s32 a) {
        Unk020fa3a0 *h = new Unk020fa3a0;
        if (h != 0) {
            h->mUnk_00 = 0;
            Unk020fa3a0D t(func_0209ac38(1, a, 0, 0, 0, 0));
            h->func_reset(t.func_release());
            func_02099b40(h->mUnk_00, 1);
            *(vu32 *) 0x04000000 = (*(vu32 *) 0x04000000 & 0xffffe0ff) | 0x1300;
            h->mUnk_00->mUnk_4d &= ~8;
        }
        mUnk_00 = h;
    }
    ~Unk020fa3a0B() {
        delete mUnk_00;
    }

    /* 00 */ Unk020fa3a0 *mUnk_00;
};

class UnkStruct_020fb920 {
public:
    virtual ~UnkStruct_020fb920() {}
    virtual s32 func_v2();
};

class UnkStruct_020fae84 {
public:
    UnkStruct_020fae84() : mUnk_00(0), mUnk_04(0, 9) {}
    ~UnkStruct_020fae84() {}
    s32 func_ov009_020fae84();

    /* 00 */ u8 mUnk_00;
    /* 04 */ UnkStruct_0208eebc mUnk_04;
    /* 74 */ UnkStruct_020b7ac8 mUnk_74;
};

class UnkStruct_020fb628 : public UnkStruct_020fb920 {
public:
    UnkStruct_020fb628(s32 a);
    virtual ~UnkStruct_020fb628();
    virtual s32 func_v2();

    /* 04 */ u32 mUnk_04;
    /* 08 */ Unk020fa3a0B mUnk_08;
    /* 0c */ UnkStruct_020fae84 mUnk_0c;
};

class UnkStruct_020fb864 : public UnkStruct_020fb628 {
public:
    virtual ~UnkStruct_020fb864();
};

class UnkStruct_020fb894 : public UnkStruct_020fb628 {
public:
    virtual ~UnkStruct_020fb894();
};

class UnkStruct_020fb8c4 : public UnkStruct_020fb628 {
public:
    virtual ~UnkStruct_020fb8c4();
};

class UnkStruct_020fb614 : public UnkStruct_020fb920 {
public:
    virtual ~UnkStruct_020fb614();
    virtual s32 func_v2();

    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ u32 mUnk_08;
    /* 0c */ Unk020fa3a0 mUnk_0c;
    /* 10 */ void *mUnk_10;
};

class UnkStruct_020fb83c : public UnkStruct_020fb920 {
public:
    virtual ~UnkStruct_020fb83c();
    virtual s32 func_v2();

    /* 04 */ u32 mUnk_04;
    /* 08 */ Unk020fa3a0 mUnk_08;
};

class UnkStruct_020fb8f4 : public UnkStruct_020fb920 {
public:
    virtual ~UnkStruct_020fb8f4();
    virtual s32 func_v2();

    /* 04 */ u8 pad_04[0x4];
    /* 08 */ Unk020fa3a0B mUnk_08;
};

class UnkStruct_020fb130 : public UnkStruct_0201f360 {
public:
    UnkStruct_020fb130();
    virtual ~UnkStruct_020fb130();
};

class UnkStruct_020faf60 : public UnkStruct_020fb130 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    UnkStruct_020faf60();
    virtual ~UnkStruct_020faf60();
    virtual UnkStruct_0201e8d0B * func_v118();
    virtual void func_v119();

    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ void *mUnk_3c;
    /* 40 */ u8 pad_40[0x4];
    /* 44 */ Unk020f4fd0 mUnk_44;
    /* 48 */ UnkStruct_02097f74 mUnk_48;
    /* 78 */ Unk020f4754 mUnk_78;
    /* e4 */ s32 mUnk_e4;
};
