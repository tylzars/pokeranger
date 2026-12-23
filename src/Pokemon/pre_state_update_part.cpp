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

void UpdateToonBlinkAndResetScale(Pokemon *pokemon) {
    pokemon->mToonShaded = FALSE;
    if (pokemon->mLoopFlashPending != 0) {
        pokemon->mLoopFlashPending = FALSE;
        pokemon->mToonShaded = TRUE;
        return;
    }
    if (pokemon->mCaptureCount != 0) {
        s32 count = pokemon->mCaptureCount;
        s32 limit = pokemon->mCaptureCountNeeded;
        if (count >= limit) {
            pokemon->mToonShaded = TRUE;
        } else if (count >= limit - 1) {
            if ((pokemon->mUpdateFrames & 1) == 0) {
                pokemon->mToonShaded = TRUE;
            }
        } else if (count >= limit - 2) {
            if ((pokemon->mUpdateFrames & 3) == 0) {
                pokemon->mToonShaded = TRUE;
            }
        } else if (count >= limit - 3) {
            if ((pokemon->mUpdateFrames & 7) == 0) {
                pokemon->mToonShaded = TRUE;
            }
        }
        if (pokemon->mCaptureStarted != 0) {
            Vec3 countScale;
            SetVec(&countScale, 0x10000, 0x10000, 0x1000);
            pokemon->mScale.x = countScale.x;
            pokemon->mScale.y = countScale.y;
            pokemon->mScale.z = countScale.z;
        }
    } else {
        Vec3 restScale;
        SetVec(&restScale, 0x10000, 0x10000, 0x1000);
        pokemon->mScale.x = restScale.x;
        pokemon->mScale.y = restScale.y;
        pokemon->mScale.z = restScale.z;
    }
}

// Shakes the map with a thud in time with the steps of a few species.
BOOL UpdateFootstepShake(Pokemon *pokemon) {
    BOOL isFootstepFrame = FALSE;
    u32 kind = pokemon->mKind;
    if (kind == POKEMON_KIND_FIELD || kind == POKEMON_KIND_CAPTURE) {
        switch (pokemon->GetNoInKind()) {
            case SPECIES_NO_GROUDON:
                if (pokemon->mFootstepShakeFrames == 1 || pokemon->mFootstepShakeFrames == 32) {
                    isFootstepFrame = TRUE;
                }
                break;
            case SPECIES_NO_LIZAADON:
                if (pokemon->mFootstepShakeFrames == 1 || pokemon->mFootstepShakeFrames == 25) {
                    isFootstepFrame = TRUE;
                }
                break;
            case SPECIES_NO_BANGIRASU:
                if (pokemon->mFootstepShakeFrames == 1 || pokemon->mFootstepShakeFrames == 38) {
                    isFootstepFrame = TRUE;
                }
                break;
            default:
                return FALSE;
        }
    }
    if (pokemon->GetAnimation() == POKEMON_ANIM_WALK) {
        pokemon->mFootstepShakeFrames = pokemon->mFootstepShakeFrames + 1;
        if (isFootstepFrame != 0) {
            if (pokemon->mKind == POKEMON_KIND_FIELD) {
                // In the field the thud gets quieter the farther the player is.
                Vec3 *playerPos = GetPlayerPosition();
                s32 deltaX = playerPos->x - pokemon->GetPosition()->x;
                playerPos = GetPlayerPosition();
                s32 deltaZ = playerPos->z - pokemon->GetPosition()->z;
                s32 distance = FX_Sqrt(MUL_FIXED12_ROUNDED(deltaX, deltaX) + MUL_FIXED12_ROUNDED(deltaZ, deltaZ));
                if (distance < 0x50000) {
                    s32 volume = (0x50000 - distance) * 127 / 0x48000;
                    if (volume > 127) {
                        volume = 127;
                    }
                    if (volume > 24) {
                        pokemon->mFgmHandle[0].Play(SE_POKE_FOOT02);
                        pokemon->mFgmHandle[0].SetVolume(volume);
                    }
                }
            } else {
                pokemon->mFgmHandle[0].Play(SE_CAP_POKE_FOOT02);
            }
            StartMapShake(1);
        }
        if (pokemon->mAnim.IsAnimEnding(pokemon->mData) != FALSE) {
            pokemon->mFootstepShakeFrames = 0;
        }
    } else {
        pokemon->mFootstepShakeFrames = 0;
    }
    return TRUE;
}
