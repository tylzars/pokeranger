#include "main/code_020296f4.h"
#include "main/code_01ff8000.h"
#include "itcm/code_01ffa148.h"

#pragma thumb off

void func_0202971c(Obj *obj) {
    if ((obj->mUnk_28 & 8) == 0) {
        if ((obj->mUnk_28 & 0x1000) != 0) {
            AdvanceAnim(&obj->mUnk_34, (Unk02007048B *) obj->mUnk_1c, &obj->mVelocityX, &obj->mAccelerationX, 1);
        } else {
            AdvanceAnim(&obj->mUnk_34, (Unk02007048B *) obj->mUnk_1c, &obj->mVelocityX, &obj->mAccelerationX, 0);
        }
        if ((obj->mUnk_28 & 0x40) != 0) {
            u8 cell = obj->mUnk_34.mCellIndex;
            if ((obj->mUnk_28 & 0x80) != 0 || obj->mUploadedCellIndex != cell) {
                func_01ffaf24(obj, cell);
                obj->mUploadedCellIndex = cell;
            }
        }
        obj->mUnk_28 &= ~0x80;
    }
}

void Obj::vfunc_10() {
    if ((mUnk_28 & 0x40) != 0) {
        func_01ffabfc(this);
    } else {
        func_01ffa804(this);
    }
}
