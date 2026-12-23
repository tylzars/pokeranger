#include "main/code_0204307c.h"
#include "main/code_020b132c.h"
#include "code_020c1504.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_02003260.h"
#include "main/code_0202cb30.h"
#include "main/code_020148d4.h"
#include "main/code_02041f44.h"
#include "main/code_0203f27c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203ff9c.h"
#include "main/code_02044934.h"
#include "main/code_0206e858.h"
#include "main/code_0206efd8.h"
#include "main/code_020a5c54.h"
#include "main/code_02022808.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"
#include "main/code_0206eb40.h"
#include "main/code_02026ff0.h"
#include "main/code_0203ce74.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fdf4.h"
#include "main/code_02042d84.h"
#include "main/code_02044ab4.h"
#include "main/code_0206a390.h"
#include "main/code_02007818.h"
#include "main/code_02040fe0.h"
#include "main/code_02041624.h"
#include "main/code_02041724.h"
#include "main/code_02041d88.h"
#include "main/code_02042acc.h"
#include "main/code_02042e7c.h"
#include "main/code_020448bc.h"
#include "main/code_020415d8.h"
#include "main/code_0205611c.h"
#include "main/code_02007bc4.h"
#include "main/code_0204487c.h"
#include "main/code_02004f14.h"
#include "main/code_02005008.h"
#include "main/code_020077c8.h"
#include "main/code_02041ce8.h"
#include "fixed_vector_math.h"
#include "main/code_020411d0.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_02047210.h"

s32 gFacingHeadings[4] = {9651, 3217, -3217, -9651};

int GetPokemonHeadingQuadrant(int heading) {
    if (heading <= -6434) {
        return 3;
    }
    if (heading < 0) {
        return 2;
    }
    if (heading < 6434) {
        return 1;
    }
    return 0;
}

s32 GetFacingHeading(s32 facing) {
    return gFacingHeadings[facing & 3];
}

// Unit vector (-sin, 0, -cos) of an fx32 radian angle.
Vec3 GetAngleVector(s32 angle) {
    Vec3 direction;
    s32 sine;
    s32 cosine;

    cosine = gSinCosTable[((((((angle < 0) ? -angle : angle) << 16) / 0x6488) & 0xffff) >> 4 << 1) + 1];
    if (angle >= 0) {
        sine = gSinCosTable[(((angle << 16) / 0x6488) & 0xffff) >> 4 << 1];
    } else {
        sine = -gSinCosTable[(((-angle << 16) / 0x6488) & 0xffff) >> 4 << 1];
    }
    SetVec(&direction, -sine, 0, -cosine);
    return direction;
}

// Signed step from one angle toward another by the shorter way, at most the given size.
int ComputeTurnStep(int fromAngle, int toAngle, int maxStep) {
    s32 difference;

    if (((fromAngle < 0) ? -fromAngle : fromAngle) >= 0x6488) {
        fromAngle = fromAngle % 0x6488;
    }
    if (((toAngle < 0) ? -toAngle : toAngle) >= 0x6488) {
        toAngle = toAngle % 0x6488;
    }
    if (fromAngle < 0) {
        fromAngle += 0x6488;
    }
    if (toAngle < 0) {
        toAngle += 0x6488;
    }
    difference = toAngle - fromAngle;
    if (difference >= 0) {
        if (difference < 0x3244) {
            if (maxStep > difference) {
                maxStep = difference;
            }
        } else {
            difference = 0x6488 - difference;
            if (maxStep > difference) {
                maxStep = difference;
            }
            maxStep = -maxStep;
        }
    } else if (difference > -0x3244) {
        maxStep = -maxStep;
        if (maxStep < difference) {
            maxStep = difference;
        }
    } else {
        difference = -0x6488 - difference;
        if (-maxStep < difference) {
            maxStep = -difference;
        }
    }
    return maxStep;
}

int ComputeLength2D(int sideX, int sideZ) {
    s64 wideX;
    s64 wideZ;

    wideX = sideX;
    wideZ = sideZ;
    return FX_Sqrt((s32) ((wideX * wideX) >> 12) + (s32) ((wideZ * wideZ) >> 12));
}

