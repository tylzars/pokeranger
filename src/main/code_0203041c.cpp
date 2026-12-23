#include "main/code_02066e28.h"
#include "main/code_020a5c54.h"
#include "main/code_020676ec.h"
#include "main/code_02067a20.h"
#include "main/code_0203041c.h"
#include "main/code_020375f0.h"
#include "main/code_02041584.h"
#include "main/code_0203ffe0.h"
#include "main/code_02040018.h"
#include "main/code_0203a618.h"
#include "main/code_0203e81c.h"
#include "main/code_02042e7c.h"
#include "main/code_02007818.h"
#include "main/code_0203f27c.h"
#include "main/code_020148d4.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_02041078.h"
#include "main/code_02041d88.h"
#include "main/code_02042b8c.h"
#include "main/code_02042d84.h"
#include "main/code_0204307c.h"
#include "main/code_02067cc0.h"
#include "main/code_020b132c.h"

UnkStruct_020346f0 *UnkStruct_020346f0::StateFindNearestFollower() {
    UnkStruct_020346f0 *object;
    UnkStruct_020346f0 *nearest = NULL;
    int nearestDist = 0x7fffffff;
    for (object = mList->mFirst; object != NULL; object = object->mNext) {
        if (object != this && (object->mUnk_418 & 0x10) && object->mKind == 1) {
            void *speciesTable = gPokemonDataTable;
            if (IsExcludedSpecies(speciesTable, object->vfunc_4()) == 0) {
                Vec3 *pos = vfunc_76();
                Vec3 *otherPos = object->vfunc_76();
                Vec3 *pos2 = vfunc_76();
                Vec3 *otherPos2 = object->vfunc_76();
                int dist = ComputeLength2D(pos->x - otherPos->x, pos2->z - otherPos2->z);
                if (dist < nearestDist) {
                    nearest = object;
                    nearestDist = dist;
                }
            }
        }
    }
    if (nearestDist > GetFarDistance()) {
        nearest = NULL;
    }
    return nearest;
}

void UnkStruct_020346f0::UpdateState32(Vec3 *velocity) {
    ApplyFall(velocity);
    switch (mStep) {
        case 0:
            mFallAccel = mBaseFallAccel;
            mPokemonFlags |= 0x10;
            SpawnFacingRecordEffect();
            if (mAnimData10) {
                SetAnimation(10);
                mStep = 1;
            } else {
                SetAnimation(5);
                mStep = 2;
            }
            break;
        case 1:
            if (IsAnimEnding(mAnim, mUnk_38)) {
                SetAnimation(5);
                mStep = 2;
            }
            break;
        case 2:
            mStateTimer = MapRandomBelow(120) + 180;
            mStep = 3;
            break;
        case 3:
            if (mStateTimer == 0) {
                if (mAnimData11) {
                    SetAnimation(11);
                    mStep = 4;
                } else {
                    mStep = 10;
                }
            }
            break;
        case 4:
            if (IsAnimEnding(mAnim, mUnk_38)) {
                mStep = 10;
            }
            break;
        case 10:
            ClearCaptureBlockedFlag();
            if ((s32) mNoActionTimer < 240) {
                mNoActionTimer = 240;
            }
            SetState(2);
            break;
    }
}

void UnkStruct_020346f0::UpdateGrowState(Vec3 *velocity) {
    u8 amount = mUnk_63d;
    if (amount == 0) {
        SetState(2);
        return;
    }
    Vec3 *size = &mUnk_78;
    s32 x = mUnk_78.x;
    s32 y = size->y;
    s32 z = size->z;
    switch (mStep) {
        case 0:
            if (amount == 0) {
                SetState(2);
                return;
            }
            mGrown = 1;
            SetAnimation(3);
            mStateValue = GetNextGrowSize(x);
            mStep = 1;
            break;
        case 1:
            if (mUnk_66c) {
                if (mUpdateFrames & 2) {
                    x += 0x8000;
                } else {
                    y += 0x8000;
                }
            } else {
                x += 0x1000;
                y += 0x1000;
            }
            if (x >= mStateValue) {
                x = mStateValue;
                y = mStateValue;
                SetState(2);
            }
            mUnk_78.x = x;
            mUnk_78.y = y;
            mUnk_78.z = z;
            break;
    }
}

