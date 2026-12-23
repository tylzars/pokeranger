#include "main/code_02031ef0.h"
#include "main/code_020346f0.h"
#include "main/code_0203f27c.h"
#include "main/code_02041210.h"
#include "main/code_0204204c.h"
#include "main/code_02042e7c.h"
#include "main/code_020319dc.h"
#include "main/code_0203fe78.h"
#include "main/code_0206eb08.h"
#include "main/code_0206efd8.h"
#include "main/code_020378d0.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fe8c.h"
#include "main/code_020413cc.h"
#include "main/code_02044aa0.h"
#include "main/code_0204487c.h"
#include "main/code_020a5c54.h"
#include "main/code_02021cc0.h"
#include "main/code_02041bf4.h"
#include "main/code_02003260.h"
#include "main/code_02041ce8.h"
#include "main/code_020415d8.h"
#include "main/code_02041624.h"
#include "main/code_0204307c.h"
#include "main/code_0204198c.h"
#include "main/code_0203a91c.h"
#include "main/code_02040d7c.h"
#include "main/code_020567c4.h"
#include "main/code_02040018.h"
#include "main/code_02041324.h"
#include "main/code_020414fc.h"
#include "main/code_02041584.h"
#include "main/code_02041714.h"
#include "main/code_02041724.h"
#include "main/code_020426a4.h"
#include "main/code_02042d84.h"
#include "main/code_0203041c.h"
#include "main/code_0203a618.h"
#include "main/code_0203fd6c.h"
#include "main/code_02044934.h"
#include "main/code_020b132c.h"
#include "code_020c1b28.h"
#include "main/code_02047210.h"

#pragma thumb on

