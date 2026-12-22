#pragma once

#include "types.h"
#include "main/code_020295fc.h"

struct Unk02029ab4 {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ Unk020295fcH *mUnk_20;
    /* 0x24 */ Unk020295fcB *mUnk_24;
    /* 0x28 */ u16 mUnk_28;
};

void func_02029ab4(Unk02029ab4 *obj, void *data, u32 size);
void func_02029b14(Unk02029ab4 *obj, void *data, u32 size);
void func_02029b74(Unk02029ab4 *obj, void *data, u32 size);
void func_02029be8(Unk02029ab4 *obj, void *data, u32 size);
