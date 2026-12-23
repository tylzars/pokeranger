#include "main/code_02035f3c.h"
#include "main/code_0202cb30.h"
#include "main/code_0203a618.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_02041584.h"
#include "main/code_02041724.h"
#include "main/code_02042e7c.h"
#include "main/code_02042acc.h"
#include "main/code_02042b4c.h"
#include "main/code_02040fe0.h"
#include "main/code_02041210.h"
#include "main/code_0204307c.h"
#include "main/code_02041324.h"
#include "main/code_02041624.h"
#include "main/code_02003260.h"
#include "main/code_02040018.h"
#include "main/code_020b132c.h"
#include "main/code_02041078.h"
#include "main/code_0204487c.h"
#include "main/code_020414fc.h"
#include "main/code_0203e81c.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02001afc.h"
#include "main/code_02042d84.h"
#include "main/code_02047210.h"

#pragma thumb on

// Stay hidden until the player comes near or a map flag calls the character out
void Pokemon::UpdateHiddenWaitState(Vec3 *velocity) {
    Vec3 zeroVec;
    s32 isRevealed = 0;
    if (mNoActionTimer == 0 && GetPlayerDistance() < GetNearDistance()) {
        isRevealed = 1;
    } else if (IsInView() != 0) {
        if (mAccessMap->mRevealsHiddenPokemon != 0) {
            isRevealed = 1;
        }
    }
    if (isRevealed != 0) {
        SetTouchable(1);
        if (IsBlockedPosition(GetPosition()) == 0) {
            SetCollisionEnabled(1);
        }
        mHidden = 0;
        if (mUsesSpawnHeading == 0) {
            if ((mPokemonFlags & 0x40) != 0) {
                mVelocityY = 0;
                Vec3 *playerPosition = GetPlayerPosition();
                mTarget.x = playerPosition->x;
                mTarget.y = playerPosition->y;
                mTarget.z = playerPosition->z;
                mHeading = GetTargetHeading();
                FaceHeading();
                mFgmHandle[0].Play(46);
                SetState(15);
            } else if ((mPokemonFlags & 0x80) != 0) {
                mVelocityY = 0;
                Vec3 *playerPosition = GetPlayerPosition();
                mTarget.x = playerPosition->x;
                mTarget.y = playerPosition->y;
                mTarget.z = playerPosition->z;
                mHeading = GetTargetHeading();
                FaceHeading();
                SetVec(&zeroVec, 0, 0, 0);
                mAttackDirection.x = zeroVec.x;
                mAttackDirection.y = zeroVec.y;
                mAttackDirection.z = zeroVec.z;
                mAttackStrength = 0;
                mHitKind = 2;
                mFgmHandle[0].Play(46);
                SetState(15);
            } else {
                s32 angle = WrapRadians(GetPlayerHeading() + 0x3244);
                Vec3 targetPoint = *GetPosition();
                targetPoint.x =
                    targetPoint.x - (angle >= 0 ? gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2]
                                                : -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2]);
                if (angle < 0) {
                    angle = -angle;
                }
                targetPoint.z = targetPoint.z - gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
                mTarget.x = targetPoint.x;
                mTarget.y = targetPoint.y;
                mTarget.z = targetPoint.z;
                s32 noActionTimer = mNoActionTimer;
                if (noActionTimer < 240) {
                    mNoActionTimer = 240;
                }
                SetState(18);
            }
        } else {
            Vec3 targetPoint = *GetPosition();
            mHeading = mSpawnHeading;
            s32 angle = mHeading;
            targetPoint.x = targetPoint.x - (angle >= 0 ? gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2]
                                                        : -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2]);
            if (angle < 0) {
                angle = -angle;
            }
            targetPoint.z = targetPoint.z - gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
            mTarget.x = targetPoint.x;
            mTarget.y = targetPoint.y;
            mTarget.z = targetPoint.z;
            s32 noActionTimer = mNoActionTimer;
            if (noActionTimer < 240) {
                mNoActionTimer = 240;
            }
            SetState(18);
        }
        mPokemonFlags = mPokemonFlags & ~0x20;
        if (GetPosition()->y == 0) {
            SpawnTerrainEffect();
            PlayLandingFgm();
        }
    }
}

