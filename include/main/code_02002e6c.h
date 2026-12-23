#pragma once

#include "types.h"
#include "main/code_02002708.h"
#include "main/code_02003260.h"

struct Unk02002e6cB {
    /* 0x000 */ u8 pad_000[0x418];
    /* 0x418 */ u32 mUnk_418;
    /* 0x41c */ u8 pad_41c[0x48];
    /* 0x464 */ Control *mUnk_464;
};

void RemoveActionControl(void *mgr, Unk02003260A *character);
