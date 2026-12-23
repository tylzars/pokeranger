#include "main/code_02029ee4.h"

#pragma thumb off

void SetObjAnimPaused(Obj *obj, BOOL paused) {
    if (paused != 0) {
        obj->mFlags |= OBJ_FLAG_ANIM_PAUSED;
    } else {
        obj->mFlags &= ~OBJ_FLAG_ANIM_PAUSED;
    }
}

void SetObjReverseParts(Obj *obj, BOOL reverse) {
    if (reverse != 0) {
        obj->mFlags |= OBJ_FLAG_REVERSE_PARTS;
    } else {
        obj->mFlags &= ~OBJ_FLAG_REVERSE_PARTS;
    }
}

void SetObjPosition(Obj *obj, int posX, int posY) {
    obj->mX = posX;
    obj->mY = posY;
}

void SetObjPositionVec(Obj *obj, Vec3 *pos) {
    obj->mX = pos->x;
    obj->mY = pos->y;
}

s32 GetObjX(Obj *obj) {
    return obj->mX;
}

s32 GetObjY(Obj *obj) {
    return obj->mY;
}

// Sets the hardware priority the object is drawn with.
void SetObjPriority(Obj *obj, s32 priority) {
    obj->mPriority = priority;
}
