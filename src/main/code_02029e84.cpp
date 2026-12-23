#include "main/code_02029e84.h"

#pragma thumb off

void ResetObjAnim(Obj *obj) {
    obj->mAnim.ResetToDefaults();
    obj->mVelocityY = 0;
    obj->mVelocityX = obj->mVelocityY;
    obj->mAccelerationY = 0;
    obj->mAccelerationX = obj->mAccelerationY;
}
