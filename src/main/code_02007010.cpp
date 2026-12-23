#include "main/code_02007010.h"

#pragma thumb off

void SetBillboardPosition(Billboard &billboard, const Vec3 &position) {
    billboard.mBillboardPos.x = position.x;
    billboard.mBillboardPos.y = position.y;
    billboard.mBillboardPos.z = position.z;
}

void ResetBillboardColors(Billboard *billboard) {
    billboard->mColor = 0x7fff;
    ResetPaletteBlend(&billboard->mPaletteBlend);
}
