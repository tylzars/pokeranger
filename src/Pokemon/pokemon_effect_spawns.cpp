#include "Pokemon/pokemon_effect_spawns.h"
#include "Effect/effect_mgr_picked_effects.h"
#include "Effect/effect_ids.h"
#include "Collision/map_collision.h"

void Pokemon::StopRecordEffect() {
    GetNoInKind();
    if (IsEffectAlive(&mRecordEffect)) {
        u16 effectId = mRecord->mAttackParams->mEffectId;
        RemoveEffectEmittersByIdOwner(&mAccessMap->mEffectMgr, effectId, this);
        if (effectId == 0x18e) {
            RemoveEffectEmittersByIdOwner(&mAccessMap->mEffectMgr, 0x18f, this);
        }
    }
    EffectEmitter *noEmitter = NULL;
    mRecordEffect.mEmitter = noEmitter;
    if (noEmitter != NULL) {
        mRecordEffect.mSerial = noEmitter->mSerial;
    } else {
        mRecordEffect.mSerial = 0;
    }
}

s32 Pokemon::GetEffectHeight() {
    PokemonDrawParams *record = mRecord->mDrawParams;
    return (record->mRingHeight + record->mRingRadius) << 9;
}

Vec3 Pokemon::GetEffectOffset() {
    Vec3 offset;
    SetVec(&offset, 0, GetEffectHeight(), 1);
    return offset;
}

s32 Pokemon::GetSizeClassExtent() {
    if (IsLargeSize() != FALSE) {
        return 0x3000;
    }
    if (IsSmallSize() != FALSE) {
        return 0x1000;
    }
    return 0x2000;
}

// Shows one of two effects for a rate above or below 100 percent.
void Pokemon::SpawnRateEffect(s32 kind) {
    EffectHandle effectUp;
    EffectHandle effectDown;
    Vec3 offset;
    Vec3 position;
    s32 rate;
    if (mKind == POKEMON_KIND_CAPTURE && RemapKind(kind) != 0x12 && kind != LINE_TYPE_NORMAL &&
        kind != LINE_TYPE_DENKI) {
        SetVec(&offset, 0, GetEffectHeight(), 0xb);
        position = *GetPosition();
        rate = GetPercentAgainstKind(kind);
        if (rate > 100) {
            SpawnPlainEffect(&effectUp, this, EFFECT_ID_MANPU_UP_M, &position, 0, &offset, 0xffff);
        } else if (rate < 100) {
            SpawnPlainEffect(&effectDown, this, EFFECT_ID_MANPU_DOWN_M, &position, 0, &offset, 0xffff);
        }
    }
}

// The first effect is the same for all; the second is picked by size and drawn just in front.
void Pokemon::SpawnEffect53Pair() {
    EffectHandle baseHandle;
    EffectHandle largeHandle;
    EffectHandle smallHandle;
    EffectHandle middleHandle;
    Vec3 basePosition;
    Vec3 sizedPosition;
    Vec3 *source = GetPosition();
    SetVec(&basePosition, source->x, 0, GetPosition()->z);
    SpawnPlainEffect(&baseHandle, this, EFFECT_ID_HIDELEAF_E, &basePosition, 0, 0, 0xffff);
    source = GetPosition();
    SetVec(&sizedPosition, source->x, 0, GetPosition()->z + 1);
    if (IsLargeSize()) {
        SpawnPlainEffect(&largeHandle, this, EFFECT_ID_GRASS_E_LARGE, &sizedPosition, 0, 0, 0xffff);
    } else if (IsSmallSize()) {
        SpawnPlainEffect(&smallHandle, this, EFFECT_ID_GRASS_E_SMALL, &sizedPosition, 0, 0, 0xffff);
    } else {
        SpawnPlainEffect(&middleHandle, this, EFFECT_ID_GRASS_E_MIDDLE, &sizedPosition, 0, 0, 0xffff);
    }
}

// Small and middle sizes use the same two effects.
void Pokemon::SpawnEffect5fPair() {
    EffectHandle largeHandle;
    EffectHandle largeSecondHandle;
    EffectHandle smallHandle;
    EffectHandle smallSecondHandle;
    EffectHandle middleHandle;
    EffectHandle middleSecondHandle;
    Vec3 position;
    Vec3 *source = GetPosition();
    SetVec(&position, source->x, 0, GetPosition()->z + 1);
    if (IsLargeSize()) {
        SpawnPlainEffect(&largeHandle, this, EFFECT_ID_SHIRO_TUBU_M_LARGE, &position, 0, 0, 0xffff);
        SpawnPlainEffect(&largeSecondHandle, this, EFFECT_ID_RIPPLE_P_LARGE, &position, 0, 0, 0xffff);
    } else if (IsSmallSize()) {
        SpawnPlainEffect(&smallHandle, this, 0x5f, &position, 0, 0, 0xffff);
        SpawnPlainEffect(&smallSecondHandle, this, 0x62, &position, 0, 0, 0xffff);
    } else {
        SpawnPlainEffect(&middleHandle, this, 0x5f, &position, 0, 0, 0xffff);
        SpawnPlainEffect(&middleSecondHandle, this, 0x62, &position, 0, 0, 0xffff);
    }
}

