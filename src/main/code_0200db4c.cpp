#include "main/code_0200db4c.h"
#include "main/code_0200f410.h"
#include "main/code_02002398.h"
#include "main/code_0205611c.h"
#include "main/code_02047210.h"
#include "main/code_020567c4.h"

#pragma thumb off

inline void SubtractStoredLookAt(Vec3 *vector, UnkStruct_02007bc4 *character) {
    Vec3 lookAt;
    lookAt.x = character->mUnk_7f0;
    lookAt.y = character->mUnk_7f4;
    lookAt.z = character->mUnk_7f8;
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
    if (mUnk_618 != 0) {
        mUnk_615 = TRUE;
        if (mUnk_616 == 0) {
            mUnk_618 = mUnk_618 - 1;
        }
    } else {
        mUnk_615 = FALSE;
    }
    if (mUnk_61a != 0) {
        mUnk_61a = mUnk_61a - 1;
    }
}

void UnkStruct_02007bc4::ClearToonShaded() {
    mUnk_614 = 0;
}

// Counts down the hold timer; the rest of the character's update is skipped while it runs.
void UnkStruct_02007bc4::UpdateHoldTimer() {
    if (mUnk_610 != 0) {
        mUnk_60e = TRUE;
        mUnk_610 = mUnk_610 - 1;
    } else {
        mUnk_60e = FALSE;
    }
}

// Spawns the two step effects of the terrain, thrown back from the heading.
void SpawnStepEffects(Unk02040018E *map, Vec3 *position, s32 heading) {
    TerrainStepEffects effects = func_0204fcc8(map, GetMapTerrainAt(position));
    if (effects.mFirstEffectId != 0 || effects.mSecondEffectId != 0) {
        Vec3 start = *position;
        Vec3 velocity;
        Vec3 forward = GetStepHeadingVector(heading);
        velocity = forward;
        Unk0206a318C first;
        Unk0206a318C second;
        ScaleVec(&velocity, -256);
        if (effects.mFirstEffectId != 0) {
            SetEffectHandle(
                &first, SpawnEffect(&map->mUnk_19b0, effects.mFirstEffectId, 0, &start, &velocity, 0, 0xffff, 0, 0, 6));
        }
        if (effects.mSecondEffectId != 0) {
            SetEffectHandle(&second, SpawnEffect(&map->mUnk_19b0, effects.mSecondEffectId, 0, &start, &velocity, 0,
                                                 0xffff, 0, 0, 6));
        }
    }
}

void NopSpawnLandingEffects(Unk02040018E *map, Vec3 *position) {}

// Spawns the surface effect of the terrain under a character.
void SpawnSurfaceEffect(Unk0206a318C *handle, UnkStruct_02007bc4 *character, s32 height, s32 isRiding) {
    Unk02040018E *map = character->mUnk_2f8;
    Vec3 offset;
    SetVec(&offset, 0, height << 9, 1);
    SetEffectHandle(handle, SpawnEffect(&map->mUnk_19b0, func_0204fc68(map, isRiding), (UnkStruct_020346f0 *) character,
                                        0, 0, &offset, 0xffff, 0, 0, 6));
}

// Heading of the camera movement since the stored look-at position; FALSE when there is none.
BOOL UnkStruct_02007bc4::TryGetCameraMoveHeading(s32 *heading) {
    if (mUnk_7fc != 0) {
        Vec3 movement;
        const Vec3 &lookAt = func_02053dd0(data_020f18c8->vfunc_94(mUnk_558), (Unk02003260C *) mUnk_2f8);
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
s32 UnkStruct_02007bc4::IsAtScreenEdgeOrHit() {
    Unk02040018F screenPos = GetMapScreenPosition(&mUnk_2f8, vfunc_130());
    if (screenPos.mUnk_00 < 8 || screenPos.mUnk_04 < 8 || screenPos.mUnk_00 > 248 || screenPos.mUnk_04 > 184) {
        return 1;
    }
    return mUnk_612;
}

s32 Player::func_02002524() {
    s32 r = mUnk_5f0;
    if (r == 0x34 || r == 0x35 || r == 0x2c || r == 0x2a || r == 0x37 || r == 0x39 || r == 0x3b || r == 0x3d ||
        (u32) (r - 13) <= 3) {
        return 1;
    }
    return 0;
}

void UnkStruct_02007bc4::ClearVelocity() {
    mUnk_650.z = 0;
    mUnk_650.y = mUnk_650.z;
    mUnk_650.x = mUnk_650.y;
}

s32 UnkStruct_02007bc4::GetStepFgm(s32 terrain) {
    s32 fgm = func_02056750(&mUnk_2f8, terrain);
    switch (mUnk_750) {
        case 1:
        case 2:
            if (fgm != 0x40) {
                fgm = 0x51;
            }
    }
    return fgm;
}

s32 Player::func_02005668() {
    if (mUnk_5f0 == 9) {
        return 0;
    }
    if (mUnk_5f0 == 10) {
        return 0;
    }
    return Character::func_02005668();
}

void UnkStruct_02007bc4::StopCondition4Timer() {
    mUnk_5fa = 0;
    func_02004f14(this, FALSE);
}

void UnkStruct_02007bc4::StopSlowTimer() {
    mUnk_5fc = 0;
    func_02005008(this, FALSE);
}

void UnkStruct_02007bc4::UpdateStatusTimers() {
    if (mUnk_5fa != 0) {
        mUnk_5fa = mUnk_5fa - 1;
        if (mUnk_5fa == 0) {
            StopCondition4Timer();
        } else if (mUnk_6e4 != 0) {
            mUnk_6e4 = mUnk_6e4 - 1;
        } else {
            func_02010b58();
        }
    }
    if (mUnk_5fc != 0) {
        mUnk_5fc = mUnk_5fc - 1;
        if (mUnk_5fc == 0) {
            StopSlowTimer();
        }
    }
}

s32 IsNotPlayingNumber(Unk02003260A *handle, s32 number) {
    return handle->vfunc_14(number) == 0;
}
