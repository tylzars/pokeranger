#include "Pokemon/pokemon_reactions.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/polygon_effect.h"
#include "Pokemon/pokemon_effect_updates.h"
#include "Pokemon/pokemon.h"
#include "Input/input_mgr_and_random_player_id.h"
#include "Character/character.h"
#include "Player/player_states_and_movement.h"
#include "types.h"
#include "Character/character_mgr.h"
#include "Weather/pulse_kiri_switch.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Menu/menu_screens.h"
#include "Character/spawns_from_character.h"
#include "Pokemon/pokemon_state_set.h"
#include "Pokemon/pokemon_position_and_distance.h"
#include "Pokemon/pokemon_speeds_and_rest_times.h"
#include "Pokemon/pokemon_facing_and_animation.h"
#include "Pokemon/pokemon_record_values.h"
#include "Party/party_and_map_shake_calls.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Player/player_position.h"
#include "Math/map_random.h"
#include "Pokemon/state_record_effect.h"
#include "Math/vector_arithmetic.h"
#include "fixed_divide_and_square_root.h"
#include "Pokemon/pokemon_effect_spawns.h"
#include "Pokemon/states_attack_and_spawn.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Map/map.h"
#include "Sound/sound_mgr.h"
#include "Pokemon/yakumono_target_pick.h"
#include "Effect/effect_handle.h"
#include "Pokemon/state_remove_follower.h"
#include "Pokemon/hit_rate.h"
#include "Character/character_handle.h"
#include "Pokemon/state_retreat.h"
#include "Math/sin_cos.h"

// Housekeeping after the state has run: timers, hiding, fading out, its beam and shrinking back.
void UpdateAfterState(Pokemon *pokemon) {
    pokemon->mUnk_656 = 0;
    pokemon->mUnk_657 = 0;
    pokemon->mSlowed = FALSE;
    pokemon->mUnk_659 = FALSE;
    switch (pokemon->mState) {
        case POKEMON_STATE_RECORD_EFFECT:
        case POKEMON_STATE_KEPT_RECORD_EFFECT:
        case POKEMON_STATE_SMOKE_EFFECT:
        case POKEMON_STATE_WEIGHTED_SMOKE_EFFECT:
            // These effect states hold the timers up instead of letting them run down.
            if ((s32) pokemon->mNoActionTimer < 60) {
                pokemon->mNoActionTimer = 60;
            }
            if ((s32) pokemon->mGroupTurnBlockTimer < 60) {
                pokemon->mGroupTurnBlockTimer = 60;
            }
            break;
        default:
            if ((s32) ((const Pokemon *) pokemon)->mNoActionTimer > 0) {
                pokemon->mNoActionTimer--;
            }
            if ((s32) ((const Pokemon *) pokemon)->mGroupTurnBlockTimer > 0) {
                pokemon->mGroupTurnBlockTimer--;
            }
            break;
    }
    if (pokemon->mCanHide != 0 && pokemon->mHidden != 0) {
        pokemon->mPokemonFlags |= POKEMON_FLAG_HIDING;
        pokemon->SetBodyOffsetAndRadius(FALSE);
    } else {
        pokemon->mPokemonFlags &= ~POKEMON_FLAG_HIDING;
        pokemon->SetBodyOffsetAndRadius(TRUE);
    }
    if ((pokemon->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0) {
        if (pokemon->mHiddenInObject != 0 && pokemon->mState != POKEMON_STATE_FADE_OUT) {
            if (IsCharacterHandleValid(&pokemon->mOtherObject) == FALSE ||
                (pokemon->mOtherObject.GetCharacter()->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) == 0) {
                pokemon->StartFadeOut();
            }
        }
        if (pokemon->IsCaptured() == FALSE) {
            pokemon->mUncapturedFrames = pokemon->mUncapturedFrames + 1;
        }
    } else {
        pokemon->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
        pokemon->mShadow.mHidden = TRUE;
    }
    PolygonEffect *effect = pokemon->mPolygonEffect.mEffect;
    if (effect == NULL || pokemon->mPolygonEffect.mId != effect->mId || effect->mPresent == 0) {
        effect = NULL;
    }
    if (effect != NULL) {
        Vec3 point = pokemon->GetFacingPointPosition(pokemon->GetFacing());
        SetCurveBeamStart(&pokemon->mPolygonEffect, &point);
    }
    pokemon->UpdateShrinkBack();
    u8 *flag = &pokemon->mUnk_65f;
    if (*flag != 0) {
        u16 state = pokemon->mState;
        if (state != POKEMON_STATE_SHAKE && state != POKEMON_STATE_DROP_SHAKE) {
            *flag = FALSE;
        }
    }
    if (pokemon->GetCharacterId() == SPECIES_ENTEI_SPAWN_FLANKS && pokemon->mKind == POKEMON_KIND_CAPTURE) {
        pokemon->StartOthersCaptureReaction();
    }
}
