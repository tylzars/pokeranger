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
#include "Math/wrap_radians.h"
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