// True when x and z lie in the 0x100 by 0xc0 box at the view origin, widened by margin.
BOOL IsPointNearView(Vec3 *point, s32 margin) {
    const Vec3 &viewOrigin = func_02024a4c_inline();
    s32 x = viewOrigin.x;
    s32 z = viewOrigin.z;
    if (point->x > x - margin && point->x < x + margin + 0x100 && point->z > z - margin &&
        point->z < z + margin + 0xc0) {
        return TRUE;
    }
    return FALSE;
}

void UnkStruct_020346f0::GetMemberFollowPosition(s32 player, s32 member, Vec3 *output) {
    if (mUnk_623 != 0) {
        GetFlyingSidePosition(&gGameData->mParties[player], member, output);
    } else {
        GetGroundSidePosition(&gGameData->mParties[player], member, output);
    }
}

void UnkStruct_020346f0::ApplyPokemonFlags(u32 flags) {
    Vec3 unused;
    SetVec(&unused, 0, 0, 0);
    if ((flags & 0x20) != 0 && mKind == 0) {
        if (mUnk_6f4 != 0) {
            SetState21WithAngle(mUnk_5f4);
        } else {
            SetState21();
        }
    } else if ((flags & 0x10) != 0) {
        mPokemonFlags &= ~0x10;
    } else if ((flags & 2) != 0) {
        ApplyCondition2();
    } else if ((flags & 4) != 0) {
        ApplyCondition4();
    } else if ((flags & 8) != 0) {
        ApplyCondition8();
    } else if ((flags & 0x100) != 0 && mKind == 0) {
        Vec3 *playerPosition = GetPlayerPosition();
        mTarget.x = playerPosition->x;
        mTarget.y = playerPosition->y;
        mTarget.z = playerPosition->z;
        mTargetSet = 1;
        mRunning = 1;
        SetState(3);
    } else if ((flags & 0x400) != 0) {
        mHidden = 1;
        mUnk_8c |= 1;
        mUnk_520.mHidden = 1;
        SetGroundEffect(1);
    }
}

int UnkStruct_020346f0::GetSpeciesIdWrapper() {
    return vfunc_4();
}

s32 UnkStruct_020346f0::IsCapturableNow() {
    if (mUnk_626 != 0 && mHidden != 0) {
        return 0;
    }
    return mUnk_628;
}

void UnkStruct_020346f0::SetCaptureCount(s32 loopCount, s32 loopCharacterCount) {
    u8 previousCount;
    if (mUnk_639 != 0) {
        return;
    }
    previousCount = mUnk_63d;
    if (mUnk_632 != 0) {
        mUnk_630 = 0;
        SetState(2);
    }
    if (loopCount > 255) {
        loopCount = 255;
    }
    mUnk_63d = loopCount;
    if (mUnk_63d != 0) {
        mUnk_63c = 1;
    }
    switch (mState) {
        case 0x39:
        case 0x3a:
        case 0x3b:
        case 0x3c:
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x47:
        case 0x4a:
        case 0x5a:
            break;
        default:
            switch (func_02042d08()) {
                case 0x34:
                    mUnk_66c = 0;
                    SetState(0x21);
                    break;
                case 0x35:
                    mUnk_66c = 1;
                    SetState(0x21);
                    break;
            }
    }
    Unk0203f27cB *record = mRecord;
    s32 baseExperience = record->mBaseExperience;
    if (loopCount > 0) {
        if (previousCount < loopCount) {
            s32 surplusExperience = record->mUnk_1c;
            if (surplusExperience > 0) {
                s32 experienceCurve = record->mUnk_1e;
                s32 extraLoops = loopCount - GetRecordCaptureCountNeeded();
                if (extraLoops > 0) {
                    s32 percent;
                    PokemonDataTable *table = gPokemonDataTable;
                    extraLoops--;
                    if ((u32) extraLoops > 31) {
                        extraLoops = 31;
                    }
                    percent = *(experienceCurve * 32 + ((u8 *) table->mExperienceData + extraLoops));
                    if (percent > 0) {
                        surplusExperience = surplusExperience * percent;
                        mSurplusExperienceBonus += surplusExperience / 100;
                    }
                }
            }
            s32 bonus;
            switch (loopCharacterCount) {
                case 0:
                case 1:
                    bonus = 0;
                    break;
                case 2:
                    bonus = baseExperience * 50 / 100;
                    break;
                case 3:
                    bonus = baseExperience * 70 / 100;
                    break;
                default:
                    bonus = baseExperience * 100 / 100;
                    break;
            }
            mTargetCountExperienceBonus = bonus;
        }
    } else {
        mSurplusExperienceBonus = 0;
        mTargetCountExperienceBonus = 0;
    }
    if (mUnk_5f0 != 0 && previousCount < loopCount) {
        s32 offset = mUnk_5f0 - 1;
        if (IsEffectAlive(&mUnk_574[offset]) != 0) {
            Vec3 position = *GetEffectPos(&mUnk_574[offset]);
            Unk0206a318C newEffect;
            StopEffect(&mUnk_574[offset]);
            Unk0206a318B *cleared = 0;
            mUnk_574[offset].mUnk_00 = cleared;
            if (cleared != 0) {
                mUnk_574[offset].mUnk_04 = cleared->mUnk_4c;
            } else {
                mUnk_574[offset].mUnk_04 = (s32) cleared;
            }
            PlayWazaSound(gWazaSound, 0x201b);
            SpawnPlainEffect(&newEffect, this, 0x129, &position, 0, 0, 0xffff);
        }
        mUnk_5f0--;
        if (mUnk_5f0 == 0) {
            if (vfunc_4() == 0x8c) {
                mUnk_6f0 = 1;
                SetPokemonSpecies(this, 0x8d);
            }
        }
    }
}

