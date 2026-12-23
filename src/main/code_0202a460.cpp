#include "main/code_0202a460.h"
#include "main/code_02002274.h"
#include "main/code_02029640.h"
#include "main/code_0202a9d0.h"
#include "main/code_0202aa40.h"
#include "main/code_0202acd0.h"
#include "main/code_0201dba4.h"

#pragma thumb off

// Removes the object from its list, which may be the parked one or the active one.
void UnlinkObj(Obj *obj) {
    Obj *neighbor;
    Obj **list;

    neighbor = obj->mPrev;
    if (neighbor != NULL) {
        neighbor->mNext = obj->mNext;
    } else {
        list = GetParkedObjHead(obj);
        if (*list == obj) {
            *list = obj->mNext;
        } else {
            list = GetObjHead(obj);
            if (*list == obj) {
                *list = obj->mNext;
            }
        }
    }
    neighbor = obj->mNext;
    if (neighbor != NULL) {
        neighbor->mPrev = obj->mPrev;
        return;
    }
    list = GetParkedObjTail(obj);
    if (*list == obj) {
        *list = obj->mPrev;
        return;
    }
    list = GetObjTail(obj);
    if (*list == obj) {
        *list = obj->mPrev;
    }
}

Obj::Obj(u32 flags) : mPaletteOffset(0) {
    Obj **head;
    Obj **tail;

    ResetObj(this);
    mFlags = flags;
    head = GetParkedObjHead(this);
    tail = GetParkedObjTail(this);
    if (mFlags & OBJ_FLAG_LINK_AT_TAIL) {
        LinkObjAtTail(this, head, tail);
    } else {
        LinkObjAtHead(this, head, tail);
    }
}

// Copies an object, sharing its video memory, and links the copy into the object lists.
Obj::Obj(Obj &source) : mPaletteOffset(0) {
    s32 matrix[4];
    BOOL isActive;
    Obj **head;
    Obj **tail;

    mX = source.mX;
    mY = source.mY;
    mVelocityX = source.mVelocityX;
    mVelocityY = source.mVelocityY;
    mAccelerationX = source.mAccelerationX;
    mAccelerationY = source.mAccelerationY;
    mDesc = source.mDesc;
    mCharsVram = source.mCharsVram;
    mPaletteVram = source.mPaletteVram;
    // The source is flagged before its flags are copied, so both end up marked as sharing.
    if (source.mPaletteVram != NULL || source.mCharsVram != NULL) {
        mFlags |= OBJ_FLAG_SHARES_VRAM;
        source.mFlags |= OBJ_FLAG_SHARES_VRAM;
    }
    mFlags = source.mFlags;
    mUploadedCellIndex = source.mUploadedCellIndex;
    if (source.mMatrixIndex == -1) {
        mMatrixIndex = -1;
    } else {
        ReadObjMatrix(&GetObjMgr(this)->mOamBuffer[source.mMatrixIndex], matrix);
        SetObjMatrix(this, matrix);
    }
    mPriority = source.mPriority;
    mAttr0Mode = source.mAttr0Mode;
    mAttrBits = source.mAttrBits;
    mAnim = source.mAnim;
    isActive = mDesc != NULL && (mFlags & OBJ_FLAG_PARKED) == 0;
    if (isActive) {
        head = GetObjHead(this);
        tail = GetObjTail(this);
    } else {
        head = GetParkedObjHead(this);
        tail = GetParkedObjTail(this);
    }
    if (mFlags & OBJ_FLAG_LINK_AT_TAIL) {
        LinkObjAtTail(this, head, tail);
    } else {
        LinkObjAtHead(this, head, tail);
    }
}
