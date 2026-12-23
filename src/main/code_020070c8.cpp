#include "main/code_020070c8.h"
#include "main/code_0200710c.h"

#pragma thumb off

void SetBillboardDataAndRestart(Billboard *billboard, ObjDescEntry *data) {
    SetBillboardData(billboard, data);
    billboard->mAnim.ResetPlayback();
    billboard->mOffsetVelocityZ = 0;
    billboard->mOffsetVelocityY = billboard->mOffsetVelocityZ;
    billboard->mOffsetVelocityX = billboard->mOffsetVelocityY;
    billboard->mOffsetAccelerationZ = 0;
    billboard->mOffsetAccelerationY = billboard->mOffsetAccelerationZ;
    billboard->mOffsetAccelerationX = billboard->mOffsetAccelerationY;
}
