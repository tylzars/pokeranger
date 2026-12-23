#include "main/code_0203336c.h"
#include "main/code_020621d8.h"
#include "main/code_0203fe78.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203ff9c.h"
#include "main/code_02041584.h"
#include "main/code_0204186c.h"
#include "main/code_020415d8.h"
#include "main/code_02041624.h"
#include "main/code_02041724.h"
#include "main/code_0204307c.h"
#include "main/code_0204487c.h"
#include "main/code_0206ec18.h"
#include "main/code_02042e7c.h"
#include "main/code_02041a28.h"
#include "main/code_02041ab0.h"
#include "main/code_0206a390.h"
#include "main/code_0206a318.h"
#include "main/code_020413cc.h"
#include "main/code_020414fc.h"
#include "main/code_02041324.h"
#include "main/code_02042474.h"
#include "main/code_0203a618.h"
#include "main/code_0203a91c.h"
#include "main/code_0203a99c.h"
#include "main/code_02040d7c.h"
#include "main/code_02040018.h"
#include "main/code_0202cb30.h"
#include "main/code_0203ea1c.h"
#include "main/code_02021cc0.h"
#include "main/code_020a5c54.h"
#include "main/code_0206be10.h"
#include "main/code_02003260.h"
#include "main/code_02047210.h"
#include "main/code_0205f778.h"
#include "main/code_0206fd84.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_0200568c.h"
#include "main/code_0201dba4.h"
#include "main/code_020b7ce0.h"

