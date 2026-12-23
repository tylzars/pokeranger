#include "main/code_020651f8.h"

#pragma thumb off

void InitCollisionShape(CollisionShape *shape) {
    shape->mExtent = 0x1000;
    shape->mHoleExtent = 0;
    shape->mScale = 0x1000;
    shape->mScaledExtent = 0x1000;
    shape->mScaledHoleExtent = 0;
    shape->mPosZ = 0;
    shape->mPosY = shape->mPosZ;
    shape->mPosX = shape->mPosY;
    shape->mVelocityX = shape->mPosX;
    shape->mVelocityY = shape->mPosY;
    shape->mVelocityZ = shape->mPosZ;
}
