#include "Pokemon/states_group_follow.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/focus_position.h"
#include "Pokemon/pokemon_touchable.h"
#include "Pokemon/facing_point_position.h"
#include "Pokemon/facing_point_offset.h"
#include "Pokemon/pokemon_speeds.h"
#include "Pokemon/face_heading.h"
#include "Pokemon/pokemon_headings.h"
#include "Pokemon/facing_get.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/overhead_effect.h"
#include "Pokemon/record_effect_stop.h"
#include "Pokemon/jump_velocity.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Pokemon/rest_state_get.h"
#include "Pokemon/state_set.h"
#include "Effect/plain_effect_spawn.h"
#include "Effect/kind_flag_effect_spawn.h"
#include "Pokemon/pokemon_movement.h"
#include "Pokemon/record_effect_spawn.h"
#include "Pokemon/state_record_effect.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Math/wrap_radians.h"
#include "Pokemon/fall_accel_and_speed_rate.h"
#include "fixed_arctangent.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Math/map_random.h"
#include "Pokemon/pre_state_update.h"
#include "Character/character_handle.h"
#include "Math/wrap_radians.h"
#include "Map/map_origin_get.h"
#include "Map/map_screen_position.h"
#include "Weather/pulse_kiri_switch.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Pokemon/segment_chain.h"
#include "Pokemon/ground_effect_set.h"
#include "Pokemon/anim_get.h"
#include "Pokemon/player_distance.h"
#include "Character/character_mgr.h"
#include "Pokemon/rest_time_and_home_extent.h"
#include "Pokemon/facing_set.h"
#include "Pokemon/facing_point_position.h"
#include "Pokemon/facing_get.h"
#include "Message/message_window.h"
#include "Sprite/billboard.h"
#include "Pokemon/player_distance.h"
#include "Effect/kind_flag_effect_spawn.h"
#include "Pokemon/facing_point_position.h"
#include "Pokemon/facing_get.h"
#include "Effect/effect_handle.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/state_retreat.h"
#include "Pokemon/pokemon_scripted_actions.h"

#pragma thumb on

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
