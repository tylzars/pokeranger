#include "main/code_02007048.h"

#pragma thumb off

void RestartBillboardAnim(Billboard *billboard) {
    billboard->mAnim.Rewind();
    billboard->mOffsetVelocityX = billboard->mOffsetVelocityY = billboard->mOffsetVelocityZ = 0;
    billboard->mOffsetAccelerationX = billboard->mOffsetAccelerationY = billboard->mOffsetAccelerationZ = 0;
}

void ResetBillboardAnim(Billboard *billboard) {
    billboard->mAnim.ResetToDefaults();
    billboard->mOffsetVelocityX = billboard->mOffsetVelocityY = billboard->mOffsetVelocityZ = 0;
    billboard->mOffsetAccelerationX = billboard->mOffsetAccelerationY = billboard->mOffsetAccelerationZ = 0;
}
