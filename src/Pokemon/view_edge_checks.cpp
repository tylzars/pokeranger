#include "Character/spawns_from_character.h"
#include "fixed_arctangent.h"
#include "Pokemon/hit_rate.h"
#include "Sprite/billboard.h"
#include "Yakumono/yakumono.h"
#include "Pokemon/pokemon_speeds_and_rest_times.h"
#include "Pokemon/move_target_and_line_search.h"
#include "Pokemon/pokemon_record_values.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/pokemon_data_table.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Map/map.h"
#include "Map/spawn_slot.h"
#include "Player/player_states_and_movement.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Map/map_screen_position.h"
#include "Map/map_origin_get.h"
#include "Mode/mode_mgr_classes.h"
#include "types.h"
#include "Graphics/screen_point.h"
#include "Character/character_mgr.h"
#include "Capture/line_end_map_positions.h"
#include "Math/wrap_radians.h"
#include "Math/sin_cos.h"

static inline s32 GetFocusHeading(Pokemon *pokemon);

#pragma thumb on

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

#pragma thumb off
