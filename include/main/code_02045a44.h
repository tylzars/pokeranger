#pragma once

#include "types.h"

struct Unk02045a44B {
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2(void *a);

    /* 04 */ Unk02045a44B *mUnk_04;
    /* 08 */ Unk02045a44B *mUnk_08;
    /* 0c */ u8 mUnk_0c;
};

struct Unk02045a44A {
    /* 00 */ u8 pad_00[4];
    /* 04 */ Unk02045a44B *mUnk_04;
};

void func_02045a44(Unk02045a44A *a, Unk02045a44B *b);
void func_02045a78(Unk02045a44A *a, Unk02045a44B *b);
