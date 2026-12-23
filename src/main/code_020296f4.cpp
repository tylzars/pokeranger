#include "main/code_020296f4.h"
#include "main/code_01ff8000.h"
#include "itcm/code_01ffa148.h"

#pragma thumb off

void AdvanceObjAnim(Obj *obj) {
    if ((obj->mFlags & OBJ_FLAG_ANIM_PAUSED) == 0) {
        if ((obj->mFlags & OBJ_FLAG_ANIM_ONCE) != 0) {
            AdvanceAnim(&obj->mAnim, (ObjDescEntry *) obj->mDesc, &obj->mVelocityX, &obj->mAccelerationX, TRUE);
        } else {
            AdvanceAnim(&obj->mAnim, (ObjDescEntry *) obj->mDesc, &obj->mVelocityX, &obj->mAccelerationX, FALSE);
        }
        if ((obj->mFlags & OBJ_FLAG_STREAM_CHARS) != 0) {
            u8 cell = obj->mAnim.mCellIndex;
            if ((obj->mFlags & OBJ_FLAG_CHARS_DIRTY) != 0 || obj->mUploadedCellIndex != cell) {
                QueueObjFrameChars(obj, cell);
                obj->mUploadedCellIndex = cell;
            }
        }
        obj->mFlags &= ~OBJ_FLAG_CHARS_DIRTY;
    }
}

// With flag 0x40 VRAM holds just the current frame's tiles, packed in part order.
void Obj::DrawObj() {
    if ((mFlags & OBJ_FLAG_STREAM_CHARS) != 0) {
        DrawObjTileParts(this);
    } else {
        DrawObjAttrParts(this);
    }
}
