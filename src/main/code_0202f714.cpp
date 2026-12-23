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

#pragma thumb on

// Jumps, then keeps turning while the target stays.
void UnkStruct_020346f0::UpdateJumpSpinState(Vec3 *velocity) {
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
            if (velocity->y + vfunc_76()->y < 0) {
                velocity->y = -vfunc_76()->y;
                mStateTimer = 0;
                mStep = 2;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                mStateTimer = 120;
                PlaySharedStream(&mStreamSoundOwner, vfunc_4(), 0);
            }
            if (IsCharacterHandleValid(&mOtherObject) != 0) {
                SetAnimation(0);
                facing = mFacing;
                if ((mUpdateFrames & 3) == 0) {
                    facing++;
                    if (facing >= 4) {
                        facing = 0;
                    }
                }
                SetFacing(facing);
            } else {
                SetCharacterHandle((Unk02003260G *) &mOtherObject, NULL);
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateState76(Vec3 *velocity) {
    s32 timer;
    Vec3 *playerPosition;
    Vec3 *targetPoint;
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            func_020426a4();
            PlaySpeciesStreamSound();
            mStateTimer = 180;
            ResetMoveState();
            mUnk_2be = 4;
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
                SetState(2);
            }
            break;
        case 2:
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                switch (GetAnimation()) {
                    case 10:
                        SetAnimation(5);
                        break;
                    case 5:
                        mHeading = GetTargetHeading();
                        FaceHeading();
                        if (IsCharacterHandleValid(&mOtherObject) != 0) {
                            Vec3 point = GetFacingPointPosition(GetFacing());
                            (IsCharacterHandleValid(&mOtherObject) != 0 ? mOtherObject : NULL)->vfunc_74(point);
                            Vec3 position;
                            targetPoint = &mTarget;
                            position.x = targetPoint->x;
                            position.y = targetPoint->y;
                            position.z = targetPoint->z;
                            (IsCharacterHandleValid(&mOtherObject) != 0 ? mOtherObject : NULL)->vfunc_94(&position);
                        }
                        SetCharacterHandle((Unk02003260G *) &mOtherObject, NULL);
                        mUnk_4fc[0].func_v2(63);
                        if (mAnimData11 != 0) {
                            SetAnimation(11);
                            break;
                        }
                    default:
                        timer = mNoActionTimer;
                        if (timer < 240) {
                            mNoActionTimer = 240;
                        }
                        SetState(6);
                        break;
                }
            }
            if (GetAnimation() == 5) {
                TurnTowardTarget();
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateRunToPlayerState(Vec3 *velocity) {
    Vec3 *playerPosition;
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            func_020426a4();
            PlaySpeciesStreamSound();
            mStateTimer = 180;
            ResetMoveState();
            mUnk_2be = 3;
            mStep = 1;
            break;
        case 1:
            playerPosition = GetPlayerPosition();
            mTarget.x = playerPosition->x;
            mTarget.y = playerPosition->y;
            mTarget.z = playerPosition->z;
            AdvanceMove(velocity, GetRunSpeed());
            if (GetPlayerDistance() > GetFarDistance() || mStateTimer == 0) {
                SetState(2);
            }
            break;
    }
}

// Rises out of view, taking the target along.
void UnkStruct_020346f0::UpdateRiseAwayState(Vec3 *velocity) {
    UnkStruct_020346f0 *target = IsCharacterHandleValid(&mOtherObject) != 0 ? mOtherObject : NULL;
    UnkStruct_020346f0 *released;
    target->vfunc_74(*vfunc_76());
    velocity->y += 0x400;
    if (func_020403d0(this) != 0) {
        mUnk_2be = 0;
        mUnk_418 &= ~0x10;
        SetState(115);
        if (IsCharacterHandleValid(&mOtherObject) != 0) {
            released = IsCharacterHandleValid(&mOtherObject) != 0 ? mOtherObject : NULL;
            released->vfunc_87(vfunc_10());
        }
        SetCharacterHandle((Unk02003260G *) &mOtherObject, NULL);
    }
}

void UnkStruct_020346f0::UpdateJumpThenRunOffState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            if (mUnk_667 != 0) {
                PlaySpeciesStreamSound();
            }
            mVelocityY = GetJumpVelocity();
            mFallAccel = mBaseFallAccel;
            mStep = 1;
            break;
        case 1:
            velocity->y = mVelocityY;
            mVelocityY += mFallAccel;
            if (velocity->y + vfunc_76()->y < 0) {
                velocity->y = -vfunc_76()->y;
                StartRunToViewEdge();
            }
            break;
    }
}

