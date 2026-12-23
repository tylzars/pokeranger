#include "Effect/effect_mgr_picked_effects.h"
#include "Effect/effect_ids.h"

void Pokemon::SpawnCondition2Effect() {
    Vec3 offset;
    Vec3 position;
    EffectHandle largeHandle;
    EffectHandle smallHandle;
    EffectHandle middleHandle;
    SetVec(&offset, 0, 0, 8);
    position = *GetPosition();
    if (IsLargeSize() != FALSE) {
        SpawnPlainEffect(&largeHandle, this, EFFECT_ID_DENGEKI_L_B_LARGE, &position, 0, &offset, 0xffff);
    } else if (IsSmallSize() != FALSE) {
        SpawnPlainEffect(&smallHandle, this, EFFECT_ID_DENGEKI_L_B_SMALL, &position, 0, &offset, 0xffff);
    } else {
        SpawnPlainEffect(&middleHandle, this, EFFECT_ID_DENGEKI_L_B_MIDDLE, &position, 0, &offset, 0xffff);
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
            SpawnPlainEffect(&largeHandle, this, EFFECT_ID_KOORI_KATAMARI_M_LARGE, &spawnPos, 0, &offset, 0xffff);
        } else if (IsSmallSize()) {
            EffectHandle smallHandle;
            SpawnPlainEffect(&smallHandle, this, EFFECT_ID_KOORI_KATAMARI_M_SMALL, &spawnPos, 0, &offset, 0xffff);
        } else {
            EffectHandle middleHandle;
            SpawnPlainEffect(&middleHandle, this, EFFECT_ID_KOORI_KATAMARI_M_MIDDLE, &spawnPos, 0, &offset, 0xffff);
        }
    } else if (IsLargeSize()) {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, EFFECT_ID_KOORI_KATAMARI_M_LARGE, this);
    } else if (IsSmallSize()) {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, EFFECT_ID_KOORI_KATAMARI_M_SMALL, this);
    } else {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, EFFECT_ID_KOORI_KATAMARI_M_MIDDLE, this);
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
            SpawnPlainEffect(&largeHandle, this, EFFECT_ID_GHOST_EFFECT_LARGE, &spawnPos, 0, 0, 0xffff);
        } else if (IsSmallSize()) {
            EffectHandle smallHandle;
            SpawnPlainEffect(&smallHandle, this, EFFECT_ID_GHOST_EFFECT_SMALL, &spawnPos, 0, 0, 0xffff);
        } else {
            EffectHandle middleHandle;
            SpawnPlainEffect(&middleHandle, this, EFFECT_ID_GHOST_EFFECT_MIDDLE, &spawnPos, 0, 0, 0xffff);
        }
    } else if (IsLargeSize()) {
        StopEffectFamilyByOwner(&mAccessMap->mEffectMgr, EFFECT_ID_GHOST_EFFECT_LARGE, this);
    } else if (IsSmallSize()) {
        StopEffectFamilyByOwner(&mAccessMap->mEffectMgr, EFFECT_ID_GHOST_EFFECT_SMALL, this);
    } else {
        StopEffectFamilyByOwner(&mAccessMap->mEffectMgr, EFFECT_ID_GHOST_EFFECT_MIDDLE, this);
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
        SpawnPlainEffect(&effect, this, EFFECT_ID_KUSA_TOME_L, &spawnPos, 0, 0, 0xffff);
    } else {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, EFFECT_ID_KUSA_TOME_L, this);
    }
}

void Pokemon::SpawnEffecte0At(Vec3 *position) {
    EffectHandle effect;
    SpawnPlainEffect(&effect, this, EFFECT_ID_KUSA_TOME_L, position, 0, 0, 0xffff);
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
        SpawnPlainEffect(&effect, this, EFFECT_ID_TUTI_TOME, &spawnPos, 0, 0, 0xffff);
    } else {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, EFFECT_ID_TUTI_TOME, this);
    }
}

void Pokemon::SpawnEffectd7At(Vec3 *position) {
    EffectHandle effect;
    SpawnPlainEffect(&effect, this, EFFECT_ID_TUTI_TOME, position, 0, 0, 0xffff);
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
        SpawnPlainEffect(&effect, this, EFFECT_ID_MUSI_BETO_L, &spawnPos, 0, &offset, 0xffff);
    } else {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, EFFECT_ID_MUSI_BETO_L, this);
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
