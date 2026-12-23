#include "main/code_02042e7c.h"
#include "main/code_02007818.h"
#include "main/code_02098a3c.h"
#include "main/code_02040fe0.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_02042d84.h"
#include "main/code_020a604c.h"

#pragma thumb on

BOOL Pokemon::ShouldDoFieldAction(Character *object) {
    if (mKind == 1) {
        return TRUE;
    }
    return FALSE;
}

BOOL Pokemon::StartApproach(Character *target, s32 slotIndex) {
    SetCharacterHandle(&mApproachTarget, target);
    mUnk_645 = slotIndex;
    mApproachCancelled = 0;
    mApproachFinished = 0;
    mApproachActionRequested = 0;
    mApproachActionDone = 0;
    SetState(0x50);
    return TRUE;
}

BOOL Pokemon::HasFinishedApproach() {
    return mApproachFinished;
}

BOOL Pokemon::StartApproachAction() {
    mApproachActionRequested = 1;
    return TRUE;
}

BOOL Pokemon::CancelApproach() {
    mApproachCancelled = 1;
    return TRUE;
}

BOOL Pokemon::HasFinishedApproachAction() {
    return mApproachActionDone;
}

s32 Pokemon::IsActionPending() {
    return 0;
}

BOOL Pokemon::StartForcedLeave() {
    if (mState != 0x51) {
        SetTouchable(0);
        SetCollisionEnabled(0);
        mForcedLeaveFinished = 0;
        SetState(0x51);
    }
    StopEffects();
    return TRUE;
}

BOOL Pokemon::StartForcedLeaveWithEffect() {
    if (mState != 0x51) {
        SetTouchable(0);
        SetCollisionEnabled(0);
        mForcedLeaveFinished = 0;
        SetState(0x51);
        mStep = 1;
    }
    StopEffects();
    return TRUE;
}

BOOL Pokemon::StartHopThenRemove() {
    if (mState != 0x52) {
        SetTouchable(0);
        SetCollisionEnabled(0);
        mForcedLeaveFinished = 0;
        mRemoveAfterLeave = 1;
        SetState(0x52);
    }
    StopEffects();
    return TRUE;
}

BOOL Pokemon::HasFinishedForcedLeave() {
    return mForcedLeaveFinished;
}

BOOL Pokemon::StartFlyAway() {
    if (mKind != 3) {
        return FALSE;
    }
    if (mState == 100) {
        return FALSE;
    }
    SetState(100);
    return TRUE;
}

BOOL Pokemon::IsOutOfPlay() {
    if (mState == 0x73) {
        return TRUE;
    }
    return FALSE;
}

void Pokemon::PlaySpeciesStreamSound() {
    if (IsInView()) {
        PlaySharedStream(&mStreamSoundOwner, GetCharacterId(), 0);
    }
}
