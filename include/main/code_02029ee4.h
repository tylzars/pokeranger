#pragma once

#include "types.h"
#include "main/code_020295fc.h"

void func_02029ee4(Obj *obj, s32 value);
s32 GetObjY(Obj *obj);
void SetObjPositionVec(Obj *obj, Vec3 *pos);
void SetObjReverseParts(Obj *obj, s32 reverse);
void SetObjAnimPaused(Obj *obj, s32 paused);
s32 GetObjX(void *self);
void SetObjPosition(void *self, int posX, int posY);
