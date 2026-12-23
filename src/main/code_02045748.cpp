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
    billboard->mScale.x = scale->x;
    billboard->mScale.y = scale->y;
    billboard->mScale.z = scale->z;
}

static inline void SetScaleXy(Billboard *billboard, s32 scale) {
    billboard->mScale.x = scale;
    billboard->mScale.y = scale;
    billboard->mScale.z = 0x1000;
}

static inline void InitSegmentAnimator(BillboardAnimator *animator, Billboard *billboard, ObjDescEntry **dataTable) {
    ResetBillboardAnimator(animator);
    animator->mBillboard = billboard;
    animator->mDataTable = dataTable;
}

static inline void StartSegmentAnimator(BillboardAnimator *animator) {
    if (animator->mBillboard != NULL && *animator->mDataTable != NULL) {
        SetBillboardDataAndRestart(*animator->mBillboard, *animator->mDataTable);
        animator->mAnimId = 0;
        animator->mPrevFrameIndex = -1;
        animator->mFrameIndex = 0;
        animator->mFrameFraction = 0;
        UpdateBillboardDirection(animator);
    }
}

// Builds the body segments of a Pokemon from its table entry, each at a random point of its animation.
SegmentChain::SegmentChain(Pokemon *character, s32 kind)
    : mOwner(character), mDistanceMoved(0), mOwnerAnimStepCount(0), mTrailHead(0), mFlags(0), mAnimSet(0),
      mHitTargetMask(HIT_AREA_TARGET_CAPTURE_LINE), mHitTypeBits(0) {
    unsigned long i;
    u32 j;
    Vec3 scale;
    if (kind == 0) {
        kind = character->GetCharacterId();
    }
    mData = GetSegmentChainData(kind);
    mFlags = mData->mFlags;
    mFlags |= SEGMENT_CHAIN_FILL_TRAIL;
    if (mData == NULL) {
        mFlags &= ~SEGMENT_CHAIN_ENABLED;
        return;
    }
    mFlags |= SEGMENT_CHAIN_HIT_AREAS_ENABLED;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            mAnimations[i][j] = character->FindPokemonDataFileRefEntry(BuildSegmentDescName(i, j));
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
        UpdateBillboardDirection(&mSegments[i]);
        for (step = 0; step < advanceCount; step++) {
            AdvanceBillboardAnimator(&mSegments[i]);
        }
    }
    for (i = 0; i < 32; i++) {
        mHitAreaIds[i] = 0;
    }
    {
        Vec3 *ownerPos = character->GetPosition();
        mLastOwnerPos.x = ownerPos->x;
        mLastOwnerPos.y = ownerPos->y;
        mLastOwnerPos.z = ownerPos->z;
    }
}
