#pragma once

#include "types.h"
#include "main/code_020a9b4c.h"
#include "main/code_020aef18.h"

// Pen state a demo command writes each frame
#define DEMO_PEN_DOWN 0
#define DEMO_PEN_UP 1
#define DEMO_PEN_HIDDEN 2
class ComArc : public Com {
public:
    ComArc(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
    virtual s32 func_v0(u32 a, Vec3 *b);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }

    /* 08 */ s32 mPenState;
    /* 0c */ s32 mCenterX;
    /* 10 */ s32 mCenterY;
    /* 14 */ s32 mInnerRadius;
    /* 18 */ s32 mStartDistance;
    /* 1c */ s32 mStartAngle;
    /* 20 */ s32 mInnerSweep;
    /* 24 */ s32 mOuterSweep;
};

void AddCom(Unk020a9b4cA *list, Com **item);

inline void AddComTagged(Unk020a9b4cA *a, Com **b, Unk020a9b4cG c) {
    if (a->mUnk_04 < a->mUnk_08) {
        a->mUnk_04++;
        a->mUnk_00[a->mUnk_04 - 1] = *b;
    } else {
        a->func_t1(b, Unk020a9b4cG());
    }
}

inline void AddComInline(Unk020a9b4cA *a, Com **b) {
    AddComTagged(a, b, Unk020a9b4cG());
}
