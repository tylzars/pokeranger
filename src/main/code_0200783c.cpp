#include "main/code_0200783c.h"
#include "main/code_01ff8000.h"
#include "main/code_020346f0.h"

enum PlayerOffset { PLAYER_OFFSET_ZERO };

void AdvanceBillboardAnimator(BillboardAnimator *anim) {
    s32 steps;
    s32 count;
    s32 i;
    s32 firstFrame;
    s32 frameOffset;
    s16 *frameIndex;

    if (anim->mBillboard != NULL) {
        steps = 0;
        anim->mPrevFrameIndex = anim->mFrameIndex;
        anim->mFrameFraction = anim->mFrameFraction + anim->mPlayRate;
        if (anim->mPlayRate > 0) {
            while (anim->mFrameFraction >= 0x1000) {
                steps++;
                anim->mFrameFraction -= 0x1000;
            }
        } else if (anim->mPlayRate < 0) {
            while (anim->mFrameFraction < 0) {
                steps--;
                anim->mFrameFraction += 0x1000;
            }
        }
        if (anim->mPrevAnimId != anim->mAnimId && steps == 0) {
            anim->mFrameFraction = 0;
            steps = 1;
        }
        if (steps == 0) {
            return;
        }
        if (steps > 0) {
            count = 0;
            firstFrame = 0;
            frameOffset = 0;
            frameIndex = &anim->mFrameIndex;
            for (; count < steps; count++) {
                AdvanceBillboardAnim(anim->mBillboard);
                if (func_020020d4(&anim->mBillboard->mUnk_2a0, anim->mBillboard->mUnk_30) != 0) {
                    anim->mFrameIndex = firstFrame;
                } else {
                    *(s16 *) ((u8 *) frameIndex + frameOffset) = *(s16 *) ((u8 *) frameIndex + frameOffset) + 1;
                }
            }
        } else {
            count = anim->mFrameIndex;
            if (count + steps >= 0) {
                anim->mFrameIndex = count + steps;
                RestartBillboardAnim(anim->mBillboard);
                for (i = 1; i < anim->mFrameIndex; i++) {
                    AdvanceBillboardAnim(anim->mBillboard);
                }
            } else {
                PlayerOffset playerOffset = (PlayerOffset) 0x2a0;
                for (; func_020020d4((u8 *) anim->mBillboard + playerOffset, anim->mBillboard->mUnk_30) == 0; count++) {
                    AdvanceBillboardAnim(anim->mBillboard);
                }
                anim->mFrameIndex = anim->mFrameIndex + steps;
                anim->mFrameIndex = anim->mFrameIndex + count;
                RestartBillboardAnim(anim->mBillboard);
                for (i = 1; i < anim->mFrameIndex; i++) {
                    AdvanceBillboardAnim(anim->mBillboard);
                }
            }
        }
        anim->mPrevAnimId = anim->mAnimId;
    }
}
