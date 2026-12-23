#include "main/code_0202f714.h"
#include "main/code_0202cb30.h"
#include "main/code_02040018.h"
#include "main/code_02040d7c.h"
#include "main/code_02040fe0.h"
#include "main/code_02041028.h"
#include "main/code_02041078.h"
#include "main/code_02041324.h"
#include "main/code_02041584.h"
#include "main/code_020414fc.h"
#include "main/code_020415d8.h"
#include "main/code_02041724.h"
#include "main/code_020426a4.h"
#include "main/code_02042acc.h"
#include "main/code_02042b4c.h"
#include "main/code_02042d84.h"
#include "main/code_0203041c.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203ff9c.h"
#include "main/code_0203ffe0.h"
#include "main/code_0203a618.h"
#include "main/code_020375f0.h"
#include "main/code_020378d0.h"
#include "main/code_0204307c.h"
#include "main/code_0204487c.h"
#include "main/code_02044aa0.h"
#include "main/code_02044ab4.h"
#include "main/code_0205683c.h"
#include "main/code_020567c4.h"
#include "main/code_0205f738.h"
#include "main/code_0206be10.h"
#include "main/code_02044bd4.h"
#include "main/code_02041f44.h"
#include "main/code_02041714.h"
#include "main/code_02041210.h"
#include "main/code_02003260.h"
#include "main/code_0204124c.h"
#include "main/code_02041624.h"
#include "main/code_02041028.h"
#include "main/code_020415d8.h"
#include "main/code_02098a3c.h"
#include "main/code_0203a91c.h"
#include "main/code_02007048.h"
#include "main/code_02042e7c.h"
#include "main/code_020319dc.h"
#include "main/code_02044b28.h"
#include "main/code_02007818.h"
#include "main/code_020a604c.h"
#include "main/code_020b7ce0.h"

#pragma thumb on

// Jumps, then keeps turning while the target stays.
void Pokemon::UpdateJumpSpinState(Vec3 *velocity) {
    u32 facing;
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            SpawnEffect77();
            mVelocityY = GetJumpVelocity();
            mFallAccel = mBaseFallAccel;
            mStep = 1;
            break;
        case 1:
            velocity->y = mVelocityY;
            mVelocityY += mFallAccel;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                mStateTimer = 0;
                mStep = 2;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                mStateTimer = 120;
                PlaySharedStream(&mStreamSoundOwner, GetCharacterId(), FALSE);
            }
            if (IsCharacterHandleValid(&mOtherObject) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                facing = mFacing;
                if ((mUpdateFrames & 3) == 0) {
                    facing++;
                    if (facing >= 4) {
                        facing = POKEMON_FACING_DOWN_LEFT;
                    }
                }
                SetFacing(facing);
            } else {
                SetCharacterHandle(&mOtherObject, NULL);
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Runs at the player for a while; once it has hold of the player, turns round and throws them.
void Pokemon::UpdateLaunchPlayerState(Vec3 *velocity) {
    s32 timer;
    Vec3 *playerPosition;
    Vec3 *targetPoint;
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            SpawnOverheadEffect();
            PlaySpeciesStreamSound();
            mStateTimer = 180;
            ResetMoveState();
            mHitKind = HIT_KIND_PLAYER_LAUNCH;
            mStep = 1;
            break;
        case 1:
            playerPosition = GetPlayerPosition();
            mTarget.x = playerPosition->x;
            mTarget.y = playerPosition->y;
            mTarget.z = playerPosition->z;
            AdvanceMove(velocity, GetRunSpeed());
            if (mStateTimer == 0 ||
                (GetHomeDistance() > GetHomeAreaExtent() && GetPlayerDistance() > GetFarDistance())) {
                timer = mNoActionTimer;
                if (timer < 240) {
                    mNoActionTimer = 240;
                }
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
        case 2:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                switch (GetAnimation()) {
                    case POKEMON_ANIM_STAND_ABILITY:
                        SetAnimation(POKEMON_ANIM_ABILITY);
                        break;
                    case POKEMON_ANIM_ABILITY:
                        mHeading = GetTargetHeading();
                        FaceHeading();
                        if (IsCharacterHandleValid(&mOtherObject) != FALSE) {
                            Vec3 point = GetFacingPointPosition(GetFacing());
                            mOtherObject.GetCharacter()->SetPosition(&point);
                            Vec3 position;
                            targetPoint = &mTarget;
                            position.x = targetPoint->x;
                            position.y = targetPoint->y;
                            position.z = targetPoint->z;
                            mOtherObject.GetPokemon()->StartLaunchToward(&position);
                        }
                        SetCharacterHandle(&mOtherObject, NULL);
                        mFgmHandle[0].Play(SE_HAKU02);
                        if (mAbilityStandDesc != 0) {
                            SetAnimation(POKEMON_ANIM_ABILITY_STAND);
                            break;
                        }
                    default:
                        timer = mNoActionTimer;
                        if (timer < 240) {
                            mNoActionTimer = 240;
                        }
                        SetState(POKEMON_STATE_UNREACTING_GROUND_REST);
                        break;
                }
            }
            if (GetAnimation() == POKEMON_ANIM_ABILITY) {
                TurnTowardTarget();
            }
            break;
    }
}

