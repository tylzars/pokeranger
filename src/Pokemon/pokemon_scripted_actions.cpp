#include "Pokemon/pokemon_scripted_actions.h"
#include "Character/character_handle.h"
#include "Message/message_window.h"
#include "Pokemon/pokemon_position_and_distance.h"
#include "Pokemon/pokemon_hit.h"
#include "Pokemon/pokemon_state_set.h"
#include "Pokemon/pokemon_record_values.h"
#include "Trial/trial.h"

#pragma thumb on

BOOL Pokemon::ShouldDoFieldAction(Character *object) {
    if (mKind == POKEMON_KIND_FOLLOWER) {
        return TRUE;
    }
    return FALSE;
}

BOOL Pokemon::StartApproach(Character *target, s32 slotIndex) {
    SetCharacterHandle(&mApproachTarget, target);
    mApproachSlotIndex = slotIndex;
    mApproachCancelled = 0;
    mApproachFinished = 0;
    mApproachActionRequested = 0;
    mApproachActionDone = 0;
    SetState(POKEMON_STATE_APPROACH);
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

BOOL Pokemon::IsActionPending() {
    return FALSE;
}

BOOL Pokemon::StartForcedLeave() {
    if (mState != POKEMON_STATE_FORCED_LEAVE) {
        SetTouchable(FALSE);
        SetCollisionEnabled(FALSE);
        mForcedLeaveFinished = 0;
        SetState(POKEMON_STATE_FORCED_LEAVE);
    }
    StopEffects();
    return TRUE;
}

BOOL Pokemon::StartForcedLeaveWithEffect() {
    if (mState != POKEMON_STATE_FORCED_LEAVE) {
        SetTouchable(FALSE);
        SetCollisionEnabled(FALSE);
        mForcedLeaveFinished = 0;
        SetState(POKEMON_STATE_FORCED_LEAVE);
        mStep = 1;
    }
    StopEffects();
    return TRUE;
}

BOOL Pokemon::StartHopThenRemove() {
    if (mState != POKEMON_STATE_HOP_THEN_REMOVE) {
        SetTouchable(FALSE);
        SetCollisionEnabled(FALSE);
        mForcedLeaveFinished = 0;
        mRemoveAfterLeave = 1;
        SetState(POKEMON_STATE_HOP_THEN_REMOVE);
    }
    StopEffects();
    return TRUE;
}

BOOL Pokemon::HasFinishedForcedLeave() {
    return mForcedLeaveFinished;
}

BOOL Pokemon::StartFlyAway() {
    if (mKind != POKEMON_KIND_ASSIST) {
        return FALSE;
    }
    if (mState == POKEMON_STATE_FLY_AWAY) {
        return FALSE;
    }
    SetState(POKEMON_STATE_FLY_AWAY);
    return TRUE;
}

BOOL Pokemon::IsOutOfPlay() {
    if (mState == POKEMON_STATE_OUT_OF_PLAY) {
        return TRUE;
    }
    return FALSE;
}

void Pokemon::PlaySpeciesStreamSound() {
    if (IsInView()) {
        PlaySharedStream(&mStreamSoundOwner, GetCharacterId(), FALSE);
    }
}
