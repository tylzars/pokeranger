#include "main/code_02042e7c.h"
#include "main/code_02007818.h"
#include "main/code_02098a3c.h"
#include "main/code_02040fe0.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_02042d84.h"
#include "main/code_020a604c.h"

#pragma thumb on

int UnkStruct_020346f0::IsFollower() {
    if (mKind == 1) {
        return TRUE;
    }
    return FALSE;
}

int UnkStruct_020346f0::StartApproach(Unk02003260A *target, u8 slotIndex) {
    SetCharacterHandle(&mApproachTarget, target);
    mUnk_645 = slotIndex;
    mApproachCancelled = 0;
    mApproachFinished = 0;
    mApproachActionRequested = 0;
    mApproachActionDone = 0;
    SetState(0x50);
    return TRUE;
}

u8 UnkStruct_020346f0::HasFinishedApproach() {
    return mApproachFinished;
}

int UnkStruct_020346f0::StartApproachAction() {
    mApproachActionRequested = 1;
    return TRUE;
}

int UnkStruct_020346f0::CancelApproach() {
    mApproachCancelled = 1;
    return TRUE;
}

u8 UnkStruct_020346f0::HasFinishedApproachAction() {
    return mApproachActionDone;
}

int func_02042fb8() {
    return 0;
}

int UnkStruct_020346f0::StartForcedLeave() {
    if (mState != 0x51) {
        SetTouchable(0);
        SetCollisionEnabled(0);
        mForcedLeaveFinished = 0;
        SetState(0x51);
    }
    StopEffects();
    return TRUE;
}

int UnkStruct_020346f0::StartForcedLeaveWithEffect() {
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

int UnkStruct_020346f0::StartHopThenRemove() {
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

u8 UnkStruct_020346f0::HasFinishedForcedLeave() {
    return mForcedLeaveFinished;
}

int UnkStruct_020346f0::StartFlyAway() {
    if (mKind != 3) {
        return FALSE;
    }
    if (mState == 100) {
        return FALSE;
    }
    SetState(100);
    return TRUE;
}

int UnkStruct_020346f0::IsOutOfPlay() {
    if (mState == 0x73) {
        return TRUE;
    }
    return FALSE;
}

void UnkStruct_020346f0::PlaySpeciesStreamSound() {
    if (func_020043d8()) {
        PlaySharedStream(&mStreamSoundOwner, vfunc_4(), 0);
    }
}