void Pokemon::UpdateApproachState(Vec3 *velocity) {
    if (IsCharacterHandleValid(&mApproachTarget) == 0 || mApproachCancelled != 0) {
        SetState(2);
        return;
    }
    switch (mStep) {
        case 0:
            if (GetWazaKind() == 14) {
                mStep = 10;
            } else {
                PickApproachPoint();
                mStep = 1;
            }
            break;
        case 1:
            SetMoveAnimation();
            SetFacing(GetPokemonHeadingQuadrant(GetTargetHeading()));
            mAnim.mStepsPerCall = 2;
            mStep = 2;
            break;
        case 2: {
            s32 heading = GetTargetHeading();
            s32 runSpeed = GetRunSpeed();
            if (GetTargetDistance() < runSpeed * 2) {
                mStep = 10;
            } else {
                AddHeadingStep(velocity, runSpeed, heading);
            }
            break;
        }
        case 10: {
            mApproachFinished = 1;
            Vec3 *targetPosition = GetCharacterHandlePosition(&mApproachTarget);
            mTarget.x = targetPosition->x;
            mTarget.y = targetPosition->y;
            mTarget.z = targetPosition->z;
            mHeading = GetTargetHeading();
            FaceHeading();
            mAnim.mStepsPerCall = 1;
            mStep = 11;
            break;
        }
        case 11:
            if (mApproachActionRequested != 0) {
                SetTouchable(0);
                switch (GetWazaKind()) {
                    case 7:
                        SetState(111);
                        break;
                    case 14:
                        SetState(14);
                        break;
                    default:
                        SetState(8);
                        break;
                }
            }
            break;
    }
}