void UnkStruct_020346f0::ResetCaptureCount() {
    UnkStruct_020f44bc_2 *map;

    if (mUnk_639 != 0) {
        return;
    }
    mUnk_63d = 0;
    if (mKind == 2) {
        map = data_020f44bc->mUnk_6f2c;
        if (map != 0 && map->mUnk_19e8 != 0) {
            RemoveLineCharacter(map->mUnk_19e8, this);
        }
    }
    mUnk_718 = 0;
    mSurplusExperienceBonus = 0;
    mTargetCountExperienceBonus = 0;
}

void UnkStruct_020346f0::ReactToLineBreak() {
    if (mUnk_639 != 0) {
        return;
    }
    if (mUnk_63d == 0) {
        return;
    }
    switch (vfunc_4()) {
        case 8:
            if (mState == 0x5f) {
                return;
            }
            mUnk_640 = 0;
            StopEffects();
            SetPokemonSpecies(this, 6);
            SetState(0x5f);
            return;
        case 0xdb:
            if (vfunc_76()->y != 0) {
                return;
            }
            mUnk_640 = 0;
            StopEffects();
            mUnk_6f0 = MapRandomBelow(0x3c) + 0x258;
            mUnk_623 = 1;
    }
}

void UnkStruct_020346f0::SetCaptureRoll(s32 roll) {
    if (mUnk_639 == 0) {
        mUnk_63f = roll;
    }
}

void UnkStruct_020346f0::CountDrawnLoop() {
    mUnk_718++;
    mUnk_71c++;
    if (mUnk_718 > mUnk_720) {
        mUnk_720 = mUnk_718;
    }
    if (GetCapturePercent() >= 100) {
        if (mUnk_718 <= 1) {
            mUnk_728 = 1;
        } else {
            mUnk_728++;
        }
    } else {
        mUnk_728 = 0;
    }
}

BOOL UnkStruct_020346f0::IsNotInState15To18() {
    switch (mState) {
        case 0xf:
        case 0x10:
        case 0x11:
        case 0x12:
            return FALSE;
    }
    return TRUE;
}

BOOL UnkStruct_020346f0::IsMovingToPoint() {
    if (mState == 0x65) {
        return TRUE;
    }
    return FALSE;
}

BOOL UnkStruct_020346f0::IsInSteeredState() {
    if (mState == 1) {
        return TRUE;
    }
    return FALSE;
}

// True when a line loop adds nothing to the count.
s32 UnkStruct_020346f0::IgnoresLoops() {
    if ((mPokemonFlags & 0x10) != 0) {
        return 1;
    }
    return mUnk_66a;
}

