#include "Pokemon/pokemon_state_choice_and_reactions.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/polygon_effect.h"
#include "Pokemon/pokemon_fade.h"
#include "Pokemon/pokemon.h"
#include "Input/input_mgr_and_random_player_id.h"
#include "Character/character.h"
#include "Player/player_states_and_movement.h"
#include "types.h"
#include "Character/character_mgr.h"
#include "Weather/pulse_kiri_switch.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Menu/menu_screens.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/state_set.h"
#include "Pokemon/rest_state_get.h"
#include "Pokemon/body_shape.h"
#include "Pokemon/facing_point_position.h"
#include "Pokemon/pokemon_speeds.h"
#include "Pokemon/facing_set.h"
#include "Pokemon/anim_get.h"
#include "Pokemon/facing_get.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Party/party_and_map_shake_calls.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Player/player_position.h"
#include "Math/map_random.h"
#include "Pokemon/state_record_effect.h"
#include "Math/vector_arithmetic.h"
#include "fixed_divide_and_square_root.h"
#include "Pokemon/record_effect_stop.h"
#include "Pokemon/action_fields_reset.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Map/map.h"
#include "Sound/sound_mgr.h"
#include "Pokemon/pick_other_target.h"
#include "Effect/effect_handle.h"
#include "Pokemon/player_distance.h"
#include "Pokemon/rest_time_and_home_extent.h"
#include "Pokemon/states_group_follow.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/pokemon_headings.h"
#include "Pokemon/fall_accel_and_speed_rate.h"
#include "Character/character_handle.h"
#include "Pokemon/state_retreat.h"
#include "Pokemon/overhead_effect.h"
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
