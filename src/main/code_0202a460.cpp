#include "main/code_0202a460.h"
#include "main/code_02002274.h"
#include "main/code_02029640.h"
#include "main/code_0202a9d0.h"
#include "main/code_0202aa40.h"
#include "main/code_0202acd0.h"
#include "main/code_0201dba4.h"

#pragma thumb off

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

Obj::Obj(u32 flags) {
    Obj **head;
    Obj **tail;

    mPaletteOffset = 0;
    InitAnimPlayer(&mAnim);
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
Obj::Obj(Obj &source) {
    s32 matrix[4];
    BOOL isActive;
    Obj **head;
    Obj **tail;

    mPaletteOffset = 0;
    InitAnimPlayer(&mAnim);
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
    mUnk_2e = source.mUnk_2e;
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