s32 UnkStruct_020346f0::IsIgnoringHits() {
    return mUnk_66a;
}
// Always false.
BOOL UnkStruct_020346f0::IsCapturedInstantly() {
    return FALSE;
}

int UnkStruct_020346f0::GetCapturePercent() {
    if ((s32) mUnk_63d >= (s32) mUnk_63e) {
        return 100;
    }
    return 0;
}

s32 UnkStruct_020346f0::GetRecordCaptureCountNeeded() {
    return mRecord->mUnk_1f;
}

void UnkStruct_020346f0::SpawnCaptureFullEffect() {
    Vec3 position;
    Vec3 *current = vfunc_80();
    position.x = current->x;
    position.y = current->y;
    position.z = current->z;
    Unk0206a318C effect;
    s32 effectId;
    if (IsLargeSize() != 0) {
        effectId = 0xeb;
    } else if (IsSmallSize() != 0) {
        effectId = 0xe9;
    } else {
        effectId = 0xea;
    }
    SetEffectHandle(&effect,
                    SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, effectId, 0, &position, 0, 0, 0xffff, 0, 0, 6));
}

BOOL UnkStruct_020346f0::IsCaptureRollWon() {
    u8 roll;
    if (func_0203fdf4() != 0) {
        return FALSE;
    }
    roll = mUnk_63f;
    if (GetCapturePercent() > roll) {
        return TRUE;
    }
    return FALSE;
}

void UnkStruct_020346f0::RequestLineHitReaction() {
    if ((s32) mUnk_640 > 0) {
        return;
    }
    if ((mPokemonFlags & 0x10) != 0) {
        return;
    }
    if (mUnk_66a != 0) {
        return;
    }
    if (IsActionEffectActive(this) != 0) {
        return;
    }
    switch (mState) {
        case 8:
        case 9:
        case 10:
        case 11:
        case 0xf:
        case 0x10:
        case 0x11:
        case 0x13:
        case 0x16:
        case 0x18:
        case 0x22:
        case 0x23:
        case 0x25:
        case 0x27:
        case 0x2c:
        case 0x2d:
        case 0x2e:
        case 0x2f:
        case 0x30:
        case 0x31:
        case 0x34:
        case 0x35:
        case 0x38:
        case 0x39:
        case 0x3a:
        case 0x3b:
        case 0x3c:
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4a:
        case 0x57:
        case 0x58:
        case 0x59:
        case 0x5a:
        case 0x5b:
        case 0x5c:
        case 0x5d:
        case 0x5e:
        case 0x5f:
        case 0x60:
        case 0x61:
        case 0x62:
            return;
    }
    if (vfunc_4() == 0xdb) {
        if (vfunc_76()->y == 0) {
            return;
        }
    }
    mUnk_640 = 1;
}

int UnkStruct_020346f0::func_02043e38() {
    if (mUnk_5f0 != 0) {
        return FALSE;
    }
    if (mUnk_632 == 0) {
        return TRUE;
    }
    return FALSE;
}

// The stored direction if one is set, else the unit vector toward the player.
void UnkStruct_020346f0::GetStoredOrPlayerDirection(Vec3 *direction, s32 *scale) {
    Vec3 toPlayer;
    s32 offsetX;
    s32 offsetZ;
    if (mUnk_6a0 != 0) {
        direction->x = mUnk_6a4.x;
        direction->y = mUnk_6a4.y;
        direction->z = mUnk_6a4.z;
        *scale = mUnk_6a0;
    } else {
        offsetX = vfunc_76()->x - GetPlayerPosition()->x;
        offsetZ = vfunc_76()->z - GetPlayerPosition()->z;
        SetVec(&toPlayer, -offsetX, 0, -offsetZ);
        NormalizeVec(&toPlayer);
        direction->x = toPlayer.x;
        direction->y = toPlayer.y;
        direction->z = toPlayer.z;
        *scale = 0x1000;
    }
}

int UnkStruct_020346f0::GetNearDistance() {
    if (mKind == 0) {
        return mRecord->mUnk_2c->mUnk_18 << 9;
    }
    return 0;
}

