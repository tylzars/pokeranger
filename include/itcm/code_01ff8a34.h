#pragma once

#include "types.h"
#include "main/code_02007048.h"
#include "main/code_02007558.h"
#include "main/code_020075cc.h"
#include "main/code_02003260.h"

void QueueBillboardCellLoad(Billboard *billboard, u32 cell);
void AdvanceBillboardAnim(Billboard *billboard);
BOOL BlendBillboardPalette(PaletteBlendBuffer *palette, ObjDescEntry *data);
BOOL AdvanceColorFade(ColorFade *fade);
Vec3 ComputeCharacterNextPos(Player *character);
void DrawCharacterShadow(Player *character);