#pragma thumb on
// Restores HP one point at a time.
void Pokemon::UpdateHealState(Vec3 *velocity) {
    s32 speed = GetRunSpeed() * 2;
    EffectHandle effectHandle;
    Vec3 effectPosition;
    switch (mStep) {
        case 0:
            if (mKind == POKEMON_KIND_FOLLOWER) {
                mStep = 10;
            } else {
                mAnim.mStepsPerCall = 2;
                const Vec3 &focus = GetFocusPosition(this);
                mTarget.x = focus.x;
                mTarget.y = focus.y;
                mTarget.z = focus.z;
                mTargetSet = 1;
                mHeading = GetTargetHeading();
                FaceHeading();
                ResetMoveState();
                mStep = 1;
            }
            break;
        case 1:
            AdvanceMove(velocity, speed);
            if (GetPosition()->y > 0) {
                ApplyFall(velocity);
            } else {
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(velocity, speed) != 0) {
                mStep = 10;
            }
            break;
        case 10: {
            s32 facing;
            mAnim.mStepsPerCall = 1;
            facing = GetFacing();
            if (facing == POKEMON_FACING_UP_LEFT) {
                facing = POKEMON_FACING_DOWN_LEFT;
            }
            if (facing == POKEMON_FACING_UP_RIGHT) {
                facing = POKEMON_FACING_DOWN_RIGHT;
            }
            mHeading = GetFacingHeading(facing);
            FaceHeading();
            if (mStandAbilityDesc != 0) {
                SetAnimation(POKEMON_ANIM_STAND_ABILITY);
                mStep = 11;
            } else {
                SetAnimation(POKEMON_ANIM_ABILITY);
                mStep = 12;
            }
            break;
        }
        case 11:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mStep = 12;
            }
            break;
        case 12: {
            Vec3 *position = GetPosition();
            effectPosition.x = position->x;
            effectPosition.y = position->y;
            effectPosition.z = position->z;
            SpawnPlainEffect(&effectHandle, this, 0x1a2, &effectPosition, NULL, NULL, 0xffff);
            mStateEffect.mEmitter = effectHandle.mEmitter;
            mStateEffect.mSerial = effectHandle.mSerial;
            mStateCounter = GetLineTypeValue();
            mStateValue = 0;
            mStateTimer = 10;
            mStep = 13;
            break;
        }
        case 13:
            if (mStateTimer == 0) {
                if (mStateCounter > 0 && gMenuMgr->mHp < gMenuMgr->mHpGauge.mHpMax) {
                    IncrementMenuHpGaugeHp(gMenuMgr);
                    mFgmHandle[0].Play(SE_ICON_HEAL);
                    mStateCounter--;
                } else {
                    mStateCounter = 0;
                }
                if (mStateCounter <= 0) {
                    SetHpGaugeEffectVisible(&gMenuMgr->mHpGauge, FALSE);
                    mStep = 14;
                } else {
                    if (mStateValue == 0) {
                        mStateValue = 1;
                        SetHpGaugeEffectVisible(&gMenuMgr->mHpGauge, TRUE);
                    }
                    mStateTimer = 10;
                }
            }
            break;
        case 14:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                StopEffects();
                StopAllEffectsByOwner(&mAccessMap->mEffectMgr, this);
                if (mAbilityStandDesc != 0) {
                    SetAnimation(POKEMON_ANIM_ABILITY_STAND);
                    mStep = 15;
                } else {
                    SetAnimation(POKEMON_ANIM_STAND);
                    mStep = 16;
                }
            }
            break;
        case 15:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                mStep = 16;
            }
            break;
        case 16:
            if (mKind == POKEMON_KIND_FOLLOWER) {
                SetState(POKEMON_STATE_DECIDE);
            } else {
                mStep = 20;
            }
            break;
        case 20: {
            mAnim.mStepsPerCall = 2;
            const Vec3 &sidePoint = GetViewSidePoint(this, TRUE);
            mTarget.x = sidePoint.x;
            mTarget.y = sidePoint.y;
            mTarget.z = sidePoint.z;
            mHeading = GetTargetHeading();
            FaceHeading();
            ResetMoveState();
            mStep = 21;
            break;
        }
        case 21:
            AdvanceMove(velocity, speed);
            if (IsNearViewSide(this) != FALSE) {
                mStep = 22;
            }
            break;
        case 22:
            velocity->y = velocity->y + 0x800;
            AddHeadingStep(velocity, speed, mHeading);
            if (HasRisenOutOfView(this) != FALSE) {
                gModeMgr->HideMenuCapturePokemon(0);
                if (gMapMgr->mCurrentMap != NULL && gMapMgr->mCurrentMap->mCaptureLine != NULL) {
                    SetLineType(gMapMgr->mCurrentMap->mCaptureLine, LINE_TYPE_NORMAL, 0, 0);
                }
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// The share of the current HP that setting the line type takes.
s32 Pokemon::GetLineTypeHpCost() {
    s16 costKind = GetLineTypeValue();
    s32 cost = gMenuMgr->mHp;
    if (cost <= 1) {
        return 0;
    }
    switch (costKind) {
        case 1:
            cost = cost / 3;
            break;
        case 2:
            cost = cost / 4;
            break;
        default:
            cost = cost / 2;
            break;
    }
    if (cost <= 0) {
        cost = 1;
    }
    return cost;
}

void Map::StartHoldOthers(Pokemon *exceptPokemon) {}

// Spends HP and gives the line type a matching duration.
void Pokemon::UpdateHpToLineTypeState(Vec3 *velocity) {
    s32 speed = GetRunSpeed() * 2;
    switch (mStep) {
        case 0: {
            mAnim.mStepsPerCall = 2;
            if (gMapMgr->mCurrentMap != NULL) {
                gMapMgr->mCurrentMap->StartHoldOthers(this);
            }
            const Vec3 &targetPoint = GetFocusPosition(this);
            mTarget.x = targetPoint.x;
            mTarget.y = targetPoint.y;
            mTarget.z = targetPoint.z;
            mTargetSet = 1;
            mHeading = GetTargetHeading();
            FaceHeading();
            ResetMoveState();
            mStep = 1;
            break;
        }
        case 1:
            AdvanceMove(velocity, speed);
            if (GetPosition()->y > 0) {
                ApplyFall(velocity);
            } else {
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(velocity, speed) != 0) {
                mStep = 10;
            }
            break;
        case 10:
            mAnim.mStepsPerCall = 1;
            SetAnimation(POKEMON_ANIM_ATTACK1);
            mStateValue = GetLineTypeHpCost();
            mStateExtraValue = 0;
            mStateTimer = 0;
            mStep = 11;
            break;
        case 11:
            if (mStateTimer == 0) {
                mStateTimer = 10;
                DecrementMenuHpGaugeHp(gMenuMgr);
                PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_EVIL_PEN03));
                mStateExtraValue = mStateExtraValue + 0x168;
                mStateValue = mStateValue - 1;
                if (mStateValue <= 0) {
                    s32 extraValue = GetLineTypeExtraValue();
                    s32 duration = mStateExtraValue;
                    s32 lineType = GetLineType();
                    if (gMapMgr->mCurrentMap != NULL && gMapMgr->mCurrentMap->mCaptureLine != NULL) {
                        SetLineType(gMapMgr->mCurrentMap->mCaptureLine, lineType, duration, extraValue);
                    }
                    mStep = 12;
                }
            }
            break;
        case 12:
            if (mStateTimer == 0) {
                PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_EVILL_PEN01));
                mStep = 13;
            }
            break;
        case 13:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                mStep = 20;
            }
            break;
        case 20: {
            mAnim.mStepsPerCall = 2;
            const Vec3 &targetPoint = GetViewSidePoint(this, TRUE);
            mTarget.x = targetPoint.x;
            mTarget.y = targetPoint.y;
            mTarget.z = targetPoint.z;
            mTargetSet = 1;
            mHeading = GetTargetHeading();
            FaceHeading();
            ResetMoveState();
            mStep = 21;
            break;
        }
        case 21:
            AdvanceMove(velocity, speed);
            if (IsNearViewSide(this) != FALSE) {
                mStep = 22;
            }
            break;
        case 22:
            velocity->y = velocity->y + 0x800;
            AddHeadingStep(velocity, speed, mHeading);
            if (HasRisenOutOfView(this) != FALSE) {
                if (gMapMgr->mCurrentMap != NULL) {
                    gMapMgr->mCurrentMap->StopHoldOthers();
                }
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

void Map::StartWhiteFlash() {}

void Map::StopHoldOthers() {}

// Holds other characters of kind 2 until the state ends.
void Pokemon::UpdateHoldOthersState(Vec3 *velocity) {
    s32 speed = GetRunSpeed() * 2;
    switch (mStep) {
        case 0: {
            mAnim.mStepsPerCall = 2;
            const Vec3 &targetPoint = GetFocusPosition(this);
            mTarget.x = targetPoint.x;
            mTarget.y = targetPoint.y;
            mTarget.z = targetPoint.z;
            mHeading = GetTargetHeading();
            FaceHeading();
            if (mMoveKind == POKEMON_MOVE_KIND_WARP) {
                SetPosition(&mTarget);
                SetAnimation(POKEMON_ANIM_ABILITY_STAND);
                mStep = 3;
            } else {
                mTargetSet = 1;
                ResetMoveState();
                mStep = 1;
            }
            break;
        }
        case 1:
            AdvanceMove(velocity, speed);
            if (GetPosition()->y > 0) {
                ApplyFall(velocity);
            } else {
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(velocity, speed) != 0) {
                mStep = 10;
            }
            break;
        case 3:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                mStep = 10;
            }
            break;
        case 10:
            mAnim.mStepsPerCall = 1;
            SetAnimation(POKEMON_ANIM_ATTACK1);
            PlaySpeciesStreamSound();
            mStep = 11;
            break;
        case 11:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                mAccessMap->StartWhiteFlash();
                mStep = 20;
            }
            break;
        case 20: {
            Pokemon *other;
            for (other = mList->mFirst; other != NULL; other = other->mNext) {
                if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) &&
                    other->mKind == POKEMON_KIND_CAPTURE && (other->mFlags & COLLISION_FLAG_ENABLED) &&
                    other->mCaptureOrder == 0) {
                    other->ApplyHit(HIT_AREA_KIND_HELD, NULL);
                }
            }
            if (mMoveKind == POKEMON_MOVE_KIND_WARP) {
                SetAnimation(POKEMON_ANIM_ABILITY);
                mStep = 23;
            } else {
                mAnim.mStepsPerCall = 2;
                const Vec3 &targetPoint = GetViewSidePoint(this, TRUE);
                mTarget.x = targetPoint.x;
                mTarget.y = targetPoint.y;
                mTarget.z = targetPoint.z;
                mTargetSet = 1;
                mHeading = GetTargetHeading();
                FaceHeading();
                ResetMoveState();
                mStep = 21;
            }
            break;
        }
        case 21:
            AdvanceMove(velocity, speed);
            if (IsNearViewSide(this) != FALSE) {
                mStep = 22;
            }
            break;
        case 22:
            velocity->y = velocity->y + 0x800;
            AddHeadingStep(velocity, speed, mHeading);
            if (HasRisenOutOfView(this) != FALSE) {
                mStep = 30;
            }
            break;
        case 23:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                mStep = 30;
            }
            break;
        case 30: {
            Pokemon *held;
            for (held = mList->mFirst; held != NULL; held = held->mNext) {
                if (held != this && (held->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) &&
                    (held->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) && held->mKind == POKEMON_KIND_CAPTURE) {
                    held->RequestHeldEnd();
                }
            }
            PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_VOICE));
            if (gMapMgr->mCurrentMap != NULL) {
                gMapMgr->mCurrentMap->StopHoldOthers();
            }
            gModeMgr->HideMenuCapturePokemon(0);
            if (gMapMgr->mCurrentMap != NULL && gMapMgr->mCurrentMap->mCaptureLine != NULL) {
                SetLineType(gMapMgr->mCurrentMap->mCaptureLine, LINE_TYPE_NORMAL, 0, 0);
            }
            SetState(POKEMON_STATE_DECIDE);
            break;
        }
    }
}