int UnkStruct_020346f0::GetFarDistance() {
    s32 r = mKind;
    if (r == 0) {
        return mRecord->mUnk_2c->mUnk_19 << 9;
    } else if (r == 1) {
        return mRecord->mUnk_34->mUnk_0e << 9;
    } else if (r == 2) {
        return mRecord->mUnk_30->mUnk_1e << 9;
    }
    return 0;
}

int UnkStruct_020346f0::GetSightAngle() {
    if (mKind == 0) {
        return mRecord->mUnk_2c->mSightDegrees * 0x47;
    }
    if (mKind == 2) {
        return mRecord->mUnk_30->mSightDegrees * 0x47;
    }
    return 0;
}

int UnkStruct_020346f0::func_02043cf8() {
    if (mState == 0 || mState == 0x15) {
        return FALSE;
    }
    return TRUE;
}

int UnkStruct_020346f0::IsHidden() {
    if (mUnk_626 != 0 && mHidden != 0) {
        return TRUE;
    }
    if (mUnk_665 != 0 && (mUnk_8c & 1) != 0) {
        return TRUE;
    }
    return FALSE;
}

void UnkStruct_020346f0::StartFacingPlayer() {
    mFacesPlayer = 1;
}

void UnkStruct_020346f0::StopFacingPlayer() {
    mFacesPlayer = 0;
    s32 timer = mNoActionTimer;
    if (timer < 240) {
        mNoActionTimer = 240;
    }
    if (mMoveKind == 9) {
        SetAnimation(0);
    }
}

// Experience for this object, or 0 when it gives none.
int UnkStruct_020346f0::GetGrantedExperience() {
    if (vfunc_36()) {
        return GetExperienceReward();
    }
    return 0;
}

int UnkStruct_020346f0::GetExperienceReward() {
    return mTargetCountExperienceBonus + (mRecord->mBaseExperience + mSurplusExperienceBonus);
}

int UnkStruct_020346f0::StartFollowerJumpSpin(Unk02003260A *target) {
    if (mKind == 1) {
        SetCharacterHandle((Unk02003260G *) &mOtherObject, target);
        SetTouchable(0);
        mClaimed = 1;
        SetState(0x4f);
        return TRUE;
    }
    return FALSE;
}

int UnkStruct_020346f0::DismissFollower(s32 unused) {
    if (mKind == 1) {
        func_020448d8(vfunc_13(), this);
        SetCollisionEnabled(0);
        SetState(0x1f);
        return TRUE;
    }
    return FALSE;
}

void UnkStruct_020346f0::ClearFollowerTarget() {
    if (mKind == 1) {
        SetCharacterHandle((Unk02003260G *) &mOtherObject, NULL);
    }
}

void UnkStruct_020346f0::FollowGroupLeader(Unk02003260A *leader) {
    if (mKind != 1) {
        mLeadsGroup = 0;
        SetCharacterHandle((Unk02003260G *) &mOtherObject, leader);
        if (mState != 0x1e) {
            SetState(0x1e);
        }
    }
}

void UnkStruct_020346f0::SetState42() {
    if (mAnimData11 != 0) {
        SetFacing(0);
        mHeading = GetFacingHeading(GetFacing());
        SetAnimation(0xb);
        PlaySpeciesStreamSound();
        SetState(0x2a);
    }
}

void UnkStruct_020346f0::StartTurnToFocusState() {
    if (mState != 10) {
        if (mStandAttack1Desc != 0) {
            SetAnimation(8);
        }
        mUnk_640 = 0;
        SetState(10);
    }
}

void UnkStruct_020346f0::StartState22(Vec3 *position) {
    s32 index;
    s32 index2;
    Vec3 point;
    switch (mState) {
        case 3:
        case 4:
            mUnk_669 = 1;
            mStateValue = 0;
            SetState(0x16);
            if (func_02040868(this, &point, &index, &index2) != 0) {
                mTarget.x = point.x;
                mTarget.y = point.y;
                mTarget.z = point.z;
            } else {
                mTarget.x = position->x;
                mTarget.y = position->y;
                mTarget.z = position->z;
            }
            break;
    }
}

void UnkStruct_020346f0::StartFadeOut() {
    if (mUnk_632 != 0) {
        mUnk_632 = 0;
        func_02041d88();
        mAlpha = 2;
    }
    StopRecordEffect();
    StopEffects();
    mUnk_2be = 0;
    SetCollisionEnabled(0);
    SetState(0x1f);
}

