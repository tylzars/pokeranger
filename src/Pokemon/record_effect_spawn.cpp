#include "Pokemon/record_effect_spawn.h"
#include "Pokemon/face_heading.h"
#include "Pokemon/facing_get.h"
#include "Pokemon/facing_point_position.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Math/wrap_radians.h"
#include "Math/map_random.h"
#include "Effect/kind_flag_effect_spawn.h"
#include "Weather/smoke_starts.h"
#include "Pokemon/pokemon_hit.h"
#include "Character/character.h"
#include "types.h"
#include "Pokemon/pokemon.h"
#include "Map/map.h"

static const EffectWeight gEffectWeights[8] = {
    {50, 15}, {52, 5}, {53, 5}, {74, 20}, {276, 20}, {75, 20}, {77, 15}, {0, 0},
};

// Spawns the record's effect in front of the object and returns its handle.
void Pokemon::SpawnRecordEffect(EffectHandle *handle, s32 value, Vec3 *offset, Vec3 *spawnPos) {
    EffectHandle offsetHandle;
    EffectHandle plainHandle;
    EffectHandle raisedHandle;
    int speed;
    int heading;

    if (mKind == POKEMON_KIND_FOLLOWER) {
        switch (GetWazaKind()) {
            case 17:
            case 18:
            case 23:
            case 30:
            case 48:
                if (value == POKEMON_FACING_UP_LEFT) {
                    value = POKEMON_FACING_DOWN_LEFT;
                }
                if (value == POKEMON_FACING_UP_RIGHT) {
                    value = POKEMON_FACING_DOWN_RIGHT;
                }
                mHeading = GetFacingHeading(value);
                FaceHeading();
                value = GetFacing();
                break;
        }
    }
    if (mMoveKind == 36) {
        if (value == POKEMON_FACING_UP_LEFT) {
            value = POKEMON_FACING_DOWN_LEFT;
        }
        if (value == POKEMON_FACING_UP_RIGHT) {
            value = POKEMON_FACING_DOWN_RIGHT;
        }
    }
    heading = WrapRadians(GetFacingHeading(value));
    if (value == POKEMON_FACING_DOWN_LEFT || value == POKEMON_FACING_UP_RIGHT) {
        mEffectHeading = heading - 0x429;
    } else {
        mEffectHeading = heading + 0x429;
    }
    Vec3 velocity = GetAngleVector(mEffectHeading);
    Vec3 position;
    Vec3 raisedPos;
    Vec3 facingPos;
    speed = mRecord->mAttackParams->mEffectSpeed;
    velocity.x = (velocity.x * speed) >> 12;
    velocity.z = (velocity.z * speed) >> 12;
    facingPos = GetFacingPointPosition(value);
    position.x = facingPos.x;
    position.y = facingPos.y;
    position.z = facingPos.z;
    if (spawnPos != NULL) {
        spawnPos->x = position.x;
        spawnPos->y = position.y;
        spawnPos->z = position.z;
    }
    value = mRecord->mAttackParams->mEffectId;
    if (value == 0x18e) {
        if (MapRandomBelow(2) != 0) {
            value = 0x18f;
        }
    }
    if (mState == POKEMON_STATE_WEIGHTED_SMOKE_EFFECT) {
        int row = 0;
        int total = 0;
        int roll = MapRandomBelow(100);
        for (; gEffectWeights[row].mEffectId != 0; row++) {
            total += gEffectWeights[row].mWeight;
            if (total >= roll) {
                value = gEffectWeights[row].mEffectId;
                break;
            }
        }
    }
    mEffectStrength = mRecord->mAttackParams->mAttackStrength;
    if (offset != NULL) {
        SpawnKindFlagOffsetEffect(&offsetHandle, this, value, &position, &velocity, offset, 0xffff);
        handle->mEmitter = offsetHandle.mEmitter;
        handle->mSerial = offsetHandle.mSerial;
    } else {
        SpawnKindFlagEffect(&plainHandle, this, value, &position, &velocity, 0xffff);
        handle->mEmitter = plainHandle.mEmitter;
        handle->mSerial = plainHandle.mSerial;
    }
    mEffectStrength = 0;
    if (GetNoInKind() == SPECIES_NO_REGISTEEL) {
        raisedPos.x = position.x;
        raisedPos.y = position.y;
        raisedPos.z = position.z;
        raisedPos.y = position.y + 0x8000;
        SpawnKindFlagEffect(&raisedHandle, this, 0x164, &raisedPos, &velocity, 0xffff);
    }
    switch (mState) {
        case POKEMON_STATE_SMOKE_EFFECT:
        case POKEMON_STATE_WEIGHTED_SMOKE_EFFECT: {
            MapWeatherSet *receiver = &mAccessMap->mWeather;
            if (receiver != NULL) {
                switch (value) {
                    case 51:
                        StartMagentaSmoke(receiver, &position);
                        break;
                    case 52:
                        StartWhiteSmoke(receiver, &position);
                        break;
                    case 53:
                        StartDarkGraySmoke(receiver, &position);
                        break;
                    case 47:
                        StartGraySmoke(receiver, &position);
                        break;
                }
            }
        }
    }
    if (mKind == POKEMON_KIND_FOLLOWER) {
        u32 hitFlags = 0;
        switch (GetWazaKind()) {
            case 17:
                hitFlags = HIT_AREA_KIND_CONDITION8;
                break;
            case 18:
                hitFlags = HIT_AREA_KIND_CONDITION4;
                break;
            case 48:
                hitFlags = 0x200000;
                break;
        }
        if (hitFlags != 0) {
            Pokemon *other = mList->mFirst;
            while (other != NULL) {
                if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) &&
                    other->mKind == POKEMON_KIND_FIELD) {
                    if (other->IsInView() != FALSE) {
                        other->ApplyHit(hitFlags, 0);
                    }
                }
                other = other->mNext;
            }
        }
    }
}
