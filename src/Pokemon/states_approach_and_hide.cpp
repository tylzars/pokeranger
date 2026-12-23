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

// Runs a Pokemon forced to leave the map; how it goes depends on how it moves.
void Pokemon::UpdateForcedLeaveState(Vec3 *velocity) {
    s32 speed = (gGameData->mTuningValues.mSpeedRate * 1000) >> 12;
    switch (mStep) {
        case 0:
        case 1:
            mViewWarpDisabled = 1;
            // One that cannot fly drops to the ground first.
            if (mFlying == 0) {
                if (GetPosition()->y > 0) {
                    ApplyFall(velocity);
                    break;
                }
            }
            if (mStep != 0) {
                SpawnEffect77();
            }
            switch (mMoveKind) {
                case POKEMON_MOVE_KIND_HIDE_WHILE_MOVING:
                    PlaySpeciesStreamSound();
                    SpawnEffect9b();
                    SetAnimation(POKEMON_ANIM_STAND_WALK);
                    mStep = 20;
                    break;
                case POKEMON_MOVE_KIND_WARP:
                    PlaySpeciesStreamSound();
                    SetAnimation(POKEMON_ANIM_ABILITY);
                    mStep = 20;
                    break;
                case POKEMON_MOVE_KIND_WEAVE_FLY:
                    PlaySpeciesStreamSound();
                    mActionEffectTimer = 1;
                    mStep = 30;
                    break;
                default:
                    const Vec3 &sidePoint = GetViewSidePoint(this, TRUE);
                    mTarget.x = sidePoint.x;
                    mTarget.y = sidePoint.y;
                    mTarget.z = sidePoint.z;
                    if (GetPosition()->x > mTarget.x) {
                        mTarget.x = mTarget.x - 0x20000;
                    } else {
                        mTarget.x = mTarget.x + 0x20000;
                    }
                    mTargetSet = 1;
                    ResetMoveState();
                    SetMoveAnimation();
                    mHeading = GetTargetHeading();
                    FaceHeading();
                    mAnim.mStepsPerCall = 2;
                    if (mStep == 0) {
                        mStep = 10;
                    } else {
                        mStateTimer = 60;
                        mStep = 2;
                    }
                    break;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                mStep = 10;
            }
            break;
        // Head for the side of the view, then rise out of it or vanish.
        case 10:
            AdvanceMove(velocity, speed);
            if (IsNearViewSide(this) != FALSE) {
                PlaySpeciesStreamSound();
                if (DoesVanish() != FALSE) {
                    if (mHidden == 0) {
                        SpawnEffectPairBelow();
                    }
                    mStep = 40;
                } else {
                    mAfterimageSpacing = 4;
                    mStep = 11;
                }
            }
            break;
        case 11:
            velocity->y = velocity->y + 0x800;
            AddHeadingStep(velocity, speed, mHeading);
            if (HasRisenOutOfView(this) != FALSE) {
                mStep = 100;
            }
            break;
        case 20:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mStep = 100;
            }
            break;
        case 30:
            if (mAlpha <= 1) {
                mStep = 100;
            }
            break;
        case 40:
            mCanHide = 1;
            mHidden = 1;
            mStateCounter = 64;
            mStep = 41;
            break;
        case 41:
            mStateCounter = mStateCounter - 1;
            mAlpha = mStateCounter >> 1;
            if (mStateCounter <= 0) {
                mStep = 100;
            }
            break;
        case 100:
            mForcedLeaveFinished = 1;
            mCharacterFlags = mCharacterFlags & ~CHARACTER_FLAG_IN_PLAY;
            SetState(POKEMON_STATE_OUT_OF_PLAY);
            if (mRemoveAfterLeave != 0) {
                RemoveFromPlay();
            }
            break;
    }
}

void Pokemon::UpdateHopState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            mViewWarpDisabled = 1;
            SetMoveAnimation();
            PlaySpeciesStreamSound();
            SpawnEffect77();
            if (ShouldSkipHop() != FALSE) {
                StartForcedLeave();
            } else {
                mVelocityY = GetJumpVelocity();
                mFallAccel = mBaseFallAccel;
                mStep = 1;
            }
            break;
        case 1:
            velocity->y = mVelocityY;
            mVelocityY = mVelocityY + mFallAccel;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                StartForcedLeave();
            }
            break;
    }
}

