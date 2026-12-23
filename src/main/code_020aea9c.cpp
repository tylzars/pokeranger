#include "main/code_020aea9c.h"
#include "main/code_020ac32c.h"
#include "main/code_020aee8c.h"
#include "main/code_020ad118.h"
#include "main/code_020621d8.h"
#include "main/code_02096248.h"
#include "main/code_02006e80.h"
#include "main/code_020b20b0.h"
#include "main/code_020d93b4.h"
#include "main/code_02029f5c.h"
#include "main/code_020a2fb4.h"
#include "code_020c1504.h"
#include "code_020c1734.h"
#include "fixed_arctangent.h"

#pragma thumb on

void func_020aee80(Unk020a9b4cA *a) {
    a->mUnk_00 = NULL;
    a->mUnk_04 = 0;
    a->mUnk_08 = 0;
}

void func_020aee7c(Unk020aef18D *a) {}

void func_020aee68(Unk020a9b4cA *a, u32 b) {
    if (b > a->mUnk_08) {
        a->func_t2(b);
    }
}

Unk020aef18D func_020aee60(const Unk020aef18D &a, s32 b) {
    return a;
}

void func_020aee58(Unk020aef18D *a, const Unk020aef18D &b) {
    a->mUnk_00 = b.mUnk_00;
}

inline DemoPenScript::DemoPenScript() : mScriptFrames(0), mCommandFrames(0), mHeap(0x800) {
    func_020aee80(&mCommands);
    func_020aee7c(&mCurrentCommand);
    func_020aee68(&mCommands, 0x80);
    func_020aee58(&mCurrentCommand, func_020aee60(func_020aed14(&mCommands), 0));
    SetObjParked(&mPen, 1);
}

Unk020aef18C *ConstructDemoPenHandle(Unk020aef18C *handle) {
    HeapSettingsScope s;
    handle->mUnk_00 = new DemoPenScript;
    return handle;
}

Unk020aef18C *DestructDemoPenHandle(Unk020aef18C *handle) {
    DemoPenScript *script;
    u8 e;
    script = handle->mUnk_00;
    if (script != NULL) {
        func_020aecec(func_020aed20(&script->mCommands), func_020aed14(&script->mCommands),
                      *(Unk020aef18G *) __clear(&e, 1));
        func_020aece0(&script->mCommands);
        script->mHeap.HSN::HeapExpBuf::~HeapExpBuf();
        script->mPen.DemoPen::~DemoPen();
        ::operator delete(script);
    }
    return handle;
}

Unk020aef18D func_020aed20(Unk020a9b4cA *a) {
    Unk020aef18D r;
    r.mUnk_00 = a->mUnk_00;
    return r;
}

Unk020aef18D func_020aed14(Unk020a9b4cA *a) {
    Unk020aef18D r;
    r.mUnk_00 = a->mUnk_00 + a->mUnk_04;
    return r;
}

Unk020aef18G func_020aecec(Unk020aef18D a, Unk020aef18D b, Unk020aef18G c) {
    Com **d;
    Com **e;
    e = b.mUnk_00;
    d = a.mUnk_00;
    for (; d != e; d++) {
        ::operator delete(*d);
    }
    return c;
}

Unk020a9b4cA *func_020aece0(Unk020a9b4cA *a) {
    a->func_t0();
    return a;
}

DemoPen::~DemoPen() {}

void UpdateDemoPenHandle(Unk020aef18C *handle) {
    UpdateDemoPenScript(handle->mUnk_00);
}

void StartDemoPenHandle(Unk020aef18C *handle, s32 demoId) {
    StartDemoPenScript(handle->mUnk_00, demoId);
}

BOOL IsDemoPenHandleFinished(Unk020aef18C *handle) {
    if (handle->mUnk_00->mCurrentCommand.mUnk_00 ==
        handle->mUnk_00->mCommands.mUnk_00 + handle->mUnk_00->mCommands.mUnk_04) {
        return TRUE;
    }
    return FALSE;
}

s32 ComLinear::func_v0(u32 step, Vec3 *point) {
    s32 ratio;
    if (step == 0) {
        mStartX = point->x;
        mStartY = point->y;
    } else {
        ratio = DivideFixed(step << 12, mUnk_04 << 12);
        point->x = ComputeLinearBlend(mStartX, mEndX, ratio);
        point->y = ComputeLinearBlend(mStartY, mEndY, ratio);
    }
    point->z = mPenState;
    if (step >= mUnk_04) {
        return 1;
    }
    return 0;
}

s32 ComArc::func_v0(u32 step, Vec3 *point) {
    s32 offsetX;
    s32 offsetY;
    s64 ratio;
    s32 angle;
    s32 tableAngle;
    s32 cosine;
    s32 sine;
    if (step == 0) {
        offsetX = TO_FIXED12(point->x - mCenterX);
        offsetY = TO_FIXED12(point->y - mCenterY);
        mStartDistance =
            FROM_FIXED12(FX_Sqrt(MUL_FIXED12_ROUNDED(offsetX, offsetX) + MUL_FIXED12_ROUNDED(offsetY, offsetY)));
        mStartAngle = FX_Atan2Idx(offsetY, offsetX) >> 4;
    } else {
        ratio = DivideFixed(step << 12, mUnk_04 << 12);
        angle = mStartAngle + MUL_FIXED12_ROUNDED(mInnerSweep, ratio);
        tableAngle = ((angle << 4) & 0xffff) >> 4;
        cosine = gSinCosTable[tableAngle * 2 + 1];
        sine = gSinCosTable[tableAngle * 2];
        point->x = mCenterX + MUL_FIXED12_ROUNDED(cosine, mInnerRadius);
        point->y = mCenterY + MUL_FIXED12_ROUNDED(sine, mInnerRadius);
        angle = mStartAngle + MUL_FIXED12_ROUNDED(mOuterSweep, ratio);
        tableAngle = ((angle << 4) & 0xffff) >> 4;
        cosine = gSinCosTable[tableAngle * 2 + 1];
        sine = gSinCosTable[tableAngle * 2];
        point->x += MUL_FIXED12_ROUNDED(cosine, mStartDistance - mInnerRadius);
        point->y += MUL_FIXED12_ROUNDED(sine, mStartDistance - mInnerRadius);
    }
    point->z = mPenState;
    if (step >= mUnk_04) {
        return 1;
    }
    return 0;
}
