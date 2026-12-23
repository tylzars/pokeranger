#include "main/code_0203a4dc.h"
#include "main/code_02041714.h"
#include "main/code_020415d8.h"
#include "main/code_020375f0.h"
#include "main/code_0206efd8.h"
#include "main/code_0206eca8.h"

// In state 11 with animation 3, starts the move effect at the set call count.
void UnkStruct_020346f0::UpdateMoveEffect() {
    if (mState == 11) {
        if (GetAnimation() == 3 && mMoveEffectFrames == mRecord->mUnk_28->mEffectDelayFrameCount) {
            if (IsEffectAlive(&mRecordEffect) == 0 || IsEffectTimerZero(&mRecordEffect) == 0) {
                SpawnRecordEffect(&mRecordEffect, GetFacing(), 0, 0);
            }
        }
        mMoveEffectFrames++;
    }
}