int UnkStruct_020346f0::GetGrowStepSize(int step) {
    if (mUnk_66c) {
        return 0x30000;
    }
    return (step << 14) + 0x10000;
}

int UnkStruct_020346f0::GetNextGrowSize(int size) {
    int i;
    int stepSize;
    if (mUnk_66c) {
        return GetGrowStepSize(0);
    }
    for (i = 1; i <= 8; i++) {
        stepSize = GetGrowStepSize(i);
        if (stepSize > size) {
            i++;
            if (i > 8) {
                i = 8;
            }
            return GetGrowStepSize(i);
        }
    }
    return stepSize;
}

void UnkStruct_020346f0::UpdateShrinkBack() {
    if (mGrown) {
        if (mState != 33) {
            Vec3 *size = &mUnk_78;
            s32 x = mUnk_78.x;
            s32 y = size->y;
            s32 z = size->z;
            if (x > 0x10000) {
                if (mUnk_66c) {
                    if (mUpdateFrames & 2) {
                        x -= 0x2000;
                    } else {
                        y -= 0x2000;
                    }
                } else {
                    x -= 0x100;
                    y -= 0x100;
                }
                if (x <= 0x10000) {
                    ResetGrowth();
                } else {
                    mUnk_78.x = x;
                    mUnk_78.y = y;
                    mUnk_78.z = z;
                }
            } else {
                ResetGrowth();
            }
        }
    }
}

