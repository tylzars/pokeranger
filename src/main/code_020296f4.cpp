#include "main/code_020296f4.h"
#include "main/code_01ff8000.h"
#include "itcm/code_01ffa148.h"

#pragma thumb off

void AdvanceObjAnim(Obj *obj) {
    if ((obj->mFlags & OBJ_FLAG_ANIM_PAUSED) == 0) {
        if ((obj->mFlags & OBJ_FLAG_ANIM_ONCE) != 0) {
            AdvanceAnim(&obj->mAnim, (Unk02007048B *) obj->mDesc, &obj->mVelocityX, &obj->mAccelerationX, 1);
        } else {
            AdvanceAnim(&obj->mAnim, (Unk02007048B *) obj->mDesc, &obj->mVelocityX, &obj->mAccelerationX, 0);
        }
        if ((obj->mFlags & OBJ_FLAG_STREAM_CHARS) != 0) {
            u8 cell = obj->mAnim.mCellIndex;
            if ((obj->mFlags & OBJ_FLAG_CHARS_DIRTY) != 0 || obj->mUploadedCellIndex != cell) {
                func_01ffaf24(obj, cell);
                obj->mUploadedCellIndex = cell;
            }
        }
        obj->mFlags &= ~OBJ_FLAG_CHARS_DIRTY;
    }
}

void Obj::DrawObj() {
    if ((mFlags & OBJ_FLAG_STREAM_CHARS) != 0) {
        func_01ffabfc(this);
    } else {
        func_01ffa804(this);
    }
}
