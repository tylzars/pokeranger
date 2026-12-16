#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_0209b118.h"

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
