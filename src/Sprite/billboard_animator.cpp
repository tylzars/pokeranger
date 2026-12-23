#include "Sprite/billboard_animator.h"
#include "Sprite/billboard_animator_reset.h"
#include "Character/direction_anim_index.h"
#include "Sprite/billboard_animator_direction.h"
#include "Sprite/billboard_anim_restart.h"
#include "Sprite/anim_player_set.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "Pokemon/states_fly_away_and_circle.h"

void ResetBillboardAnimator(BillboardAnimator *anim) {
    anim->mBillboard = 0;
    anim->mIsDirectionSet = FALSE;
    anim->mAnimId = -1;
    anim->mPrevAnimId = -1;
    anim->mFrameIndex = 0;
    anim->mPrevFrameIndex = 0;
    anim->mPlayRate = 0x1000;
    anim->mFrameFraction = 0;
    anim->mAngle = 0;
    anim->mDirectionMode = FACING_MODE_NONE;
    anim->mUnk_24 = 0;
}

void UpdateBillboardDirection(BillboardAnimator *anim) {
    u8 current;
    s32 wanted;
    Billboard *billboard = anim->mBillboard;
    if (billboard != NULL) {
        if (anim->mIsDirectionSet != 0 && anim->mPrevAnimId == anim->mAnimId) {
            return;
        }
        current = billboard->mAnim.mAnimIndex;
        wanted = GetDirectionAnimIndex(current, anim->mAngle, anim->mDirectionMode);
        if (current != wanted) {
            SetAnim(&anim->mBillboard->mAnim, anim->mBillboard->mData, wanted);
            anim->mIsDirectionSet = TRUE;
        }
    }
}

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
                if (anim->mBillboard->mAnim.IsAnimEnding(anim->mBillboard->mData) != FALSE) {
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
                for (; (anim->mBillboard->*&Billboard::mAnim).IsAnimEnding(anim->mBillboard->mData) == FALSE;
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
