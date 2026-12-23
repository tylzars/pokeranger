#include "main/code_02045564.h"
#include "code_020c1b28.h"
#include "main/code_0200783c.h"
#include "main/code_02007960.h"
#include "main/code_02045960.h"

#pragma thumb on

struct Unk02045590A {
    u8 pad_00[0x2a2];
    s16 mUnk_2a2;
    s16 mUnk_2a4;
};

void AnimateSegmentChain(SegmentChainView *chain, s32 animKind) {
    u8 flags = chain->mFlags;
    s32 enabled;
    if ((flags & 1) == 0) {
        enabled = 0;
    } else {
        enabled = 1;
    }
    if (enabled != 0) {
        s32 animating;
        if ((flags & 4) == 0) {
            animating = 1;
        } else {
            animating = 0;
        }
        if (animating != 0) {
            Vec3 position = *chain->mOwner->vfunc_76();
            s32 movedX;
            s32 animSet;
            s32 setChanged;
            u32 index;
            s32 noAdvance;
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
            if (chain->mOwner->vfunc_2() != 5 && chain->mOwner->vfunc_7() == 0x52) {
                chain->mUnk_052 = chain->mUnk_052 + *(signed char *) &chain->mOwner->mUnk_2b6;
                Unk02045590A *w = (Unk02045590A *) ((u8 *) chain->mOwner + 8);
                if (w->mUnk_2a4 == 0 && w->mUnk_2a2 == 10) {
                    chain->mUnk_052 = 0;
                }
            }
            animSet = GetSegmentAnimSet(animKind);
            setChanged = animSet != chain->mAnimSet;
            noAdvance = 0;
            for (index = 0; index < chain->mData->mSegmentCount; index++) {
                if (setChanged != 0) {
                    SetSegmentAnimation(chain, animSet, index, (chain->mFlags & 2) != 0 ? 1 : noAdvance);
                }
                UpdateBillboardDirection((BillboardAnimator *) &chain->mSegments[index]);
                AdvanceBillboardAnimator((BillboardAnimator *) &chain->mSegments[index]);
            }
        }
    }
}

// Which eighth of a full turn the (x, -z) direction falls in.
s32 ComputeOctant(s32 vecX, s32 vecZ) {
    s32 angle = FX_Atan2(vecX, -vecZ);
    if (angle > 0x6488) {
        angle -= 0x6488;
    }
    if (angle < 0) {
        angle += 0x6488;
    }
    return (angle << 3) / 0x6488;
}
