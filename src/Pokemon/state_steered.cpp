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

static const s32 gMoveDirectionByKeys[16] = {-1, 6, 2, -1, 4, 5, 3, -1, 0, 7, 1, -1, -1, -1, -1, -1};

// Moves a steered Pokemon from the keys, its controller or a script, and picks its animation.
void UpdateSteeredState(Pokemon *pokemon, Vec3 *velocity) {
    s32 directionBits = 0;
    s32 inputX;
    s32 facing;
    s32 strength;
    s32 pressed = 0;
    s32 inputY;
    s32 direction;
    // With nothing steering it, it goes back to deciding.
    if (gGameData->mTuningValues.mSteerPokemonByKeys == 0 && pokemon->mControl == NULL &&
        pokemon->mScriptThread == NULL && pokemon->mScriptControl == NULL) {
        pokemon->SetState(POKEMON_STATE_DECIDE);
        return;
    }
    // Turn the movement input into direction bits and a strength.
    if (pokemon->mControl != NULL || pokemon->mScriptThread != NULL || pokemon->mScriptControl != NULL) {
        pokemon->Character::UpdateVelocity();
        inputX = GetCharacterMoveX(pokemon);
        inputY = GetCharacterMoveY(pokemon);
        if (inputX >= 227) {
            directionBits |= KEY_RIGHT >> 4;
        } else if (inputX <= -227) {
            directionBits |= KEY_LEFT >> 4;
        }
        if (inputY <= -227) {
            directionBits |= KEY_DOWN >> 4;
        } else if (inputY >= 227) {
            directionBits |= KEY_UP >> 4;
        }
        strength = FX_Sqrt(MUL_FIXED12_ROUNDED(inputX, inputX) + MUL_FIXED12_ROUNDED(inputY, inputY));
        if (strength < 0x2aa) {
            strength = 0;
        }
    } else {
        directionBits = (GetHeldKeys(&gInputMgr->mInput) >> 4) & 15;
        pressed = GetPressedKeys(&gInputMgr->mInput);
        strength = 0x955;
    }
    pressed &= KEY_B;
    // One button uses the attack instead of moving.
    if (pressed != 0) {
        if (pokemon->mAttack1Desc != 0) {
            pokemon->SetState(POKEMON_STATE_RECORD_EFFECT);
        }
    } else {
        // The table gives no direction when nothing is held or opposite directions cancel.
        facing = pokemon->mFacing;
        direction = gMoveDirectionByKeys[directionBits];
        if (direction >= 0) {
            s32 speed;
            s32 diagonalSpeed;
            if (strength <= 0) {
                if (pokemon->mFlying != 0 && pokemon->GetPosition()->y > 0) {
                    if (pokemon->GetAnimation() != POKEMON_ANIM_HOVER) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_HOVER);
                    }
                } else {
                    if (pokemon->GetAnimation() != POKEMON_ANIM_STAND) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_STAND);
                    }
                }
            } else if (strength < 0x1000) {
                if (pokemon->mFlying != 0) {
                    if (pokemon->GetAnimation() != POKEMON_ANIM_FLY) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_FLY);
                    }
                } else {
                    if (pokemon->GetAnimation() != POKEMON_ANIM_WALK) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_WALK);
                    }
                }
            } else {
                if (pokemon->GetAnimation() != POKEMON_ANIM_RUN) {
                    if (SetCharacterObjDesc(pokemon, POKEMON_ANIM_RUN) == FALSE) {
                        if (pokemon->mFlying != 0) {
                            if (pokemon->GetAnimation() != POKEMON_ANIM_FLY) {
                                SetCharacterObjDesc(pokemon, POKEMON_ANIM_FLY);
                            }
                        } else {
                            if (pokemon->GetAnimation() != POKEMON_ANIM_WALK) {
                                SetCharacterObjDesc(pokemon, POKEMON_ANIM_WALK);
                            }
                        }
                    }
                }
            }
            speed = pokemon->GetWalkSpeed();
            // Diagonals are slower on each axis so the pace stays even.
            diagonalSpeed = speed * 7 / 10;
            switch (direction) {
                case 0:
                    velocity->z = speed;
                    pokemon->SetFacing((facing == POKEMON_FACING_DOWN_LEFT || facing == POKEMON_FACING_UP_LEFT)
                                           ? POKEMON_FACING_DOWN_LEFT
                                           : POKEMON_FACING_DOWN_RIGHT);
                    break;
                case 1:
                    velocity->x = -diagonalSpeed;
                    velocity->z = diagonalSpeed;
                    pokemon->SetFacing(POKEMON_FACING_DOWN_LEFT);
                    break;
                case 2:
                    velocity->x = -speed;
                    pokemon->SetFacing((facing == POKEMON_FACING_DOWN_LEFT || facing == POKEMON_FACING_DOWN_RIGHT)
                                           ? POKEMON_FACING_DOWN_LEFT
                                           : POKEMON_FACING_UP_LEFT);
                    break;
                case 3:
                    velocity->x = -diagonalSpeed;
                    velocity->z = -diagonalSpeed;
                    pokemon->SetFacing(POKEMON_FACING_UP_LEFT);
                    break;
                case 4:
                    velocity->z = -speed;
                    pokemon->SetFacing((facing == POKEMON_FACING_DOWN_LEFT || facing == POKEMON_FACING_UP_LEFT)
                                           ? POKEMON_FACING_UP_LEFT
                                           : POKEMON_FACING_UP_RIGHT);
                    break;
                case 5:
                    velocity->x = diagonalSpeed;
                    velocity->z = -diagonalSpeed;
                    pokemon->SetFacing(POKEMON_FACING_UP_RIGHT);
                    break;
                case 6:
                    velocity->x = speed;
                    pokemon->SetFacing((facing == POKEMON_FACING_DOWN_LEFT || facing == POKEMON_FACING_DOWN_RIGHT)
                                           ? POKEMON_FACING_DOWN_RIGHT
                                           : POKEMON_FACING_UP_RIGHT);
                    break;
                case 7:
                    velocity->x = diagonalSpeed;
                    velocity->z = diagonalSpeed;
                    pokemon->SetFacing(POKEMON_FACING_DOWN_RIGHT);
                    break;
            }
            velocity->x = MUL_FIXED12_ROUNDED(velocity->x, strength);
            velocity->z = MUL_FIXED12_ROUNDED(velocity->z, strength);
        } else {
            // No direction: drop from a moving animation to standing or hovering.
            switch (pokemon->GetAnimation()) {
                case POKEMON_ANIM_STAND:
                case POKEMON_ANIM_HOVER:
                    break;
                case POKEMON_ANIM_FLY:
                case POKEMON_ANIM_FLY_STAND:
                case POKEMON_ANIM_STAND_FLY:
                    if (pokemon->mHoverDesc != 0) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_HOVER);
                    }
                    break;
                default:
                    if (pokemon->mStandDesc != 0) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_STAND);
                    }
                    break;
            }
        }
    }
    pokemon->mHeading = GetFacingHeading(pokemon->GetFacing());
}
