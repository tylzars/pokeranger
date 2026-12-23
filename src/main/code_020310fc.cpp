#include "main/code_020310fc.h"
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
#include "main/code_020413cc.h"
#include "code_020c1b28.h"
#include "main/code_02042d84.h"
#include "main/code_02044aa0.h"
#include "main/code_0203ce74.h"
#include "main/code_02007818.h"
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
#include "main/code_02041210.h"
#include "main/code_0203ffe0.h"
#include "main/code_02041028.h"
#include "main/code_020415d8.h"
#include "main/code_0206a318.h"
#include "main/code_0203f27c.h"
#include "main/code_02044ab4.h"
#include "main/code_020319dc.h"
#include "main/code_02042e7c.h"

#pragma thumb on

// Runs a Pokemon back to its home spot and hops it into place; gives up if the way is barred.
void Pokemon::UpdateReturnHomeState(Vec3 *velocity) {
    s32 speed = GetRunSpeed();
    s32 value;
    s32 result;
    s32 offsetZ;
    s32 offsetX;
    Vec3 *home;
    switch (mStep) {
        case 0:
            SpawnNoticeEffect();
            // Only head home if the player is not facing roughly from the home spot toward the Pokemon.
            result = GetPlayerHeading();
            offsetZ = GetPosition()->z - mHomePosition.z;
            offsetX = GetPosition()->x - mHomePosition.x;
            result = ComputeTurnStep(result, WrapRadians(FX_Atan2(offsetX, offsetZ)), 0x3243);
            if (result < 0) {
                result = -result;
            }
            if (result > 0xc7b) {
                home = &mHomePosition;
                mTarget.x = home->x;
                mTarget.y = home->y;
                mTarget.z = home->z;
                mTurnHeading = GetTargetHeading();
                SetMoveAnimation();
                mAnim.mStepsPerCall = 2;
                ResetMoveState();
                mStep = 1;
            } else {
                SetState(POKEMON_STATE_RETREAT);
            }
            break;
        case 1:
            if (mSmoothTurnTimer != 0) {
                TurnTowardHeading(mTurnHeading);
            } else {
                mHeading = mTurnHeading;
                FaceHeading();
            }
            result = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (result < 0) {
                result = -result;
            }
            if (result < 0x648) {
                mStep = 2;
            }
            break;
        case 2:
            result = AdvanceMove(velocity, speed);
            if (GetHomeDistance() < 0x4000) {
                SetCollisionEnabled(FALSE);
                mVelocityY = 0x1000;
                mStep = 10;
            } else if (result != 0) {
                // Blocked: turn about and give up.
                mTurnHeading = WrapRadians(mTurnHeading + RADIANS_HALF_TURN);
                mStep = 3;
            }
            break;
        case 3:
            if (mSmoothTurnTimer != 0) {
                TurnTowardHeading(mTurnHeading);
            } else {
                mHeading = mTurnHeading;
                FaceHeading();
            }
            result = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (result < 0) {
                result = -result;
            }
            if (result < 0x648) {
                mSmoothTurnTimer = 60;
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
        // Jump the last stretch and settle on landing.
        case 10:
            result = ScaleBySpeedRate(0x400);
            if (GetHomeDistance() > result * 2) {
                AdvanceMove(velocity, result);
            }
            mVelocityY += ComputeFallAccel(0x1000);
            velocity->y = mVelocityY;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                SpawnTerrainEffect();
                value = mNoActionTimer;
                if (value < 240) {
                    mNoActionTimer = 240;
                }
                PlayLandingFgm();
                if (mUsesSpawnHeading != 0) {
                    SetHiddenWaitStateWithAngle(mSpawnHeading);
                } else {
                    SetHiddenWaitState();
                }
            }
            break;
    }
    value = mStep;
    if (value < 10 && (mUpdateFrames & 31) == 0) {
        SpawnEffect7a();
    }
}

