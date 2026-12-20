#pragma once

#include "types.h"

struct Unk0209b118;
struct Unk020f475c;

class Unk02002708B {
public:
    virtual void vfunc_0();
};

struct Unk02002708 {
    /* 0x000 */ u8 pad_000[0x468];
    /* 0x468 */ Unk02002708B *mUnk_468;
    /* 0x46c */ u8 pad_46c[0x8];
    /* 0x474 */ Unk0209b118 *mUnk_474;
};

void func_02002708(void *a, Unk02002708 *b);

extern Unk020f475c *data_020f475c;
