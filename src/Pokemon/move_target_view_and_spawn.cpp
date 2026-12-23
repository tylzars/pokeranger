#include "Pokemon/move_target_view_and_spawn.h"
#include "fixed_arctangent.h"
#include "Pokemon/hit_rate.h"
#include "Sprite/billboard.h"
#include "Yakumono/yakumono.h"
#include "Pokemon/rest_time_and_home_extent.h"
#include "Pokemon/focus_position.h"
#include "Pokemon/time_limit_seconds.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/pokemon_data.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Map/map.h"
#include "Map/spawn_slot.h"
#include "Player/player_states_and_movement.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Map/map_screen_position.h"
#include "Map/map_origin_get.h"
#include "Mode/mode_mgr_classes.h"
#include "types.h"
#include "Graphics/screen_point.h"
#include "Character/character_mgr.h"
#include "Capture/line_end_map_positions.h"
#include "Math/wrap_radians.h"
#include "Math/sin_cos.h"

#pragma thumb on

static inline s32 GetFocusHeading(Pokemon *pokemon);

Vec3 GetPointPastFocus(Pokemon *pokemon) {
    s32 distance = pokemon->mRecord->mSize;
    distance = distance + distance;
    Vec3 point = GetFocusPosition(pokemon);
    s32 heading = GetPokemonPointHeading(pokemon, point);
    distance = 0x80 - distance;
    s32 sine;
    sine = LookupSin(heading);
    point.x = point.x + distance * -(sine >> 3);
    s32 k = LookupCos(heading);
    point.z = point.z + distance * -(k >> 3);
    return point;
}

// Find the capture line end in sight, keeping to one already seen
BOOL FindLineEndInSight(Pokemon *character, Vec3 *outPosition, s32 *outHeading, s32 *outDistance) {
    s32 farDistance = character->GetFarDistance();
    s32 tailDistance;
    s32 headDistance;
    s32 tailHeading;
    s32 headHeading;
    s32 isTailSeen = 0;
    s32 isHeadSeen = 0;
    s32 tailDeltaZ;
    s32 headDeltaZ;
    Vec3 *ownPosForTail;
    Vec3 *ownPosForHead;
    Vec3 tailPos;
    Vec3 headPos;
    s32 lineEnd = character->mSightedLineEnd;
    if (GetLineTailMapPos(&tailPos) != FALSE) {
        tailPos.z = tailPos.z + character->mTargetHeight;
        ownPosForTail = character->GetPosition();
        tailDistance = ComputeLength2D(ownPosForTail->x - tailPos.x, character->GetPosition()->z - tailPos.z);
        if (lineEnd != 0 || tailDistance < farDistance) {
            tailDeltaZ = character->GetPosition()->z - tailPos.z;
            tailHeading = WrapRadians(FX_Atan2(character->GetPosition()->x - tailPos.x, tailDeltaZ));
            if (lineEnd != 0 || character->IsHeadingInView(tailHeading) != FALSE) {
                isTailSeen = 1;
            }
        }
    }
    if (GetLineHeadMapPos(&headPos) != FALSE) {
        headPos.z = headPos.z + character->mTargetHeight;
        ownPosForHead = character->GetPosition();
        headDistance = ComputeLength2D(ownPosForHead->x - headPos.x, character->GetPosition()->z - headPos.z);
        if (lineEnd != 0 || headDistance < farDistance) {
            headDeltaZ = character->GetPosition()->z - headPos.z;
            headHeading = WrapRadians(FX_Atan2(character->GetPosition()->x - headPos.x, headDeltaZ));
            if (lineEnd != 0 || character->IsHeadingInView(headHeading) != FALSE) {
                isHeadSeen = 1;
            }
        }
    }
    if (lineEnd == 0) {
        lineEnd = character->mRecord->mCaptureParams->mPreferredLineEnd;
    }
    switch (lineEnd) {
        case LINE_END_TAIL:
            if (isTailSeen != 0 || isHeadSeen != 0) {
                outPosition->x = tailPos.x;
                outPosition->y = tailPos.y;
                outPosition->z = tailPos.z;
                *outHeading = tailHeading;
                *outDistance = tailDistance;
                character->mSightedLineEnd = lineEnd;
                return TRUE;
            }
            break;
        case LINE_END_HEAD:
            if (isTailSeen != 0 || isHeadSeen != 0) {
                outPosition->x = headPos.x;
                outPosition->y = headPos.y;
                outPosition->z = headPos.z;
                *outHeading = headHeading;
                *outDistance = headDistance;
                character->mSightedLineEnd = lineEnd;
                return TRUE;
            }
            break;
        default:
            if (isTailSeen != 0 && isHeadSeen != 0) {
                if (tailDistance < headDistance) {
                    outPosition->x = tailPos.x;
                    outPosition->y = tailPos.y;
                    outPosition->z = tailPos.z;
                    *outHeading = tailHeading;
                    *outDistance = tailDistance;
                    character->mSightedLineEnd = LINE_END_TAIL;
                } else {
                    outPosition->x = headPos.x;
                    outPosition->y = headPos.y;
                    outPosition->z = headPos.z;
                    *outHeading = headHeading;
                    *outDistance = headDistance;
                    character->mSightedLineEnd = LINE_END_HEAD;
                }
                return TRUE;
            } else if (isTailSeen != 0) {
                outPosition->x = tailPos.x;
                outPosition->y = tailPos.y;
                outPosition->z = tailPos.z;
                *outHeading = tailHeading;
                *outDistance = tailDistance;
                character->mSightedLineEnd = LINE_END_TAIL;
                return TRUE;
            } else if (isHeadSeen != 0) {
                outPosition->x = headPos.x;
                outPosition->y = headPos.y;
                outPosition->z = headPos.z;
                *outHeading = headHeading;
                *outDistance = headDistance;
                character->mSightedLineEnd = LINE_END_HEAD;
                return TRUE;
            }
            break;
    }
    return FALSE;
}

