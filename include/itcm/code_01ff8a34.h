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
void AdvanceBillboardAnim(Billboard *billboard);
void DrawZSortList(Unk01ff8bbc *camera);
BOOL BlendBillboardPalette(PaletteBlendBuffer *palette, Unk02007048B *data);
s32 AdvanceColorFade(ColorFade *fade);
Vec3 ComputeCharacterNextPos(Unk02003260A *character);
void DrawCharacterShadow(Unk02003260A *character);
