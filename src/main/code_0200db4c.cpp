#include "main/code_0200db4c.h"
#include "main/code_0200f410.h"
#include "main/code_02002398.h"
#include "main/code_0205611c.h"
#include "main/code_02047210.h"
#include "main/code_020567c4.h"

#pragma thumb off

inline void SubtractStoredLookAt(Vec3 *vector, UnkStruct_02007bc4 *character) {
    Vec3 lookAt;
    lookAt.x = character->mCameraLookAtX;
    lookAt.y = character->mCameraLookAtY;
    lookAt.z = character->mCameraLookAtZ;
    SubtractFromVec(vector, &lookAt);
}

static inline Vec3 GetStepHeadingVector(s32 heading) {
    s32 sine;
    if (heading >= 0) {
        sine = gSinCosTable[(((heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        sine = -gSinCosTable[(((-heading << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    Vec3 direction;
    direction.x = -sine;
    direction.y = 0;
    if (heading < 0) {
        heading = -heading;
    }
    direction.z = -gSinCosTable[(((heading << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
    return direction;
}

void UnkStruct_02007bc4::UpdateNoHitTimers() {
    if (mInvincibleTimer != 0) {
        mInvincible = TRUE;
        if (mInvincibleTimerPaused == 0) {
            mInvincibleTimer = mInvincibleTimer - 1;
        }
    } else {
        mInvincible = FALSE;
    }
    if (mNoHitTimer != 0) {
        mNoHitTimer = mNoHitTimer - 1;
    }
}

void UnkStruct_02007bc4::ClearToonShaded() {
    mToonShaded = 0;
}

// Counts down the hold timer; the rest of the character's update is skipped while it runs.
void UnkStruct_02007bc4::UpdateHoldTimer() {
    if (mUpdateHoldTimer != 0) {
        mUpdateHeld = TRUE;
        mUpdateHoldTimer = mUpdateHoldTimer - 1;
    } else {
        mUpdateHeld = FALSE;
    }
}

// Spawns the two step effects of the terrain, thrown back from the heading.
void SpawnStepEffects(Map *map, Vec3 *position, s32 heading) {
    TerrainStepEffects effects = GetMapTerrainStepEffects(map, GetMapTerrainAt(position));
    if (effects.mFirstEffectId != 0 || effects.mSecondEffectId != 0) {
        Vec3 start = *position;
        Vec3 velocity;
        Vec3 forward = GetStepHeadingVector(heading);
        velocity = forward;
        Unk0206a318C first;
        Unk0206a318C second;
        ScaleVec(&velocity, -256);
        if (effects.mFirstEffectId != 0) {
            SetEffectHandle(&first, SpawnEffect(&map->mEffectMgr, effects.mFirstEffectId, 0, &start, &velocity, 0,
                                                0xffff, 0, 0, 6));
        }
        if (effects.mSecondEffectId != 0) {
            SetEffectHandle(&second, SpawnEffect(&map->mEffectMgr, effects.mSecondEffectId, 0, &start, &velocity, 0,
                                                 0xffff, 0, 0, 6));
        }
    }
}

void NopSpawnLandingEffects(Map *map, Vec3 *position) {}

// Spawns the surface effect of the terrain under a character.
void SpawnSurfaceEffect(Unk0206a318C *handle, UnkStruct_02007bc4 *character, s32 height, s32 isRiding) {
    Map *map = character->mMap;
    Vec3 offset;
    SetVec(&offset, 0, height << 9, 1);
    SetEffectHandle(handle, SpawnEffect(&map->mEffectMgr, GetMapSurfaceEffectId(map, isRiding), (Pokemon *) character,
                                        0, 0, &offset, 0xffff, 0, 0, 6));
}

// Heading of the camera movement since the stored look-at position; FALSE when there is none.
BOOL UnkStruct_02007bc4::TryGetCameraMoveHeading(s32 *heading) {
    if (mCameraLookAtSet != 0) {
        Vec3 movement;
        const Vec3 &lookAt = GetCameraLookAtInMap(gModeMgr->vfunc_94(mPartyIndex), mMap);
        movement = lookAt;
        SubtractStoredLookAt(&movement, this);
        if (GetVecLengthXZ(&movement) > 0) {
            movement.y = 0;
            NormalizeVec(&movement);
            *heading = FX_Atan2(-movement.x, -movement.z);
            return TRUE;
        }
    }
    return FALSE;
}

void UnkStruct_02007bc4::NopPlayerRide() {}

// TRUE near the screen edge or outside it, else whether the last move hit a wall.
BOOL UnkStruct_02007bc4::IsAtScreenEdgeOrHit() {
    Unk02040018F screenPos = GetMapScreenPosition(&mMap, vfunc_130());
    if (screenPos.mUnk_00 < 8 || screenPos.mUnk_04 < 8 || screenPos.mUnk_00 > 248 || screenPos.mUnk_04 > 184) {
        return TRUE;
    }
    return mHit;
}

s32 Player::IsBusy() {
    s32 state = mState;
    if (state == 0x34 || state == 0x35 || state == 0x2c || state == 0x2a || state == 0x37 || state == 0x39 ||
        state == 0x3b || state == 0x3d || (u32) (state - 13) <= 3) {
        return 1;
    }
    return 0;
}

void UnkStruct_02007bc4::ClearVelocity() {
    mVelocity.z = 0;
    mVelocity.y = mVelocity.z;
    mVelocity.x = mVelocity.y;
}

s32 UnkStruct_02007bc4::GetStepFgm(s32 terrain) {
    s32 fgm = GetTerrainStepFgm(&mMap, terrain);
    switch (mRideKind) {
        case 1:
        case 2:
            if (fgm != 0x40) {
                fgm = 0x51;
            }
    }
    return fgm;
}

s32 Player::IsControlDone() {
    if (mState == 9) {
        return 0;
    }
    if (mState == 10) {
        return 0;
    }
    return Character::IsControlDone();
}

void UnkStruct_02007bc4::StopCondition4Timer() {
    mCondition4Timer = 0;
    SetCondition4Effect(this, FALSE);
}

void UnkStruct_02007bc4::StopSlowTimer() {
    mSlowTimer = 0;
    SetCondition8Effect(this, FALSE);
}

void UnkStruct_02007bc4::UpdateStatusTimers() {
    if (mCondition4Timer != 0) {
        mCondition4Timer = mCondition4Timer - 1;
        if (mCondition4Timer == 0) {
            StopCondition4Timer();
        } else if (mInputRotationTimer != 0) {
            mInputRotationTimer = mInputRotationTimer - 1;
        } else {
            func_02010b58();
        }
    }
    if (mSlowTimer != 0) {
        mSlowTimer = mSlowTimer - 1;
        if (mSlowTimer == 0) {
            StopSlowTimer();
        }
    }
}

s32 HSN::FgmHandle::IsNotPlayingNumber(s32 number) {
    return IsPlayingNumber(number) == 0;
}
