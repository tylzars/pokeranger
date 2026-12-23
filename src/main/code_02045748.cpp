#include "main/code_02045748.h"
#include "main/code_02005400.h"
#include "main/code_02006e80.h"
#include "main/code_020070c8.h"
#include "main/code_0200783c.h"
#include "main/code_02007960.h"
#include "main/code_020079b0.h"
#include "main/code_0200f410.h"
#include "main/code_02045960.h"
#include "main/code_02045984.h"
#include "main/code_020459a4.h"
#include "main/code_020459c4.h"
#include "main/code_020b132c.h"
#include "main/code_020dab14.h"
#include "main/code_0200a0d8.h"

#pragma thumb on

static inline void SetScaleFromVec(Billboard *billboard, Vec3 *scale) {
    billboard->mUnk_70 = scale->x;
    billboard->mUnk_74 = scale->y;
    billboard->mUnk_78 = scale->z;
}

static inline void SetScaleXy(Billboard *billboard, s32 scale) {
    billboard->mUnk_70 = scale;
    billboard->mUnk_74 = scale;
    billboard->mUnk_78 = 0x1000;
}

static inline void InitSegmentAnimator(Unk02045748B *animator, Billboard *billboard, u8 **dataTable) {
    ResetBillboardAnimator((BillboardAnimator *) animator);
    animator->mBillboard = billboard;
    animator->mDataTable = dataTable;
}

static inline void StartSegmentAnimator(Unk02045748B *animator) {
    if (animator->mBillboard != NULL && *animator->mDataTable != NULL) {
        SetBillboardDataAndRestart(animator->mBillboard, (Unk02007048B *) *animator->mDataTable);
        animator->mAnimId = 0;
        animator->mPrevFrameIndex = -1;
        animator->mFrameIndex = 0;
        animator->mFrameFraction = 0;
        UpdateBillboardDirection((BillboardAnimator *) animator);
    }
}

Unk02045748::Unk02045748(UnkStruct_020346f0 *character, s32 kind)
    : mOwner(character), mDistanceMoved(0), mUnk_52(0), mTrailHead(0), mFlags(0), mAnimSet(0), mHitTargetMask(1),
      mHitTypeBits(0) {
    unsigned long i;
    u32 j;
    Vec3 scale;
    if (kind == 0) {
        kind = character->vfunc_4();
    }
    mData = GetSegmentChainData(kind);
    mFlags = mData->mFlags;
    mFlags |= 0x40;
    if (mData == NULL) {
        mFlags &= ~1;
        return;
    }
    mFlags |= 0x10;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            mAnimations[i][j] = character->func_02005400(BuildSegmentDescName(i, j));
        }
    }
    SetVec(&scale, 0x10000, 0x10000, 0x1000);
    for (i = 0; i < mData->mSegmentCount; i++) {
        u32 advanceCount;
        u32 step;
        mBillboards[i] = AllocBillboard(gBillboardPool);
        SetScaleFromVec(mBillboards[i], &scale);
        InitSegmentAnimator(&mSegments[i], mBillboards[i], &mAnimations[mAnimSet][mData->mSegmentDefs[i].mPart]);
        SetScaleXy(mSegments[i].mBillboard, mData->mSegmentDefs[i].mScale);
        StartSegmentAnimator(&mSegments[i]);
        advanceCount = GetRandomAnimAdvanceCount();
        UpdateBillboardDirection((BillboardAnimator *) &mSegments[i]);
        for (step = 0; step < advanceCount; step++) {
            AdvanceBillboardAnimator((BillboardAnimator *) &mSegments[i]);
        }
    }
    for (i = 0; i < 32; i++) {
        mHitAreaIds[i] = 0;
    }
    {
        Vec3 *ownerPos = character->vfunc_76();
        mLastOwnerPos.x = ownerPos->x;
        mLastOwnerPos.y = ownerPos->y;
        mLastOwnerPos.z = ownerPos->z;
    }
}
