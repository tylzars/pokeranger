#include "main/code_02007010.h"

#pragma thumb off

void SetBillboardPosition(void *self, Vec3 *position) {
    Unk02007010 *billboard = (Unk02007010 *) self;
    billboard->mUnk_4c.x = position->x;
    billboard->mUnk_4c.y = position->y;
    billboard->mUnk_4c.z = position->z;
}

void ResetBillboardColors(Unk02007010 *billboard) {
    billboard->mUnk_88 = 0x7fff;
    ResetPaletteBlend(&billboard->mUnk_8c);
}
