#pragma once

#include "types.h"

struct Obj;

void SetSubObjDesc(Obj *obj, s32 desc, u32 paletteCount, s32 upload);
void SetMainObjDesc(Obj *obj, s32 desc, u32 paletteCount, s32 upload);