void Pokemon::SpawnNoticeEffect() {
    EffectHandle effect;
    Vec3 offset;
    Vec3 position;
    s32 height;
    if (mNoticeEffectTimer == 0) {
        if (mCanHide != 0 && mHidden != 0) {
            height = GetSizeClassExtent();
        } else {
            height = GetEffectHeight();
        }
        SetVec(&offset, 0, height, 6);
        position = *GetPosition();
        SpawnPlainEffect(&effect, this, EFFECT_ID_MANPU_HATTO_L, &position, 0, &offset, 0xffff);
        mNoticeEffectTimer = 60;
    }
}

void Pokemon::SpawnEffect77() {
    EffectHandle effect;
    Vec3 offset;
    Vec3 position;
    SetVec(&offset, 0, GetEffectHeight(), 5);
    position = *GetPosition();
    SpawnPlainEffect(&effect, this, EFFECT_ID_MANPU_BIKKURI_M, &position, 0, &offset, 0xffff);
}

void Pokemon::SpawnEffect79() {
    EffectHandle effect;
    Vec3 offset;
    Vec3 position;
    SetVec(&offset, 0, GetEffectHeight(), 5);
    position = *GetPosition();
    SpawnPlainEffect(&effect, this, EFFECT_ID_MANPU_HATENA_M, &position, 0, &offset, 0xffff);
}

void Pokemon::SpawnOverheadEffect() {
    EffectHandle effect;
    Vec3 offset;
    Vec3 position;
    SetVec(&offset, 0, GetEffectHeight(), 10);
    position = *GetPosition();
    SpawnPlainEffect(&effect, this, EFFECT_ID_MANPU_KOUGEKI_L, &position, 0, &offset, 0xffff);
}

void Pokemon::SpawnEffect78() {
    EffectHandle effect;
    Vec3 offset;
    Vec3 position;
    SetVec(&offset, 0, GetEffectHeight(), 7);
    position = *GetPosition();
    SpawnPlainEffect(&effect, this, EFFECT_ID_ANGRY_E, &position, 0, &offset, 0xffff);
}

void Pokemon::SpawnEffect7a() {
    EffectHandle effect;
    Vec3 offset;
    Vec3 position;
    s32 height;
    if (mCanHide != 0 && mHidden != 0) {
        height = GetSizeClassExtent();
    } else {
        height = GetEffectHeight();
    }
    SetVec(&offset, 0, height, 4);
    position = *GetPosition();
    SpawnPlainEffect(&effect, this, 0x7a, &position, 0, &offset, 0xffff);
}

void Pokemon::SpawnTimeLimitEffect() {
    Vec3 offset;
    Vec3 position;
    EffectHandle handle;
    Vec3 *source;
    s32 height;
    if (mCanHide != 0 && mHidden != 0) {
        height = GetSizeClassExtent();
    } else {
        height = GetEffectHeight();
    }
    SetVec(&offset, 0, height, 4);
    source = GetPosition();
    position.x = source->x;
    position.y = source->y;
    position.z = source->z;
    SpawnPlainEffect(&handle, this, EFFECT_ID_ASE_BIKKURI_L, &position, NULL, &offset, 0xffff);
}

void Pokemon::SpawnSlowedEffect() {
    Vec3 offset;
    Vec3 position;
    EffectHandle handle;
    Vec3 *source;
    SetVec(&offset, 0, GetEffectHeight(), 8);
    source = GetPosition();
    position.x = source->x;
    position.y = source->y;
    position.z = source->z;
    SpawnPlainEffect(&handle, this, 0x7d, &position, NULL, &offset, 0xffff);
}

