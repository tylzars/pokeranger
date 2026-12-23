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

Obj::Obj(Obj &a) {
    s32 matrix[4];
    BOOL isActive;
    Obj **p;
    Obj **q;

    mPaletteOffset = 0;
    InitAnimPlayer(&mAnim);
    mX = a.mX;
    mY = a.mY;
    mVelocityX = a.mVelocityX;
    mVelocityY = a.mVelocityY;
    mAccelerationX = a.mAccelerationX;
    mAccelerationY = a.mAccelerationY;
    mDesc = a.mDesc;
    mCharsVram = a.mCharsVram;
    mPaletteVram = a.mPaletteVram;
    if (a.mPaletteVram != NULL || a.mCharsVram != NULL) {
        mFlags |= OBJ_FLAG_SHARES_VRAM;
        a.mFlags |= OBJ_FLAG_SHARES_VRAM;
    }
    mFlags = a.mFlags;
    mUploadedCellIndex = a.mUploadedCellIndex;
    if (a.mMatrixIndex == -1) {
        mMatrixIndex = -1;
    } else {
        ReadObjMatrix(&GetObjMgr(this)->mOamBuffer[a.mMatrixIndex], matrix);
        SetObjMatrix(this, matrix);
    }
    mPriority = a.mPriority;
    mUnk_2e = a.mUnk_2e;
    mAttrBits = a.mAttrBits;
    mAnim = a.mAnim;
    isActive = mDesc != 0 && (mFlags & OBJ_FLAG_PARKED) == 0;
    if (isActive) {
        p = GetObjHead(this);
        q = GetObjTail(this);
    } else {
        p = GetParkedObjHead(this);
        q = GetParkedObjTail(this);
    }
    if (mFlags & OBJ_FLAG_LINK_AT_TAIL) {
        LinkObjAtTail(this, p, q);
    } else {
        LinkObjAtHead(this, p, q);
    }
}
