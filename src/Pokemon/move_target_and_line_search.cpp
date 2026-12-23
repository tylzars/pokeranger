#include "Pokemon/move_target_and_line_search.h"
#include "Player/player_position.h"
#include "Character/spawns_from_character.h"
#include "Map/map_origin_get.h"
#include "Pokemon/hit_rate.h"
#include "Character/character.h"
#include "types.h"
#include "Pokemon/pokemon.h"
#include "Math/map_random.h"
#include "fixed_arctangent.h"
#include "Sprite/billboard.h"
#include "Yakumono/yakumono.h"
#include "Pokemon/pokemon_speeds_and_rest_times.h"
#include "Pokemon/pokemon_record_values.h"
#include "Pokemon/pokemon_data_table.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Map/map.h"
#include "Map/spawn_slot.h"
#include "Player/player_states_and_movement.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Map/map_screen_position.h"
#include "Mode/mode_mgr_classes.h"
#include "Graphics/screen_point.h"
#include "Character/character_mgr.h"
#include "Capture/line_end_map_positions.h"
#include "Math/wrap_radians.h"
#include "Math/sin_cos.h"

Vec3 GetFocusPosition(Pokemon *object) {
    Vec3 position;
    if (object->mKind == POKEMON_KIND_FIELD) {
        position = *GetPlayerPosition();
    } else {
        position = GetMapOrigin(&object->mAccessMap);
        position.x = position.x + 0x10000;
        position.z = position.z + 0xc000;
    }
    return position;
}

s32 Pokemon::GetPointQuadrant(Vec3 *point) {
    if (GetPosition()->x < point->x) {
        if (GetPosition()->z < point->z) {
            return 1;
        }
        return 0;
    }
    if (GetPosition()->z < point->z) {
        return 2;
    }
    return 3;
}

// Picks a point just outside the view around the focus position.
Vec3 PickOffViewPoint(Pokemon *actor) {
    Vec3 point = GetFocusPosition(actor);
    point.z -= actor->GetPosition()->y;
    s32 quadrant;
    if (actor->IsInView() != FALSE) {
        quadrant = MapRandomBelow(4);
    } else {
        quadrant = (actor->GetPointQuadrant(&point) + 2) & 3;
    }
    s32 margin = actor->mRecord->mSize;
    margin = margin + margin;
    switch (quadrant) {
        case 0:
            if ((MapRandomBelow(2) & 1) != 0) {
                point.x += -(margin + 0x80) << 9;
                point.z += (margin + MapRandomBelow(0x60)) << 9;
            } else {
                point.x += -(MapRandomBelow(0x80) + margin) << 9;
                point.z += (margin + 0x60) << 9;
            }
            break;
        case 1:
            if ((MapRandomBelow(2) & 1) != 0) {
                point.x += -(margin + 0x80) << 9;
                point.z += -(margin + MapRandomBelow(0x60)) << 9;
            } else {
                point.x += -(MapRandomBelow(0x80) + margin) << 9;
                point.z += -(margin + 0x60) << 9;
            }
            break;
        case 2:
            if ((MapRandomBelow(2) & 1) != 0) {
                point.x += (margin + 0x80) << 9;
                point.z += -(margin + MapRandomBelow(0x60)) << 9;
            } else {
                point.x += (MapRandomBelow(0x80) + margin) << 9;
                point.z += -(margin + 0x60) << 9;
            }
            break;
        default:
            if ((MapRandomBelow(2) & 1) != 0) {
                point.x += (margin + 0x80) << 9;
                point.z += (margin + MapRandomBelow(0x60)) << 9;
            } else {
                point.x += (MapRandomBelow(0x80) + margin) << 9;
                point.z += (margin + 0x60) << 9;
            }
            break;
    }
    return point;
}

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
