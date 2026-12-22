#pragma once

#include "types.h"
#include "main/code_020b20b0.h"

struct UnkStruct_020e89dc;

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

extern UnkStruct_020e89dc data_ov008_020fcfac[];
extern char data_ov008_020fd1b4[];
extern char data_ov008_020fd1d4[];
extern char data_ov008_020fd1f4[];
extern char data_ov008_020fd210[];
extern char data_ov008_020fd21c[];

struct Unk020fc4f4G {
    /* 00 */ u8 mUnk_00;
};
