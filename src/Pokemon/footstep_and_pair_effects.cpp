#include "Pokemon/footstep_and_pair_effects.h"
#include "Effect/plain_effect_spawn.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Player/player_states_and_movement.h"
#include "Collision/map_collision.h"

#pragma thumb on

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
        SpawnPlainEffect(&largeHandle, this, 0x5a, &position, NULL, NULL, 0xffff);
    } else if (IsSmallSize() != FALSE) {
        SpawnPlainEffect(&smallHandle, this, 0x59, &position, NULL, NULL, 0xffff);
    } else {
        SpawnPlainEffect(&middleHandle, this, 0x59, &position, NULL, NULL, 0xffff);
    }
}

// Part 0, 1 or 2 of one effect sequence, sized to the object.
EffectHandleResult Pokemon::SpawnSizedEffectPart(int part) {
    EffectHandleResult result;
    Vec3 offset;
    Vec3 position;
    Vec3 *source;
    SetVec(&offset, 0, mBodyOffsetY, 1);
    source = GetPosition();
    position.x = source->x;
    position.y = source->y;
    position.z = source->z;
    result.mEmitter = NULL;
    result.mSerial = 0;
    if (IsLargeSize() != FALSE) {
        if (part == 0) {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, 0xf7, &position, NULL, &offset, 0xffff);
            result.mEmitter = handle.mEmitter;
            result.mSerial = handle.mSerial;
        } else if (part == 1) {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, 0xf8, &position, NULL, &offset, 0xffff);
            result.mEmitter = handle.mEmitter;
            result.mSerial = handle.mSerial;
        } else {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, 0xf9, &position, NULL, &offset, 0xffff);
            result.mEmitter = handle.mEmitter;
            result.mSerial = handle.mSerial;
        }
    } else if (IsSmallSize() != FALSE) {
        if (part == 0) {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, 0xf1, &position, NULL, &offset, 0xffff);
            result.mEmitter = handle.mEmitter;
            result.mSerial = handle.mSerial;
        } else if (part == 1) {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, 0xf2, &position, NULL, &offset, 0xffff);
            result.mEmitter = handle.mEmitter;
            result.mSerial = handle.mSerial;
        } else {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, 0xf3, &position, NULL, &offset, 0xffff);
            result.mEmitter = handle.mEmitter;
            result.mSerial = handle.mSerial;
        }
    } else {
        if (part == 0) {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, 0xf4, &position, NULL, &offset, 0xffff);
            result.mEmitter = handle.mEmitter;
            result.mSerial = handle.mSerial;
        } else if (part == 1) {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, 0xf5, &position, NULL, &offset, 0xffff);
            result.mEmitter = handle.mEmitter;
            result.mSerial = handle.mSerial;
        } else {
            EffectHandle handle;
            SpawnPlainEffect(&handle, this, 0xf6, &position, NULL, &offset, 0xffff);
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
