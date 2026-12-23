#include "Pokemon/pokemon_state_set.h"
#include "Pokemon/pokemon_position_and_distance.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/hit_rate.h"
#include "Sound/sound_mgr.h"
#include "Pokemon/pokemon_data_table.h"
#include "Character/character_mgr.h"
#include "Character/character_handle.h"
#include "Character/spawns_from_character.h"
#include "Pokemon/pokemon_effect_spawns.h"
#include "Pokemon/pokemon_record_values.h"
#include "Math/map_random.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Pokemon/pokemon_hit.h"
#include "Pokemon/random_target_and_action.h"
#include "Map/map_origin_get.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Save/game_data.h"
#include "Yakumono/yakumono.h"
#include "Map/map.h"

// Resets the per-action flags and values to their starting values.
void Pokemon::ResetActionFields() {
    mAnim.mStepsPerCall = 1;
    SetTouchable(TRUE);
    mRunning = FALSE;
    mFootstepsEnabled = 0;
    mVelocityY = 0;
    mFallAccel = mBaseFallAccel;
    mSpawnsEffect7a = 0;
    mLineHitIgnored = 0;
    mIgnoresHits = 0;
    mSightedLineEnd = 0;
    mStopFollowingRequested = 0;
    mRepeatsEffect = 0;
    mHoldRest = FALSE;
    mRepeatRemaining = mRecord->mAttackParams->mRepeatCount;
    if (mKind == POKEMON_KIND_FIELD) {
        mHitKind = HIT_KIND_CAPTURE;
        return;
    }
    if (mKind == POKEMON_KIND_CAPTURE) {
        if (mMoveKind == POKEMON_MOVE_KIND_HARMFUL_BODY) {
            mAttackStrength = mRecord->mAttackParams->mAttackStrength;
            mHitKind = HIT_KIND_KNOCKBACK;
        } else {
            mHitKind = HIT_KIND_NONE;
        }
        mAfterimageSpacing = mRecord->mDrawParams->mAfterimageSpacing;
        mCapturable = 1;
        return;
    }
    if (mKind == POKEMON_KIND_FOLLOWER) {
        mClaimed = 0;
        if (mApproachActionRequested != 0) {
            mApproachActionRequested = 0;
            mApproachActionDone = 1;
        }
    }
}

void Pokemon::ClearCaptureBlockedFlag() {
    mPokemonFlags &= ~POKEMON_FLAG_CAPTURE_BLOCKED;
}

void Pokemon::PlayFgmByKind() {
    switch (mRecord->mCaptureParams->mFgmKind) {
        case FLYING_SOUND_NORMAL:
            mFgmHandle[0].Play(SE_FLYINGBALL);
            break;
        case FLYING_SOUND_HEAVY:
            mFgmHandle[0].Play(SE_FLYINGBALL_HEAVY);
            break;
        case FLYING_SOUND_LIGHT:
            mFgmHandle[0].Play(SE_FLYINGBALL_LIGHT);
            break;
    }
}

BOOL Pokemon::IsDeoxysOtherThanN() {
    switch (GetCharacterId()) {
        case SPECIES_DEOXYS_A_TO_N:
        case SPECIES_DEOXYS_A_OUT_OF_PLAY:
        case SPECIES_DEOXYS_D_TO_N:
        case SPECIES_DEOXYS_D_OUT_OF_PLAY:
        case SPECIES_DEOXYS_S_TO_N:
        case SPECIES_DEOXYS_S_OUT_OF_PLAY:
            return TRUE;
    }
    return FALSE;
}

// For kind 2, also sets whether hits and line hits are ignored in the new state.
void Pokemon::SetState(s32 state) {
    mState = state;
    mStep = 0;
    if (mKind == POKEMON_KIND_CAPTURE) {
        switch (state) {
            case POKEMON_STATE_DROP_SHAKE:
            case POKEMON_STATE_NEW_SPECIES:
            case POKEMON_STATE_RANDOM_EFFECT:
            case POKEMON_STATE_START_EFFECT_SERIES:
            case POKEMON_STATE_SPAWN_FLANKS:
            case POKEMON_STATE_AIMED_EFFECT:
                mIgnoresHits = 1;
                break;
            default:
                mIgnoresHits = 0;
                break;
        }
        switch (state) {
            case POKEMON_STATE_HOP_THEN_RUN:
            case POKEMON_STATE_HOP_BACK:
            case 59:
            case POKEMON_STATE_KNOCKBACK:
                mLineHitIgnored = 1;
                break;
            default:
                mLineHitIgnored = 0;
                break;
        }
    }
}

