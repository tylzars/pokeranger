#pragma once

#include "types.h"
#include "Sprite/billboard_anim_restart.h"
#include "Graphics/palette_blend.h"
#include "Graphics/color_fade_class.h"
#include "Character/character_mgr.h"

void QueueBillboardCellLoad(Billboard *billboard, u32 cell);
void AdvanceBillboardAnim(Billboard *billboard);
BOOL BlendBillboardPalette(PaletteBlend *palette, ObjDescEntry *data);
BOOL AdvanceColorFade(ColorFade *fade);
Vec3 ComputeCharacterNextPos(Player *character);
void DrawCharacterShadow(Player *character);