// Reaching the player does not end it: only getting past the far distance or the timer does.
void Pokemon::UpdateRunToPlayerState(Vec3 *velocity) {
    Vec3 *playerPosition;
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            SpawnOverheadEffect();
            PlaySpeciesStreamSound();
            mStateTimer = 180;
            ResetMoveState();
            mHitKind = HIT_KIND_FORCED_CAPTURE;
            mStep = 1;
            break;
        case 1:
            playerPosition = GetPlayerPosition();
            mTarget.x = playerPosition->x;
            mTarget.y = playerPosition->y;
            mTarget.z = playerPosition->z;
            AdvanceMove(velocity, GetRunSpeed());
            if (GetPlayerDistance() > GetFarDistance() || mStateTimer == 0) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Rises out of view, taking the target along.
void Pokemon::UpdateRiseAwayState(Vec3 *velocity) {
    Pokemon *target = mOtherObject.GetPokemon();
    Pokemon *released;
    target->SetPosition(GetPosition());
    velocity->y += 0x400;
    if (HasRisenOutOfView(this) != FALSE) {
        mHitKind = HIT_KIND_NONE;
        mCharacterFlags &= ~CHARACTER_FLAG_IN_PLAY;
        SetState(POKEMON_STATE_OUT_OF_PLAY);
        if (IsCharacterHandleValid(&mOtherObject) != FALSE) {
            released = mOtherObject.GetPokemon();
            released->RequestSpawnMapChange(GetSpawnId());
        }
        SetCharacterHandle(&mOtherObject, NULL);
    }
}

void Pokemon::UpdateJumpThenRunOffState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            if (mJumpStreamSoundEnabled != 0) {
                PlaySpeciesStreamSound();
            }
            mVelocityY = GetJumpVelocity();
            mFallAccel = mBaseFallAccel;
            mStep = 1;
            break;
        case 1:
            velocity->y = mVelocityY;
            mVelocityY += mFallAccel;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                StartRunToViewEdge();
            }
            break;
    }
}

// Appears from hiding for one animation, then hides again.
void Pokemon::UpdatePeekOutState(Vec3 *velocity) {
    s32 timer;
    switch (mStep) {
        case 0:
            SpawnEffectPairBelow();
            SetGroundEffect(FALSE);
            SetAnimation(POKEMON_ANIM_ATTACK1);
            mHidden = 0;
            SetCollisionEnabled(TRUE);
            PlaySpeciesStreamSound();
            mStep = 1;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SpawnEffectPairBelow();
                mHidden = 1;
                SetCollisionEnabled(FALSE);
                timer = mNoActionTimer;
                if (timer < 180) {
                    mNoActionTimer = 180;
                }
                SetAnimation(POKEMON_ANIM_STAND);
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

void Pokemon::UpdatePeekDelayState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            mStateTimer = GetSightActionTime();
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                SetState(POKEMON_STATE_PEEK_OUT);
            }
            break;
    }
}