void UnkStruct_020346f0::UpdateState34(Vec3 *velocity) {
    switch (mStep) {
        case 0: {
            Unk0206a318C effect;
            Vec3 position;
            Vec3 direction;
            int effectId;
            SetAnimation(3);
            PlaySpeciesStreamSound();
            func_020426a4();
            effectId = GetIdleActionValue();
            if (effectId) {
                position = GetFacingPointPosition(GetFacing());
                direction = GetAngleVector(mHeading);
                Vec3 offset = GetFacingPointOffset(GetFacing());
                offset.z = 0;
                offset.x = 0;
                SpawnKindFlagOffsetEffect(&effect, this, effectId, &position, &direction, &offset, 0xffff);
            }
            if (mKind == 0) {
                Vec3 playerDirection;
                Vec3 *selfPosition = vfunc_76();
                s32 deltaX = selfPosition->x - GetPlayerPosition()->x;
                Vec3 *selfPositionForZ = vfunc_76();
                s32 deltaZ = selfPositionForZ->z - GetPlayerPosition()->z;
                SetVec(&playerDirection, -deltaX, 0, -deltaZ);
                NormalizeVec(&playerDirection);
                mUnk_6a4.x = playerDirection.x;
                mUnk_6a4.y = playerDirection.y;
                mUnk_6a4.z = playerDirection.z;
                mUnk_6a0 = 0x1000;
            } else if (mKind == 2) {
                mUnk_6a0 = mRecord->mUnk_28->mUnk_07;
            }
            mUnk_2be = 2;
            mStep = 1;
            break;
        }
        case 1:
            if (IsAnimEnding(mAnim, mUnk_38)) {
                if ((s32) mNoActionTimer < 240) {
                    mNoActionTimer = 240;
                }
                mUnk_2be = 0;
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateActionEffectState(Vec3 *velocity) {
    Unk0206a318C effect;
    Vec3 direction;
    Vec3 position;
    PlaySpeciesStreamSound();
    mUnk_680 = 300;
    int effectId = GetIdleActionValue();
    SetVec(&direction, 0, 0, 0);
    Vec3 *effectPosition = vfunc_80();
    position.x = effectPosition->x;
    position.y = effectPosition->y;
    position.z = effectPosition->z;
    SpawnKindFlagEffect(&effect, this, effectId, &position, &direction, 0xffff);
    SetState(2);
}

void UnkStruct_020346f0::UpdateRunAheadState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetAnimation(3);
            PlaySpeciesStreamSound();
            func_020426a4();
            mStateTimer = 180;
            mStep = 1;
            break;
        case 1: {
            Vec3 direction;
            direction = GetAngleVector(mHeading);
            s32 directionX = direction.x;
            s32 directionZ = direction.z;
            Vec3 point = *vfunc_76();
            point.x += directionX << 3;
            point.z += directionZ << 3;
            mTargetX = point.x;
            mTargetY = point.y;
            mTargetZ = point.z;
            if ((mUpdateFrames & 0x3f) == 0) {
                Unk0206a318C effect;
                effect.mUnk_00 = 0;
                effect.mUnk_04 = 0;
                SpawnRecordEffect(&effect, GetFacing(), 0, 0);
            }
            AdvanceMove(velocity, GetRunSpeed());
            if (mStateTimer == 0) {
                int noActionTime = GetNoActionTime();
                if (mNoActionTimer < noActionTime) {
                    mNoActionTimer = noActionTime;
                }
                SetState(2);
            }
            break;
        }
    }
}

void UnkStruct_020346f0::UpdateState37(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetAnimation(5);
            PlaySpeciesStreamSound();
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(mAnim, mUnk_38)) {
                if ((s32) mNoActionTimer < 60) {
                    mNoActionTimer = 60;
                }
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateState39(Vec3 *velocity) {
    switch (mStep) {
        case 0: {
            Vec3 direction;
            Unk0206a318C effect;
            SetAnimation(5);
            PlaySpeciesStreamSound();
            func_020426a4();
            direction = GetAngleVector(mHeading);
            Vec3 position = GetFacingPointPosition(GetFacing());
            SpawnKindFlagEffect(&effect, this, GetIdleActionValue(), &position, &direction, 0xffff);
            mStep = 1;
            break;
        }
        case 1:
            if (IsAnimEnding(mAnim, mUnk_38)) {
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdatePolygonEffectState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            if (mStandAttack1Desc) {
                SetAnimation(8);
                mStep = 1;
            } else {
                SetAnimation(3);
                mStep = 2;
            }
            break;
        case 1:
            if (IsAnimEnding(mAnim, mUnk_38)) {
                SetAnimation(3);
                mStep = 2;
            }
            break;
        case 2: {
            PolygonEffectRef ref;
            PlaySpeciesStreamSound();
            func_020426a4();
            Vec3 position = GetFacingPointPosition(GetFacing());
            Vec3 targetPoint = *(Vec3 *) &mTargetX;
            Unk020f46b0 *effectMgr = data_020f46b0;
            func_020676ec(&ref, effectMgr, &position, &targetPoint, this, 16, func_02040098(this), 0, 10);
            mUnk_610.mEffect = ref.mEffect;
            mUnk_610.mId = ref.mId;
            mStep = 3;
            break;
        }
        case 3: {
            PolygonEffect *polygonEffect = mUnk_610.mEffect;
            if (!(polygonEffect != NULL && mUnk_610.mId == polygonEffect->mId && polygonEffect->mPresent != 0)) {
                polygonEffect = NULL;
            }
            if (polygonEffect != NULL) {
                if (func_02067c70(&mUnk_610) == 0) {
                    break;
                }
            }
            if (mKind != 1) {
                PolygonEffect *liveEffect = mUnk_610.mEffect;
                if (!(liveEffect != NULL && mUnk_610.mId == liveEffect->mId && liveEffect->mPresent != 0)) {
                    liveEffect = NULL;
                }
                if (liveEffect != NULL) {
                    RemovePolygonEffectByRef(&mUnk_610);
                }
            }
            if (mAttack1StandDesc) {
                SetAnimation(9);
                mStep = 4;
            } else {
                int noActionTime = GetNoActionTime();
                if (mNoActionTimer < noActionTime) {
                    mNoActionTimer = noActionTime;
                }
                SetAnimation(0);
                SetState(2);
            }
            break;
        }
        case 4:
            if (IsAnimEnding(mAnim, mUnk_38)) {
                int noActionTime = GetNoActionTime();
                if (mNoActionTimer < noActionTime) {
                    mNoActionTimer = noActionTime;
                }
                SetAnimation(0);
                SetState(2);
            }
            break;
    }
}

enum Unk0203071cA { Unk0203071cA_0, Unk0203071cA_1 };

void UnkStruct_020346f0::UpdateState40(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetAnimation(5);
            PlaySpeciesStreamSound();
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(mAnim, mUnk_38)) {
                Unk0203071cA enabled = Unk0203071cA_0;
                if (enabled) {
                    if (mUnk_672 != 0) {
                        mUnk_672 = mUnk_672 - 1;
                    }
                    Vec3 homePosition = mHomePosition;
                    UnkStruct_020346f0 *spawned = func_02040140(this, 0, &homePosition, mUnk_5f4);
                    spawned->StartState18WithAngle(mUnk_5f4);
                }
                SetState(6);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateState41(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            if (GetFacing() == 0) {
                SetAnimation(10);
                PlaySpeciesStreamSound();
                mStep = 1;
            } else {
                TurnTowardHeading(GetFacingHeading(0));
                SetMoveAnimation();
            }
            break;
        case 1:
            if (IsAnimEnding(mAnim, mUnk_38)) {
                u16 yakumonoId = mRecord->mUnk_14;
                if (yakumonoId != 0) {
                    func_020400c8(this, yakumonoId, vfunc_76());
                    func_0203e924();
                } else {
                    SetState(6);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateState42(Vec3 *velocity) {
    if (IsAnimEnding(mAnim, mUnk_38)) {
        if ((s32) mNoActionTimer < 240) {
            mNoActionTimer = 240;
        }
        SetAnimation(0);
        SetState(2);
    }
}

void UnkStruct_020346f0::UpdateFollowerTargetState(Vec3 *velocity) {
    if (mUnk_66f) {
        if (IsCharacterHandleValid(&mOtherObject)) {
            (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : NULL)->ClearFollowerTarget();
        }
        SetCharacterHandle((Unk02003260G *) &mOtherObject, 0);
    }
    if (IsCharacterHandleValid(&mOtherObject) == 0) {
        SetCharacterHandle((Unk02003260G *) &mOtherObject, 0);
        if ((s32) mNoActionTimer < 240) {
            mNoActionTimer = 240;
        }
        SetState(2);
        return;
    }
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            ResetMoveState();
            mStep = 1;
            break;
        case 1: {
            UnkStruct_020346f0 *follower = IsCharacterHandleValid(&mOtherObject) ? mOtherObject : NULL;
            if (follower->mClaimed) {
                SetCharacterHandle((Unk02003260G *) &mOtherObject, 0);
                return;
            }
            Vec3 *followerPosition = GetCharacterHandlePosition((Unk02003260G *) &mOtherObject);
            mTargetX = followerPosition->x;
            mTargetY = followerPosition->y;
            mTargetZ = followerPosition->z;
            if (GetTargetDistance() < (mRecord->mBodyRadius << 9) + 0x1000) {
                (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : NULL)
                    ->StartFollowerJumpSpin((Unk02003260A *) this);
                SetAnimation(3);
                PlaySpeciesStreamSound();
                mStateTimer = 300;
                mStep = 2;
            } else {
                AdvanceMove(velocity, GetRunSpeed());
            }
            break;
        }
        case 2:
            if (mStateTimer == 0) {
                mStep = 3;
            }
            break;
        case 3:
            if (IsCharacterHandleValid(&mOtherObject)) {
                Vec3 *followerPosition = GetCharacterHandlePosition((Unk02003260G *) &mOtherObject);
                s32 y = followerPosition->y;
                s32 z = followerPosition->z;
                s32 x = followerPosition->x;
                mTargetX = x;
                mTargetY = y;
                mTargetZ = z + 0x1000;
                if (AdvanceMove(velocity, GetRunSpeed())) {
                    UnkStruct_020346f0 *follower = IsCharacterHandleValid(&mOtherObject) ? mOtherObject : NULL;
                    UnkStruct_020f18c8 *modeMgr = data_020f18c8;
                    modeMgr->vfunc_31(vfunc_13(), this, follower);
                    PlayWazaSound(gWazaSound, 0x2056);
                    (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : NULL)->DismissFollower(0);
                    SetCharacterHandle((Unk02003260G *) &mOtherObject, 0);
                    StartFadeOut();
                }
            }
            break;
    }
}
