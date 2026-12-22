#pragma once

#include "types.h"

struct Unk02003260A;
struct Unk020067acC;

class Control {
public:
    virtual ~Control();
    virtual void func_v2(Unk02003260A *a) = 0;
    virtual s32 func_v3() = 0;
    virtual s32 func_v4() = 0;
    virtual s32 func_v5();
    virtual u8 func_v6();
    virtual s32 func_v7();
    virtual void func_v8(Unk020067acC *a);
    virtual void func_v9(Unk020067acC *a);
    Control() {
        mUnk_04 = 1;
    }

    /* 04 */ u8 mUnk_04;
};

struct Unk0209b118;
struct Unk020f475c;

class Control;

struct Unk02002708 {
    /* 0x000 */ u8 pad_000[0x468];
    /* 0x468 */ Control *mUnk_468;
    /* 0x46c */ u8 pad_46c[0x8];
    /* 0x474 */ Unk0209b118 *mUnk_474;
};

void func_02002708(void *a, Unk02002708 *b);

extern Unk020f475c *data_020f475c;