void Pokemon::UpdateState64(Vec3 *move) {
    s32 facing;
    ApplyFall(move);
    switch (mStep) {
        case 0:
            mFallAccel = mBaseFallAccel;
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            mAnim.mStepsPerCall = 2;
            mStateCounter = mStateValue;
            mStateTimer = 0;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                s32 oldFacing = GetFacing();
                mStateTimer = 30;
                if (oldFacing == 0) {
                    facing = 3;
                } else {
                    facing = 0;
                }
                SetFacing(facing);
                mHeading = GetFacingHeading(facing);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect7a();
            }
            if (mStateCounter != 0) {
                mStateCounter--;
                if (mStateCounter == 0) {
                    SetEffect152(0);
                    SetAnimation(0);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
}

void Pokemon::UpdateState65(Vec3 *move) {
    ClearCaptureBlockedFlag();
}

void Pokemon::UpdateConditionWaitState(Vec3 *move) {
    if (mStep == 0) {
        ClearCaptureBlockedFlag();
        SetAnimation(0);
        ApplyFall(move);
        if ((mPokemonFlags & POKEMON_FLAG_CONDITION2) == 0) {
            SetState(POKEMON_STATE_DECIDE);
        }
    }
}

// Floats inside an effect for a set time, bobbing for most species, then lets go of it and falls.
void Pokemon::UpdateFloatState(Vec3 *move) {
    Vec3 effectPos;
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(0);
            mStateTimer = 20;
            mLineLoopCount = 0;
            EffectHandleResult startHandle = SpawnSizedEffectPart(0);
            mStateEffect = startHandle;
            SetEffectUniformScale(&mStateEffect, mStateExtraValue);
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                EffectHandleResult partHandle = SpawnSizedEffectPart(1);
                mStateEffect = partHandle;
                SetEffectUniformScale(&mStateEffect, mStateExtraValue);
                mStateTimer = mStateValue;
                mStep = 2;
            }
            break;
        case 2:
            if (mStateTimer != 0) {
                if (ShouldSkipHop() == FALSE) {
                    // The line loop count serves as the bob's angle here.
                    move->y += gSinCosTable[((mLineLoopCount & 0xffff) >> 4) * 2] / 32;
                    mLineLoopCount += 0x222;
                    if (move->y < 0) {
                        if (move->y + GetPosition()->y < 0) {
                            move->y = 0;
                        }
                    }
                    if (move->y > 0) {
                        if (move->y + GetPosition()->y > 0x1000) {
                            move->y = 0;
                        }
                    }
                }
                SetVec(&effectPos, 0, mBodyOffsetY, 1);
                if (IsEffectAlive(&mStateEffect) != FALSE) {
                    PlaceFollowEffect(&mStateEffect, &effectPos);
                }
            } else {
                StopEffects();
                EffectHandleResult endHandle = SpawnSizedEffectPart(2);
                mStateEffect = endHandle;
                SetEffectUniformScale(&mStateEffect, mStateExtraValue);
                mStateTimer = 20;
                mStep = 3;
            }
            break;
        case 3:
            if (mStateTimer == 0) {
                ResetActionFields();
                mStep = 4;
            }
            break;
        case 4:
            ApplyFall(move);
            if (GetPosition()->y <= 0) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Slides back with a fading hit velocity, hopping and spinning, then recovers.
void Pokemon::UpdateKnockbackState(Vec3 *move) {
    u32 facing = mFacing;
    Vec3 velocity;
    Vec3 scaled;
    Vec3 copy;
    velocity.x = mHitVelocity.x;
    velocity.y = mHitVelocity.y;
    velocity.z = mHitVelocity.z;
    copy = velocity;
    scaled = *ScaleVec(&copy, 0xf31);
    CopyVec(&velocity, &scaled);
    CopyVec(&mHitVelocity, &velocity);
    AddToVec(move, velocity);
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(0);
            mStateTimer = mStateValue / 2;
            // One that skips the hop only spins while it slides.
            if (ShouldSkipHop() != FALSE) {
                mStep = 10;
                break;
            }
            mVelocityY = 0x200;
            mFallAccel = ComputeFallAccel(this, 0x800);
            PlayWazaSound(gWazaSound, 0x204f);
            mStep = 1;
            break;
        case 1:
            move->y = move->y + mVelocityY;
            if (mStateTimer == 0) {
                mFallAccel = ComputeFallAccel(this, 0x800);
                mStep = 2;
            }
            if ((mUpdateFrames & 3) == 0) {
                facing++;
                if (facing >= 4) {
                    facing = 0;
                }
            }
            break;
        case 2:
            if (mVelocityY < 0) {
                mFallAccel = ComputeFallAccel(this, 75);
                mStep = 3;
            }
        case 3:
            if (GetPosition()->y > 0) {
                ApplyFall(move);
            } else {
                mStateTimer = 30;
                mStep = 100;
            }
            if ((mUpdateFrames & 0xf) == 0) {
                facing++;
                if (facing >= 4) {
                    facing = 0;
                }
            }
            break;
        case 10:
            if (mStateTimer == 0) {
                mStateTimer = 30;
                mStep = 100;
            }
            if ((mUpdateFrames & 3) == 0) {
                facing++;
                if (facing >= 4) {
                    facing = 0;
                }
            }
            break;
        case 100:
            if (mStateTimer == 0) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
    SetFacing(facing);
    mHeading = GetFacingHeading(facing);
    mToonShaded = (mUpdateFrames & 3) == 0 ? 1 : 0;
}

void Pokemon::UpdatePausedState(Vec3 *move) {
    Vec3 *worldPos;
    Map *map;
    ApplyFall(move);
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetSizedEffect14e(1);
            mAnim.mFlags |= ANIM_FLAG_PAUSED;
            mStateTimer = mStateValue;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                if (HasFreeWazaPlayer(gWazaSound) != FALSE) {
                    PlayWazaSound(gWazaSound, 0x2049);
                }
                worldPos = GetShapePosition();
                map = gMapMgr->mCurrentMap;
                if (map != NULL && map->mCaptureLine != NULL) {
                    SpawnCyanLineParticles(map->mCaptureLine, worldPos);
                }
                mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
                SetSizedEffect14e(0);
                mState69HitIgnoreTimer = 60;
                SetAnimation(0);
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Slides away spinning, then drifts in small circles with a slower spin before deciding again.
void Pokemon::UpdatePushSpinState(Vec3 *move) {
    u32 facing;
    s32 value;
    ApplyFall(move);
    facing = mFacing;
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(0);
            mStateTimer = 3;
            mStep = 1;
        case 1:
            AddToVec(move, mHitVelocity);
            if (mStateTimer == 0) {
                mTurnHeading = MapRandomSigned(0x3244);
                mStateTimer = 120;
                mStep = 2;
            }
            if ((mStateTimer & 1) == 0) {
                facing++;
                if (facing >= 4) {
                    facing = 0;
                }
            }
            SetFacing(facing);
            return;
        case 2:
            if ((mStateTimer & 3) == 0) {
                facing++;
                if (facing >= 4) {
                    facing = 0;
                }
            }
            SetFacing(facing);
            if (mStateTimer == 0) {
                SetState(POKEMON_STATE_DECIDE);
                return;
            }
            mTurnHeading += 0x1ac;
            mTurnHeading = WrapRadians(mTurnHeading);
            value = LookupSin(mTurnHeading);
            move->x += value >> 5;
            move->z += LookupCos(mTurnHeading) >> 5;
            return;
    }
}

void Pokemon::UpdateHitBounceState(Vec3 *move) {
    ApplyFall(move);
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(0);
            mStateTimer = mStateValue;
            mStep = 1;
            mVelocityY = 0;
            mFallAccel = mBaseFallAccel;
            break;
        case 1:
            if (mStateTimer == 0) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
    if (GetNoInKind() != 82 && (s32) mStateTimer >= 8 && (mUpdateFrames & 7) == 0) {
        move->y += 0x800;
    }
    if ((mUpdateFrames & 0x1f) == 0) {
        SpawnCondition2Effect();
    }
}

void Pokemon::UpdateState72(Vec3 *move) {
    u32 facing;
    ApplyFall(move);
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(0);
            mStateTimer = 15;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                mStateTimer = 60;
                mStep = 2;
            } else {
                move->x = mHitVelocity.x;
                move->z = mHitVelocity.z;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
    facing = mFacing;
    if ((mUpdateFrames & 1) == 0) {
        facing++;
        if (facing >= 4) {
            facing = 0;
        }
    }
    SetFacing(facing);
}

void Pokemon::UpdateLookAroundState(Vec3 *move) {
    s32 facing;
    ApplyFall(move);
    facing = mFacing;
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SpawnEffect79();
            if (facing == 1) {
                facing = 0;
            }
            if (facing == 2) {
                facing = 3;
            }
            SetFacing(facing);
            SetAnimation(0);
            mStateTimer = 60;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
    if ((mUpdateFrames & 0xf) == 0) {
        SetFacing(facing == 0 ? 3 : 0);
    }
}

// Turns from side to side in place, hovering for most species, and is nudged back from the screen edges.
void Pokemon::UpdateHeldState(Vec3 *move) {
    Vec3 focus;
    Vec3 focusOut;
    s32 value;
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            mAnim.mStepsPerCall = 2;
            mStateCounter = mStateValue;
            mStateTimer = 0;
            mStep = 1;
            break;
        case 1:
        case 10:
            if (mStateTimer == 0) {
                s32 oldFacing = GetFacing();
                mStateTimer = 30;
                if (oldFacing == 0) {
                    value = 3;
                } else {
                    value = 0;
                }
                SetFacing(value);
                mHeading = GetFacingHeading(value);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect7a();
            }
            // The countdown that ends this state runs only in the second phase.
            if ((s32) mStep >= 10) {
                if (mStateCounter != 0) {
                    mStateCounter--;
                    if (mStateCounter == 0) {
                        mVelocityY = 0;
                        SetEffect152(0);
                        if (GetPosition()->y > 0) {
                            mStep = 20;
                        } else {
                            SetState(POKEMON_STATE_DECIDE);
                        }
                    }
                }
            }
            value = GetNoInKind();
            if (value != 28 && value != 29) {
                if (GetPosition()->y < 0x2800) {
                    move->y = move->y + 0x800;
                }
            }
            ScreenPoint screenPos = GetMapScreenPosition(&mAccessMap, GetPosition());
            if (screenPos.mX < 32 || screenPos.mX > 224 || screenPos.mY < 52 || screenPos.mY > 160) {
                focusOut = GetFocusPosition(this);
                focus = focusOut;
                AddHeadingStep(move, 1000, GetPointHeading(&focus));
            }
            break;
        case 20:
            mVelocityY += mBaseFallAccel;
            move->y = mVelocityY;
            if (move->y + GetPosition()->y < 0) {
                move->y = -GetPosition()->y;
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Runs a chase: a short wind-up, then a run at the player or the line.
void Pokemon::UpdateChaseState(Vec3 *move) {
    s32 heading;
    s32 distance;
    Vec3 targetPos;
    Vec3 selfPos;
    Vec3 goalPos;
    BOOL outsideHomeArea = FALSE;
    Vec3 *playerPos;
    Vec3 *goal;
    s32 value;
    s32 moveResult;
    // Keep facing the target during the wind-up.
    if ((s32) mStep > 0 && (s32) mStep < 10) {
        if (mKind == 0) {
            TurnTowardPlayer();
        } else {
            if (mChaseEndsInEffect == 0 && FindLineEndInSight(this, &targetPos, &heading, &distance) != FALSE) {
                mTarget.x = targetPos.x;
                mTarget.y = targetPos.y;
                mTarget.z = targetPos.z;
            }
            TurnTowardTarget();
        }
    }
    switch (mStep) {
        case 0:
            mStateCounter = 0;
            SpawnOverheadEffect();
            PlaySpeciesStreamSound();
            ResetMoveState();
            // The wind-up animation depends on how the Pokemon moves.
            switch (mMoveKind) {
                case 15:
                    if (mChaseEndsInEffect != 0) {
                        SetMoveAnimation();
                        mStep = 10;
                    } else {
                        SetAnimation(5);
                        mStateTimer = 60;
                        mStep = 1;
                    }
                    break;
                case 3:
                case 5:
                case 38:
                    if (mChaseEndsInEffect != 0) {
                        SetAnimation(5);
                        mStep = 10;
                    } else if (mAnimData10 != 0) {
                        SetAnimation(10);
                        mStep = 2;
                    } else {
                        SetAnimation(5);
                        mStep = 10;
                    }
                    break;
                default:
                    if (mChaseEndsInEffect != 0) {
                        SetMoveAnimation();
                        mStep = 10;
                    } else if (mAnimData5 != 0) {
                        SetAnimation(5);
                        mStep = 3;
                    } else {
                        SetMoveAnimation();
                        mStep = 10;
                    }
                    break;
            }
            break;
        case 1:
            if (mStateTimer == 0) {
                SetMoveAnimation();
                mStep = 10;
            }
            break;
        case 2:
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                SetAnimation(5);
                mStep = 10;
            }
            break;
        case 3:
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                SetMoveAnimation();
                mStep = 10;
            }
            break;
        case 10:
            value = mStateValue;
            if (value != 0) {
                mStateTimer = value;
            } else {
                mStateTimer = 180;
            }
            mStep = 11;
        case 11:
            // Run at the target; a chase of the player stops outside the home area, unless that is ignored.
            if (mKind == 0) {
                playerPos = GetPlayerPosition();
                mTarget.x = playerPos->x;
                mTarget.y = playerPos->y;
                mTarget.z = playerPos->z;
                distance = GetPlayerDistance();
                if (mIgnoresHomeArea == 0) {
                    selfPos = *GetPosition();
                    if (IsInHomeArea(&selfPos) == FALSE) {
                        outsideHomeArea = TRUE;
                    }
                    goal = &mTarget;
                    goalPos = *goal;
                    if (IsInHomeArea(&goalPos) == FALSE) {
                        outsideHomeArea = TRUE;
                    }
                }
            } else if (mChaseEndsInEffect == 0 && FindLineEndInSight(this, &targetPos, &heading, &distance) != FALSE) {
                mTarget.x = targetPos.x;
                mTarget.y = targetPos.y;
                mTarget.z = targetPos.z;
            } else {
                distance = GetTargetDistance();
            }
            moveResult = AdvanceMove(move, GetRunSpeed());
            mStateCounter++;
            // A chase that ends in an effect counts as arrived from farther away the longer it has run.
            if (mChaseEndsInEffect != 0) {
                value = (mStateCounter >> 5) << 9;
                value = value + (GetShapeExtent() + 0x2000);
                if (distance < value) {
                    SetState(POKEMON_STATE_RECORD_EFFECT);
                    break;
                }
            }
            if (mStateTimer == 0 || moveResult != 0 || outsideHomeArea != 0) {
                if (moveResult != 0) {
                    if ((s32) mNoActionTimer < 120) {
                        mNoActionTimer = 120;
                    }
                }
                if (mChaseEndsInEffect != 0) {
                    SetState(POKEMON_STATE_RECORD_EFFECT);
                } else if (mAnimData11 != 0) {
                    SetAnimation(11);
                    mStep = 100;
                } else {
                    SetState((u16) GetUnreactingRestState());
                }
            }
            break;
        case 100:
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                SetState((u16) GetUnreactingRestState());
            }
            break;
    }
    // Some move kinds leave a trail of effects while chasing.
    if ((s32) mStep < 100) {
        if (mMoveKind == 3 || mMoveKind == 38) {
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect78();
            }
        }
    }
}

