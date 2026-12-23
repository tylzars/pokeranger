#include "main/code_02029ee4.h"

#pragma thumb off

void SetObjAnimPaused(Obj *obj, s32 paused) {
    if (paused != 0) {
        obj->mFlags |= OBJ_FLAG_ANIM_PAUSED;
    } else {
        obj->mFlags &= ~OBJ_FLAG_ANIM_PAUSED;
    }
}

void SetObjReverseParts(Obj *obj, s32 reverse) {
    if (reverse != 0) {
        obj->mFlags |= OBJ_FLAG_REVERSE_PARTS;
    } else {
        obj->mFlags &= ~OBJ_FLAG_REVERSE_PARTS;
    }
}

void SetObjPosition(void *self, int posX, int posY) {
    Obj *obj = (Obj *) self;
    obj->mX = posX;
    obj->mY = posY;
}

void SetObjPositionVec(Obj *obj, Vec3 *pos) {
    obj->mX = pos->x;
    obj->mY = pos->y;
}

s32 GetObjX(void *self) {
    return ((Obj *) self)->mX;
}

s32 GetObjY(Obj *obj) {
    return obj->mY;
}

void func_02029ee4(Obj *obj, s32 value) {
    obj->mUnk_2c = value;
}