// Stays near the target while it leads the group.
void Pokemon::UpdateFollowLeaderState(Vec3 *velocity) {
    s32 spacing = mRecord->mGroupSpacing << 9;
    Vec3 *position;
    switch (mStep) {
        case 0:
            ResetMoveState();
            mStateTimer = 0;
            mStep = 1;
        case 1:
            SetMoveAnimation();
            if (IsCharacterHandleValid(&mOtherObject) != FALSE && mOtherObject.GetPokemon()->mLeadsGroup != 0) {
                if (mStateTimer == 0) {
                    mStateTimer = 120;
                    Vec3 point = *GetCharacterHandlePosition(&mOtherObject);
                    point.x += MapRandomSigned(spacing);
                    point.z += MapRandomSigned(spacing);
                    mTarget.x = point.x;
                    mTarget.y = point.y;
                    mTarget.z = point.z;
                }
                if (AdvanceMove(velocity, GetRunSpeed()) != 0) {
                    StopActionEffect(this);
                    mStep = 2;
                }
            } else {
                SetCharacterHandle(&mOtherObject, NULL);
                SetState(POKEMON_STATE_MOVE);
            }
            break;
        case 2:
            SetAnimation(POKEMON_ANIM_STAND);
            if (IsCharacterHandleValid(&mOtherObject) != FALSE && mOtherObject.GetPokemon()->mLeadsGroup != 0) {
                Vec3 point2 = *GetCharacterHandlePosition(&mOtherObject);
                position = GetPosition();
                if (ComputeLength2D(position->x - point2.x, GetPosition()->z - point2.z) > spacing) {
                    point2.x += MapRandomSigned(spacing);
                    point2.z += MapRandomSigned(spacing);
                    mTarget.x = point2.x;
                    mTarget.y = point2.y;
                    mTarget.z = point2.z;
                    mStep = 1;
                    if (GetIdleAction() == POKEMON_IDLE_ACTION_ACTION_EFFECT && mActionEffectTimer == 0) {
                        if (mOtherObject.GetPokemon()->mActionEffectTimer != 0) {
                            SetState(POKEMON_STATE_ACTION_EFFECT);
                        }
                    }
                }
            } else {
                SetCharacterHandle(&mOtherObject, NULL);
                SetState(POKEMON_STATE_GROUND_REST);
            }
            break;
    }
}

// Joins a nearby leader of the same species or becomes the leader.
void Pokemon::UpdateGroupLeadership() {
    Pokemon *leader;
    Pokemon *other;
    Vec3 *position;
    s32 x;
    s32 z;
    if (mRecord->mGroupSpacing == 0) {
        return;
    }
    if (mLeadsGroup != 0) {
        if (MapRandomBelow(100) < 1) {
            mLeadsGroup = 0;
        }
        return;
    }
    leader = NULL;
    for (other = mList->mFirst; other != NULL; other = other->mNext) {
        if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 && other->mLeadsGroup != 0 &&
            GetCharacterId() == other->GetCharacterId()) {
            position = other->GetPosition();
            x = position->x;
            z = position->z;
            if (ComputeLength2D(GetPosition()->x - x, GetPosition()->z - z) < 0xc000) {
                leader = other;
                break;
            }
        }
    }
    if (leader != NULL) {
        FollowGroupLeader(leader);
        return;
    }
    mLeadsGroup = 1;
    for (other = mList->mFirst; other != NULL; other = other->mNext) {
        if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 &&
            (other->mKind == POKEMON_KIND_FIELD || other->mKind == POKEMON_KIND_CAPTURE) &&
            GetCharacterId() == other->GetCharacterId()) {
            position = other->GetPosition();
            x = position->x;
            z = position->z;
            if (ComputeLength2D(GetPosition()->x - x, GetPosition()->z - z) < 0xc000) {
                other->FollowGroupLeader(this);
            }
        }
    }
}

// Attacks while the player is close; an attack that runs long enough also sends away the nearest follower.
void Pokemon::UpdateRemoveFollowerState(Vec3 *velocity) {
    Pokemon *follower;
    s32 distance;
    s32 step;
    Vec3 position;
    Vec3 direction;
    EffectHandle effect;
    TurnTowardPlayer();
    step = mStep;
    // The countdown to that only runs after the shot, while the attack animations still play.
    if (step >= 10 && mStateCounter > 0) {
        mStateCounter = mStateCounter - 1;
        if (mStateCounter == 0) {
            follower = StateFindNearestFollower();
            if (follower != NULL) {
                follower->StartHopThenRemove();
                RemovePartyCharacter(follower->GetCharacterPartyIndex(), follower);
            }
        }
    }
    switch (mStep) {
        case 0:
            mStateTimer = 0;
            SetAnimation(POKEMON_ANIM_STAND);
            SpawnOverheadEffect();
            mStep = 1;
        case 1:
            distance = GetPlayerDistance();
            if (distance < GetFarDistance()) {
                if (distance < GetNearDistance()) {
                    if (mStateTimer == 0) {
                        if (mStandAttack1Desc != 0) {
                            SetAnimation(POKEMON_ANIM_STAND_ATTACK1);
                            mStep = 2;
                        } else {
                            SetAnimation(POKEMON_ANIM_ATTACK1);
                            mStep = 3;
                        }
                    }
                }
            } else {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
        case 2:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_ATTACK1);
                mStep = 3;
            }
            break;
        case 3:
            PlaySpeciesStreamSound();
            mStateTimer = 240;
            position = GetFacingPointPosition(GetFacing());
            direction = GetAngleVector(mHeading);
            SpawnKindFlagEffect(&effect, this, 0x140, &position, &direction, 0xffff);
            mStateCounter = 30;
            mStep = 10;
            break;
        case 10:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                if (mAttack1StandDesc != 0) {
                    SetAnimation(POKEMON_ANIM_ATTACK1_STAND);
                    mStep = 11;
                } else {
                    SetAnimation(POKEMON_ANIM_STAND);
                    mStep = 1;
                }
            }
            break;
        case 11:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                mStep = 1;
            }
            break;
    }
}
