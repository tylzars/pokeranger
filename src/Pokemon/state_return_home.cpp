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

// Runs a Pokemon back to its home spot and hops it into place; gives up if the way is barred.
void Pokemon::UpdateReturnHomeState(Vec3 *velocity) {
    s32 speed = GetRunSpeed();
    s32 value;
    s32 result;
    s32 offsetZ;
    s32 offsetX;
    Vec3 *home;
    switch (mStep) {
        case 0:
            SpawnNoticeEffect();
            // Only head home if the player is not facing roughly from the home spot toward the Pokemon.
            result = GetPlayerHeading();
            offsetZ = GetPosition()->z - mHomePosition.z;
            offsetX = GetPosition()->x - mHomePosition.x;
            result = ComputeTurnStep(result, WrapRadians(FX_Atan2(offsetX, offsetZ)), 0x3243);
            if (result < 0) {
                result = -result;
            }
            if (result > 0xc7b) {
                home = &mHomePosition;
                mTarget.x = home->x;
                mTarget.y = home->y;
                mTarget.z = home->z;
                mTurnHeading = GetTargetHeading();
                SetMoveAnimation();
                mAnim.mStepsPerCall = 2;
                ResetMoveState();
                mStep = 1;
            } else {
                SetState(POKEMON_STATE_RETREAT);
            }
            break;
        case 1:
            if (mSmoothTurnTimer != 0) {
                TurnTowardHeading(mTurnHeading);
            } else {
                mHeading = mTurnHeading;
                FaceHeading();
            }
            result = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (result < 0) {
                result = -result;
            }
            if (result < 0x648) {
                mStep = 2;
            }
            break;
        case 2:
            result = AdvanceMove(velocity, speed);
            if (GetHomeDistance() < 0x4000) {
                SetCollisionEnabled(FALSE);
                mVelocityY = 0x1000;
                mStep = 10;
            } else if (result != 0) {
                // Blocked: turn about and give up.
                mTurnHeading = WrapRadians(mTurnHeading + RADIANS_HALF_TURN);
                mStep = 3;
            }
            break;
        case 3:
            if (mSmoothTurnTimer != 0) {
                TurnTowardHeading(mTurnHeading);
            } else {
                mHeading = mTurnHeading;
                FaceHeading();
            }
            result = ComputeTurnStep(mHeading, mTurnHeading, 0x3243);
            if (result < 0) {
                result = -result;
            }
            if (result < 0x648) {
                mSmoothTurnTimer = 60;
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
        // Jump the last stretch and settle on landing.
        case 10:
            result = ScaleBySpeedRate(0x400);
            if (GetHomeDistance() > result * 2) {
                AdvanceMove(velocity, result);
            }
            mVelocityY += ComputeFallAccel(0x1000);
            velocity->y = mVelocityY;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                SpawnTerrainEffect();
                value = mNoActionTimer;
                if (value < 240) {
                    mNoActionTimer = 240;
                }
                PlayLandingFgm();
                if (mUsesSpawnHeading != 0) {
                    SetHiddenWaitStateWithAngle(mSpawnHeading);
                } else {
                    SetHiddenWaitState();
                }
            }
            break;
    }
    value = mStep;
    if (value < 10 && (mUpdateFrames & 31) == 0) {
        SpawnEffect7a();
    }
}
