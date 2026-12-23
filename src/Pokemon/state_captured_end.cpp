#include "Pokemon/state_captured_end.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/hit_rate.h"
#include "Math/map_random_below.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Pokemon/action_fields_reset.h"
#include "Pokemon/state_set.h"
#include "Pokemon/state_captured.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Map/map.h"

#pragma thumb on

void Map::RequestStopCapture() {}

void Pokemon::EndCapturedState() {
    s32 capturePercent = GetCapturePercent();
    SetAnimation(POKEMON_ANIM_STAND);
    mCaptureStarted = 0;
    mCaptureOrder = 0;
    ResetCaptureCount();
    SetCollisionEnabled(TRUE);
    mCaptureSucceeded = 0;
    ResetActionFields();
    s32 noActionTimer = mNoActionTimer;
    if (noActionTimer < 30) {
        mNoActionTimer = 30;
    }
    if (DoesVanish()) {
        SpawnEffectPairBelow();
        if (mCanHide != 0) {
            mHidden = 1;
        }
    }
    if (IsDeoxysOtherThanN() != FALSE && capturePercent >= 100) {
        int characterId = GetCharacterId();
        if (characterId == SPECIES_DEOXYS_A_OUT_OF_PLAY || characterId == SPECIES_DEOXYS_D_OUT_OF_PLAY ||
            characterId == SPECIES_DEOXYS_S_OUT_OF_PLAY) {
            mAccessMap->RequestStopCapture();
            SetState(POKEMON_STATE_OUT_OF_PLAY);
        } else {
            mStateValue = 1;
            SetState(POKEMON_STATE_NEW_SPECIES);
        }
    } else if (TryStartActionState() == FALSE) {
        SetState(POKEMON_STATE_DECIDE);
    }
}

void Pokemon::SetRecordAnim() {
    int anim = POKEMON_ANIM_STAND;
    switch (mRecord->mCaptureParams->mRecordAnimKind) {
        case 1:
            anim = POKEMON_ANIM_WALK;
            break;
        case 2:
            anim = POKEMON_ANIM_ATTACK1;
            break;
        case 3:
            anim = POKEMON_ANIM_ABILITY;
            break;
        case 4:
            anim = POKEMON_ANIM_HOVER;
            break;
        case 5:
            anim = POKEMON_ANIM_FLY;
            break;
    }
    SetAnimation(anim);
}

// Rock the roll angle from side to side with random pauses
void Pokemon::UpdateWobble() {
    s32 angleStep;
    if (mStateExtraValue == 0) {
        mStateValue = mStateValue + 1;
        s32 wobbleAngle = mRecord->mDrawParams->mWobbleAngle;
        s32 angle = mAngle;
        s32 sign = ((mStateValue >> 2 & 1) != 0) ? (1) : (-1);
        angleStep = wobbleAngle * sign;
        mAngle = angleStep + angle;
        s32 pivotY = mBodyOffsetZ;
        s32 pivotX = mBodyOffsetX;
        mPivotX = pivotX;
        mPivotY = pivotY;
        if ((mStateValue - 2) % 16 == 0) {
            mStateExtraValue = (u8) MapRandomBelow(20);
        }
    } else {
        mStateExtraValue = mStateExtraValue - 1;
    }
}
