#include "main/code_02044b58.h"
#include "main/code_020079b0.h"
#include "main/code_02007960.h"
#include "main/code_0200783c.h"
#include "main/code_020459a4.h"

#pragma thumb on

void SetSegmentAnimation(SegmentChainView *chain, s32 animSet, s32 index, s32 advance) {
    Billboard *billboard;
    Unk02007048B **animation;
    BillboardAnimator *animator;
    u32 i;
    u32 stepCount;
    chain->mAnimSet = animSet;
    animation = &chain->mAnimations[animSet][chain->mData->mSegmentDefs[index].mPart];
    billboard = chain->mBillboards[index];
    ResetBillboardAnimator(&chain->mSegments[index]);
    chain->mSegments[index].mBillboard = billboard;
    chain->mSegments[index].mDataTable = animation;
    if (advance != 0) {
        stepCount = GetRandomAnimAdvanceCount();
        animator = chain->mSegments;
        animator += index;
        UpdateBillboardDirection(animator);
        for (i = 0; i < stepCount; i++) {
            AdvanceBillboardAnimator(animator);
        }
    }
}
