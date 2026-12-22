#include "main/code_0200710c.h"
#include "main/code_020b5bec.h"

#pragma thumb off

void SetBillboardData(Billboard *billboard, Unk02007048B *data) {
    billboard->mUnk_30 = data;
    billboard->mUnk_34 = billboard->mUnk_30->mUnk_08->mUnk_00;
    billboard->mUnk_38 = billboard->mUnk_30->mUnk_04->mUnk_00;
    billboard->mUnk_84 |= 0x40;
    billboard->mUnk_84 &= ~0x80;
    if ((billboard->mUnk_84 & 0x10) == 0) {
        Unk02007048C *texture = billboard->mUnk_30->mUnk_08;
        func_020b5fcc(&billboard->mUnk_3c, 3, billboard->mUnk_34->mUnk_00, texture->mUnk_04, texture->mUnk_00, 0);
    }
    func_020b5f7c(&billboard->mUnk_3c, billboard->mUnk_30->mUnk_0c->mUnk_00, billboard->mUnk_30->mUnk_0c->mUnk_04);
}
