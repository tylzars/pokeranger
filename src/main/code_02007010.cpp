#include "main/code_02007010.h"

#pragma thumb off

void SetBillboardPosition(void *self, Vec3 *position) {
    Unk02007010 *billboard = (Unk02007010 *) self;
    billboard->mBillboardPos.x = position->x;
    billboard->mBillboardPos.y = position->y;
    billboard->mBillboardPos.z = position->z;
}

void ResetBillboardColors(Unk02007010 *billboard) {
    billboard->mColor = 0x7fff;
    ResetPaletteBlend(&billboard->mPaletteBlend);
}
