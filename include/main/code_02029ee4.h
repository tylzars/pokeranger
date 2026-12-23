#pragma once

#include "types.h"
#include "main/code_020295fc.h"

void SetObjPriority(Obj *obj, s32 priority);
s32 GetObjY(Obj *obj);
void SetObjPositionVec(Obj *obj, Vec3 *pos);
void SetObjReverseParts(Obj *obj, s32 reverse);
void SetObjAnimPaused(Obj *obj, s32 paused);
s32 GetObjX(Obj *obj);
void SetObjPosition(Obj *obj, int posX, int posY);
