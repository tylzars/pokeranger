#include "main/code_02041584.h"
#include "main/code_020378d0.h"
#include "main/code_020375f0.h"
#include "main/code_0203041c.h"
#include "main/code_0203f27c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0206efd8.h"
#include "main/code_020b132c.h"
#include "main/code_02040018.h"
#include "main/code_02041028.h"
#include "main/code_02041714.h"
#include "main/code_02041724.h"
#include "main/code_020415d8.h"
#include "main/code_020426a4.h"
#include "main/code_02042acc.h"
#include "main/code_02044ab4.h"
#include "main/code_0204307c.h"
#include "main/code_02042e7c.h"
#include "main/code_02042b8c.h"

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
            if (GetAnimation() == 1 && mMoveKind == 9 && mHidesWhileMoving != 0) {
                secondValue = 1;
            } else {
                secondValue = 0;
            }
            if (mWalkStandDesc != 0 && secondValue != 0) {
                SetAnimation(7);
                mStep = 1;
                break;
            }
            if (GetAnimation() != 8 && mStandAttack1Desc != 0) {
                SetAnimation(8);
                mStep = 1;
                break;
            }
            SetAnimation(3);
            mStateTimer = mRecord->mAttackParams->mEffectDelayFrameCount;
            if (mRecord->mAttackParams->mSoundMode >= 1) {
                PlaySpeciesStreamSound();
            }
            if (mKind == 0 && mRecord->mFieldParams->mAttackClearsHitKind != 0) {
                mHitKind = 0;
            }
            mStep = 10;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData) == FALSE) {
                break;
            }
            switch (GetAnimation()) {
                case 7:
                    if (mStandAttack1Desc != 0) {
                        SetAnimation(8);
                    } else {
                        SetAnimation(3);
                    }
                    break;
                case 8:
                    SetAnimation(3);
                    break;
            }
            if (GetAnimation() == 3) {
                mStateTimer = mRecord->mAttackParams->mEffectDelayFrameCount;
                if (mRecord->mAttackParams->mSoundMode >= 1) {
                    PlaySpeciesStreamSound();
                }
                if (mKind == 0 && mRecord->mFieldParams->mAttackClearsHitKind != 0) {
                    mHitKind = 0;
                }
                mStep = 10;
            }
            break;
        case 10:
            if (GetAnimation() == 3 && mStateTimer == 0) {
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
                    case 3:
                        mStateCounter = mStateCounter - 1;
                        if (mStateCounter <= 0) {
                            if (mAttack1StandDesc != 0) {
                                SetAnimation(9);
                            } else {
                                SetAnimation(0);
                            }
                            if (mState != POKEMON_STATE_KEPT_RECORD_EFFECT &&
                                mState != POKEMON_STATE_WEIGHTED_SMOKE_EFFECT) {
                                StopRecordEffect();
                            }
                            if (mKind == 0) {
                                mHitKind = 1;
                            }
                        } else {
                            mStateTimer = mRecord->mAttackParams->mEffectDelayFrameCount;
                            if (mRecord->mAttackParams->mSoundMode == 2) {
                                PlaySpeciesStreamSound();
                            }
                            mStep = 10;
                        }
                        if (mRecord->mAttackParams->mEffectId == 1) {
                            StopRecordEffect();
                        }
                        break;
                    case 9:
                        SetAnimation(0);
                        break;
                }
                if (GetAnimation() == 0) {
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
            } else if (mKind == 2 && GetAnimation() == 3 && mRecord->mAttackParams->mEffectId == 4) {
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
