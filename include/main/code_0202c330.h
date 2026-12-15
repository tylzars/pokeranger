#pragma once

#include "types.h"
#include "main/unk_types.h"

struct Unk0202c330 {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ Unk0202c330 *mUnk_20;
    /* 0x24 */ Unk0202c330 *mUnk_24;
};

void func_0202c330(Unk0202c330 *a, Unk0202c330 **b);
u8 *func_0202c35c();
