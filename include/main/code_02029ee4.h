#pragma once

#include "types.h"
#include "main/code_020295fc.h"

void SetObjPriority(Obj *obj, s32 priority);
s32 GetObjY(Obj *obj);
void SetObjPositionVec(Obj *obj, Vec3 *pos);
void SetObjReverseParts(Obj *obj, BOOL reverse);
void SetObjAnimPaused(Obj *obj, BOOL paused);
s32 GetObjX(Obj *obj);
void SetObjPosition(Obj *obj, s32 posX, s32 posY);