void Pokemon::UpdateAnimThenRestState(Vec3 *velocity) {
    if (mAnim.IsAnimEnding(mData) != FALSE) {
        SetAnimation(POKEMON_ANIM_STAND);
        SetState(POKEMON_STATE_DECIDE);
    }
}

// Hops once, then runs between picked points until the count ends.
void Pokemon::UpdateHopThenRunState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            mStateCounter = mStateValue;
            if (ShouldSkipHop() != FALSE) {
                mStep = 2;
            } else {
                mVelocityY = 0x1000;
                velocity->y = velocity->y + mVelocityY;
                mStep = 1;
            }
            break;
        case 1:
            mVelocityY = mVelocityY - 0x199;
            velocity->y = mVelocityY;
            if (velocity->y + GetPosition()->y <= 0) {
                velocity->y = -GetPosition()->y;
                if (mStateCounter == 0) {
                    mHopHitIgnoreTimer = 60;
                    SetAnimation(POKEMON_ANIM_STAND);
                    SetState(POKEMON_STATE_DECIDE);
                } else {
                    mStateTimer = 30;
                    ResetMoveState();
                    PickMoveTarget(this);
                    mStep = 2;
                }
            } else if ((mUpdateFrames & 7) == 0) {
                SpawnSizedEffectfb();
            }
            break;
        case 2:
            if (AdvanceMove(velocity, ScaleBySpeedRate(0x300)) != 0) {
                mStateTimer = 0;
            }
            if (mStateTimer == 0) {
                mStep = 1;
            }
            mHeading = GetTargetHeading();
            FaceHeading();
            break;
    }
    mToonShaded = (mUpdateFrames & 3) == 0 ? 1 : 0;
    if (mStateCounter != 0) {
        mStateCounter--;
    }
}

