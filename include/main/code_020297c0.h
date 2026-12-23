#pragma once

#include "types.h"

struct Obj;

void SetSubObjDesc(Obj *obj, u8 *desc, u32 paletteCount, s32 upload);
void SetMainObjDesc(Obj *obj, u8 *desc, u32 paletteCount, s32 upload);
