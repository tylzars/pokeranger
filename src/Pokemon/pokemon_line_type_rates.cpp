#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Math/vector_arithmetic.h"
#include "fixed_divide_and_square_root.h"
#include "types.h"
#include "Math/sin_cos.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Character/character_mgr.h"
#include "Pokemon/pokemon.h"
#include "Save/game_data.h"
#include "Pokemon/ground_effect_set.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/state_set.h"
#include "Effect/plain_effect_spawn.h"
#include "Player/player_position.h"
#include "Effect/effect_handle.h"
#include "Sound/stream_and_waza_sound.h"
#include "Capture/capture_line_class.h"
#include "Player/player_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Pokemon/pre_state_update.h"
#include "Pokemon/pokemon_hit.h"
#include "Pokemon/fgm_kind_and_species_test.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Math/map_random.h"
#include "Effect/effect_emitter.h"
#include "Character/character_handle.h"
#include "Pokemon/pokemon_touchable.h"
#include "Pokemon/facing_set.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/ground_and_fade_effects.h"
#include "Pokemon/record_effect_stop.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Party/party_and_map_shake_calls.h"
#include "Pokemon/facing_get.h"
#include "Map/terrain_params_and_gene_lists.h"
#include "Player/player_states_and_movement.h"
#include "Math/wrap_radians.h"
#include "Character/character.h"
#include "Pokemon/condition2_effect.h"
#include "Pokemon/target_distance.h"
#include "Pokemon/pokemon_data.h"
#include "Yakumono/yakumono.h"
#include "Map/map.h"
#include "Sound/sound_mgr.h"

// Maps one numbering of kinds to another; 18 means that the kind is not listed.
s32 RemapKind(s32 kind) {
    switch (kind) {
        case LINE_TYPE_DOKU:
            return 0;
        case LINE_TYPE_HIKOU:
            return 1;
        case LINE_TYPE_GHOST:
            return 2;
        case LINE_TYPE_HONOO:
            return 3;
        case LINE_TYPE_MIZU:
            return 4;
        case LINE_TYPE_KUSA:
            return 6;
        case LINE_TYPE_KOORI:
            return 7;
        case LINE_TYPE_MUSI:
            return 11;
        case LINE_TYPE_JIMEN:
            return 12;
        case LINE_TYPE_IWA:
            return 13;
        case LINE_TYPE_ESP:
            return 15;
        case LINE_TYPE_KAKUTOU:
            return 14;
        case LINE_TYPE_DENKI:
            return 5;
        case 17:
            return 16;
        case 18:
            return 17;
        default:
            return 18;
    }
}

BOOL Pokemon::IsBestPercentOver100() {
    if (GetBestPercentAgainstSelf() > 100) {
        return TRUE;
    }
    return FALSE;
}

s32 Pokemon::GetBestPercentAgainstSelf() {
    s32 kind;
    s32 best;
    s32 percent;
    Pokemon *other;
    kind = GetLineType();
    if (RemapKind(kind) == 18) {
        return 100;
    }
    best = 0;
    other = mList->mFirst;
    while (other != NULL) {
        if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 &&
            other->mKind == POKEMON_KIND_CAPTURE) {
            percent = other->GetPercentAgainstKind(kind);
            if (percent > best) {
                best = percent;
            }
        }
        other = other->mNext;
    }
    return best;
}

s32 Pokemon::GetPercentAgainstKind(s32 kind) {
    s32 result = 0;
    s32 percent = 100;
    s32 remappedKind = RemapKind(kind);
    EnumInt column = (EnumInt) mRecord->mTypeIndex;
    EnumInt rowOffset = (EnumInt) (kind * 20);
    kind = rowOffset;
    u8 *table = gPokemonDataTable->mTypeLines;
    u8 value = (table + column)[kind];
    if (value == 0) {
        percent = 0;
    } else if ((table + kind)[18] != 0) {
        percent = FX_DivS32(value * percent, (table + kind)[18]);
    }
    if (remappedKind == 6 || remappedKind == 7 || remappedKind == 12) {
        if (mFlying == 0) {
            result = percent;
        }
    } else {
        result = percent;
    }
    return result;
}