// Turns away and hops back, or slides back where it should not hop, flickering as it goes.
void Pokemon::UpdateHopBackState(Vec3 *velocity) {
    s32 speed = ScaleBySpeedRate(0x100);
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            mHeading = WrapRadians(mHeading + RADIANS_HALF_TURN);
            FaceHeading();
            if (ShouldSkipHop() != FALSE) {
                mStep = 10;
            } else {
                mVelocityY = 0xbb8;
                velocity->y = velocity->y + mVelocityY;
                mStep = 1;
            }
            break;
        case 1:
            mVelocityY = mVelocityY - 0x190;
            AddHeadingStep(velocity, speed, mHeading);
            velocity->y = mVelocityY;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                mStep = 100;
            } else if ((mUpdateFrames & 7) == 0) {
                SpawnSizedEffectfb();
            }
            break;
        case 10:
            AddHeadingStep(velocity, speed, mHeading);
            if (mStateTimer == 0) {
                velocity->y = -GetPosition()->y;
                mStep = 100;
            } else if ((mUpdateFrames & 7) == 0) {
                SpawnSizedEffectfb();
            }
            break;
        case 100:
            if (*(const u32 *) &mPokemonFlags & 0x800) {
                mPokemonFlags &= ~0x800;
                mConditionTimer = 0;
            }
            mHopHitIgnoreTimer = 40;
            SetAnimation(POKEMON_ANIM_STAND);
            SetState(POKEMON_STATE_DECIDE);
            break;
    }
    mToonShaded = (mUpdateFrames & 3) == 0 ? 1 : 0;
}

