#include "main/code_020ac32c.h"
#include "main/code_020d93b4.h"
#include "main/code_020aef18.h"

#pragma thumb on

void AddCom(Unk020a9b4cA *list, Com **item) {
    AddComTagged(list, item, Unk020a9b4cG());
}

ComArc::ComArc(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g)
    : Com(a), mPenState(b), mCenterX(c), mCenterY(d), mInnerRadius(e), mInnerSweep(f), mOuterSweep(g) {}