// Runs at the player or the end of the line until it gets there or time is up, then rests.
void Pokemon::UpdateRunToTargetState(Vec3 *move) {
    s32 heading;
    s32 distance;
    Vec3 targetPos;
    s32 reach;
    BOOL reached = FALSE;
    Vec3 *playerPos;
    s32 moveResult;
    switch (mStep) {
        case 0:
            ResetMoveState();
            SetMoveAnimation();
            mStateTimer = 180;
            mStep = 10;
            break;
        case 10:
            reach = (mRecord->mBodyRadius << 10) + 0x2000;
            if (mKind == 0) {
                playerPos = GetPlayerPosition();
                mTarget.x = playerPos->x;
                mTarget.y = playerPos->y;
                mTarget.z = playerPos->z;
                distance = GetPlayerDistance();
                if (distance < reach) {
                    reached = TRUE;
                }
            } else if (FindLineEndInSight(this, &targetPos, &heading, &distance) != FALSE) {
                mTarget.x = targetPos.x;
                mTarget.y = targetPos.y;
                mTarget.z = targetPos.z;
                if (distance < reach) {
                    reached = TRUE;
                }
            } else {
                SetState(POKEMON_STATE_DECIDE);
            }
            moveResult = AdvanceMove(move, GetRunSpeed());
            if (mStateTimer == 0 || moveResult != 0 || reached != 0) {
                if ((s32) mNoActionTimer < 600) {
                    mNoActionTimer = 600;
                }
                SetState(POKEMON_STATE_UNREACTING_GROUND_REST);
            }
            break;
    }
}