void Pokemon::UpdateSinkState(Vec3 *velocity) {
    if ((mUpdateFrames & 15) == 0) {
        SpawnEffectPairBelow();
    }
    switch (mStep) {
        case 0:
            SetAnimation(POKEMON_ANIM_STAND_ABILITY);
            mStep = 1;
            break;
        case 1:
            velocity->y = -0x200;
            if (velocity->y + GetPosition()->y < -0x8000) {
                SetPosition(GetPosition()->x, 0, GetPosition()->z);
                mHidden = 1;
                mDrawFlags &= ~BILLBOARD_FLAG_CLIPPED;
                SetState(POKEMON_STATE_MOVE);
            } else {
                mHidden = 0;
                mClipHeight = -GetPosition()->y >> 9;
                mDrawFlags |= BILLBOARD_FLAG_CLIPPED;
                SetGroundEffect(TRUE);
            }
            break;
    }
}

// Launches from below the ground, clipped until it is above it, and lands back with collision on.
void Pokemon::UpdateEmergeState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetGroundEffect(FALSE);
            SpawnEffectPairBelow();
            SetAnimation(POKEMON_ANIM_ABILITY_STAND);
            mVelocityY = GetJumpVelocity();
            SetPosition(GetPosition()->x, -0x8000, GetPosition()->z);
            mStep = 1;
            break;
        case 1:
            mVelocityY += mBaseFallAccel;
            velocity->y = mVelocityY;
            mHidden = 0;
            if (velocity->y + GetPosition()->y < 0) {
                mClipHeight = -GetPosition()->y >> 9;
                mDrawFlags |= BILLBOARD_FLAG_CLIPPED;
            } else {
                mDrawFlags &= ~BILLBOARD_FLAG_CLIPPED;
                mStep = 2;
            }
            break;
        case 2:
            mVelocityY += mBaseFallAccel;
            velocity->y = mVelocityY;
            if (velocity->y < 0) {
                if (velocity->y + GetPosition()->y <= 0) {
                    velocity->y = -GetPosition()->y;
                    SetCollisionEnabled(TRUE);
                    SpawnEffectPairBelow();
                    SetState(POKEMON_STATE_MOVE);
                }
            }
            break;
    }
}

// Leaps out from below the ground.
void Pokemon::UpdateLeapOutState(Vec3 *velocity) {
    s32 spawned = 0;
    s32 anyAbove = 0;
    u32 i;
    s32 timer;
    Vec3 position;
    Vec3 position2;
    Vec3 *segment;
    switch (mStep) {
        case 0:
            if (mAbilityStandDesc != 0) {
                SetAnimation(POKEMON_ANIM_ABILITY_STAND);
            } else {
                SetAnimation(POKEMON_ANIM_WALK);
            }
            SetGroundEffect(FALSE);
            SpawnEffectPairBelow();
            mVelocityY = GetJumpVelocity();
            SetPosition(GetPosition()->x, -0x8000, GetPosition()->z);
            PickMoveTarget(this);
            mTurnHeading = mHeading;
            FaceHeading();
            mHidden = 0;
            mStep = 1;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                if (GetAnimation() == POKEMON_ANIM_ABILITY_STAND) {
                    SetAnimation(POKEMON_ANIM_WALK);
                }
            }
            if (mSegmentChain != NULL) {
                for (i = 0; i < mSegmentChain->mData->mSegmentCount; i++) {
                    segment = GetSegmentPosition(mSegmentChain, i);
                    if (segment->y > 0) {
                        if (mSegmentChain->mData != NULL && i <= mSegmentChain->mData->mSegmentCount) {
                            mSegmentChain->mSegments[i].mBillboard->mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
                        }
                    } else {
                        if (mSegmentChain->mData != NULL && i <= mSegmentChain->mData->mSegmentCount) {
                            mSegmentChain->mSegments[i].mBillboard->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
                        }
                        if (spawned == 0 && (mUpdateFrames & 15) == 0) {
                            spawned = 1;
                            position.x = segment->x;
                            position.y = segment->y;
                            position.z = segment->z;
                            SpawnEffectPairAt(&position);
                        }
                    }
                }
            }
            mVelocityY += mBaseFallAccel;
            velocity->y = mVelocityY;
            AddHeadingStep(velocity, GetRunSpeed(), mTurnHeading);
            if (velocity->y < 0) {
                if (velocity->y + GetPosition()->y <= 0) {
                    SpawnEffectPairBelow();
                    if (mSegmentChain != NULL) {
                        mHidden = 1;
                        mStep = 3;
                    } else {
                        velocity->y = -GetPosition()->y;
                        if (mStandAbilityDesc != 0) {
                            SetAnimation(POKEMON_ANIM_STAND_ABILITY);
                            mStep = 2;
                        } else {
                            mStep = 10;
                        }
                    }
                }
            }
            break;
        case 2:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mStep = 10;
            }
            break;
        case 3:
            mVelocityY += mBaseFallAccel;
            velocity->y = mVelocityY;
            for (i = spawned; i < mSegmentChain->mData->mSegmentCount; i++) {
                segment = GetSegmentPosition(mSegmentChain, i);
                if (segment->y > 0) {
                    anyAbove = 1;
                    if (mSegmentChain->mData != NULL && i <= mSegmentChain->mData->mSegmentCount) {
                        mSegmentChain->mSegments[i].mBillboard->mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
                    }
                    if (spawned == 0 && (mUpdateFrames & 15) == 0) {
                        spawned = 1;
                        position2.x = segment->x;
                        position2.y = segment->y;
                        position2.z = segment->z;
                        SpawnEffectPairAt(&position2);
                    }
                } else {
                    if (mSegmentChain->mData != NULL && i <= mSegmentChain->mData->mSegmentCount) {
                        mSegmentChain->mSegments[i].mBillboard->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
                    }
                }
            }
            if (anyAbove == 0) {
                velocity->y = -GetPosition()->y;
                mStep = 10;
            }
            break;
        case 10:
            mHidden = 1;
            timer = mNoActionTimer;
            if (timer < 240) {
                mNoActionTimer = 240;
            }
            SetState(POKEMON_STATE_DECIDE);
            break;
    }
}