// Some move kinds always rest in the air, some only while above the ground, all others on the ground.
s32 Pokemon::GetRestState() {
    switch (mMoveKind) {
        case 15:
        case 17:
        case POKEMON_MOVE_KIND_WEAVE_FLY:
        case 19:
        case POKEMON_MOVE_KIND_HOVER:
        case POKEMON_MOVE_KIND_ZIGZAG_FLY:
        case POKEMON_MOVE_KIND_GLIDE_RANDOM_HEIGHT:
        case POKEMON_MOVE_KIND_RANDOM_BOB:
            return POKEMON_STATE_AIR_REST;
        case POKEMON_MOVE_KIND_STEADY_HEIGHT:
        case POKEMON_MOVE_KIND_RISE_AND_FALL:
        case POKEMON_MOVE_KIND_GLIDE:
        case POKEMON_MOVE_KIND_SLOPE:
            if (GetPosition()->y > 0) {
                return POKEMON_STATE_AIR_REST;
            }
            break;
    }
    return POKEMON_STATE_GROUND_REST;
}

// Some move kinds always rest in the air, some only while above the ground, all others on the ground.
s32 Pokemon::GetUnreactingRestState() {
    switch (mMoveKind) {
        case 15:
        case 17:
        case POKEMON_MOVE_KIND_WEAVE_FLY:
        case 19:
        case POKEMON_MOVE_KIND_HOVER:
        case POKEMON_MOVE_KIND_ZIGZAG_FLY:
        case POKEMON_MOVE_KIND_GLIDE_RANDOM_HEIGHT:
        case POKEMON_MOVE_KIND_RANDOM_BOB:
            return POKEMON_STATE_UNREACTING_AIR_REST;
        case POKEMON_MOVE_KIND_STEADY_HEIGHT:
        case POKEMON_MOVE_KIND_RISE_AND_FALL:
        case POKEMON_MOVE_KIND_GLIDE:
        case POKEMON_MOVE_KIND_SLOPE:
            if (GetPosition()->y > 0) {
                return POKEMON_STATE_UNREACTING_AIR_REST;
            }
            break;
    }
    return POKEMON_STATE_UNREACTING_GROUND_REST;
}

s32 Pokemon::GetRecordEffectState() {
    if (mState == POKEMON_STATE_RECORD_EFFECT) {
        return 0;
    }
    if (mState == POKEMON_STATE_KEPT_RECORD_EFFECT) {
        return 0;
    }
    switch (mMoveKind) {
        case 0x1b:
        case POKEMON_MOVE_KIND_HIDDEN_NO_SHADOW:
            if (mHidden != 0) {
                return 0;
            }
    }
    if (GetNoInKind() == SPECIES_NO_BOOMANDA && GetPosition()->y > 0) {
        return 0;
    }
    return POKEMON_STATE_RECORD_EFFECT;
}

void Pokemon::StartCapturedState() {
    mCaptureStarted = 1;
    SetCollisionEnabled(FALSE);
    StopRecordEffect();
    StopEffects();
    StopFollowEffectsByOwner(&mAccessMap->mEffectMgr, this);
    SetState(POKEMON_STATE_CAPTURED);
}

void Pokemon::StartSpinState() {
    mAfterimageSpacing = mRecord->mDrawParams->mAfterimageSpacing;
    mAnim.mStepsPerCall = 1;
    if (TryStartActionState() == FALSE) {
        StopEffects();
        SetState(POKEMON_STATE_SPIN);
    }
}