// Picks where to wander next: round home, at the follow spot or in a fixed part of the view, by kind.
Vec3 PickWanderPoint(Pokemon *character) {
    Vec3 point;
    if (character->mKind == POKEMON_KIND_FIELD) {
        Vec3 homePos = character->mHomePosition;
        s32 extent = character->GetHomeAreaExtent();
        point.y = homePos.y;
        s32 range = extent >> 3;
        s32 z = homePos.z;
        do {
            point.x = homePos.x + (MapRandomSigned(range) << 3);
            point.z = z + (MapRandomSigned(range) << 3);
        } while (character->IsBlockedPosition(&point) != FALSE);
    } else if (character->mKind == POKEMON_KIND_FOLLOWER) {
        point.x = character->mFollowPoint.x;
        point.y = character->mFollowPoint.y;
        point.z = character->mFollowPoint.z;
    } else if (character->mKind == POKEMON_KIND_CAPTURE) {
        s32 minX;
        s32 minZ;
        s32 maxX;
        s32 maxZ;
        switch (character->mRecord->mCaptureParams->mWanderAreaKind) {
            case 1:
                minX = 0x40;
                minZ = 0x4a;
                maxX = 0xc0;
                maxZ = 0xa2;
                break;
            case 2:
                minX = 0x50;
                minZ = 0x46;
                maxX = 0xb0;
                maxZ = 0x8e;
                break;
            case 3:
                minX = 0x12;
                minZ = 0x5a;
                maxX = 0xee;
                maxZ = 0xb4;
                break;
            case 4:
                minX = 0x20;
                minZ = 0x50;
                maxX = 0xe0;
                maxZ = 0xa2;
                break;
            default:
                minX = 0x20;
                minZ = 0x3d;
                maxX = 0xe0;
                maxZ = 0xaa;
                break;
        }
        point = GetMapOrigin(&character->mAccessMap);
        point.x = point.x + ((minX + MapRandomBelow(maxX - minX)) << 9);
        point.z = point.z + ((minZ + MapRandomBelow(maxZ - minZ)) << 9);
    } else {
        Vec3 *homePos = &character->mHomePosition;
        point.x = homePos->x;
        point.y = homePos->y;
        point.z = homePos->z;
    }
    return point;
}

