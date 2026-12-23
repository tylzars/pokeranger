#include "Pokemon/ground_and_fade_effects.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/fgm_kind_and_species_test.h"
#include "Effect/plain_effect_spawn.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/facing_point_position.h"
#include "Pokemon/facing_get.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Effect/effect_finish_find_by_id_owner.h"
#include "Map/map.h"

#pragma thumb on

// Passes the fade level on to the ground effect.
void Pokemon::SetGroundEffectLevel(s32 level) {
    if (IsLargeSize() != FALSE) {
        SetEffectAlphaMaxByIdOwner(&mAccessMap->mEffectMgr, 0xc1, this, level);
    } else if (IsSmallSize() != FALSE) {
        SetEffectAlphaMaxByIdOwner(&mAccessMap->mEffectMgr, 0xbf, this, level);
    } else {
        SetEffectAlphaMaxByIdOwner(&mAccessMap->mEffectMgr, 0xc0, this, level);
    }
}

void Pokemon::SpawnGroundEffect() {
    Vec3 *forX = GetPosition();
    Vec3 *forZ = GetPosition();
    Vec3 position;
    EffectHandle handle;
    SetVec(&position, forX->x, 0, forZ->z);
    SpawnPlainEffect(&handle, this, 0x21, &position, NULL, NULL, 0xffff);
}

void Pokemon::SpawnEffectBelow(EffectHandle *outHandle) {
    Vec3 *forX = GetPosition();
    Vec3 *forZ = GetPosition();
    Vec3 position;
    Vec3 direction;
    EffectHandle handle;
    SetVec(&position, forX->x, 0, forZ->z);
    SetVec(&direction, 0, 0, 1);
    SpawnPlainEffect(&handle, this, 0xc3, &position, NULL, &direction, 0xffff);
    outHandle->mEmitter = handle.mEmitter;
    outHandle->mSerial = handle.mSerial;
}

void Pokemon::SpawnFacingRecordEffect() {
    if (IsDeoxysOtherThanN() == FALSE) {
        Vec3 position;
        EffectHandle handle;
        position = GetFacingPointPosition(GetFacing());
        SpawnPlainEffect(&handle, this, mRecord->mAttackParams->mEffectId, &position, NULL, NULL, 0xffff);
    }
}

void Pokemon::SpawnFadeOutEffect() {
    Vec3 *forX = GetPosition();
    Vec3 *forY = GetPosition();
    Vec3 *forZ = GetPosition();
    Vec3 position;
    EffectHandle handle;
    SetVec(&position, forX->x, forY->y, forZ->z + 1);
    SpawnPlainEffect(&handle, this, 0x68, &position, NULL, NULL, 0xffff);
}
