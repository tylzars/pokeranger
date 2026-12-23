#include "Pokemon/state_remove_follower.h"
#include "Pokemon/pokemon.h"
#include "Character/spawns_from_character.h"
#include "Pokemon/move_target_and_line_search.h"
#include "Pokemon/pokemon_position_and_distance.h"
#include "Pokemon/pokemon_speeds_and_rest_times.h"
#include "Pokemon/pokemon_facing_and_animation.h"
#include "Pokemon/pokemon_effect_spawns.h"
#include "Pokemon/pokemon_record_values.h"
#include "Pokemon/states_attack_and_spawn.h"
#include "Pokemon/pokemon_state_set.h"
#include "Pokemon/pokemon_movement.h"
#include "Pokemon/record_effect_spawn.h"
#include "Pokemon/state_record_effect.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Math/wrap_radians.h"
#include "fixed_arctangent.h"
#include "Math/map_random.h"
#include "Pokemon/pre_state_update.h"
#include "Character/character_handle.h"
#include "Map/map_origin_get.h"
#include "Map/map_screen_position.h"
#include "Weather/pulse_kiri_switch.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Pokemon/segment_chain.h"
#include "Character/character_mgr.h"
#include "Message/message_window.h"
#include "Sprite/billboard.h"
#include "Effect/effect_handle.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/state_retreat.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Sound/stream_and_waza_sound.h"
#include "Effect/polygon_effect.h"
#include "Pokemon/remove_and_sight_pick.h"
#include "Save/game_data.h"
#include "Pokemon/pokemon_data_table.h"
#include "Yakumono/yakumono.h"
#include "Math/vector_arithmetic.h"
#include "Mode/mode_mgr_classes.h"
#include "Sound/sound_mgr.h"
#include "Effect/polygon_effect_set_ref.h"
#include "types.h"
#include "Player/player_position.h"
#include "Character/character.h"

// Attacks while the player is close; an attack that runs long enough also sends away the nearest follower.
void Pokemon::UpdateRemoveFollowerState(Vec3 *velocity) {
    Pokemon *follower;
    s32 distance;
    s32 step;
    Vec3 position;
    Vec3 direction;
    EffectHandle effect;
    TurnTowardPlayer();
    step = mStep;
    // The countdown to that only runs after the shot, while the attack animations still play.
    if (step >= 10 && mStateCounter > 0) {
        mStateCounter = mStateCounter - 1;
        if (mStateCounter == 0) {
            follower = StateFindNearestFollower();
            if (follower != NULL) {
                follower->StartHopThenRemove();
                RemovePartyCharacter(follower->GetCharacterPartyIndex(), follower);
            }
        }
    }
    switch (mStep) {
        case 0:
            mStateTimer = 0;
            SetAnimation(POKEMON_ANIM_STAND);
            SpawnOverheadEffect();
            mStep = 1;
        case 1:
            distance = GetPlayerDistance();
            if (distance < GetFarDistance()) {
                if (distance < GetNearDistance()) {
                    if (mStateTimer == 0) {
                        if (mStandAttack1Desc != 0) {
                            SetAnimation(POKEMON_ANIM_STAND_ATTACK1);
                            mStep = 2;
                        } else {
                            SetAnimation(POKEMON_ANIM_ATTACK1);
                            mStep = 3;
                        }
                    }
                }
            } else {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
        case 2:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_ATTACK1);
                mStep = 3;
            }
            break;
        case 3:
            PlaySpeciesStreamSound();
            mStateTimer = 240;
            position = GetFacingPointPosition(GetFacing());
            direction = GetAngleVector(mHeading);
            SpawnKindFlagEffect(&effect, this, 0x140, &position, &direction, 0xffff);
            mStateCounter = 30;
            mStep = 10;
            break;
        case 10:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                if (mAttack1StandDesc != 0) {
                    SetAnimation(POKEMON_ANIM_ATTACK1_STAND);
                    mStep = 11;
                } else {
                    SetAnimation(POKEMON_ANIM_STAND);
                    mStep = 1;
                }
            }
            break;
        case 11:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                mStep = 1;
            }
            break;
    }
}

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
