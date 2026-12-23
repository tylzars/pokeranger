#include "Pokemon/states_land_and_fade_move.h"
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
#include "Math/map_random.h"
#include "Map/map_origin_get.h"
#include "Map/map_screen_position.h"
#include "Weather/pulse_kiri_switch.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Pokemon/segment_chain.h"
#include "Character/character_mgr.h"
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
