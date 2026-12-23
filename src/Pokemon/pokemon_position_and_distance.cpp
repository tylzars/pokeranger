#include "Pokemon/pokemon_position_and_distance.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Player/player_position.h"
#include "Pokemon/pokemon_speeds_and_rest_times.h"
#include "Math/vector_arithmetic.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/pokemon_facing_and_animation.h"
#include "Pokemon/pokemon_effect_spawns.h"
#include "Collision/map_collision.h"

s32 Pokemon::GetPlayerDistance() {
    Vec3 *position = GetPosition();
    Vec3 *player = GetPlayerPosition();
    Vec3 *positionAgain = GetPosition();
    Vec3 *playerAgain = GetPlayerPosition();
    return ComputeLength2D(position->x - player->x, positionAgain->z - playerAgain->z);
}

s32 Pokemon::GetTargetDistance() {
    Vec3 *positionForX = GetPosition();
    Vec3 *positionForZ = GetPosition();
    return ComputeLength2D(positionForX->x - mTarget.x, positionForZ->z - mTarget.z);
}

s32 Pokemon::GetPointDistance(Vec3 *point) {
    Vec3 *forX = GetPosition();
    Vec3 *forZ = GetPosition();
    return ComputeLength2D(forX->x - point->x, forZ->z - point->z);
}

s32 Pokemon::GetHomeDistance() {
    Vec3 *forX = GetPosition();
    Vec3 *forZ = GetPosition();
    return ComputeLength2D(forX->x - mHomePosition.x, forZ->z - mHomePosition.z);
}

BOOL Pokemon::IsInHomeArea(Vec3 *point) {
    Vec3 home = mHomePosition;
    s32 extent = GetHomeAreaExtent();
    if (point->x < home.x - extent || point->x > home.x + extent || point->z < home.z - extent ||
        point->z > home.z + extent) {
        return FALSE;
    }
    return TRUE;
}

// Facings 2 and 3 mirror the points of facings 1 and 0 in x.
Vec3 Pokemon::GetFacingPointOffset(u32 facing) {
    Vec3 offset;
    PokemonAttackParams *record;
    switch (facing) {
        case POKEMON_FACING_DOWN_LEFT:
        case POKEMON_FACING_UP_LEFT:
            offset.x = mRecord->mAttackParams->mFacingPointOffsets[facing].mX << 9;
            offset.y = mRecord->mAttackParams->mFacingPointOffsets[facing].mY << 9;
            offset.z = mRecord->mAttackParams->mFacingPointOffsets[facing].mZ << 9;
            break;
        case POKEMON_FACING_UP_RIGHT:
            record = mRecord->mAttackParams;
            offset.x = -record->mFacingPointOffsets[1].mX << 9;
            offset.y = record->mFacingPointOffsets[1].mY << 9;
            offset.z = record->mFacingPointOffsets[1].mZ << 9;
            break;
        case POKEMON_FACING_DOWN_RIGHT:
            record = mRecord->mAttackParams;
            offset.x = -record->mFacingPointOffsets[0].mX << 9;
            offset.y = record->mFacingPointOffsets[0].mY << 9;
            offset.z = record->mFacingPointOffsets[0].mZ << 9;
            break;
    }
    return offset;
}

Vec3 Pokemon::GetFacingPointPosition(s32 facing) {
    Vec3 position;
    Vec3 offset;
    Vec3 offsetCopy;

    position = *GetPosition();
    offset = GetFacingPointOffset(facing);
    offsetCopy = offset;
    AddToVec(&position, offsetCopy);
    return position;
}

void Pokemon::SetTouchable(BOOL enabled) {
    s32 kind = mKind;
    if (kind == POKEMON_KIND_FIELD || kind == POKEMON_KIND_FOLLOWER || kind == POKEMON_KIND_ASSIST) {
        if (enabled != 0) {
            mTouchFlags |= TOUCH_TARGET_FLAG_TOUCHABLE;
        } else {
            mTouchFlags &= ~TOUCH_TARGET_FLAG_TOUCHABLE;
        }
    } else {
        mTouchFlags &= ~TOUCH_TARGET_FLAG_TOUCHABLE;
    }
}

// Sets the body offset and radius for the facing and scale, or a zero offset when off.
void Pokemon::SetBodyOffsetAndRadius(BOOL enable) {
    Vec3 offset;
    Vec3 zero;
    s32 yShift;
    s32 x;
    s32 y;
    s32 z;
    s32 scale;
    if (enable != 0) {
        PokemonRecord *record = mRecord;
        x = record->mBodyOffsetX;
        y = record->mBodyOffsetY;
        z = record->mBodyOffsetZ;
        if (GetFacing() >= POKEMON_FACING_UP_RIGHT) {
            x = -x;
        }
        x = (x + (mAnim.mOffsetX >> 8)) << 9;
        yShift = mAnim.mOffsetY >> 8;
        yShift = -yShift;
        y = (y + yShift) << 9;
        z = z << 9;
        if (mGrown != 0) {
            scale = mScale.x / 16;
            mBodyRadius = ((scale * mRecord->mBodyRadius) >> 12) << 9;
            x = (x * scale) >> 12;
            y = (y * scale) >> 12;
            z = (z * scale) >> 12;
        } else {
            mBodyRadius = mRecord->mBodyRadius << 9;
        }
        SetVec(&offset, x, y, z);
        mBodyOffsetX = offset.x;
        mBodyOffsetY = offset.y;
        mBodyOffsetZ = offset.z;
    } else {
        SetVec(&zero, 0, 0, 0);
        mBodyOffsetX = zero.x;
        mBodyOffsetY = zero.y;
        mBodyOffsetZ = zero.z;
        mBodyRadius = GetSizeClassExtent();
    }
}

// Undoes the growth and restores the starting radius.
void Pokemon::ResetGrowth() {
    Vec3 start;
    mGrown = FALSE;
    SetVec(&start, 0x10000, 0x10000, 0x1000);
    mScale.x = start.x;
    mScale.y = start.y;
    mScale.z = start.z;
    mBodyRadius = mRecord->mBodyRadius << 9;
}

BOOL Pokemon::IsBlockedPosition(Vec3 *position) {
    s32 flags = GetProbeNonFlowCollisionAt(*this, position);
    s32 mask = MAP_ATTRS_BLOCKED;
    if (mKind == POKEMON_KIND_FIELD || mKind == POKEMON_KIND_CAPTURE) {
        mask |= MAP_ATTR_BLOCKS_POKEMON;
    }
    if ((flags & mask) != 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL Pokemon::IsNoRestPosition(Vec3 *position) {
    if ((GetProbeNonFlowCollisionAt(*this, position) & 0x10000000) != 0) {
        return TRUE;
    }
    return FALSE;
}

// TRUE for movers that vanish rather than moving off.
BOOL Pokemon::DoesVanish() {
    switch (mMoveKind) {
        case POKEMON_MOVE_KIND_ABILITY_ANIM:
        case POKEMON_MOVE_KIND_HIDDEN_NO_SHADOW:
        case 29:
        case POKEMON_MOVE_KIND_LEAP_OUT:
        case 38:
            return TRUE;
    }
    if (mCanHide != 0 && mHidden != 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL Pokemon::ShouldSkipHop() {
    int group = GetNoInKind();
    if (group == SPECIES_NO_DIGDA || group == SPECIES_NO_DAGTRIO || group == SPECIES_NO_GYARADOS_F) {
        return TRUE;
    }
    return FALSE;
}