// Asks every other active object of kind 2 to leave.
void UnkStruct_020346f0::RequestOtherKind2Leave() {
    UnkStruct_020346f0 *other;
    for (other = mList->mFirst; other != NULL; other = other->mNext) {
        if (other != this && (other->mUnk_418 & 0x10) != 0 && other->mKind == 2) {
            if (vfunc_4() == 0x52) {
                SetPokemonSpecies(this, 0x51);
            }
            other->mLeaveRequested = 1;
        }
    }
}

int UnkStruct_020346f0::StartRiseAwayState(Unk02003260A *target) {
    SetCharacterHandle((Unk02003260G *) &mOtherObject, target);
    mUnk_2be = 0;
    SetAnimation(5);
    SetState(0x4e);
    return TRUE;
}

int UnkStruct_020346f0::SetState76Step2(Unk02003260A *target) {
    if (mState == 0x4c && mStep == 1) {
        SetCharacterHandle((Unk02003260G *) &mOtherObject, target);
        mTarget = GetMapRecordOrCenter(&mUnk_2f8, vfunc_10());
        mUnk_2be = 0;
        if (mAnimData10 != 0) {
            SetAnimation(10);
        } else {
            SetAnimation(5);
        }
        mUnk_4fc[0].func_v2(0x41);
        mStep = 2;
        return TRUE;
    }
    return FALSE;
}

void UnkStruct_020346f0::SetState21() {
    PrepareState21();
    SetState(21);
}

void UnkStruct_020346f0::SetState21WithAngle(s32 angle) {
    mUnk_6f4 = 1;
    mUnk_5f4 = WrapRadians(angle);
    PrepareState21();
    SetState(21);
}

void UnkStruct_020346f0::SetState21WithBit6() {
    PrepareState21();
    mPokemonFlags |= 0x40;
    SetState(0x15);
}

void UnkStruct_020346f0::SetState21WithBit7() {
    PrepareState21();
    mPokemonFlags |= 0x80;
    SetState(0x15);
}

void UnkStruct_020346f0::PrepareState21() {
    SetTouchable(0);
    SetCollisionEnabled(0);
    ResetCaptureCount();
    mHidden = 1;
    mUnk_8c |= 1;
    mUnk_520.mHidden = 1;
    mUnk_2be = 0;
    mPokemonFlags |= 0x20;
}

