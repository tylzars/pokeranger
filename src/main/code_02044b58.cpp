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
    ResetBillboardAnimator((BillboardAnimator *) (&chain->mSegments[index]));
    chain->mSegments[index].mBillboard = billboard;
    chain->mSegments[index].mAnimation = animation;
    if (advance != 0) {
        stepCount = GetRandomAnimAdvanceCount();
        animator = chain->mSegments;
        animator += index;
        UpdateBillboardDirection((BillboardAnimator *) animator);
        for (i = 0; i < stepCount; i++) {
            AdvanceBillboardAnimator((BillboardAnimator *) animator);
        }
    }
}