// Fades out, moves to the target and fades back in.
void Pokemon::UpdateFadeMoveState(Vec3 *velocity) {
    s32 timer;
    switch (mStep) {
        case 0:
            SetCollisionEnabled(FALSE);
            mStateCounter = 64;
            SpawnNoticeEffect();
            mStep = 1;
            break;
        case 1:
            mStateCounter = mStateCounter - 1;
            mAlpha = mStateCounter >> 1;
            if (mStateCounter <= 0) {
                PickMoveTarget(this);
                ResetMoveState();
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(velocity, GetWalkSpeed()) != 0) {
                mStateCounter = 0;
                mStep = 3;
            }
            break;
        case 3:
            mStateCounter = mStateCounter + 1;
            mAlpha = mStateCounter >> 1;
            if (mStateCounter >= 64) {
                mAlpha = 30;
                timer = mNoActionTimer;
                if (timer < 300) {
                    mNoActionTimer = 300;
                }
                SetCollisionEnabled(TRUE);
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Heads through the air to a wandering point and takes up rest once it is down.
void Pokemon::UpdateLandingState(Vec3 *velocity) {
    s32 i;
    s32 j;
    s32 timer;
    Vec3 point;
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            SpawnOverheadEffect();
            PlaySpeciesStreamSound();
            const Vec3 &destination = PickWanderPoint(this);
            mTarget.x = destination.x;
            mTarget.y = destination.y;
            mTarget.z = destination.z;
            ResetMoveState();
            mStep = 1;
            break;
        case 1:
            AdvanceMove(velocity, GetRunSpeed());
            if (GetPosition()->y < 0x1000) {
                timer = mNoActionTimer;
                if (timer < 240) {
                    mNoActionTimer = 240;
                }
                SetState((u16) GetRestState());
            }
            break;
    }
    // Some Pokemon steer while moving: at the player, or else at an end of the line in sight.
    if (GetSightAction() == POKEMON_ACTION_LANDING) {
        if (mKind == POKEMON_KIND_FIELD) {
            Vec3 *playerPosition = GetPlayerPosition();
            mTarget.x = playerPosition->x;
            mTarget.y = playerPosition->y;
            mTarget.z = playerPosition->z;
        } else if (FindLineEndInSight(this, &point, &i, &j) != FALSE) {
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
        }
    }
}
