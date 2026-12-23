#pragma once

#include "types.h"

struct Obj;

void SetSubObjDesc(Obj *obj, u8 *desc, u32 paletteCount, BOOL upload);
void SetMainObjDesc(Obj *obj, u8 *desc, u32 paletteCount, BOOL upload);
