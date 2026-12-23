#pragma once

#include "types.h"
#include "main/code_020b090c.h"

struct ItemTable;

extern ItemTable *data_020f4fc8;

typedef struct Unk020f4fc8C {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ u16 mUnk_04;
    /* 06 */ u8 pad_06[0x2];
} Unk020f4fc8C;

ItemTable *func_020b0820(ItemTable *a);
ItemTable *func_020b0838(ItemTable *a);
