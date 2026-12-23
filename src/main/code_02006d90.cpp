#include "main/code_02006d90.h"
#include "main/code_020b62ac.h"
#include "main/code_02007048.h"

#pragma thumb on

inline Vec3 *Billboard::vfunc_08() {
    return &mBillboardPos;
}

static Vec3 *GetBillboardVec(Billboard *billboard) {
    return billboard->vfunc_08();
}

#pragma thumb off
