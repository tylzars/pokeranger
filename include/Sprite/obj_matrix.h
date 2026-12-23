#pragma once

#include "types.h"
#include "Sprite/obj_base.h"

void FreeObjMatrix(Obj *obj);
void SetObjMatrix(Obj *obj, s32 *values);

typedef struct ObjMatrix {
    /* 0x00 */ ObjEntry mEntries[4];
} ObjMatrix;
