#include "Effect/polygon_effect_spawn_and_list.h"
#include "Sound/stream_and_waza_sound.h"
#include "Effect/polygon_effect.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Pokemon/record_effect_spawn.h"
#include "Pokemon/face_heading.h"
#include "Effect/kind_flag_effect_spawn.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/pokemon_movement.h"
#include "Pokemon/remove_and_sight_pick.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Character/character_handle.h"
#include "Pokemon/hit_rate.h"
#include "Save/game_data.h"
#include "Pokemon/pokemon_data.h"
#include "Yakumono/yakumono.h"
#include "Pokemon/facing_point_offset.h"
#include "Pokemon/ground_and_fade_effects.h"
#include "Pokemon/no_action_time.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Math/vector_arithmetic.h"
#include "Mode/mode_mgr_classes.h"
#include "Sound/sound_mgr.h"
#include "Effect/polygon_effect_set_ref.h"
#include "types.h"
#include "Player/player_position.h"
#include "Character/character.h"
#include "Pokemon/pokemon.h"

// Finds the nearest kind 1 Pokemon of a species not excluded, within the far distance; else NULL.
Pokemon *Pokemon::StateFindNearestFollower() {
    Pokemon *object;
    Pokemon *nearest = NULL;
    s32 nearestDist = 0x7fffffff;
    for (object = mList->mFirst; object != NULL; object = object->mNext) {
        if (object != this && (object->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) &&
            object->mKind == POKEMON_KIND_FOLLOWER) {
            PokemonDataTable *speciesTable = gPokemonDataTable;
            if (speciesTable->IsExcludedSpecies(object->GetCharacterId()) == FALSE) {
                Vec3 *pos = GetPosition();
                Vec3 *otherPos = object->GetPosition();
                Vec3 *pos2 = GetPosition();
                Vec3 *otherPos2 = object->GetPosition();
                s32 dist = ComputeLength2D(pos->x - otherPos->x, pos2->z - otherPos2->z);
                if (dist < nearestDist) {
                    nearest = object;
                    nearestDist = dist;
                }
            }
        }
    }
    if (nearestDist > GetFarDistance()) {
        nearest = NULL;
    }
    return nearest;
}
