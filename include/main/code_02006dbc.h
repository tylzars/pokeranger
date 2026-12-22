#pragma once

#include "types.h"

struct Unk02006dbc {
    virtual void vfunc_00();
    /* 04 */ u8 pad_04[0x7e];
    /* 82 */ s16 mUnk_82;
    /* 84 */ u16 mUnk_84;
    /* 86 */ u8 pad_86[0x12];
    /* 98 */ u8 mUnk_98;
    /* 99 */ u8 pad_99;
    /* 9a */ u16 mUnk_9a;
    /* 9c */ u16 mUnk_9c;
};

// Returns a billboard's slot to the pool and destroys the billboard.
void func_02006dbc(u32 *usedBits, Unk02006dbc *billboard);