// Runs a charge: aim at a point past the player or line, rush it, then rest.
void Pokemon::UpdateRunPastState(Vec3 *move) {
    s32 heading;
    s32 distance;
    Vec3 targetPos;
    Vec3 goal;
    Vec3 direction;
    Vec3 playerPos;
    Vec3 goalCopy;
    s32 value;
    s32 deltaZ;
    s32 sineOrAngle;
    Vec3 *goalPtr;
    targetPos.z = 0;
    targetPos.y = 0;
    targetPos.x = 0;
    goal.z = 0;
    goal.y = 0;
    goal.x = 0;
    switch (mStep) {
        case 0:
            SpawnOverheadEffect();
            // The aim point lies past the player, on the side away from the Pokemon.
            if (mKind == 0) {
                value = GetPosition()->x - GetPlayerPosition()->x;
                deltaZ = GetPosition()->z - GetPlayerPosition()->z;
                heading = WrapRadians(FX_Atan2(value, deltaZ));
                playerPos = *GetPlayerPosition();
                CopyVec(&goal, &playerPos);
                sineOrAngle = LookupSin(heading);
                goal.x = goal.x - sineOrAngle * 4;
                goal.z = goal.z - LookupCos(heading) * 4;
                mTarget.x = goal.x;
                mTarget.y = goal.y;
                mTarget.z = goal.z;
                SetVec(&direction, -value, 0, -deltaZ);
                NormalizeVec(&direction);
                // The idle action's value sets how strong the hit is, never below one.
                value = (u32) GetIdleActionValue() / 10 << 12;
                if (value < 0x1000) {
                    value = 0x1000;
                }
                mAttackDirection.x = direction.x;
                mAttackDirection.y = direction.y;
                mAttackDirection.z = direction.z;
                mAttackStrength = value;
                mHeading = GetTargetHeading();
                FaceHeading();
            }
            mFootstepsEnabled = TRUE;
            if (mWalkStandDesc != 0 && GetAnimation() == 1) {
                SetAnimation(7);
                mStep = 1;
                break;
            }
            if (mAnimData10 != 0) {
                SetAnimation(10);
                PlaySpeciesStreamSound();
                mStep = 1;
            } else {
                SetAnimation(5);
                PlaySpeciesStreamSound();
                mStep = 10;
            }
            break;
        case 1:
            if (mKind != 0) {
                if (FindLineEndInSight(this, &targetPos, &heading, &distance) != FALSE) {
                    TurnTowardHeading(heading);
                } else {
                    TurnTowardTarget();
                }
            }
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                switch (GetAnimation()) {
                    case 7:
                        if (mAnimData10 != 0) {
                            SetAnimation(10);
                            PlaySpeciesStreamSound();
                        } else {
                            SetAnimation(5);
                        }
                        break;
                    case 10:
                        SetAnimation(5);
                        break;
                }
                if (GetAnimation() == 5) {
                    mStep = 10;
                }
            }
            break;
        case 10:
            PlayWazaSound(gWazaSound, 0x205a);
            if (mKind != 0) {
                if (FindLineEndInSight(this, &targetPos, &heading, &distance) == FALSE) {
                    goalPtr = &mTarget;
                    goalCopy = *goalPtr;
                    CopyVec(&targetPos, &goalCopy);
                    value = GetPosition()->x - targetPos.x;
                    deltaZ = GetPosition()->z - targetPos.z;
                    heading = WrapRadians(FX_Atan2(value, deltaZ));
                }
                CopyVec(&goal, &targetPos);
                sineOrAngle = LookupSin(heading);
                goal.x = goal.x - sineOrAngle * 4;
                goal.z = goal.z - LookupCos(heading) * 4;
                mTarget.x = goal.x;
                mTarget.y = goal.y;
                mTarget.z = goal.z;
            }
            ResetMoveState();
            mHitKind = 2;
            mStep = 11;
            break;
        case 11:
            value = GetRunSpeed();
            distance = GetTargetDistance();
            // Close to the goal, ease down to walking speed and start the closing animation, if there is one.
            if (distance < 0x4000) {
                value = GetRunSpeed();
                value -= GetWalkSpeed();
                value *= distance;
                value = value / 0x4000;
                value += GetWalkSpeed();
                if (GetAnimation() == 5 && mAnimData11 != 0) {
                    if (mKind == 0) {
                        mHitKind = 1;
                    } else {
                        mHitKind = 0;
                    }
                    SetAnimation(11);
                }
            }
            if (AdvanceMove(move, value) != 0) {
                if (mMoveKind == 3) {
                    mStep = 12;
                } else {
                    mStep = 20;
                }
            }
            break;
        case 12:
            if (IsAnimEnding(&mAnim, mData) != FALSE) {
                mStep = 20;
            }
            break;
        case 20:
            if ((s32) mNoActionTimer < 0x78) {
                mNoActionTimer = 0x78;
            }
            SetState(POKEMON_STATE_DECIDE);
            break;
    }
}
