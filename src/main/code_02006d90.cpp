#include "main/code_02006d90.h"
#include "main/code_020b62ac.h"
#include "main/code_02007048.h"

#pragma thumb on

inline Vec3 *Billboard::GetPosition() {
    return &mBillboardPos;
}

static Vec3 *GetBillboardVec(Billboard *billboard) {
    return billboard->GetPosition();
}

#pragma thumb off
