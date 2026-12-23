#include "main/code_0203a4dc.h"
#include "main/code_02041714.h"
#include "main/code_020415d8.h"
#include "main/code_020375f0.h"
#include "main/code_0206efd8.h"
#include "main/code_0206eca8.h"

// In the move attack state with animation 3, starts the move effect at the set call count.
void Pokemon::UpdateMoveEffect() {
    if (mState == POKEMON_STATE_MOVE_ATTACK) {
        if (GetAnimation() == POKEMON_ANIM_ATTACK1 &&
            mMoveEffectFrames == mRecord->mAttackParams->mEffectDelayFrameCount) {
            if (IsEffectAlive(&mRecordEffect) == FALSE || IsEffectTimerZero(&mRecordEffect) == FALSE) {
                SpawnRecordEffect(&mRecordEffect, GetFacing(), 0, 0);
            }
        }
        mMoveEffectFrames++;
    }
}
