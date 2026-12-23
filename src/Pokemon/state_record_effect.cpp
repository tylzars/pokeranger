#include "Pokemon/face_heading.h"
#include "Pokemon/state_record_effect.h"
#include "Pokemon/record_effect_spawn.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/state_set.h"
#include "Effect/effect_handle.h"
#include "Math/vector_arithmetic.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/facing_point_position.h"
#include "Pokemon/anim_get.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/facing_get.h"
#include "Pokemon/overhead_effect.h"
#include "Pokemon/record_effect_stop.h"
#include "Math/map_random.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Pokemon/no_action_time.h"
#include "types.h"
#include "Character/character_handle.h"
#include "Math/wrap_radians.h"
#include "Pokemon/pokemon.h"

#pragma thumb on

// Spawns the record effect a counted number of times, then ends the state.
void Pokemon::UpdateRecordEffectState(Vec3 *move) {
    Vec3 spawnPos;
    Vec3 otherPos;
    Vec3 facingPos;
    int value;
    int secondValue;
    int thirdValue;
    if (mFlying == 0) {
        ApplyFall(move);
    }
    switch (mStep) {
        case 0:
            FaceHeading();
            switch (GetNoInKind()) {
                case SPECIES_NO_REGIROCK:
                case SPECIES_NO_REGICE:
                case SPECIES_NO_REGISTEEL:
                    mIgnoresHits = TRUE;
            }
            if (mRepeatsEffect == 0 || mRepeatRemaining == mRecord->mAttackParams->mRepeatCount) {
                SpawnOverheadEffect();
            }
            StopRecordEffect();
            mStateCounter = mRecord->mAttackParams->mEffectCountBase;
            if (mRecord->mAttackParams->mEffectCountRange != 0) {
                mStateCounter = mStateCounter + (s16) MapRandomBelow(mRecord->mAttackParams->mEffectCountRange + 1);
            }
            if (GetAnimation() == POKEMON_ANIM_WALK && mMoveKind == POKEMON_MOVE_KIND_HIDE_WHILE_MOVING &&
                mHidesWhileMoving != 0) {
                secondValue = 1;
            } else {
                secondValue = 0;
            }
            if (mWalkStandDesc != 0 && secondValue != 0) {
                SetAnimation(POKEMON_ANIM_WALK_STAND);
                mStep = 1;
                break;
            }
            if (GetAnimation() != POKEMON_ANIM_STAND_ATTACK1 && mStandAttack1Desc != 0) {
                SetAnimation(POKEMON_ANIM_STAND_ATTACK1);
                mStep = 1;
                break;
            }
            SetAnimation(POKEMON_ANIM_ATTACK1);
            mStateTimer = mRecord->mAttackParams->mEffectDelayFrameCount;
            if (mRecord->mAttackParams->mSoundMode >= ATTACK_SOUND_STREAM) {
                PlaySpeciesStreamSound();
            }
            if (mKind == POKEMON_KIND_FIELD && mRecord->mFieldParams->mAttackClearsHitKind != 0) {
                mHitKind = HIT_KIND_NONE;
            }
            mStep = 10;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData) == FALSE) {
                break;
            }
            switch (GetAnimation()) {
                case POKEMON_ANIM_WALK_STAND:
                    if (mStandAttack1Desc != 0) {
                        SetAnimation(POKEMON_ANIM_STAND_ATTACK1);
                    } else {
                        SetAnimation(POKEMON_ANIM_ATTACK1);
                    }
                    break;
                case POKEMON_ANIM_STAND_ATTACK1:
                    SetAnimation(POKEMON_ANIM_ATTACK1);
                    break;
            }
            if (GetAnimation() == POKEMON_ANIM_ATTACK1) {
                mStateTimer = mRecord->mAttackParams->mEffectDelayFrameCount;
                if (mRecord->mAttackParams->mSoundMode >= ATTACK_SOUND_STREAM) {
                    PlaySpeciesStreamSound();
                }
                if (mKind == POKEMON_KIND_FIELD && mRecord->mFieldParams->mAttackClearsHitKind != 0) {
                    mHitKind = HIT_KIND_NONE;
                }
                mStep = 10;
            }
            break;
        case 10:
            if (GetAnimation() == POKEMON_ANIM_ATTACK1 && mStateTimer == 0) {
                SpawnRecordEffect(&mRecordEffect, GetFacing(), NULL, &spawnPos);
                if (mApproachActionRequested != 0 && mApproachCancelled == 0 &&
                    IsCharacterHandleValid(&mApproachTarget) != FALSE) {
                    Pokemon *other = mApproachTarget.GetPokemon();
                    const Vec3 &otherPoint = other->GetReactionPoint(GetWazaKind());
                    otherPos = otherPoint;
                    if (IsEffectAlive(&mRecordEffect) != FALSE) {
                        value = GetPointDistance(&otherPos);
                        Vec3 spawnCopy;
                        spawnCopy = spawnPos;
                        if (value >= GetPointDistance(&spawnCopy)) {
                            AimEffectAtPoint(&mRecordEffect, &otherPos);
                        } else {
                            AimEffectAtPoint(&mRecordEffect, &spawnPos);
                        }
                    }
                }
                if (mRecord->mAttackParams->mShakeLevel != 0) {
                    StartMapShake(mRecord->mAttackParams->mShakeLevel);
                }
                mStep = 11;
            }
        case 11:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                switch (GetAnimation()) {
                    case POKEMON_ANIM_ATTACK1:
                        mStateCounter = mStateCounter - 1;
                        if (mStateCounter <= 0) {
                            if (mAttack1StandDesc != 0) {
                                SetAnimation(POKEMON_ANIM_ATTACK1_STAND);
                            } else {
                                SetAnimation(POKEMON_ANIM_STAND);
                            }
                            if (mState != POKEMON_STATE_KEPT_RECORD_EFFECT &&
                                mState != POKEMON_STATE_WEIGHTED_SMOKE_EFFECT) {
                                StopRecordEffect();
                            }
                            if (mKind == POKEMON_KIND_FIELD) {
                                mHitKind = HIT_KIND_CAPTURE;
                            }
                        } else {
                            mStateTimer = mRecord->mAttackParams->mEffectDelayFrameCount;
                            if (mRecord->mAttackParams->mSoundMode == ATTACK_SOUND_STREAM_EVERY_REPEAT) {
                                PlaySpeciesStreamSound();
                            }
                            mStep = 10;
                        }
                        if (mRecord->mAttackParams->mEffectId == 1) {
                            StopRecordEffect();
                        }
                        break;
                    case 9:
                        SetAnimation(POKEMON_ANIM_STAND);
                        break;
                }
                if (GetAnimation() == POKEMON_ANIM_STAND) {
                    if (mApproachActionRequested != 0 && mApproachCancelled == 0 &&
                        IsCharacterHandleValid(&mApproachTarget) != FALSE) {
                        value = GetWazaKind();
                        secondValue = GetWazaLevel();
                        thirdValue = GetCharacterPartyIndex();
                        TryStartCharacterReaction(&mApproachTarget, value, secondValue, thirdValue);
                    }
                    value = GetNoActionTime();
                    if (mNoActionTimer < value) {
                        mNoActionTimer = value;
                    }
                    value = GetNoActionTime();
                    if (mGroupTurnBlockTimer < value) {
                        mGroupTurnBlockTimer = value;
                    }
                    mIgnoresHits = FALSE;
                    if (mRepeatsEffect != 0 && mRepeatRemaining != 0) {
                        mRepeatRemaining = mRepeatRemaining - 1;
                        if (mRepeatRemaining != 0) {
                            value = MapRandomBelow(2) != 0 ? RADIANS_QUARTER_TURN : -RADIANS_QUARTER_TURN;
                            mHeading = WrapRadians(value + mHeading);
                            FaceHeading();
                            SetState(POKEMON_STATE_RECORD_EFFECT);
                            break;
                        }
                    }
                    SetState(POKEMON_STATE_DECIDE);
                }
            } else if (mKind == POKEMON_KIND_CAPTURE && GetAnimation() == POKEMON_ANIM_ATTACK1 &&
                       mRecord->mAttackParams->mEffectId == 4) {
                const Vec3 &backward = GetAngleVector(WrapRadians(mEffectHeading + RADIANS_HALF_TURN));
                Vec3 push;
                Vec3 scaled;
                Vec3 direction;
                direction = backward;
                scaled = *ScaleVec(&direction, 64);
                push = *DivideVec(&scaled, 0x1000);
                CopyVec(move, &push);
                if (IsEffectAlive(&mRecordEffect) != FALSE) {
                    facingPos = GetFacingPointPosition(GetFacing());
                    PlaceFollowEffect(&mRecordEffect, &facingPos);
                }
            }
            break;
    }
}