void Pokemon::PickApproachPoint() {
    Vec3 point;
    Vec3 otherPoint;
    Vec3 minXCorner;
    Vec3 maxXCorner;
    Vec3 minZCorner;
    Vec3 maxZCorner;
    Vec3 minXMinZCorner;
    Vec3 maxXMinZCorner;
    Vec3 minXMaxZCorner;
    Vec3 maxXMaxZCorner;
    Vec3 sideMinXCorner;
    Vec3 sideMaxXCorner;
    point = *GetCharacterHandlePosition(&mApproachTarget);
    Character *character = IsCharacterHandleValid(&mApproachTarget) != 0 ? mApproachTarget.mCharacter : 0;
    switch (character->GetReactionValue(GetWazaKind())) {
        case 1:
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        case 2: {
            minXCorner =
                (IsCharacterHandleValid(&mApproachTarget) != 0 ? mApproachTarget.mCharacter : 0)->GetCellRectCorner(1);
            point.x = point.x + (minXCorner.x - 0x3000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        case 3: {
            maxXCorner =
                (IsCharacterHandleValid(&mApproachTarget) != 0 ? mApproachTarget.mCharacter : 0)->GetCellRectCorner(2);
            point.x = point.x + (maxXCorner.x + 0x4000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        case 4: {
            minZCorner =
                (IsCharacterHandleValid(&mApproachTarget) != 0 ? mApproachTarget.mCharacter : 0)->GetCellRectCorner(1);
            point.z = point.z + (minZCorner.z - 0x3000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        case 5: {
            maxZCorner =
                (IsCharacterHandleValid(&mApproachTarget) != 0 ? mApproachTarget.mCharacter : 0)->GetCellRectCorner(0);
            point.z = point.z + (maxZCorner.z + 0x4000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        case 6: {
            minXMinZCorner =
                (IsCharacterHandleValid(&mApproachTarget) != 0 ? mApproachTarget.mCharacter : 0)->GetCellRectCorner(1);
            point.x = point.x + (minXMinZCorner.x - 0x3000);
            point.z = point.z + (minXMinZCorner.z - 0x3000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        case 7: {
            maxXMinZCorner =
                (IsCharacterHandleValid(&mApproachTarget) != 0 ? mApproachTarget.mCharacter : 0)->GetCellRectCorner(2);
            point.x = point.x + (maxXMinZCorner.x + 0x4000);
            point.z = point.z + (maxXMinZCorner.z - 0x3000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        case 8: {
            minXMaxZCorner =
                (IsCharacterHandleValid(&mApproachTarget) != 0 ? mApproachTarget.mCharacter : 0)->GetCellRectCorner(0);
            point.x = point.x + (minXMaxZCorner.x - 0x3000);
            point.z = point.z + (minXMaxZCorner.z + 0x4000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        case 9: {
            maxXMaxZCorner =
                (IsCharacterHandleValid(&mApproachTarget) != 0 ? mApproachTarget.mCharacter : 0)->GetCellRectCorner(3);
            point.x = point.x + (maxXMaxZCorner.x + 0x4000);
            point.z = point.z + (maxXMaxZCorner.z + 0x4000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        case 10: {
            otherPoint = point;
            sideMinXCorner =
                (IsCharacterHandleValid(&mApproachTarget) != 0 ? mApproachTarget.mCharacter : 0)->GetCellRectCorner(1);
            point.x = point.x + (sideMinXCorner.x - 0x3000);
            s32 distance = GetPointDistance(&point);
            sideMaxXCorner =
                (IsCharacterHandleValid(&mApproachTarget) != 0 ? mApproachTarget.mCharacter : 0)->GetCellRectCorner(2);
            otherPoint.x = otherPoint.x + (sideMaxXCorner.x + 0x4000);
            if (distance <= GetPointDistance(&otherPoint)) {
                mTarget.x = point.x;
                mTarget.y = point.y;
                mTarget.z = point.z;
            } else {
                mTarget.x = otherPoint.x;
                mTarget.y = otherPoint.y;
                mTarget.z = otherPoint.z;
            }
            break;
        }
        default:
            FindSidePointNearPlayer(&point, 2);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
    }
}

// Take the point beside the other character that is nearest the player
BOOL Pokemon::FindSidePointNearPlayer(Vec3 *point, s32 flags) {
    Vec3 candidates[4];
    candidates[0].z = 0;
    candidates[0].y = 0;
    candidates[0].x = 0;
    candidates[1].z = 0;
    candidates[1].y = 0;
    candidates[1].x = 0;
    candidates[2].z = 0;
    candidates[2].y = 0;
    candidates[2].x = 0;
    candidates[3].z = 0;
    candidates[3].y = 0;
    candidates[3].x = 0;
    s32 angle;
    s32 bestDistance = 0x7fffffff;
    s32 bestIndex = -1;
    s32 deltaX;
    s32 deltaZ;
    s32 isFromPoint = flags & 1;
    s32 cornerIndex;
    s32 edgeX;
    Character *noCharacter = 0;
    s32 m;
    Character *noCharacterMaxZ = 0;
    s32 maxZCornerIndex = 0;
    Character *noCharacterMinX = 0;
    Character *noCharacterMinZ = 0;
    Character *noCharacterMaxX = 0;
    s32 m2;
    s32 notBlocked = 0;
    s32 j;
    s32 blocked = -1;
    s32 i;
    int distances[4];
    int blockedFlags[4];
    Vec3 probePoint;
    Vec3 cornerCopy;
    Vec3 corner;
    Vec3 facingOffset;
    Vec3 maxZCorner;
    Vec3 minXCorner;
    Vec3 minZCorner;
    Vec3 maxXCorner;
    flags = flags & 2;
    for (i = 0; i < 4; i++) {
        if (isFromPoint == 0) {
            corner = (IsCharacterHandleValid(&mApproachTarget) != 0 ? mApproachTarget.mCharacter : noCharacter)
                         ->GetCellRectCorner(i & 3);
            cornerIndex = i & 3;
            cornerCopy = corner;
            m = i * 12;
            CopyVec(&candidates[i], &cornerCopy);
            facingOffset = GetFacingPointOffset((i + 2) & 3);
            edgeX = facingOffset.x + candidates[i].x;
            switch (i) {
                case 0:
                case 1:
                    if (edgeX > -0x1000) {
                        candidates[i].x = candidates[i].x - (edgeX + 0x1000);
                    }
                    break;
                case 2:
                case 3:
                    if (edgeX < 0x1000) {
                        candidates[i].x = candidates[i].x + (0x1000 - edgeX);
                    }
                    break;
            }
            AddToVec(&candidates[i], *point);
            switch (cornerIndex) {
                case 0:
                    candidates[i].x = candidates[i].x & 0xfffff000;
                    candidates[i].z = (candidates[i].z + 0x1000) & 0xfffff000;
                    break;
                case 1:
                    candidates[i].x = candidates[i].x & 0xfffff000;
                    candidates[i].z = candidates[i].z & 0xfffff000;
                    break;
                case 2:
                    candidates[i].x = (candidates[i].x + 0x1000) & 0xfffff000;
                    candidates[i].z = candidates[i].z & 0xfffff000;
                    break;
                case 3:
                    candidates[i].x = (candidates[i].x + 0x1000) & 0xfffff000;
                    candidates[i].z = (candidates[i].z + 0x1000) & 0xfffff000;
                    break;
            }
        } else {
            m = i * 12;
            CopyVec(&candidates[i], point);
            switch (i & 3) {
                case 0:
                    maxZCorner =
                        (IsCharacterHandleValid(&mApproachTarget) != 0 ? mApproachTarget.mCharacter : noCharacterMaxZ)
                            ->GetCellRectCorner(maxZCornerIndex);
                    candidates[i].z = candidates[i].z + maxZCorner.z;
                    candidates[i].z = (candidates[i].z + 0x1000) & 0xfffff000;
                    break;
                case 1:
                    minXCorner =
                        (IsCharacterHandleValid(&mApproachTarget) != 0 ? mApproachTarget.mCharacter : noCharacterMinX)
                            ->GetCellRectCorner(1);
                    candidates[i].x = candidates[i].x + minXCorner.x;
                    candidates[i].x = candidates[i].x & 0xfffff000;
                    break;
                case 2:
                    minZCorner =
                        (IsCharacterHandleValid(&mApproachTarget) != 0 ? mApproachTarget.mCharacter : noCharacterMinZ)
                            ->GetCellRectCorner(2);
                    candidates[i].z = candidates[i].z + minZCorner.z;
                    candidates[i].z = candidates[i].z & 0xfffff000;
                    break;
                case 3:
                    maxXCorner =
                        (IsCharacterHandleValid(&mApproachTarget) != 0 ? mApproachTarget.mCharacter : noCharacterMaxX)
                            ->GetCellRectCorner(3);
                    candidates[i].x = candidates[i].x + maxXCorner.x;
                    candidates[i].x = (candidates[i].x + 0x1000) & 0xfffff000;
                    break;
            }
        }
        m2 = i * 12;
        distances[i] =
            ComputeLength2D(GetPlayerPosition()->x - candidates[i].x, GetPlayerPosition()->z - candidates[i].z);
        blockedFlags[i] = notBlocked;
        if (flags == 0) {
            deltaX = candidates[i].x - GetPosition()->x;
            deltaZ = candidates[i].z - GetPosition()->z;
            angle = WrapRadians(FX_Atan2(deltaX, deltaZ));
            deltaX = (-(angle >= 0 ? gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2]
                                   : -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2])) /
                     2;
            if (angle < 0) {
                angle = -angle;
            }
            deltaZ = (-gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) / 2;
            probePoint.x = candidates[i].x;
            probePoint.y = candidates[i].y;
            probePoint.z = candidates[i].z;
            for (j = 0; j < 4; j++) {
                if (IsBlockedPosition(&probePoint) != 0) {
                    blockedFlags[i] = blocked;
                    break;
                }
                probePoint.x = probePoint.x + deltaX;
                probePoint.z = probePoint.z + deltaZ;
            }
        }
        if (blockedFlags[i] == 0) {
            if (distances[i] < bestDistance) {
                bestDistance = distances[i];
                bestIndex = i;
            }
        }
    }
    if (bestIndex >= 0) {
        CopyVec(point, &candidates[bestIndex]);
        return TRUE;
    }
    return FALSE;
}

void Pokemon::UpdateForcedLeaveState(Vec3 *velocity) {
    s32 speed = (gGameData->mTuningValues.mSpeedRate * 1000) >> 12;
    switch (mStep) {
        case 0:
        case 1:
            mViewWarpDisabled = 1;
            if (mFlying == 0) {
                if (GetPosition()->y > 0) {
                    ApplyFall(velocity);
                    break;
                }
            }
            if (mStep != 0) {
                SpawnEffect77();
            }
            switch (mMoveKind) {
                case 9:
                    PlaySpeciesStreamSound();
                    SpawnEffect9b();
                    SetAnimation(6);
                    mStep = 20;
                    break;
                case 10:
                    PlaySpeciesStreamSound();
                    SetAnimation(5);
                    mStep = 20;
                    break;
                case 18:
                    PlaySpeciesStreamSound();
                    mActionEffectTimer = 1;
                    mStep = 30;
                    break;
                default:
                    const Vec3 &sidePoint = GetViewSidePoint(this, 1);
                    mTarget.x = sidePoint.x;
                    mTarget.y = sidePoint.y;
                    mTarget.z = sidePoint.z;
                    if (GetPosition()->x > mTarget.x) {
                        mTarget.x = mTarget.x - 0x20000;
                    } else {
                        mTarget.x = mTarget.x + 0x20000;
                    }
                    mTargetSet = 1;
                    ResetMoveState();
                    SetMoveAnimation();
                    mHeading = GetTargetHeading();
                    FaceHeading();
                    mAnim.mStepsPerCall = 2;
                    if (mStep == 0) {
                        mStep = 10;
                    } else {
                        mStateTimer = 60;
                        mStep = 2;
                    }
                    break;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                mStep = 10;
            }
            break;
        case 10:
            AdvanceMove(velocity, speed);
            if (IsNearViewSide(this) != 0) {
                PlaySpeciesStreamSound();
                if (DoesVanish() != 0) {
                    if (mHidden == 0) {
                        SpawnEffectPairBelow();
                    }
                    mStep = 40;
                } else {
                    mAfterimageSpacing = 4;
                    mStep = 11;
                }
            }
            break;
        case 11:
            velocity->y = velocity->y + 0x800;
            AddHeadingStep(velocity, speed, mHeading);
            if (HasRisenOutOfView(this) != 0) {
                mStep = 100;
            }
            break;
        case 20:
            if (IsAnimEnding(&mAnim, mData) != 0) {
                mStep = 100;
            }
            break;
        case 30:
            if (mAlpha <= 1) {
                mStep = 100;
            }
            break;
        case 40:
            mCanHide = 1;
            mHidden = 1;
            mStateCounter = 64;
            mStep = 41;
            break;
        case 41:
            mStateCounter = mStateCounter - 1;
            mAlpha = mStateCounter >> 1;
            if (mStateCounter <= 0) {
                mStep = 100;
            }
            break;
        case 100:
            mForcedLeaveFinished = 1;
            mCharacterFlags = mCharacterFlags & ~0x10;
            SetState(115);
            if (mRemoveAfterLeave != 0) {
                RemoveFromPlay();
            }
            break;
    }
}

void Pokemon::UpdateHopState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            mViewWarpDisabled = 1;
            SetMoveAnimation();
            PlaySpeciesStreamSound();
            SpawnEffect77();
            if (ShouldSkipHop() != 0) {
                StartForcedLeave();
            } else {
                mVelocityY = GetJumpVelocity();
                mFallAccel = mBaseFallAccel;
                mStep = 1;
            }
            break;
        case 1:
            velocity->y = mVelocityY;
            mVelocityY = mVelocityY + mFallAccel;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                StartForcedLeave();
            }
            break;
    }
}

void Pokemon::UpdateSpinState(Vec3 *velocity) {
    ApplyFall(velocity);
    switch (mStep) {
        case 0:
            if (mMoveKind != 9) {
                if (mMoveKind == 36) {
                    SetAnimation(12);
                } else {
                    SetMoveAnimation();
                }
            }
            mLineHitReaction = 2;
            StopEffects();
            {
                s32 characterId = GetCharacterId();
                if (characterId != 140 && characterId != 141) {
                    StopRecordEffect();
                }
            }
            mAnim.mFlags = mAnim.mFlags & ~ANIM_FLAG_PAUSED;
            mStateTimer = 30;
            mStep = 1;
            break;
        case 1: {
            u32 facing = mFacing;
            if ((mStateTimer & 3) == 0) {
                facing = facing + 1;
                if (facing >= 4) {
                    facing = 0;
                }
            }
            SetFacing(facing);
            if (mStateTimer == 0) {
                if (mGrown == 0) {
                    mLineHitReaction = 0;
                    SetState(2);
                }
            }
            break;
        }
    }
}

void Pokemon::UpdateLeaveState(Vec3 *velocity) {
    s32 speed = (gGameData->mTuningValues.mSpeedRate * 1000) >> 12;
    s32 hasArrived;
    switch (mStep) {
        case 0:
            if (mFlying == 0) {
                if (GetPosition()->y > 0) {
                    ApplyFall(velocity);
                    break;
                }
            }
            SetMoveAnimation();
            switch (mMoveKind) {
                case 9:
                    mFgmHandle[0].Play(59);
                    SpawnEffect9b();
                    SetAnimation(6);
                    mStep = 20;
                    break;
                case 18:
                    mFgmHandle[0].Play(59);
                    mActionEffectTimer = 1;
                    mStep = 30;
                    break;
                case 10:
                    mFgmHandle[0].Play(59);
                    SetAnimation(5);
                    mStep = 20;
                    break;
                default:
                    const Vec3 &sidePoint = GetViewSidePoint(this, 1);
                    mTarget.x = sidePoint.x;
                    mTarget.y = sidePoint.y;
                    mTarget.z = sidePoint.z;
                    mTargetSet = 1;
                    mHeading = GetTargetHeading();
                    FaceHeading();
                    if (DoesVanish() != 0) {
                        mFgmHandle[0].Play(59);
                        if (mHidden == 0) {
                            SpawnEffectPairBelow();
                        }
                        mCanHide = 1;
                        mHidden = 1;
                        mStateCounter = 64;
                    } else {
                        mAnim.mStepsPerCall = 2;
                    }
                    ResetMoveState();
                    mStep = 10;
                    break;
            }
            break;
        case 10:
            hasArrived = AdvanceMove(velocity, speed);
            if (DoesVanish() != 0) {
                mStateCounter = mStateCounter - 1;
                mAlpha = mStateCounter >> 1;
                if (mStateCounter <= 0) {
                    mStep = 100;
                }
            } else if (IsNearViewSide(this) != 0) {
                mStep = 11;
            } else if (hasArrived != 0) {
                mStep = 0;
            }
            break;
        case 11:
            hasArrived = AdvanceMove(velocity, speed);
            if (IsNearViewSide(this) != 0) {
                mFgmHandle[0].Play(59);
                mAfterimageSpacing = 4;
                mStep = 12;
            } else if (hasArrived != 0) {
                mStep = 0;
            }
            break;
        case 12:
            velocity->y = velocity->y + 0x800;
            AddHeadingStep(velocity, speed, mHeading);
            if (HasRisenOutOfView(this) != 0) {
                mStep = 100;
            }
            break;
        case 20:
            if (IsAnimEnding(&mAnim, mData) != 0) {
                mStep = 100;
            }
            break;
        case 30:
            if (mAlpha <= 1) {
                mStep = 100;
            }
            break;
        case 100:
            mHidden = 1;
            mDrawFlags = mDrawFlags | 1;
            mShadow.mHidden = 1;
            mCharacterFlags = mCharacterFlags & ~0x10;
            mCanHide = 0;
            mPokemonFlags = mPokemonFlags & ~0x400;
            SetState(115);
            break;
    }
}

BOOL Map::IsCaptureActive() {
    return FALSE;
}
