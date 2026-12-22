#pragma once

#include "types.h"
#include "main/code_02007048.h"
#include "main/code_02007558.h"
#include "main/code_020075cc.h"
#include "main/code_02003260.h"

struct Unk01ff8a34B {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u8 pad_02[0xa];
};

struct Unk01ff8bbc {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ u32 mUnk_44;
};

struct PaletteBlendBuffer : Unk02007558 {
    /* 0x12 */ u8 pad_12[0x2];
    /* 0x14 */ u16 mColors[1];
};

void QueueBillboardCellLoad(Billboard *billboard, u32 cell);
void func_01ff8b04(Billboard *billboard);
void DrawZSortList(Unk01ff8bbc *camera);
BOOL BlendBillboardPalette(PaletteBlendBuffer *palette, Unk02007048B *data);
s32 func_01ff90a0(Unk020075cc *fade);
Vec3 func_01ff91f0(Unk02003260A *character);
void func_01ff9620(Unk02003260A *character);
