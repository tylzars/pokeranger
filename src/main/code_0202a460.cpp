#include "main/code_0202a460.h"
#include "main/code_02002274.h"
#include "main/code_02029640.h"
#include "main/code_0202a9d0.h"
#include "main/code_0202aa40.h"
#include "main/code_0202acd0.h"
#include "main/code_0201dba4.h"

#pragma thumb off

void func_0202a938(Obj *obj) {
    Obj *other;
    Obj **list;

    other = obj->mPrev;
    if (other != NULL) {
        other->mNext = obj->mNext;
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
    other = obj->mNext;
    if (other != NULL) {
        other->mPrev = obj->mPrev;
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

Obj::Obj(u32 a) {
    Obj **p;
    Obj **q;

    mUnk_2d = 0;
    InitAnimPlayer(&mUnk_34);
    ResetObj(this);
    mUnk_28 = a;
    p = GetParkedObjHead(this);
    q = GetParkedObjTail(this);
    if (mUnk_28 & 0x800) {
        LinkObjAtTail(this, p, q);
    } else {
        LinkObjAtHead(this, p, q);
    }
}

Obj::Obj(Obj &a) {
    s32 t[4];
    BOOL c;
    Obj **p;
    Obj **q;

    mUnk_2d = 0;
    InitAnimPlayer(&mUnk_34);
    mUnk_04 = a.mUnk_04;
    mUnk_08 = a.mUnk_08;
    mVelocityX = a.mVelocityX;
    mVelocityY = a.mVelocityY;
    mAccelerationX = a.mAccelerationX;
    mAccelerationY = a.mAccelerationY;
    mUnk_1c = a.mUnk_1c;
    mUnk_20 = a.mUnk_20;
    mUnk_24 = a.mUnk_24;
    if (a.mUnk_24 != NULL || a.mUnk_20 != NULL) {
        mUnk_28 |= 0x10;
        a.mUnk_28 |= 0x10;
    }
    mUnk_28 = a.mUnk_28;
    mUploadedCellIndex = a.mUploadedCellIndex;
    if (a.mUnk_2b == -1) {
        mUnk_2b = -1;
    } else {
        ReadObjMatrix(&func_0202ac08(this)->mUnk_0008[a.mUnk_2b], t);
        func_0202967c(this, t);
    }
    mUnk_2c = a.mUnk_2c;
    mUnk_2e = a.mUnk_2e;
    mUnk_30 = a.mUnk_30;
    mUnk_34 = a.mUnk_34;
    c = mUnk_1c != 0 && (mUnk_28 & 1) == 0;
    if (c) {
        p = GetObjHead(this);
        q = GetObjTail(this);
    } else {
        p = GetParkedObjHead(this);
        q = GetParkedObjTail(this);
    }
    if (mUnk_28 & 0x800) {
        LinkObjAtTail(this, p, q);
    } else {
        LinkObjAtHead(this, p, q);
    }
}
