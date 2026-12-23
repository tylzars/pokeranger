#include "Pokemon/notice_rate_numbered_effects.h"
#include "Pokemon/size_class_extent.h"
#include "Pokemon/effect_height.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Effect/plain_effect_spawn.h"
#include "Math/vector_arithmetic.h"

#pragma thumb on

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
            SpawnPlainEffect(&effectUp, this, 0x18a, &position, 0, &offset, 0xffff);
        } else if (rate < 100) {
            SpawnPlainEffect(&effectDown, this, 0x18b, &position, 0, &offset, 0xffff);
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
    SpawnPlainEffect(&baseHandle, this, 0x53, &basePosition, 0, 0, 0xffff);
    source = GetPosition();
    SetVec(&sizedPosition, source->x, 0, GetPosition()->z + 1);
    if (IsLargeSize()) {
        SpawnPlainEffect(&largeHandle, this, 0x5d, &sizedPosition, 0, 0, 0xffff);
    } else if (IsSmallSize()) {
        SpawnPlainEffect(&smallHandle, this, 0x5b, &sizedPosition, 0, 0, 0xffff);
    } else {
        SpawnPlainEffect(&middleHandle, this, 0x5c, &sizedPosition, 0, 0, 0xffff);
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
        SpawnPlainEffect(&largeHandle, this, 0x60, &position, 0, 0, 0xffff);
        SpawnPlainEffect(&largeSecondHandle, this, 0x63, &position, 0, 0, 0xffff);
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
        SpawnPlainEffect(&effect, this, 0xbd, &position, 0, &offset, 0xffff);
        mNoticeEffectTimer = 60;
    }
}

void Pokemon::SpawnEffect77() {
    EffectHandle effect;
    Vec3 offset;
    Vec3 position;
    SetVec(&offset, 0, GetEffectHeight(), 5);
    position = *GetPosition();
    SpawnPlainEffect(&effect, this, 0x77, &position, 0, &offset, 0xffff);
}

void Pokemon::SpawnEffect79() {
    EffectHandle effect;
    Vec3 offset;
    Vec3 position;
    SetVec(&offset, 0, GetEffectHeight(), 5);
    position = *GetPosition();
    SpawnPlainEffect(&effect, this, 0x79, &position, 0, &offset, 0xffff);
}
