#include "Pokemon/states_jump_and_emerge.h"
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
#include "Math/map_random.h"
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
#include "Pokemon/pokemon_scripted_actions.h"
#include "Pokemon/state_retreat.h"
#include "Character/character_handle.h"
#include "Trial/trial.h"
#include "Sound/sound_mgr.h"
#include "types.h"
#include "Player/player_position.h"
#include "Character/character.h"

#pragma thumb on

// Fades out, moves to the target and fades back in.
void Pokemon::UpdateFadeMoveState(Vec3 *velocity) {
    s32 timer;
    switch (mStep) {
        case 0:
            SetCollisionEnabled(FALSE);
            mStateCounter = 64;
            SpawnNoticeEffect();
            mStep = 1;
            break;
        case 1:
            mStateCounter = mStateCounter - 1;
            mAlpha = mStateCounter >> 1;
            if (mStateCounter <= 0) {
                PickMoveTarget(this);
                ResetMoveState();
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(velocity, GetWalkSpeed()) != 0) {
                mStateCounter = 0;
                mStep = 3;
            }
            break;
        case 3:
            mStateCounter = mStateCounter + 1;
            mAlpha = mStateCounter >> 1;
            if (mStateCounter >= 64) {
                mAlpha = 30;
                timer = mNoActionTimer;
                if (timer < 300) {
                    mNoActionTimer = 300;
                }
                SetCollisionEnabled(TRUE);
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Heads through the air to a wandering point and takes up rest once it is down.
void Pokemon::UpdateLandingState(Vec3 *velocity) {
    s32 i;
    s32 j;
    s32 timer;
    Vec3 point;
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            SpawnOverheadEffect();
            PlaySpeciesStreamSound();
            const Vec3 &destination = PickWanderPoint(this);
            mTarget.x = destination.x;
            mTarget.y = destination.y;
            mTarget.z = destination.z;
            ResetMoveState();
            mStep = 1;
            break;
        case 1:
            AdvanceMove(velocity, GetRunSpeed());
            if (GetPosition()->y < 0x1000) {
                timer = mNoActionTimer;
                if (timer < 240) {
                    mNoActionTimer = 240;
                }
                SetState((u16) GetRestState());
            }
            break;
    }
    // Some Pokemon steer while moving: at the player, or else at an end of the line in sight.
    if (GetSightAction() == POKEMON_ACTION_LANDING) {
        if (mKind == POKEMON_KIND_FIELD) {
            Vec3 *playerPosition = GetPlayerPosition();
            mTarget.x = playerPosition->x;
            mTarget.y = playerPosition->y;
            mTarget.z = playerPosition->z;
        } else if (FindLineEndInSight(this, &point, &i, &j) != FALSE) {
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
        }
    }
}
