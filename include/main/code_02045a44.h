#pragma once

#include "types.h"

struct Unk02045a44B {
    virtual void vfunc_0();
    virtual void vfunc_1();
    virtual void vfunc_2(void *a);

    /* 04 */ Unk02045a44B *mNext;
    /* 08 */ Unk02045a44B *mPrev;
    /* 0c */ u8 mFlags;
};

struct Unk02045a44A {
    /* 00 */ u8 pad_00[4];
    /* 04 */ Unk02045a44B *mHead;
};

void UnlinkTPTarget(Unk02045a44A *list, Unk02045a44B *node);
void LinkTPTarget(Unk02045a44A *list, Unk02045a44B *node);
