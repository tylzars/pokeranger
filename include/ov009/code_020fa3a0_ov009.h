#pragma once

#include "types.h"
#include "main/code_02098a8c.h"
#include "main/code_0208eebc.h"
#include "main/code_02099b40.h"
#include "main/code_0209abc0.h"
#include "main/code_02006e80.h"
#include "main/code_0209a708.h"
#include "main/code_02085d20.h"
#include "main/code_02003260.h"

void func_ov009_020fa4fc();

struct Unk020fa3a0 {
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    Unk020fa3a0() {}
    Unk020fa3a0(s32 a);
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
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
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

class UnkStruct_020fb614 : public UnkStruct_020fb920 {
public:
    UnkStruct_020fb614(void *a);
    virtual ~UnkStruct_020fb614();
    virtual s32 func_v2();

    /* 04 */ u8 mUnk_04;
    /* 05 */ u8 mUnk_05;
    /* 06 */ u8 pad_06[0x2];
    /* 08 */ u32 mUnk_08;
    /* 0c */ Unk020fa3a0 mUnk_0c;
    /* 10 */ void *mUnk_10;
};
