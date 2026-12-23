#pragma once

#include "types.h"
#include "main/code_020aef18.h"

class ComLinear : public Com {
public:
    ComLinear(s32 a, s32 b, s32 c, s32 d) : Com(a), mPenState(b), mEndX(c), mEndY(d) {}
    virtual s32 func_v0(u32 a, Vec3 *b);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    /* 08 */ s32 mPenState;
    /* 0c */ s32 mStartX;
    /* 10 */ s32 mStartY;
    /* 14 */ s32 mEndX;
    /* 18 */ s32 mEndY;
};

BOOL IsDemoPenHandleFinished(Unk020aef18C *handle);
void StartDemoPenHandle(Unk020aef18C *handle, s32 demoId);
void UpdateDemoPenHandle(Unk020aef18C *handle);
Unk020a9b4cA *func_020aece0(Unk020a9b4cA *a);
Unk020aef18G func_020aecec(Unk020aef18D a, Unk020aef18D b, Unk020aef18G c);
Unk020aef18D func_020aed14(Unk020a9b4cA *a);
Unk020aef18D func_020aed20(Unk020a9b4cA *a);
Unk020aef18C *DestructDemoPenHandle(Unk020aef18C *handle);
Unk020aef18C *ConstructDemoPenHandle(Unk020aef18C *handle);
void func_020aee58(Unk020aef18D *a, const Unk020aef18D &b);
Unk020aef18D func_020aee60(const Unk020aef18D &a, s32 b);
void func_020aee68(Unk020a9b4cA *a, u32 b);
void func_020aee7c(Unk020aef18D *a);
void func_020aee80(Unk020a9b4cA *a);
