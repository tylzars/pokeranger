#include "main/code_020651f8.h"

#pragma thumb off

void InitCollisionShape(CollisionShape *shape) {
    shape->mExtent = 0x1000;
    shape->mHoleExtent = 0;
    shape->mScale = 0x1000;
    shape->mScaledExtent = 0x1000;
    shape->mScaledHoleExtent = 0;
    shape->mPos.z = 0;
    shape->mPos.y = shape->mPos.z;
    shape->mPos.x = shape->mPos.y;
    shape->mVelocity.x = shape->mPos.x;
    shape->mVelocity.y = shape->mPos.y;
    shape->mVelocity.z = shape->mPos.z;
}