// Choose the next point to move to
void PickMoveTarget(Pokemon *pokemon) {
    u32 outOfViewChance;
    s32 i;
    u32 targetChance;
    s32 minDistance;
    s32 maxDistance;
    Vec3 aheadPos;
    Vec3 target;
    s32 useOffView;
    if (pokemon->GetNoInKind() == SPECIES_NO_RAYQUAZA && pokemon->mKind == POKEMON_KIND_CAPTURE &&
        pokemon->mState == POKEMON_STATE_MOVE_ATTACK) {
        target = GetPointPastFocus(pokemon);
    } else {
        pokemon->GetMoveDistanceRange(&minDistance, &maxDistance);
        useOffView = 0;
        if (pokemon->mKind == POKEMON_KIND_FIELD || pokemon->mKind == POKEMON_KIND_CAPTURE) {
            targetChance = pokemon->GetRandomTargetChance();
            if (targetChance != 0) {
                if (MapRandomBelow(100) < targetChance) {
                    if (pokemon->mKind == POKEMON_KIND_CAPTURE && IsFullyInView(pokemon) == FALSE) {
                        outOfViewChance = pokemon->mRecord->mCaptureParams->mRandomTargetChance[1];
                        if (outOfViewChance != 0) {
                            if (MapRandomBelow(100) < outOfViewChance) {
                                useOffView = 1;
                            }
                        }
                    } else {
                        useOffView = 1;
                    }
                }
            }
        }
        if (useOffView != 0) {
            target = PickOffViewPoint(pokemon);
        } else {
            for (i = 0; i < 8; i++) {
                target = PickWanderPoint(pokemon);
                s32 distance = GetPokemonPointDistance(pokemon, target);
                if (distance >= minDistance && distance <= maxDistance) {
                    if (pokemon->mFlying != 0) {
                        break;
                    }
                    s32 heading = pokemon->GetTargetHeading();
                    aheadPos = *pokemon->GetPosition();
                    s32 sine;
                    sine = LookupSin(heading);
                    aheadPos.x = aheadPos.x - sine;
                    aheadPos.z = aheadPos.z - LookupCos(heading);
                    if (pokemon->IsBlockedPosition(&aheadPos) == FALSE) {
                        break;
                    }
                }
                if (minDistance == 0 && maxDistance == 0) {
                    pokemon->mTurnOnly = 1;
                    break;
                }
                if (i == 7 && pokemon->mKind == POKEMON_KIND_FIELD && pokemon->mKind == POKEMON_KIND_CAPTURE) {
                    Vec3 *homePos = &pokemon->mHomePosition;
                    target.x = homePos->x;
                    target.y = homePos->y;
                    target.z = homePos->z;
                    target.x = target.x + (MapRandomSigned(minDistance >> 3) << 8);
                    target.z = target.z + (MapRandomSigned(minDistance >> 3) << 8);
                    break;
                }
            }
        }
    }
    pokemon->mTarget.x = target.x;
    pokemon->mTarget.y = target.y;
    pokemon->mTarget.z = target.z;
}

Vec3 GetViewSidePoint(Pokemon *character, BOOL farSide) {
    Vec3 position = *character->GetPosition();
    ScreenPoint screenPos = GetMapScreenPosition(&character->mAccessMap, &position);
    s32 screenX;
    if (farSide != 0) {
        if (screenPos.mX > 0x80) {
            screenX = 0x20;
        } else {
            screenX = 0xe0;
        }
    } else {
        if (screenPos.mX < 0x80) {
            screenX = 0x20;
        } else {
            screenX = 0xe0;
        }
    }
    position.x = position.x + ((screenX - screenPos.mX) << 9);
    if (screenPos.mY < 0x20) {
        position.z = position.z + ((0x20 - screenPos.mY) << 9);
    } else if (screenPos.mY > 0xa0) {
        position.z = position.z + ((0xa0 - screenPos.mY) << 9);
    }
    return position;
}

BOOL IsNearViewSide(Pokemon *character) {
    ScreenPoint screenPos = GetMapScreenPosition(&character->mAccessMap, character->GetPosition());
    if (screenPos.mX < 0x40 || screenPos.mX > 0xc0) {
        return TRUE;
    }
    return FALSE;
}