// Appears from hiding for one animation, then hides again.
void UnkStruct_020346f0::UpdatePeekOutState(Vec3 *velocity) {
    s32 timer;
    switch (mStep) {
        case 0:
            SpawnEffectPairBelow();
            SetGroundEffect(0);
            SetAnimation(3);
            mHidden = 0;
            SetCollisionEnabled(1);
            PlaySpeciesStreamSound();
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                SpawnEffectPairBelow();
                mHidden = 1;
                SetCollisionEnabled(0);
                timer = mNoActionTimer;
                if (timer < 180) {
                    mNoActionTimer = 180;
                }
                SetAnimation(0);
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdatePeekDelayState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            mStateTimer = GetSightActionTime();
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                SetState(19);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateSinkState(Vec3 *velocity) {
    if ((mUpdateFrames & 15) == 0) {
        SpawnEffectPairBelow();
    }
    switch (mStep) {
        case 0:
            SetAnimation(10);
            mStep = 1;
            break;
        case 1:
            velocity->y = -0x200;
            if (velocity->y + vfunc_76()->y < -0x8000) {
                vfunc_75(vfunc_76()->x, 0, vfunc_76()->z);
                mHidden = 1;
                mUnk_8c &= ~2;
                SetState(3);
            } else {
                mHidden = 0;
                mUnk_8a = -vfunc_76()->y >> 9;
                mUnk_8c |= 2;
                SetGroundEffect(1);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateEmergeState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetGroundEffect(0);
            SpawnEffectPairBelow();
            SetAnimation(11);
            mVelocityY = GetJumpVelocity();
            vfunc_75(vfunc_76()->x, -0x8000, vfunc_76()->z);
            mStep = 1;
            break;
        case 1:
            mVelocityY += mBaseFallAccel;
            velocity->y = mVelocityY;
            mHidden = 0;
            if (velocity->y + vfunc_76()->y < 0) {
                mUnk_8a = -vfunc_76()->y >> 9;
                mUnk_8c |= 2;
            } else {
                mUnk_8c &= ~2;
                mStep = 2;
            }
            break;
        case 2:
            mVelocityY += mBaseFallAccel;
            velocity->y = mVelocityY;
            if (velocity->y < 0) {
                if (velocity->y + vfunc_76()->y <= 0) {
                    velocity->y = -vfunc_76()->y;
                    SetCollisionEnabled(1);
                    SpawnEffectPairBelow();
                    SetState(3);
                }
            }
            break;
    }
}

// Leaps out from below the ground.
void UnkStruct_020346f0::UpdateLeapOutState(Vec3 *velocity) {
    s32 spawned = 0;
    s32 anyAbove = 0;
    u32 i;
    s32 timer;
    Vec3 position;
    Vec3 position2;
    Vec3 *segment;
    switch (mStep) {
        case 0:
            if (mAnimData11 != 0) {
                SetAnimation(11);
            } else {
                SetAnimation(1);
            }
            SetGroundEffect(0);
            SpawnEffectPairBelow();
            mVelocityY = GetJumpVelocity();
            vfunc_75(vfunc_76()->x, -0x8000, vfunc_76()->z);
            func_02040518(this);
            mTurnHeading = mHeading;
            FaceHeading();
            mHidden = 0;
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
                if (GetAnimation() == 11) {
                    SetAnimation(1);
                }
            }
            if (mSegmentChain != NULL) {
                for (i = 0; i < mSegmentChain->mData->mSegmentCount; i++) {
                    segment = GetSegmentPosition(mSegmentChain, i);
                    if (segment->y > 0) {
                        if (mSegmentChain->mData != NULL && i <= mSegmentChain->mData->mSegmentCount) {
                            mSegmentChain->mSegments[i].mBillboard->mUnk_84 &= ~1;
                        }
                    } else {
                        if (mSegmentChain->mData != NULL && i <= mSegmentChain->mData->mSegmentCount) {
                            mSegmentChain->mSegments[i].mBillboard->mUnk_84 |= 1;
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
                if (velocity->y + vfunc_76()->y <= 0) {
                    SpawnEffectPairBelow();
                    if (mSegmentChain != NULL) {
                        mHidden = 1;
                        mStep = 3;
                    } else {
                        velocity->y = -vfunc_76()->y;
                        if (mAnimData10 != 0) {
                            SetAnimation(10);
                            mStep = 2;
                        } else {
                            mStep = 10;
                        }
                    }
                }
            }
            break;
        case 2:
            if (IsAnimEnding(&mAnim, mUnk_38) != 0) {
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
                        mSegmentChain->mSegments[i].mBillboard->mUnk_84 &= ~1;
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
                        mSegmentChain->mSegments[i].mBillboard->mUnk_84 |= 1;
                    }
                }
            }
            if (anyAbove == 0) {
                velocity->y = -vfunc_76()->y;
                mStep = 10;
            }
            break;
        case 10:
            mHidden = 1;
            timer = mNoActionTimer;
            if (timer < 240) {
                mNoActionTimer = 240;
            }
            SetState(2);
            break;
    }
}

// Fades out, moves to the target and fades back in.
void UnkStruct_020346f0::UpdateFadeMoveState(Vec3 *velocity) {
    s32 timer;
    switch (mStep) {
        case 0:
            SetCollisionEnabled(0);
            mUnk_61e = 64;
            SpawnNoticeEffect();
            mStep = 1;
            break;
        case 1:
            mUnk_61e = mUnk_61e - 1;
            mAlpha = mUnk_61e >> 1;
            if (mUnk_61e <= 0) {
                func_02040518(this);
                ResetMoveState();
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(velocity, GetWalkSpeed()) != 0) {
                mUnk_61e = 0;
                mStep = 3;
            }
            break;
        case 3:
            mUnk_61e = mUnk_61e + 1;
            mAlpha = mUnk_61e >> 1;
            if (mUnk_61e >= 64) {
                mAlpha = 30;
                timer = mNoActionTimer;
                if (timer < 300) {
                    mNoActionTimer = 300;
                }
                SetCollisionEnabled(1);
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateLandingState(Vec3 *velocity) {
    s32 i;
    s32 j;
    s32 timer;
    Vec3 point;
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            func_020426a4();
            PlaySpeciesStreamSound();
            const Vec3 &destination = func_02040720(this);
            mTarget.x = destination.x;
            mTarget.y = destination.y;
            mTarget.z = destination.z;
            ResetMoveState();
            mStep = 1;
            break;
        case 1:
            AdvanceMove(velocity, GetRunSpeed());
            if (vfunc_76()->y < 0x1000) {
                timer = mNoActionTimer;
                if (timer < 240) {
                    mNoActionTimer = 240;
                }
                SetState((u16) GetRestState());
            }
            break;
    }
    if (GetSightAction() == 35) {
        if (mKind == 0) {
            Vec3 *playerPosition = GetPlayerPosition();
            mTarget.x = playerPosition->x;
            mTarget.y = playerPosition->y;
            mTarget.z = playerPosition->z;
        } else if (func_02040868(this, &point, &i, &j) != 0) {
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
        }
    }
}
