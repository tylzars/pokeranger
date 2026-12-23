#include "main/code_02029eb4.h"

#pragma thumb off

void RewindObjAnim(Obj *obj) {
    obj->mAnim.Rewind();
    obj->mVelocityX = obj->mVelocityY = 0;
    obj->mAccelerationX = obj->mAccelerationY = 0;
}