BOOL HasRisenOutOfView(Pokemon *character) {
    s32 margin = character->mRecord->mSize << 9;
    if (character->GetNoInKind() == SPECIES_NO_GYARADOS_F) {
        margin = 0xc0;
    } else {
        margin = margin + (margin >> 1);
    }
    ScreenPoint screenPos = GetMapScreenPosition(&character->mAccessMap, character->GetPosition());
    if (screenPos.mY << 9 < -margin) {
        if (character->GetPosition()->y > 0xc000) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL IsHeadingOutOfView(Pokemon *character) {
    Vec3 origin = GetMapOrigin(&character->mAccessMap);
    Vec3 position = *character->GetPosition();
    if (position.x > origin.x + 0x5000 && position.x < origin.x + 0x1b000 && position.z > origin.z + 0x5000 &&
        position.z < origin.z + 0x13000) {
        return FALSE;
    }
    s32 turn = ComputeTurnStep(character->mHeading, WrapRadians(GetFocusHeading(character)), 0x3243);
    if (turn < 0) {
        turn = -turn;
    }
    if (turn < 0x10c1) {
        return FALSE;
    }
    return TRUE;
}

BOOL IsFullyInView(Pokemon *character) {
    Vec3 origin = GetMapOrigin(&character->mAccessMap);
    Vec3 position = *character->GetPosition();
    s32 radius = character->mRecord->mSize << 9;
    s32 margin = radius + (radius >> 1);
    if (position.x > origin.x + margin) {
        if (position.x < origin.x - margin + 0x20000) {
            if (position.z - position.y > origin.z + margin) {
                if (position.z - position.y < origin.z - margin + 0x18000) {
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

BOOL IsFlyingOrGrounded(Pokemon *pokemon) {
    if (pokemon->mFlying != 0) {
        return TRUE;
    }
    if (pokemon->GetPosition()->y == 0) {
        return TRUE;
    }
    return FALSE;
}

u32 Map::GetTimeRemaining() {
    return 0;
}

static inline s32 GetFocusHeading(Pokemon *pokemon) {
    Vec3 position;
    {
        const Vec3 &focus = GetFocusPosition(pokemon);
        position.x = focus.x;
        position.y = focus.y;
        position.z = focus.z;
    }
    return pokemon->GetPointHeading(&position);
}

// The character's time or the map's time is running out, or it was told to leave
BOOL ShouldLeaveMap(Pokemon *pokemon) {
    if (gModeMgr->IsTrialRequested(0) != FALSE) {
        return FALSE;
    }
    if (pokemon->mAccessMap->GetTimeRemaining() < 60) {
        return TRUE;
    }
    if (pokemon->mTimeLimitTimer == 0) {
        if (pokemon->GetTimeLimitSeconds() != 0) {
            return TRUE;
        }
    }
    if (pokemon->mLeaveRequested != 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsNotInHiddenWait(Pokemon *pokemon) {
    switch (pokemon->mState) {
        case POKEMON_STATE_HIDDEN_WAIT:
            return FALSE;
    }
    return TRUE;
}

void RequestStopFollowing(Pokemon *pokemon) {
    pokemon->mStopFollowingRequested = 1;
}

BOOL IsOutOfPlayDeoxysCaptured(Pokemon *pokemon) {
    int species = pokemon->GetCharacterId();
    if (species == SPECIES_DEOXYS_A_OUT_OF_PLAY || species == SPECIES_DEOXYS_D_OUT_OF_PLAY ||
        species == SPECIES_DEOXYS_S_OUT_OF_PLAY) {
        if (pokemon->mCaptureOrder != 0) {
            if (pokemon->GetCapturePercent() >= 100) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

Pokemon *SpawnPokemonFromCharacter(Pokemon *character, s32 species, Vec3 *position, s32 heading) {
    PokemonSpawnParams params;
    params.mSpecies = species;
    params.mKind = character->mKind;
    params.mPokemonFlags = 0;
    params.mPosition.mVec.x = position->x;
    params.mPosition.mVec.y = position->y;
    params.mPosition.mVec.z = position->z;
    params.mHeading = heading;
    params.mSpawnMapId = 0;
    params.mSpawnId = -1;
    params.mPartyIndex = 1;
    params.mUnk_2a = 0;
    params.mSourcePokemon = character;
    return new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, character->mAccessMap);
}

Yakumono *SpawnYakumonoFromCharacter(Pokemon *character, s32 yakumonoId, Vec3 *position) {
    MapObjectSpawnParams params;
    params.mObjectId = yakumonoId;
    params.mPosition.x = position->x;
    params.mPosition.y = position->y;
    params.mPosition.z = position->z;
    params.mSpawnMapId = character->GetSpawnMapId();
    params.mSpawnId = character->GetSpawnId();
    Yakumono *yakumono = new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&params, character->mAccessMap);
    SetSpawnSlotCharacter(character->mAccessMap->mSpawnMgr, yakumono, character->mSpawnId);
    yakumono->mSpawnCharacterId = character->mSpawnCharacterId;
    return yakumono;
}

// Effect flags that depend on mKind
u16 GetCharacterEffectFlags(Pokemon *pokemon) {
    int skipBaseFlags = 1;
    int kind = pokemon->mKind;
    if (kind != POKEMON_KIND_FOLLOWER && kind != POKEMON_KIND_ASSIST) {
        skipBaseFlags = 0;
    }
    u16 flags = skipBaseFlags ? 0 : (HIT_AREA_TARGET_CAPTURE_LINE | HIT_AREA_TARGET_PLAYER);
    if (kind == POKEMON_KIND_ASSIST) {
        flags = flags | HIT_AREA_TARGET_OTHER_POKEMON;
    }
    return flags;
}

void SpawnCharacterEffect(EffectHandle *handle, Pokemon *character, u32 effectId, Vec3 *position, Vec3 *direction,
                          Vec3 *offset, u16 duration) {
    u16 flags = GetCharacterEffectFlags(character);
    if (effectId == 0x123) {
        flags = flags | HIT_AREA_TARGET_OWNER | HIT_AREA_TARGET_OTHER_POKEMON;
    }
    if (effectId - 0x19c <= 1) {
        flags = HIT_AREA_TARGET_OTHER_POKEMON;
    }
    EffectEmitter *emitter = SpawnEffect(&character->mAccessMap->mEffectMgr, effectId, character, position, direction,
                                         offset, duration, flags, character->mEffectStrength, EFFECT_END_ANIM_LOOPS);
    SetEffectHandle(handle, emitter);
    SetEffectViewCull(handle, FALSE);
}

#pragma thumb off
