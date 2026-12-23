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

#pragma thumb off