void Pokemon::SpawnSizedEffectfb() {
    Vec3 *posX = GetPosition();
    Vec3 *posY = GetPosition();
    Vec3 *posZ = GetPosition();
    Vec3 spawnPos;
    EffectHandle effectLarge;
    EffectHandle effectSmall;
    EffectHandle effectMid;
    SetVec(&spawnPos, posX->x, posY->y, posZ->z + 0x400);
    if (IsLargeSize() != FALSE) {
        SpawnPlainEffect(&effectLarge, this, EFFECT_ID_KUMO_MOKOMOKO_L_LARGE, &spawnPos, 0, 0, 0xffff);
    } else if (IsSmallSize() != FALSE) {
        SpawnPlainEffect(&effectSmall, this, EFFECT_ID_KUMO_MOKOMOKO_L_SMALL, &spawnPos, 0, 0, 0xffff);
    } else {
        SpawnPlainEffect(&effectMid, this, EFFECT_ID_KUMO_MOKOMOKO_L_MIDDLE, &spawnPos, 0, 0, 0xffff);
    }
}

// Effect left behind while moving on the ground.
void Pokemon::SpawnFootstepEffect() {
    Vec3 *forX = GetPosition();
    Vec3 *forZ = GetPosition();
    Vec3 position;
    EffectHandle largeHandle;
    EffectHandle smallHandle;
    EffectHandle middleHandle;
    SetVec(&position, forX->x, 0, forZ->z + 3);
    if (IsLargeSize() != FALSE) {
        SpawnPlainEffect(&largeHandle, this, EFFECT_ID_KEMURI_L_FOOTSTEP_LARGE, &position, NULL, NULL, 0xffff);
    } else if (IsSmallSize() != FALSE) {
        SpawnPlainEffect(&smallHandle, this, EFFECT_ID_KEMURI_L_FOOTSTEP, &position, NULL, NULL, 0xffff);
    } else {
        SpawnPlainEffect(&middleHandle, this, EFFECT_ID_KEMURI_L_FOOTSTEP, &position, NULL, NULL, 0xffff);
    }
}

// Part 0, 1 or 2 of one effect sequence, sized to the object.
EffectHandleResult Pokemon::SpawnSizedEffectPart(int part) {
    EffectHandleResult result;
    Vec3 offset;
    Vec3 position;
    Vec3 *source;
    SetVec(&offset, 0, mBodyOffset.y, 1);
    source = GetPosition();
    position.x = source->x;
    position.y = source->y;
    position.z = source->z;
    result.mEmitter = NULL;
    result.mSerial = 0;
    if (IsLargeSize() != FALSE) {
        if (part == 0) {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, EFFECT_ID_MIZU_AWA_L_START_LARGE, &position, NULL, &offset, 0xffff);
            result.mEmitter = handle.mEmitter;
            result.mSerial = handle.mSerial;
        } else if (part == 1) {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, EFFECT_ID_MIZU_AWA_L_FLOAT_LARGE, &position, NULL, &offset, 0xffff);
            result.mEmitter = handle.mEmitter;
            result.mSerial = handle.mSerial;
        } else {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, EFFECT_ID_MIZU_AWA_PACHIN_L_LARGE, &position, NULL, &offset, 0xffff);
            result.mEmitter = handle.mEmitter;
            result.mSerial = handle.mSerial;
        }
    } else if (IsSmallSize() != FALSE) {
        if (part == 0) {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, EFFECT_ID_MIZU_AWA_L_START_SMALL, &position, NULL, &offset, 0xffff);
            result.mEmitter = handle.mEmitter;
            result.mSerial = handle.mSerial;
        } else if (part == 1) {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, EFFECT_ID_MIZU_AWA_L_FLOAT_SMALL, &position, NULL, &offset, 0xffff);
            result.mEmitter = handle.mEmitter;
            result.mSerial = handle.mSerial;
        } else {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, EFFECT_ID_MIZU_AWA_PACHIN_L_SMALL, &position, NULL, &offset, 0xffff);
            result.mEmitter = handle.mEmitter;
            result.mSerial = handle.mSerial;
        }
    } else {
        if (part == 0) {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, EFFECT_ID_MIZU_AWA_L_START_MIDDLE, &position, NULL, &offset, 0xffff);
            result.mEmitter = handle.mEmitter;
            result.mSerial = handle.mSerial;
        } else if (part == 1) {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, EFFECT_ID_MIZU_AWA_L_FLOAT_MIDDLE, &position, NULL, &offset, 0xffff);
            result.mEmitter = handle.mEmitter;
            result.mSerial = handle.mSerial;
        } else {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, EFFECT_ID_MIZU_AWA_PACHIN_L_MIDDLE, &position, NULL, &offset, 0xffff);
            result.mEmitter = handle.mEmitter;
            result.mSerial = handle.mSerial;
        }
    }
    return result;
}

void Pokemon::SpawnEffect9b() {
    Vec3 *forX = GetPosition();
    Vec3 *forY = GetPosition();
    Vec3 *forZ = GetPosition();
    Vec3 position;
    EffectHandle handle;
    SetVec(&position, forX->x, forY->y, forZ->z + 2);
    SpawnPlainEffect(&handle, this, 0x9b, &position, NULL, NULL, 0xffff);
}

