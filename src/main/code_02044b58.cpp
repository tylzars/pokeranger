#include "main/code_02044b58.h"
#include "main/code_020079b0.h"
#include "main/code_02007960.h"
#include "main/code_0200783c.h"
#include "main/code_020459a4.h"

#pragma thumb on

void SetSegmentAnimation(SegmentChainView *chain, s32 animSet, s32 index, s32 advance) {
    void *billboard;
    u8 *animation;
    SegmentAnimatorView *animator;
    u32 i;
    u32 stepCount;
    chain->mAnimSet = animSet;
    animation = chain->mAnimations + animSet * 16 + (chain->mData->mSegmentDefs[index].mPart << 2);
    billboard = chain->mBillboards[index];
    ResetBillboardAnimator((BillboardAnimator *) (&chain->mUnk_214[index]));
    chain->mUnk_214[index].mUnk_00 = billboard;
    chain->mUnk_214[index].mAnimation = animation;
    if (advance != 0) {
        stepCount = func_020459a4();
        animator = chain->mUnk_214;
        animator += index;
        UpdateBillboardDirection((BillboardAnimator *) animator);
        for (i = 0; i < stepCount; i++) {
            AdvanceBillboardAnimator((BillboardAnimator *) animator);
        }
    }
}
