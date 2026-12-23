#include "Pokemon/states_approach_and_hide.h"
#include "fixed_arctangent.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/pokemon_movement.h"
#include "Pokemon/pokemon_hit.h"
#include "Pokemon/state_set.h"
#include "Pokemon/face_heading.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Pokemon/record_effect_stop.h"
#include "Pokemon/jump_velocity.h"
#include "Pokemon/pokemon_touchable.h"
#include "Pokemon/player_distance.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Pokemon/pokemon_speeds.h"
#include "Pokemon/facing_set.h"
#include "Character/character_mgr.h"
#include "Character/character_handle.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Math/vector_arithmetic.h"
#include "Pokemon/facing_point_offset.h"
#include "Math/wrap_radians.h"
#include "Pokemon/pokemon_headings.h"
#include "Pokemon/remove_and_sight_pick.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Map/map.h"
#include "Sound/sound_mgr.h"
#include "Yakumono/yakumono.h"
#include "Pokemon/pokemon_data.h"
#include "types.h"
#include "Sprite/anim_player.h"
#include "Player/player_position.h"
#include "Character/character.h"
#include "Math/sin_cos.h"

#define APPROACH_FLAG_ALLOW_BLOCKED 2

#pragma thumb on

// Stay hidden until the player comes near or a map flag calls the character out
void Pokemon::UpdateHiddenWaitState(Vec3 *velocity) {
    Vec3 zeroVec;
    s32 isRevealed = 0;
    if (mNoActionTimer == 0 && GetPlayerDistance() < GetNearDistance()) {
        isRevealed = 1;
    } else if (IsInView() != FALSE) {
        if (mAccessMap->mRevealsHiddenPokemon != 0) {
            isRevealed = 1;
        }
    }
    if (isRevealed != 0) {
        SetTouchable(TRUE);
        if (IsBlockedPosition(GetPosition()) == FALSE) {
            SetCollisionEnabled(TRUE);
        }
        mHidden = 0;
        if (mUsesSpawnHeading == 0) {
            if ((mPokemonFlags & POKEMON_FLAG_REVEAL_FALL) != 0) {
                mVelocityY = 0;
                Vec3 *playerPosition = GetPlayerPosition();
                mTarget.x = playerPosition->x;
                mTarget.y = playerPosition->y;
                mTarget.z = playerPosition->z;
                mHeading = GetTargetHeading();
                FaceHeading();
                mFgmHandle[0].Play(SE_FALL);
                SetState(POKEMON_STATE_FALL);
            } else if ((mPokemonFlags & POKEMON_FLAG_REVEAL_FALL_ATTACK) != 0) {
                mVelocityY = 0;
                Vec3 *playerPosition = GetPlayerPosition();
                mTarget.x = playerPosition->x;
                mTarget.y = playerPosition->y;
                mTarget.z = playerPosition->z;
                mHeading = GetTargetHeading();
                FaceHeading();
                SetVec(&zeroVec, 0, 0, 0);
                mAttackDirection.x = zeroVec.x;
                mAttackDirection.y = zeroVec.y;
                mAttackDirection.z = zeroVec.z;
                mAttackStrength = 0;
                mHitKind = HIT_KIND_KNOCKBACK;
                mFgmHandle[0].Play(SE_FALL);
                SetState(POKEMON_STATE_FALL);
            } else {
                s32 angle = WrapRadians(GetPlayerHeading() + RADIANS_HALF_TURN);
                Vec3 targetPoint = *GetPosition();
                targetPoint.x = targetPoint.x - LookupSin(angle);
                targetPoint.z = targetPoint.z - LookupCos(angle);
                mTarget.x = targetPoint.x;
                mTarget.y = targetPoint.y;
                mTarget.z = targetPoint.z;
                s32 noActionTimer = mNoActionTimer;
                if (noActionTimer < 240) {
                    mNoActionTimer = 240;
                }
                SetState(POKEMON_STATE_JUMP_AHEAD);
            }
        } else {
            Vec3 targetPoint = *GetPosition();
            mHeading = mSpawnHeading;
            s32 angle = mHeading;
            targetPoint.x = targetPoint.x - LookupSin(angle);
            targetPoint.z = targetPoint.z - LookupCos(angle);
            mTarget.x = targetPoint.x;
            mTarget.y = targetPoint.y;
            mTarget.z = targetPoint.z;
            s32 noActionTimer = mNoActionTimer;
            if (noActionTimer < 240) {
                mNoActionTimer = 240;
            }
            SetState(POKEMON_STATE_JUMP_AHEAD);
        }
        mPokemonFlags = mPokemonFlags & ~POKEMON_FLAG_HIDDEN_WAIT;
        if (GetPosition()->y == 0) {
            SpawnTerrainEffect();
            PlayLandingFgm();
        }
    }
}