// Is tossed up by a hit, lands, then thrashes from side to side until the time runs out.
void Pokemon::UpdateState59(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(POKEMON_ANIM_STAND);
            SetMoveAnimation();
            mVelocityY = 0x555;
            velocity->y = velocity->y + mVelocityY;
            mStep = 1;
            break;
        case 1:
            mVelocityY = mVelocityY - 0x199;
            velocity->y = mVelocityY;
            velocity->x = mHitVelocity.x;
            velocity->z = mHitVelocity.z;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                SetMoveAnimation();
                mAnim.mStepsPerCall = 2;
                mStateCounter = mStateValue;
                mStateTimer = 0;
                SetEffectca(TRUE);
                mStep = 10;
            }
            break;
        case 10:
            if (mStateTimer == 0) {
                s32 facing = GetFacing();
                mStateTimer = 30;
                s32 newFacing =
                    facing == POKEMON_FACING_DOWN_LEFT ? POKEMON_FACING_DOWN_RIGHT : POKEMON_FACING_DOWN_LEFT;
                SetFacing(newFacing);
                mHeading = GetFacingHeading(newFacing);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect7a();
            }
            if (mStateCounter != 0) {
                mStateCounter--;
                if (mStateCounter == 0) {
                    SetEffectca(FALSE);
                    SetAnimation(POKEMON_ANIM_STAND);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
    mToonShaded = (mUpdateFrames & 3) == 0 ? 1 : 0;
}

// Thrashes from side to side on the ground until the time runs out, without being tossed first.
void Pokemon::UpdateState60(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            velocity->y = -GetPosition()->y;
            mAnim.mStepsPerCall = 2;
            mStateCounter = mStateValue;
            mStateTimer = 0;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                s32 facing = GetFacing();
                mStateTimer = 30;
                s32 newFacing =
                    facing == POKEMON_FACING_DOWN_LEFT ? POKEMON_FACING_DOWN_RIGHT : POKEMON_FACING_DOWN_LEFT;
                SetFacing(newFacing);
                mHeading = GetFacingHeading(newFacing);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect7a();
            }
            if (mStateCounter != 0) {
                mStateCounter--;
                if (mStateCounter == 0) {
                    SetEffecte0(FALSE);
                    SetAnimation(POKEMON_ANIM_STAND);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
    if ((mStateCounter & 0x3f) == 0) {
        Vec3 position;
        Vec3 *source = GetShapePosition();
        position.x = source->x;
        position.y = source->y;
        position.z = source->z;
        EffectHandle effectHandle;
        SetEffectHandle(&effectHandle,
                        SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0xa5, 0, &position, 0, 0, 0xffff, 0, 0, 6));
    }
}

// Drops to the ground, swaps between two facings and ends after mStateValue frames, never when 0.
void Pokemon::UpdateState61(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            velocity->y = -GetPosition()->y;
            mAnim.mStepsPerCall = 2;
            mStateCounter = mStateValue;
            mStateTimer = 0;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                s32 facing = GetFacing();
                mStateTimer = 30;
                s32 newFacing =
                    facing == POKEMON_FACING_DOWN_LEFT ? POKEMON_FACING_DOWN_RIGHT : POKEMON_FACING_DOWN_LEFT;
                SetFacing(newFacing);
                mHeading = GetFacingHeading(newFacing);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect7a();
            }
            if (mStateCounter != 0) {
                mStateCounter--;
                if (mStateCounter == 0) {
                    SetEffectd7(FALSE);
                    SetAnimation(POKEMON_ANIM_STAND);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
}

// As UpdateState61, but with no drop to the ground and no animation reset at the end.
void Pokemon::UpdateState63(Vec3 *velocity) {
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
            if (mStateTimer == 0) {
                s32 newFacing;
                s32 facing = GetFacing();
                mStateTimer = 30;
                newFacing = facing == POKEMON_FACING_DOWN_LEFT ? POKEMON_FACING_DOWN_RIGHT : POKEMON_FACING_DOWN_LEFT;
                SetFacing(newFacing);
                mHeading = GetFacingHeading(newFacing);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect7a();
            }
            if (mStateCounter != 0) {
                mStateCounter--;
                if (mStateCounter == 0) {
                    SetEffectc9(FALSE);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
}

// An effect circles the character while it turns.
void Pokemon::UpdateOrbitingEffectState(Vec3 *velocity) {
    Vec3 effectPosition;
    Vec3 *source = GetShapePosition();
    effectPosition.x = source->x;
    effectPosition.y = source->y;
    effectPosition.z = source->z;
    switch (mStep) {
        case 0: {
            SetAnimation(POKEMON_ANIM_STAND);
            ClearCaptureBlockedFlag();
            mAnim.mFlags |= ANIM_FLAG_PAUSED;
            mStateTimer = mStateValue;
            StopEffects();
            EffectHandle effectHandle;
            SpawnPlainEffect(&effectHandle, this, 0x172, &effectPosition, NULL, NULL, 0xffff);
            mStateEffect.mEmitter = effectHandle.mEmitter;
            mStateEffect.mSerial = effectHandle.mSerial;
            mStateExtraValue = GetFacingHeading(mFacing);
            mStep = 1;
            break;
        }
        case 1: {
            if (mStateTimer == 0) {
                StopEffects();
                mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
                SetState(POKEMON_STATE_DECIDE);
            } else {
                s32 angle = mStateExtraValue;
                s32 sine;
                sine = LookupSin(angle);
                effectPosition.x += -(sine * 0x3000) >> 12;
                s32 absAngle = angle < 0 ? -angle : angle;
                effectPosition.z += FROM_FIXED12(-(gSinCosTable[RADIANS_SIN_COS_INDEX(absAngle) + 1] * 0x1800));
                SetEffectPos(&mStateEffect, &effectPosition);
                mStateExtraValue = WrapRadians(angle + 0x359);
                mHeading = mStateExtraValue;
                FaceHeading();
            }
            break;
        }
    }
}
#pragma thumb off