static s32 gIndexedAnimationIds[14] = {0, 1, 3, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

void UnkStruct_020346f0::StartState18Ahead(s32 angle) {
    s32 aheadX;
    s32 aheadY;
    s32 selfZ;
    s32 sine;
    s32 aheadZ;
    Vec3 *position;
    mVelocityY = 0;
    position = vfunc_76();
    aheadX = position->x;
    aheadY = position->y;
    selfZ = position->z;
    angle = WrapRadians(angle);
    if (angle >= 0) {
        sine = gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        sine = -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    aheadX -= sine;
    if (angle < 0) {
        angle = -angle;
    }
    aheadZ = selfZ - ((const s16 *) gSinCosTable)[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
    mTarget.x = aheadX;
    mTarget.y = aheadY;
    mTarget.z = aheadZ;
    SetState(0x12);
}

void UnkStruct_020346f0::StartState18WithAngle(s32 angle) {
    mUnk_6f4 = 1;
    mUnk_5f4 = WrapRadians(angle);
    mVelocityY = 0;
    SetCollisionEnabled(0);
    mUsesFlyingCollision = 1;
    StartState18Ahead(angle);
}

void UnkStruct_020346f0::SetState15() {
    mVelocityY = 0;
    SetState(0xf);
}

void UnkStruct_020346f0::StartState15Ahead(s32 angle) {
    mVelocityY = 0;
    SetCollisionEnabled(0);
    mUsesFlyingCollision = 1;
    StartState18Ahead(angle);
    SetState(0xf);
}

void UnkStruct_020346f0::StartState70WithVelocity(Vec3 *velocity) {
    CopyVec(&mHitVelocity, velocity);
    SetState(0x46);
}

void UnkStruct_020346f0::EnterState115() {
    mPokemonFlags |= 0x200;
    SetCollisionEnabled(0);
    mHidden = 1;
    mUnk_8c |= 1;
    mUnk_520.mHidden = 1;
    mUnk_418 &= ~0x10;
    mUnk_2be = 0;
    SetTouchable(0);
    SetState(0x73);
}

void UnkStruct_020346f0::LeaveState115() {
    mPokemonFlags &= ~0x200;
    SetCollisionEnabled(1);
    mHidden = 0;
    mUnk_8c &= ~1;
    mUnk_520.mHidden = 0;
    mUnk_418 |= 0x10;
    SetState(0);
}

void UnkStruct_020346f0::StartState101Toward(Vec3 *position, s32 callCount) {
    s32 targetX = position->x;
    s32 targetZ = position->z;
    s32 targetHeight = position->y;
    mTargetHeight = targetHeight;
    mTarget.x = targetX;
    mTarget.y = 0;
    mTarget.z = targetZ;
    mMoveToSpeed = FX_DivS32(GetTargetDistance(), callCount);
    SetState(0x65);
}

void UnkStruct_020346f0::StartIndexedAction(s32 index) {
    if (index <= 13) {
        SetAnimation(gIndexedAnimationIds[index]);
        mHidden = 0;
        SetState(0x72);
    } else if (index == 14) {
        SetState(0x5f);
    }
}

void UnkStruct_020346f0::SetState8() {
    SetState(8);
}

void UnkStruct_020346f0::SetState106() {
    if (mState != 0x6a) {
        SetState(0x6a);
    }
}

void UnkStruct_020346f0::SetState107() {
    if (mState != 0x6b) {
        SetState(0x6b);
    }
}

void UnkStruct_020346f0::SetState109WithValue(s32 value) {
    if (mState != 0x6d) {
        mStateValue = value;
        SetState(0x6d);
    }
}

int UnkStruct_020346f0::IsNotInState109() {
    if (mState != 0x6d) {
        return TRUE;
    }
    return FALSE;
}

void UnkStruct_020346f0::SetState110WithValue(s32 value) {
    if (mState != 0x6e) {
        mStateValue = value;
        SetState(0x6e);
    }
}

int UnkStruct_020346f0::IsNotInState110() {
    if (mState != 0x6e) {
        return TRUE;
    }
    return FALSE;
}

void UnkStruct_020346f0::SetState111() {
    if (mState != 0x6f) {
        SetState(0x6f);
    }
}

int UnkStruct_020346f0::IsNotInState111() {
    if (mState != 0x6f) {
        return TRUE;
    }
    return FALSE;
}

void UnkStruct_020346f0::SetState112() {
    if (mState != 0x70) {
        SetState(0x70);
    }
}

int UnkStruct_020346f0::IsNotInState112() {
    if (mState != 0x70) {
        return TRUE;
    }
    return FALSE;
}

void UnkStruct_020346f0::SetState113() {
    if (mState != 0x71) {
        SetState(0x71);
    }
}

int UnkStruct_020346f0::IsNotInState113() {
    if (mState != 0x71) {
        return TRUE;
    }
    return FALSE;
}

void UnkStruct_020346f0::SetState74Step10() {
    if (mState == 0x4a) {
        mStep = 10;
    }
}

void UnkStruct_020346f0::SetState108() {
    if (mState != 0x6c) {
        SetState(0x6c);
    }
}

void UnkStruct_020346f0::LeaveState108() {
    if (mState == 0x6c) {
        SetAnimation(0);
        SetState(2);
    }
}

s32 RemapKind(s32 kind) {
    switch (kind) {
        case 2:
            return 0;
        case 4:
            return 1;
        case 7:
            return 2;
        case 9:
            return 3;
        case 10:
            return 4;
        case 12:
            return 6;
        case 13:
            return 7;
        case 5:
            return 11;
        case 3:
            return 12;
        case 6:
            return 13;
        case 14:
            return 15;
        case 1:
            return 14;
        case 11:
            return 5;
        case 17:
            return 16;
        case 18:
            return 17;
        default:
            return 18;
    }
}

int UnkStruct_020346f0::IsBestPercentOver100() {
    if (GetBestPercentAgainstSelf() > 100) {
        return TRUE;
    }
    return FALSE;
}

s32 UnkStruct_020346f0::GetBestPercentAgainstSelf() {
    s32 kind;
    s32 best;
    s32 percent;
    UnkStruct_020346f0 *other;
    kind = vfunc_33();
    if (RemapKind(kind) == 18) {
        return 100;
    }
    best = 0;
    other = mList->mFirst;
    while (other != NULL) {
        if (other != this && (other->mUnk_418 & 0x10) != 0 && other->mKind == 2) {
            percent = other->GetPercentAgainstKind(kind);
            if (percent > best) {
                best = percent;
            }
        }
        other = other->mNext;
    }
    return best;
}

enum Unk02043270A { Unk02043270A_0 };

s32 UnkStruct_020346f0::GetPercentAgainstKind(s32 kind) {
    s32 result = 0;
    s32 percent = 100;
    s32 remappedKind = RemapKind(kind);
    Unk02043270A column = (Unk02043270A) mRecord->mUnk_02;
    Unk02043270A rowOffset = (Unk02043270A) (kind * 20);
    kind = rowOffset;
    u8 *table = gPokemonDataTable->mTypeLines;
    u8 value = (table + column)[kind];
    if (value == 0) {
        percent = 0;
    } else if ((table + kind)[18] != 0) {
        percent = FX_DivS32(value * percent, (table + kind)[18]);
    }
    if (remappedKind == 6 || remappedKind == 7 || remappedKind == 12) {
        if (mUnk_623 == 0) {
            result = percent;
        }
    } else {
        result = percent;
    }
    return result;
}

void UnkStruct_020346f0::SetState102AtObject(Unk02003260A *object) {
    Vec3 *position;
    if (mState != 0x66) {
        SetCharacterHandle((Unk02003260G *) &mOtherObject, object);
        Vec3 copy;
        position = GetCharacterHandlePosition((Unk02003260G *) &mOtherObject);
        copy = *position;
        mTargetHeight = copy.y;
        mTarget.x = copy.x;
        mTarget.y = copy.y;
        mTarget.z = copy.z;
        SetState(0x66);
    }
}

void UnkStruct_020346f0::SetState103WithTarget(Unk02003260A *object, Vec3 *position) {
    if (mState != 0x67) {
        SetCharacterHandle((Unk02003260G *) &mOtherObject, object);
        mTarget.x = position->x;
        mTarget.y = position->y;
        mTarget.z = position->z;
        SetState(0x67);
    }
}

void UnkStruct_020346f0::SetState93() {
    if (mState != 0x5d) {
        SetCollisionEnabled(0);
        StopRecordEffect();
        StopEffects();
        SetState(0x5d);
    }
}

void UnkStruct_020346f0::SetIgnoresHomeArea(u8 ignores) {
    mIgnoresHomeArea = ignores;
}

void UnkStruct_020346f0::ApplyCondition8() {
    s32 frames;
    if ((mPokemonFlags & 8) == 0) {
        PlayWazaSound(gWazaSound, 0x202f);
    }
    SetAnimation(0);
    mPokemonFlags |= 8;
    func_02005008((Unk02003260A *) this, 1);
    frames = (mRecord->mUnk_38->mUnk_00 * 240) / 100;
    if (mConditionTimer < frames) {
        mConditionTimer = frames;
    }
    SetState(4);
}

void UnkStruct_020346f0::ApplyCondition4() {
    s32 frames;
    SetAnimation(0);
    mPokemonFlags |= 4;
    func_02004f14((Unk02003260A *) this, 1);
    frames = (mRecord->mUnk_38->mUnk_09 * 300) / 100;
    if (mConditionTimer < frames) {
        mConditionTimer = frames;
    }
    SetState(4);
}

void UnkStruct_020346f0::ApplyCondition2() {
    s32 frames;
    SetAnimation(0);
    mPokemonFlags |= 2;
    frames = (mRecord->mUnk_38->mUnk_08 * 180) / 100;
    if (mConditionTimer < frames) {
        mConditionTimer = frames;
    }
    SpawnCondition2Effect();
    SetState(0x42);
}
