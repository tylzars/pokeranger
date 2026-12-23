#pragma once

#include "types.h"
#include "main/code_020a9b4c.h"
#include "ov008/code_020fbe64.h"
#include "main/code_0201f150.h"
#include "main/code_020b20b0.h"

class ModeStaffroll;

void func_ov008_020fa3a0();

struct Unk020fa8b0A {
    void func_ov008_020fa8b0(s16 b, s16 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k, u32 l);
    /* 00 */ u32 mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ s16 mUnk_06;
};

struct Unk020fa8b0B {
    s32 func_ov008_020fa9c0();
    s32 func_ov008_020fa9d0();
    Unk020fa8b0B(s32 a, s32 b, u16 c, u8 d) {
        mUnk_00 = a;
        mUnk_04 = b;
        mUnk_08 = 0;
        mUnk_0c = 0;
        mUnk_10 = 0;
        mUnk_14 = 0;
        mUnk_18 = 0;
        mUnk_1c = 0;
        mUnk_20 = c;
        mUnk_22 = d;
    }
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ u16 mUnk_20;
    /* 22 */ u8 mUnk_22;
};

struct Unk020fc4f4B {
    /* 00 */ Unk020fc4f4A mUnk_00;
    /* 0c */ Unk020fc4f4A mUnk_0c;
    /* 18 */ Unk020fc4f4A mUnk_18;
};

class ModeStaffroll : public Mode {
public:
    ModeStaffroll();
    virtual ~ModeStaffroll();
    virtual FactoryBase *func_v118();
    virtual void func_v119();

    /* 34 */ Unk020fa8b0B *mUnk_34;
    /* 38 */ u32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ u32 mUnk_40;
    /* 44 */ void *mUnk_44;
    /* 48 */ Unk020a9b4cA mUnk_48;
    /* 54 */ Unk020fa8b0A *mUnk_54;
    /* 58 */ Unk020fa8b0A *mUnk_58;
};

struct Unk020fb0c0A {
    /* 00 */ void *mUnk_00;
};

struct Unk020fb0c0B {
    Unk020fb0c0B(void *a) : mUnk_00(a) {}
    ~Unk020fb0c0B() {
        if (mUnk_00 != 0) {
            ::operator delete(mUnk_00);
        }
    }
    Unk020fb0c0A func_release() {
        void *p = mUnk_00;
        mUnk_00 = 0;
        Unk020fb0c0A r;
        r.mUnk_00 = p;
        return r;
    }

    /* 00 */ void *mUnk_00;
};

struct Unk020fc4f4G {
    /* 00 */ u8 mUnk_00;
};