void Pokemon::SpawnEffectPairBelow() {
    Vec3 *forX = GetPosition();
    Vec3 *forZ = GetPosition();
    Vec3 position;
    EffectHandle firstHandle;
    EffectHandle secondHandle;
    SetVec(&position, forX->x, 0, forZ->z + 0x1000);
    SpawnPlainEffect(&firstHandle, this, 0x6f, &position, NULL, NULL, 0xffff);
    SpawnPlainEffect(&secondHandle, this, 0x9a, &position, NULL, NULL, 0xffff);
}

void Pokemon::SpawnEffectPairAt(Vec3 *point) {
    Vec3 position;
    EffectHandle firstHandle;
    EffectHandle secondHandle;
    SetVec(&position, point->x, point->y, point->z + 0x1000);
    SpawnPlainEffect(&firstHandle, this, 0x6f, &position, NULL, NULL, 0xffff);
    SpawnPlainEffect(&secondHandle, this, 0x9a, &position, NULL, NULL, 0xffff);
}

void Pokemon::SpawnTerrainEffect() {
    Vec3 *forX = GetPosition();
    Vec3 *forZ = GetPosition();
    Vec3 position;
    EffectHandle firstHandle;
    EffectHandle secondHandle;
    EffectHandle thirdHandle;
    SetVec(&position, forX->x, 0, forZ->z + 0x200);
    u32 terrain = GetProbeTerrainAt(*this, GetPosition());
    switch (terrain) {
        case 8:
        case 0x10:
            SpawnPlainEffect(&firstHandle, this, 0x6e, &position, NULL, NULL, 0xffff);
            break;
        case 2:
        case 0x80:
        case 0x100:
        case 0x200000:
            SpawnPlainEffect(&secondHandle, this, 0x6b, &position, NULL, NULL, 0xffff);
            break;
        case 0x200:
        case 0x100000:
            SpawnPlainEffect(&thirdHandle, this, 0x9c, &position, NULL, NULL, 0xffff);
            break;
    }
}

// Turns the effect on the ground under the object on or off.
void Pokemon::SetGroundEffect(BOOL enable) {
    if (enable) {
        Vec3 position;
        EffectHandle largeEffect;
        EffectHandle smallEffect;
        EffectHandle effect;
        Vec3 *xSource = GetPosition();
        Vec3 *zSource = GetPosition();
        SetVec(&position, xSource->x, 0, zSource->z);
        if (IsLargeSize() != FALSE) {
            if (IsEffectAlive(&mGroundEffect) == FALSE) {
                SpawnPlainEffect(&largeEffect, this, EFFECT_ID_HIDE_E_LARGE, &position, 0, 0, 0xffff);
                mGroundEffect = largeEffect;
            }
        } else if (IsSmallSize() != FALSE) {
            if (IsEffectAlive(&mGroundEffect) == FALSE) {
                SpawnPlainEffect(&smallEffect, this, EFFECT_ID_HIDE_E_SMALL, &position, 0, 0, 0xffff);
                mGroundEffect = smallEffect;
            }
        } else if (IsEffectAlive(&mGroundEffect) == FALSE) {
            SpawnPlainEffect(&effect, this, EFFECT_ID_HIDE_E_MIDDLE, &position, 0, 0, 0xffff);
            mGroundEffect = effect;
        }
    } else if (IsEffectAlive(&mGroundEffect) != FALSE) {
        StopEffectBySerial(&mAccessMap->mEffectMgr, &mGroundEffect);
    }
}

// Passes the fade level on to the ground effect.
void Pokemon::SetGroundEffectLevel(s32 level) {
    if (IsLargeSize() != FALSE) {
        SetEffectAlphaMaxByIdOwner(&mAccessMap->mEffectMgr, EFFECT_ID_HIDE_E_LARGE, this, level);
    } else if (IsSmallSize() != FALSE) {
        SetEffectAlphaMaxByIdOwner(&mAccessMap->mEffectMgr, EFFECT_ID_HIDE_E_SMALL, this, level);
    } else {
        SetEffectAlphaMaxByIdOwner(&mAccessMap->mEffectMgr, EFFECT_ID_HIDE_E_MIDDLE, this, level);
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
    SpawnPlainEffect(&handle, this, EFFECT_ID_KUSA_YURE_M, &position, NULL, &direction, 0xffff);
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
    SpawnPlainEffect(&handle, this, EFFECT_ID_KEMURI_L_FADE_OUT, &position, NULL, NULL, 0xffff);
}