// Spins on the spot for a short while, then decides again unless it has grown.
void Pokemon::UpdateSpinState(Vec3 *velocity) {
    ApplyFall(velocity);
    switch (mStep) {
        case 0:
            if (mMoveKind != POKEMON_MOVE_KIND_HIDE_WHILE_MOVING) {
                if (mMoveKind == 36) {
                    SetAnimation(POKEMON_ANIM_HOVER);
                } else {
                    SetMoveAnimation();
                }
            }
            mLineHitReaction = 2;
            StopEffects();
            {
                s32 characterId = GetCharacterId();
                if (characterId != SPECIES_ENTEI_ORBIT && characterId != SPECIES_ENTEI_NO_ORBIT) {
                    StopRecordEffect();
                }
            }
            mAnim.mFlags = mAnim.mFlags & ~ANIM_FLAG_PAUSED;
            mStateTimer = 30;
            mStep = 1;
            break;
        case 1: {
            u32 facing = mFacing;
            if ((mStateTimer & 3) == 0) {
                facing = facing + 1;
                if (facing >= 4) {
                    facing = POKEMON_FACING_DOWN_LEFT;
                }
            }
            SetFacing(facing);
            if (mStateTimer == 0) {
                if (mGrown == 0) {
                    mLineHitReaction = 0;
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
        }
    }
}

// Runs a Pokemon leaving the map on its own, in a way that suits how it moves, then hides it.
void Pokemon::UpdateLeaveState(Vec3 *velocity) {
    s32 speed = (gGameData->mTuningValues.mSpeedRate * 1000) >> 12;
    s32 hasArrived;
    switch (mStep) {
        case 0:
            // One that cannot fly drops to the ground first.
            if (mFlying == 0) {
                if (GetPosition()->y > 0) {
                    ApplyFall(velocity);
                    break;
                }
            }
            SetMoveAnimation();
            switch (mMoveKind) {
                case POKEMON_MOVE_KIND_HIDE_WHILE_MOVING:
                    mFgmHandle[0].Play(SE_RUNAWAY);
                    SpawnEffect9b();
                    SetAnimation(POKEMON_ANIM_STAND_WALK);
                    mStep = 20;
                    break;
                case POKEMON_MOVE_KIND_WEAVE_FLY:
                    mFgmHandle[0].Play(SE_RUNAWAY);
                    mActionEffectTimer = 1;
                    mStep = 30;
                    break;
                case POKEMON_MOVE_KIND_WARP:
                    mFgmHandle[0].Play(SE_RUNAWAY);
                    SetAnimation(POKEMON_ANIM_ABILITY);
                    mStep = 20;
                    break;
                // Head for the side of the view; a kind that vanishes fades as it goes.
                default:
                    const Vec3 &sidePoint = GetViewSidePoint(this, TRUE);
                    mTarget.x = sidePoint.x;
                    mTarget.y = sidePoint.y;
                    mTarget.z = sidePoint.z;
                    mTargetSet = 1;
                    mHeading = GetTargetHeading();
                    FaceHeading();
                    if (DoesVanish() != FALSE) {
                        mFgmHandle[0].Play(SE_RUNAWAY);
                        if (mHidden == 0) {
                            SpawnEffectPairBelow();
                        }
                        mCanHide = 1;
                        mHidden = 1;
                        mStateCounter = 64;
                    } else {
                        mAnim.mStepsPerCall = 2;
                    }
                    ResetMoveState();
                    mStep = 10;
                    break;
            }
            break;
        case 10:
            hasArrived = AdvanceMove(velocity, speed);
            if (DoesVanish() != FALSE) {
                mStateCounter = mStateCounter - 1;
                mAlpha = mStateCounter >> 1;
                if (mStateCounter <= 0) {
                    mStep = 100;
                }
            } else if (IsNearViewSide(this) != FALSE) {
                mStep = 11;
            } else if (hasArrived != 0) {
                mStep = 0;
            }
            break;
        case 11:
            hasArrived = AdvanceMove(velocity, speed);
            if (IsNearViewSide(this) != FALSE) {
                mFgmHandle[0].Play(SE_RUNAWAY);
                mAfterimageSpacing = 4;
                mStep = 12;
            } else if (hasArrived != 0) {
                mStep = 0;
            }
            break;
        case 12:
            velocity->y = velocity->y + 0x800;
            AddHeadingStep(velocity, speed, mHeading);
            if (HasRisenOutOfView(this) != FALSE) {
                mStep = 100;
            }
            break;
        case 20:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mStep = 100;
            }
            break;
        case 30:
            if (mAlpha <= 1) {
                mStep = 100;
            }
            break;
        case 100:
            mHidden = 1;
            mDrawFlags = mDrawFlags | BILLBOARD_FLAG_HIDDEN;
            mShadow.mHidden = 1;
            mCharacterFlags = mCharacterFlags & ~CHARACTER_FLAG_IN_PLAY;
            mCanHide = 0;
            mPokemonFlags = mPokemonFlags & ~POKEMON_FLAG_HIDING;
            SetState(POKEMON_STATE_OUT_OF_PLAY);
            break;
    }
}

BOOL Map::IsCaptureActive() {
    return FALSE;
}
