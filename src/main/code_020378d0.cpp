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
void UnkStruct_020346f0::UpdateRecordEffectState(Vec3 *move) {
    Vec3 spawnPos;
    Vec3 otherPos;
    Vec3 facingPos;
    int value;
    int secondValue;
    int thirdValue;
    if (mUnk_623 == 0) {
        ApplyFall(move);
    }
    switch (mStep) {
        case 0:
            FaceHeading();
            switch (vfunc_7()) {
                case 207:
                case 208:
                case 209:
                    mUnk_66a = 1;
            }
            if (mRepeatsEffect == 0 || mRepeatRemaining == mRecord->mUnk_28->mRepeatCount) {
                func_020426a4();
            }
            StopRecordEffect();
            mUnk_61e = mRecord->mUnk_28->mEffectCountBase;
            if (mRecord->mUnk_28->mEffectCountRange != 0) {
                mUnk_61e = mUnk_61e + (s16) MapRandomBelow(mRecord->mUnk_28->mEffectCountRange + 1);
            }
            if (GetAnimation() == 1 && mMoveKind == 9 && mUnk_625 != 0) {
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
            mStateTimer = mRecord->mUnk_28->mEffectDelayFrameCount;
            if (mRecord->mUnk_28->mSoundMode >= 1) {
                PlaySpeciesStreamSound();
            }
            if (mKind == 0 && mRecord->mUnk_2c->mUnk_1f != 0) {
                mUnk_2be = 0;
            }
            mStep = 10;
            break;
        case 1:
            if (IsAnimEnding(mAnim, mUnk_38) == 0) {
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
                mStateTimer = mRecord->mUnk_28->mEffectDelayFrameCount;
                if (mRecord->mUnk_28->mSoundMode >= 1) {
                    PlaySpeciesStreamSound();
                }
                if (mKind == 0 && mRecord->mUnk_2c->mUnk_1f != 0) {
                    mUnk_2be = 0;
                }
                mStep = 10;
            }
            break;
        case 10:
            if (GetAnimation() == 3 && mStateTimer == 0) {
                SpawnRecordEffect(&mRecordEffect, GetFacing(), NULL, &spawnPos);
                if (mApproachActionRequested != 0 && mApproachCancelled == 0 &&
                    IsCharacterHandleValid(&mApproachTarget) != 0) {
                    UnkStruct_020346f0 *other = IsCharacterHandleValid(&mApproachTarget)
                                                    ? (UnkStruct_020346f0 *) mApproachTarget.mUnk_00
                                                    : NULL;
                    const Vec3 &otherPoint = other->vfunc_39(vfunc_17());
                    otherPos = otherPoint;
                    if (IsEffectAlive(&mRecordEffect) != 0) {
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
                if (mRecord->mUnk_28->mShakeLevel != 0) {
                    func_020448fc(mRecord->mUnk_28->mShakeLevel);
                }
                mStep = 11;
            }
        case 11:
            if (IsAnimEnding(mAnim, mUnk_38) != 0) {
                switch (GetAnimation()) {
                    case 3:
                        mUnk_61e = mUnk_61e - 1;
                        if (mUnk_61e <= 0) {
                            if (mAttack1StandDesc != 0) {
                                SetAnimation(9);
                            } else {
                                SetAnimation(0);
                            }
                            if (mState != 9 && mState != 13) {
                                StopRecordEffect();
                            }
                            if (mKind == 0) {
                                mUnk_2be = 1;
                            }
                        } else {
                            mStateTimer = mRecord->mUnk_28->mEffectDelayFrameCount;
                            if (mRecord->mUnk_28->mSoundMode == 2) {
                                PlaySpeciesStreamSound();
                            }
                            mStep = 10;
                        }
                        if (mRecord->mUnk_28->mEffectId == 1) {
                            StopRecordEffect();
                        }
                        break;
                    case 9:
                        SetAnimation(0);
                        break;
                }
                if (GetAnimation() == 0) {
                    if (mApproachActionRequested != 0 && mApproachCancelled == 0 &&
                        IsCharacterHandleValid(&mApproachTarget) != 0) {
                        value = vfunc_17();
                        secondValue = vfunc_18();
                        thirdValue = vfunc_13();
                        func_02007748(&mApproachTarget, value, secondValue, thirdValue);
                    }
                    value = GetNoActionTime();
                    if (mNoActionTimer < value) {
                        mNoActionTimer = value;
                    }
                    value = GetNoActionTime();
                    if (mUnk_684 < value) {
                        mUnk_684 = value;
                    }
                    mUnk_66a = 0;
                    if (mRepeatsEffect != 0 && mRepeatRemaining != 0) {
                        mRepeatRemaining = mRepeatRemaining - 1;
                        if (mRepeatRemaining != 0) {
                            value = MapRandomBelow(2) != 0 ? 0x1922 : -0x1922;
                            mHeading = WrapRadians(value + mHeading);
                            FaceHeading();
                            SetState(8);
                            break;
                        }
                    }
                    SetState(2);
                }
            } else if (mKind == 2 && GetAnimation() == 3 && mRecord->mUnk_28->mEffectId == 4) {
                const Vec3 &backward = GetAngleVector(WrapRadians(mEffectHeading + 0x3244));
                Vec3 push;
                Vec3 scaled;
                Vec3 direction;
                direction = backward;
                scaled = *ScaleVec(&direction, 64);
                push = *DivideVec(&scaled, 0x1000);
                CopyVec(move, &push);
                if (IsEffectAlive(&mRecordEffect) != 0) {
                    facingPos = GetFacingPointPosition(GetFacing());
                    PlaceFollowEffect(&mRecordEffect, &facingPos);
                }
            }
            break;
    }
}
