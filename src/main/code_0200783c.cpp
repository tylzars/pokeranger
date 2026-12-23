#include "main/code_0200783c.h"
#include "main/code_01ff8000.h"
#include "main/code_020346f0.h"

enum PlayerOffset { PLAYER_OFFSET_ZERO };

// Steps the billboard's animation by the play rate, carrying fractions of a frame between calls.
void AdvanceBillboardAnimator(BillboardAnimator *anim) {
    s32 steps;
    s32 count;
    s32 i;
    s32 firstFrame;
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
        // A new animation shows its first frame even before a whole frame has passed.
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
            frameIndex = &anim->mFrameIndex;
            for (; count < steps; count++) {
                AdvanceBillboardAnim(anim->mBillboard);
                if (IsAnimEnding(&anim->mBillboard->mAnim, anim->mBillboard->mData) != FALSE) {
                    anim->mFrameIndex = firstFrame;
                } else {
                    *frameIndex = *frameIndex + 1;
                }
            }
        } else {
            // Animations cannot step back, so this restarts and replays up to the right frame.
            count = anim->mFrameIndex;
            if (count + steps >= 0) {
                anim->mFrameIndex = count + steps;
                RestartBillboardAnim(anim->mBillboard);
                for (i = 1; i < anim->mFrameIndex; i++) {
                    AdvanceBillboardAnim(anim->mBillboard);
                }
            } else {
                // Stepping back past the start runs to the end first, to learn the length.
                PlayerOffset playerOffset = (PlayerOffset) 0x2a0;
                for (; IsAnimEnding((u8 *) anim->mBillboard + playerOffset, anim->mBillboard->mData) == FALSE;
                     count++) {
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
