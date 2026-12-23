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

// Jumps, then keeps turning while the target stays.
void Pokemon::UpdateJumpSpinState(Vec3 *velocity) {
    u32 facing;
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            SpawnEffect77();
            mVelocityY = GetJumpVelocity();
            mFallAccel = mBaseFallAccel;
            mStep = 1;
            break;
        case 1:
            velocity->y = mVelocityY;
            mVelocityY += mFallAccel;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                mStateTimer = 0;
                mStep = 2;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                mStateTimer = 120;
                PlaySharedStream(&mStreamSoundOwner, GetCharacterId(), FALSE);
            }
            if (IsCharacterHandleValid(&mOtherObject) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                facing = mFacing;
                if ((mUpdateFrames & 3) == 0) {
                    facing++;
                    if (facing >= 4) {
                        facing = POKEMON_FACING_DOWN_LEFT;
                    }
                }
                SetFacing(facing);
            } else {
                SetCharacterHandle(&mOtherObject, NULL);
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Runs at the player for a while; once it has hold of the player, turns round and throws them.
void Pokemon::UpdateLaunchPlayerState(Vec3 *velocity) {
    s32 timer;
    Vec3 *playerPosition;
    Vec3 *targetPoint;
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            SpawnOverheadEffect();
            PlaySpeciesStreamSound();
            mStateTimer = 180;
            ResetMoveState();
            mHitKind = HIT_KIND_PLAYER_LAUNCH;
            mStep = 1;
            break;
        case 1:
            playerPosition = GetPlayerPosition();
            mTarget.x = playerPosition->x;
            mTarget.y = playerPosition->y;
            mTarget.z = playerPosition->z;
            AdvanceMove(velocity, GetRunSpeed());
            if (mStateTimer == 0 ||
                (GetHomeDistance() > GetHomeAreaExtent() && GetPlayerDistance() > GetFarDistance())) {
                timer = mNoActionTimer;
                if (timer < 240) {
                    mNoActionTimer = 240;
                }
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
        case 2:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                switch (GetAnimation()) {
                    case POKEMON_ANIM_STAND_ABILITY:
                        SetAnimation(POKEMON_ANIM_ABILITY);
                        break;
                    case POKEMON_ANIM_ABILITY:
                        mHeading = GetTargetHeading();
                        FaceHeading();
                        if (IsCharacterHandleValid(&mOtherObject) != FALSE) {
                            Vec3 point = GetFacingPointPosition(GetFacing());
                            mOtherObject.GetCharacter()->SetPosition(&point);
                            Vec3 position;
                            targetPoint = &mTarget;
                            position.x = targetPoint->x;
                            position.y = targetPoint->y;
                            position.z = targetPoint->z;
                            mOtherObject.GetPokemon()->StartLaunchToward(&position);
                        }
                        SetCharacterHandle(&mOtherObject, NULL);
                        mFgmHandle[0].Play(SE_HAKU02);
                        if (mAbilityStandDesc != 0) {
                            SetAnimation(POKEMON_ANIM_ABILITY_STAND);
                            break;
                        }
                    default:
                        timer = mNoActionTimer;
                        if (timer < 240) {
                            mNoActionTimer = 240;
                        }
                        SetState(POKEMON_STATE_UNREACTING_GROUND_REST);
                        break;
                }
            }
            if (GetAnimation() == POKEMON_ANIM_ABILITY) {
                TurnTowardTarget();
            }
            break;
    }
}

// Reaching the player does not end it: only getting past the far distance or the timer does.
void Pokemon::UpdateRunToPlayerState(Vec3 *velocity) {
    Vec3 *playerPosition;
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            SpawnOverheadEffect();
            PlaySpeciesStreamSound();
            mStateTimer = 180;
            ResetMoveState();
            mHitKind = HIT_KIND_FORCED_CAPTURE;
            mStep = 1;
            break;
        case 1:
            playerPosition = GetPlayerPosition();
            mTarget.x = playerPosition->x;
            mTarget.y = playerPosition->y;
            mTarget.z = playerPosition->z;
            AdvanceMove(velocity, GetRunSpeed());
            if (GetPlayerDistance() > GetFarDistance() || mStateTimer == 0) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Rises out of view, taking the target along.
void Pokemon::UpdateRiseAwayState(Vec3 *velocity) {
    Pokemon *target = mOtherObject.GetPokemon();
    Pokemon *released;
    target->SetPosition(GetPosition());
    velocity->y += 0x400;
    if (HasRisenOutOfView(this) != FALSE) {
        mHitKind = HIT_KIND_NONE;
        mCharacterFlags &= ~CHARACTER_FLAG_IN_PLAY;
        SetState(POKEMON_STATE_OUT_OF_PLAY);
        if (IsCharacterHandleValid(&mOtherObject) != FALSE) {
            released = mOtherObject.GetPokemon();
            released->RequestSpawnMapChange(GetSpawnId());
        }
        SetCharacterHandle(&mOtherObject, NULL);
    }
}

void Pokemon::UpdateJumpThenRunOffState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            if (mJumpStreamSoundEnabled != 0) {
                PlaySpeciesStreamSound();
            }
            mVelocityY = GetJumpVelocity();
            mFallAccel = mBaseFallAccel;
            mStep = 1;
            break;
        case 1:
            velocity->y = mVelocityY;
            mVelocityY += mFallAccel;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                StartRunToViewEdge();
            }
            break;
    }
}
