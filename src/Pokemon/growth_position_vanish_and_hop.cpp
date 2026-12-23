#include "Pokemon/growth_position_vanish_and_hop.h"
#include "Pokemon/hit_rate.h"
#include "Collision/probe_collision.h"

#pragma thumb on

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
