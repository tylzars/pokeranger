#pragma once

#include "types.h"

struct Unk020b5214B;

struct Bg {
    Bg(u16 b);
    virtual ~Bg();
    virtual void func_v2();
    virtual void func_v3();

    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ Unk020b5214B **mUnk_08;
    /* 0x0c */ Unk020b5214B **mUnk_0c;
    /* 0x10 */ void *mUnk_10;
    /* 0x14 */ u16 mUnk_14;
    /* 0x16 */ u8 pad_16[2];
    /* 0x18 */ u16 mUnk_18;
    /* 0x1a */ u16 mUnk_1a;
    /* 0x1c */ u16 mUnk_1c;
    /* 0x1e */ u8 pad_1e[2];
    /* 0x20 */ Bg *mUnk_20;
    /* 0x24 */ Bg *mUnk_24;
};

void func_0202c330(Bg *a, Bg **b);
Bg **func_0202c35c(Bg *a);
