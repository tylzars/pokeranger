#include "Pokemon/hit_state_effects.h"
#include "Pokemon/pokemon_record_values.h"
#include "Character/spawns_from_character.h"
#include "Math/vector_arithmetic.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Map/map.h"

void Pokemon::SpawnCondition2Effect() {
    Vec3 offset;
    Vec3 position;
    EffectHandle largeHandle;
    EffectHandle smallHandle;
    EffectHandle middleHandle;
    SetVec(&offset, 0, 0, 8);
    position = *GetPosition();
    if (IsLargeSize() != FALSE) {
        SpawnPlainEffect(&largeHandle, this, 0x138, &position, 0, &offset, 0xffff);
    } else if (IsSmallSize() != FALSE) {
        SpawnPlainEffect(&smallHandle, this, 0x136, &position, 0, &offset, 0xffff);
    } else {
        SpawnPlainEffect(&middleHandle, this, 0x137, &position, 0, &offset, 0xffff);
    }
}

void Pokemon::SetSizedEffect14e(BOOL enable) {
    if (enable) {
        Vec3 *position = GetPosition();
        Vec3 spawnPos;
        Vec3 offset;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        SetVec(&offset, 0, 0, 1);
        if (IsLargeSize()) {
            EffectHandle largeHandle;
            SpawnPlainEffect(&largeHandle, this, 0x150, &spawnPos, 0, &offset, 0xffff);
        } else if (IsSmallSize()) {
            EffectHandle smallHandle;
            SpawnPlainEffect(&smallHandle, this, 0x14e, &spawnPos, 0, &offset, 0xffff);
        } else {
            EffectHandle middleHandle;
            SpawnPlainEffect(&middleHandle, this, 0x14f, &spawnPos, 0, &offset, 0xffff);
        }
    } else if (IsLargeSize()) {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, 0x150, this);
    } else if (IsSmallSize()) {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, 0x14e, this);
    } else {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, 0x14f, this);
    }
}

void Pokemon::SetSizedEffect158(BOOL enable) {
    if (enable) {
        Vec3 *position = GetShapePosition();
        Vec3 spawnPos;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        if (IsLargeSize()) {
            EffectHandle largeHandle;
            SpawnPlainEffect(&largeHandle, this, 0x15a, &spawnPos, 0, 0, 0xffff);
        } else if (IsSmallSize()) {
            EffectHandle smallHandle;
            SpawnPlainEffect(&smallHandle, this, 0x158, &spawnPos, 0, 0, 0xffff);
        } else {
            EffectHandle middleHandle;
            SpawnPlainEffect(&middleHandle, this, 0x159, &spawnPos, 0, 0, 0xffff);
        }
    } else if (IsLargeSize()) {
        StopEffectFamilyByOwner(&mAccessMap->mEffectMgr, 0x15a, this);
    } else if (IsSmallSize()) {
        StopEffectFamilyByOwner(&mAccessMap->mEffectMgr, 0x158, this);
    } else {
        StopEffectFamilyByOwner(&mAccessMap->mEffectMgr, 0x159, this);
    }
}

void Pokemon::SetEffecte0(BOOL enable) {
    if (enable) {
        Vec3 *position = GetPosition();
        Vec3 spawnPos;
        EffectHandle effect;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        spawnPos.z = spawnPos.z + 0x200;
        SpawnPlainEffect(&effect, this, 224, &spawnPos, 0, 0, 0xffff);
    } else {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, 224, this);
    }
}

void Pokemon::SpawnEffecte0At(Vec3 *position) {
    EffectHandle effect;
    SpawnPlainEffect(&effect, this, 0xe0, position, 0, 0, 0xffff);
}

void Pokemon::SetEffectd7(BOOL enable) {
    if (enable) {
        Vec3 *position = GetPosition();
        Vec3 spawnPos;
        EffectHandle effect;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        spawnPos.z = spawnPos.z + 0x200;
        SpawnPlainEffect(&effect, this, 215, &spawnPos, 0, 0, 0xffff);
    } else {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, 215, this);
    }
}

void Pokemon::SpawnEffectd7At(Vec3 *position) {
    EffectHandle effect;
    SpawnPlainEffect(&effect, this, 0xd7, position, 0, 0, 0xffff);
}

void Pokemon::SetEffect152(BOOL enable) {
    if (enable) {
        Vec3 *position = GetPosition();
        Vec3 spawnPos;
        Vec3 offset;
        EffectHandle effect;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        SetVec(&offset, 0, 0, 1);
        spawnPos.z = spawnPos.z + 0x200;
        SpawnPlainEffect(&effect, this, 338, &spawnPos, 0, &offset, 0xffff);
    } else {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, 338, this);
    }
}

void Pokemon::SpawnEffect152At(Vec3 *position) {
    Vec3 offset;
    EffectHandle effect;
    SetVec(&offset, 0, 0, 1);
    SpawnPlainEffect(&effect, this, 0x152, position, 0, &offset, 0xffff);
}

void Pokemon::SetEffectc9(BOOL enable) {
    if (enable) {
        Vec3 *position = GetPosition();
        Vec3 spawnPos;
        Vec3 offset;
        EffectHandle effect;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        SetVec(&offset, 0, 0, 1);
        spawnPos.z = spawnPos.z + 0x200;
        SpawnPlainEffect(&effect, this, 201, &spawnPos, 0, &offset, 0xffff);
    } else {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, 201, this);
    }
}

void Pokemon::SetEffectca(BOOL enable) {
    if (enable) {
        Vec3 *position = GetPosition();
        Vec3 spawnPos;
        Vec3 offset;
        EffectHandle effect;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        SetVec(&offset, 0, 0, 1);
        spawnPos.z = spawnPos.z + 0x200;
        SpawnPlainEffect(&effect, this, 202, &spawnPos, 0, &offset, 0xffff);
    } else {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, 202, this);
    }
}
