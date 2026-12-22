#pragma once

#include "types.h"
#include "main/code_0208fbf8.h"
#include "main/code_020295fc.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"
#include "main/code_02096248.h"

class TouchShadowObj : public Obj {
public:
    TouchShadowObj(UnkStruct_0208fffc &a) : Obj(a) {
        mUnk_4c = 0;
        mUnk_50 = 2;
        mUnk_52 = 2;
        mUnk_4c = &a;
    }
    virtual ~TouchShadowObj();
    virtual void vfunc_08();

    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    /* 4c */ UnkStruct_0208fffc *mUnk_4c;
    /* 50 */ s16 mUnk_50;
    /* 52 */ s16 mUnk_52;
};

class Unk0208f8c8E {
public:
    Unk0208f8c8E() {
        mUnk_00 = data_020f1864->mUnk_00;
        mUnk_04 = 1;
    }
    ~Unk0208f8c8E() {
        mUnk_00->mUnk_21 = mUnk_04;
    }

    /* 0x00 */ UnkStruct_020b2690 *mUnk_00;
    /* 0x04 */ u8 mUnk_04;
};

extern u8 data_020ea9a4[];
extern u8 data_020ea9a5[];
extern char data_020ead1c[];
