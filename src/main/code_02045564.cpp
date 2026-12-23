#include "main/code_02045564.h"
#include "code_020c1b28.h"
#include "main/code_0200783c.h"
#include "main/code_02007960.h"
#include "main/code_02045960.h"

#pragma thumb on

// Keeps count of how far the owner has travelled and animates every body segment.
void AnimateSegmentChain(SegmentChain *chain, s32 animKind) {
    u8 flags = chain->mFlags;
    BOOL enabled;
    if ((flags & SEGMENT_CHAIN_ENABLED) == 0) {
        enabled = FALSE;
    } else {
        enabled = TRUE;
    }
    if (enabled != FALSE) {
        BOOL animating;
        if ((flags & SEGMENT_CHAIN_ANIM_PAUSED) == 0) {
            animating = TRUE;
        } else {
            animating = FALSE;
        }
        if (animating != FALSE) {
            Vec3 position = *chain->mOwner->GetPosition();
            s32 movedX;
            s32 animSet;
            BOOL setChanged;
            u32 index;
            BOOL noAdvance;
            s32 movedZ = chain->mLastOwnerPos.z - position.z;
            if (movedZ < 0) {
                movedZ = -movedZ;
            }
            movedX = chain->mLastOwnerPos.x - position.x;
            if (movedX < 0) {
                movedX = -movedX;
            }
            chain->mDistanceMoved = chain->mDistanceMoved + (movedX + movedZ);
            chain->mLastOwnerPos = position;
            // One species also counts its animation steps, starting over with each loop.
            if (chain->mOwner->GetCharacterKind() != 5 && chain->mOwner->GetNoInKind() == SPECIES_NO_GYARADOS_F) {
                chain->mOwnerAnimStepCount = chain->mOwnerAnimStepCount + chain->mOwner->mAnim.mStepsPerCall;
                Billboard &ownerBillboard = *chain->mOwner;
                if (ownerBillboard.mAnim.mCommandPos == 0 && ownerBillboard.mAnim.mFrameTimer == 10) {
                    chain->mOwnerAnimStepCount = 0;
                }
            }
            animSet = GetSegmentAnimSet(animKind);
            setChanged = animSet != chain->mAnimSet;
            noAdvance = FALSE;
            for (index = 0; index < chain->mData->mSegmentCount; index++) {
                if (setChanged != FALSE) {
                    SetSegmentAnimation(chain, animSet, index,
                                        (chain->mFlags & SEGMENT_CHAIN_RANDOM_ANIM_START) != 0 ? 1 : noAdvance);
                }
                UpdateBillboardDirection(&chain->mSegments[index]);
                AdvanceBillboardAnimator(&chain->mSegments[index]);
            }
        }
    }
}

// Which eighth of a full turn the (x, -z) direction falls in.
s32 ComputeOctant(s32 vecX, s32 vecZ) {
    s32 angle = FX_Atan2(vecX, -vecZ);
    if (angle > RADIANS_FULL_TURN) {
        angle -= RADIANS_FULL_TURN;
    }
    if (angle < 0) {
        angle += RADIANS_FULL_TURN;
    }
    return (angle << 3) / RADIANS_FULL_TURN;
}