// Sends the Pokemon running to a random point near one edge of the view.
s32 Pokemon::StartRunToViewEdge() {
    Vec3 seenPos;
    s32 angle;
    s32 distance;
    s32 side;
    if (mKind == POKEMON_KIND_CAPTURE) {
        // In a capture, where the line is seen narrows down which edge can be picked.
        if (FindLineEndInSight(this, &seenPos, &angle, &distance) != FALSE) {
            side = GetPokemonHeadingQuadrant(angle);
            switch (side) {
                case 0:
                    side = MapRandomBelow(2) == 0 ? 2 : 1;
                    break;
                case 1:
                    side = MapRandomBelow(2) == 0 ? 3 : 1;
                    break;
                case 2:
                    side = MapRandomBelow(2) == 0 ? 3 : 0;
                    break;
                case 3:
                    side = MapRandomBelow(2) == 0 ? 2 : 0;
                    break;
            }
        } else {
            side = MapRandomBelow(4);
        }
    } else {
        side = MapRandomBelow(4);
    }
    Vec3 target = GetMapOrigin(&mAccessMap);
    s32 margin = 16 - mStateValue;
    s32 width = 0x100 - margin;
    s32 height = 0xc0 - margin;
    switch (side) {
        case 0:
            target.x += margin << 9;
            target.z += MapRandomBelow(height) << 9;
            break;
        case 1:
            target.x += width << 9;
            target.z += MapRandomBelow(height) << 9;
            break;
        case 2:
            target.x += MapRandomBelow(width) << 9;
            target.z += margin << 9;
            break;
        default:
            target.x += MapRandomBelow(width) << 9;
            target.z += height << 9;
            break;
    }
    if (mFlying != 0) {
        target.z += GetRandomHeight();
    }
    mTarget.x = target.x;
    mTarget.y = target.y;
    mTarget.z = target.z;
    mTargetSet = TRUE;
    mRunning = TRUE;
    if ((s32) mNoActionTimer < 60) {
        mNoActionTimer = 60;
    }
    SetState(POKEMON_STATE_RUN_TO_VIEW_EDGE);
    return 1;
}

s32 Pokemon::PickFollowerTargetState() {
    if (mState != POKEMON_STATE_FOLLOWER_TARGET) {
        Pokemon *follower = FindNearestFollower();
        if (follower != NULL) {
            SetCharacterHandle(&mOtherObject, follower);
            return POKEMON_STATE_FOLLOWER_TARGET;
        }
    }
    return 0;
}

// Finds the nearest kind 1 Pokemon of a species not excluded, within the far distance; else NULL.
Pokemon *Pokemon::FindNearestFollower() {
    Pokemon *nearest = NULL;
    s32 bestDistance = 0x7fffffff;
    Pokemon *other = mList->mFirst;
    while (other != NULL) {
        if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 &&
            other->mKind == POKEMON_KIND_FOLLOWER) {
            PokemonDataTable *table = gPokemonDataTable;
            if (table->IsExcludedSpecies(other->GetCharacterId()) == FALSE) {
                Vec3 *positionForX = GetPosition();
                Vec3 *otherForX = other->GetPosition();
                Vec3 *positionForZ = GetPosition();
                Vec3 *otherForZ = other->GetPosition();
                s32 distance = ComputeLength2D(positionForX->x - otherForX->x, positionForZ->z - otherForZ->z);
                if (distance < bestDistance) {
                    nearest = other;
                    bestDistance = distance;
                }
            }
        }
        other = other->mNext;
    }
    if (bestDistance > GetFarDistance()) {
        nearest = NULL;
    }
    return nearest;
}

void Pokemon::HideInObject(Pokemon *object) {
    mHiddenInObject = 1;
    SetCharacterHandle(&mOtherObject, object);
    if (GetNoInKind() == SPECIES_NO_SUIKUN) {
        mHiddenInObjectTimer = 0x1770;
    } else {
        mHiddenInObjectTimer = 0x21c;
    }
    mHidden = 1;
    SetCollisionEnabled(FALSE);
    mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    mShadow.mHidden = 1;
    if ((object->mCharacterFlags & CHARACTER_FLAG_MAP_TINT3_DISABLED) != 0) {
        mCharacterFlags |= CHARACTER_FLAG_MAP_TINT3_DISABLED;
    } else {
        mCharacterFlags &= ~CHARACTER_FLAG_MAP_TINT3_DISABLED;
    }
    SetState(POKEMON_STATE_SPAWN_PAIR);
    mStep = 10;
}

BOOL Yakumono::HasTargetPoint() {
    YakumonoListEntry *listData = mListEntry;
    int targetFlag;
    if (listData != NULL) {
        targetFlag = listData->mTargetPointKind;
    } else {
        targetFlag = 0;
    }
    if (targetFlag != 0) {
        return TRUE;
    }
    return FALSE;
}
