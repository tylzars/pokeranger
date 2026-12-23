#pragma once

#include "types.h"
#include "Sprite/obj.h"

void QueueSubObjPalette(Obj *obj, void *data, u16 size);
void QueueMainObjPalette(Obj *obj, void *data, u16 size);
void QueueSubObjChars(Obj *obj, void *data, u32 size);
void QueueMainObjChars(Obj *obj, void *data, u32 size);
