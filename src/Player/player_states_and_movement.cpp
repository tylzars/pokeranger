#pragma thumb off

#include "Player/player_states_and_movement.h"
#include "Player/player_state_entry.h"
#include "Player/player.h"
#include "Math/vector_arithmetic.h"
#include "Player/player_try_enter_state.h"
#include "Player/player_fgm.h"
#include "Math/sin_cos.h"
#include "Player/player_timers_and_step_effects.h"
#include "Character/outline_and_character_defaults.h"
#include "Map/terrain_params_and_gene_lists.h"
#include "Map/map.h"
#include "Map/map_screen_position.h"
#include "Mode/mode_mgr_classes.h"
#include "Sound/sound_mgr.h"
#include "fixed_vector_math_4.h"
#include "Character/control_remove.h"
#include "Player/player_input_and_npc_collision.h"
#include "Player/player_pad.h"
#include "Character/character_destructors.h"
#include "Player/player_vectors_and_hp_gauge.h"
#include "Character/character_mgr.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Player/player_movement.h"
#include "Sprite/character_and_billboard.h"
#include "Save/play_stats_set_add_64.h"
#include "Mission/mission_data_and_triggers.h"
#include "types.h"
#include "Character/turning_and_obj_desc_load.h"
#include "Character/character_move_input.h"
#include "Mission/mission_variables.h"
#include "Save/game_data.h"
#include "Sprite/billboard_animator_direction.h"
#include "Sprite/billboard_animator.h"
#include "Math/vector_length_xz.h"
#include "Math/vector_resize.h"
#include "Map/map_origin_get.h"
#include "Collision/shape_init.h"
#include "Player/player_data.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Player/player_hits_holds_map_change.h"
#include "Graphics/screen_fade.h"
#include "Map/spawn_slot.h"
#include "Graphics/line_scroll_and_shape_overlap.h"
#include "code_020c1504.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/pokemon_data.h"
#include "Character/character_handle_set.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Character/control_set_wait_all_and_moves.h"
#include "Character/control_set_wait.h"
#include "Math/arc_cosine.h"
#include "Character/character_tint_and_velocity.h"


void Player::EnterLaplaceJumpOnState() {
    mState = PLAYER_STATE_LAPLACE_JUMP_ON;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FLY);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    Vec3 position = *GetCharacterHandlePosition(&mRideHandle);
    SetupJumpTo(&position);
}

// Off terrain flag 4 the player is first moved in +x, and Laplace is brought to that spot.
void Player::EnterLaplaceJumpOffState(Vec3 *goal) {
    Vec3 start;
    ReleaseRide();
    mState = PLAYER_STATE_LAPLACE_JUMP_OFF;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FLY);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    if (GetProbeTerrainBitsAt(*this, GetPosition(), 4) != 0) {
        start = *GetPosition();
    } else {
        start = *GetPosition();
        start.x += 0x6000;
        mPos.x = start.x;
        mPos.y = start.y;
        mPos.z = start.z;
    }
    SpawnOrMoveLaplace(mAccessMap, &start);
    SetupJumpTo(goal);
}

void Player::EnterPoseState() {
    mState = PLAYER_STATE_POSE;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_POSE);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    CreatePoseKoBillboard();
}

void Player::EnterHeldPoseState() {
    mState = PLAYER_STATE_HELD_POSE;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_POSE);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    CreatePoseKoBillboard();
}

void Player::EnterArriveWaitState() {
    mState = PLAYER_STATE_ARRIVE_WAIT;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
}

void Player::EnterWalkInState() {
    mState = PLAYER_STATE_WALK_IN;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_WALK);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
}

void Player::EnterState54() {
    mState = 54;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_WALK);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
}

void Player::EnterExitWaitState() {
    mState = PLAYER_STATE_EXIT_WAIT;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
}

void Player::EnterSlideInState() {
    mState = PLAYER_STATE_SLIDE_IN;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_WALK);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
    SetHiddenByState(TRUE);
    SetupRiseOffset();
}

void Player::EnterFadeOutState() {
    mState = PLAYER_STATE_FADE_OUT;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
}

void Player::EnterFadeInState() {
    mState = PLAYER_STATE_FADE_IN;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
    mRiseOffset = 0x2800;
    mColorBlend = 30;
    mAlpha = 0;
}

void Player::EnterSpinInState() {
    mState = PLAYER_STATE_SPIN_IN;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
}

void Player::EnterSpinOutState() {
    mState = PLAYER_STATE_SPIN_OUT;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
}

void EnterExitWalkState(Player *self, Vec3 *goal, s32 riseHeight, s32 startDelay, s32 hideDelay) {
    self->mState = PLAYER_STATE_EXIT_WALK;
    self->mStateFrames = 0;
    self->SetMotion(PLAYER_MOTION_STAND);
    self->ResetStateFields();
    self->mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(self, FALSE);
    self->mTerrainEnabled = TRUE;
    self->mRiseOffset = 0;
    self->mTargetX = goal->x;
    self->mTargetY = goal->y;
    self->mTargetZ = goal->z;
    self->mRiseHeight = riseHeight;
    if (startDelay == 0) {
        startDelay = 1;
    }
    self->mRiseOrEndDelayTimer = startDelay;
    self->mHideOrStartDelay = hideDelay;
}

void EnterDelayedSlideInState(Player *self, s32 startDelay, s32 endDelay) {
    self->mState = PLAYER_STATE_DELAYED_SLIDE_IN;
    self->mStateFrames = 0;
    self->SetMotion(PLAYER_MOTION_WALK);
    self->ResetStateFields();
    self->mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(self, FALSE);
    self->mTerrainEnabled = TRUE;
    self->mRiseOffset = 0x4000;
    if (startDelay == 0) {
        startDelay = 1;
    }
    self->mHideOrStartDelay = startDelay;
    self->mRiseOrEndDelayTimer = endDelay;
}

void Player::EnterAutoRunState() {
    mState = PLAYER_STATE_AUTO_RUN;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_RUN);
    ResetStateFields();
    mHitAreaEnabled = TRUE;
    mTerrainEnabled = TRUE;
}

void Player::EnterState11() {
    mState = 11;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FALL);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
}

void Player::EnterStandHoldState() {
    mState = PLAYER_STATE_STAND_HOLD;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = FALSE;
}

void Player::EnterCatchHoldState() {
    mState = PLAYER_STATE_CATCH_HOLD;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_CATCH);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = FALSE;
    SetCharacterHeading(this, -0x25b3);
}

void Player::EnterDropWaitState() {
    mState = PLAYER_STATE_DROP_WAIT;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = FALSE;
    SetCharacterHeading(this, RADIANS_HALF_TURN);
}

void Player::EnterDropFallState() {
    mState = PLAYER_STATE_DROP_FALL;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FLY);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = FALSE;
    mVerticalVelocity = 0;
    SetCharacterHeading(this, RADIANS_HALF_TURN);
}

void Player::EnterDropLandState(s32 waitFrames) {
    mState = PLAYER_STATE_DROP_LAND;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_LANDING);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
    mTerrainEnabled = TRUE;
    mLandingFrameCount = waitFrames;
    SetCharacterHeading(this, RADIANS_HALF_TURN);
}

void Player::EnterFallHideState() {
    mState = PLAYER_STATE_FALL_HIDE;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FALL);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
}

void Player::EnterLaunchState(Vec3 *goal) {
    Vec3 offset;
    mState = PLAYER_STATE_LAUNCH;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_DAMAGE);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
    SetHiddenByState(FALSE);
    offset = *goal;
    SubtractVecCopy(&offset, *GetPosition());
    if (VEC_Mag(&offset) > 0) {
        SetCharacterHeading(this, FX_Atan2(offset.x, offset.z));
    }
}

void Player::EnterSleepState() {
    mState = PLAYER_STATE_SLEEP;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_SLEEP);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    SetCharacterTurnEnabled(this, FALSE);
}

void Player::EnterStandFaceDownState() {
    mState = PLAYER_STATE_STAND_FACE_DOWN;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    SetCharacterTurnEnabled(this, FALSE);
    SetCharacterHeading(this, RADIANS_HALF_TURN);
}

void Player::EnterRideSpinState() {
    mState = PLAYER_STATE_RIDE_SPIN;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_STAND);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = TRUE;
    SetCharacterTurnEnabled(this, FALSE);
    mInvincibleTimer = 120;
    mInvincible = TRUE;
}

void Player::EnterHoverState() {
    mState = PLAYER_STATE_HOVER;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_HOVER);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
    mUnk_6ec = 0;
    mUnk_6e8 = 0x2000;
    mStatusValues.mStatusFlags = mStatusValues.mStatusFlags | PLAYER_STATUS_FLAG_HOVERING;
}

s32 Player::EnterCharacterJumpState() {
    mState = PLAYER_STATE_CHARACTER_JUMP;
    mStateFrames = 0;
    SetMotion(PLAYER_MOTION_FALL);
    ResetStateFields();
    mHitAreaEnabled = FALSE;
    mTerrainEnabled = FALSE;
    SetCharacterTurnEnabled(this, FALSE);
}

// Puts the player into the asked-for state with its setup; FALSE for a state not handled here.
s32 Player::TryEnterState(s32 state) {
    BOOL accepted = FALSE;
    switch (state) {
        case PLAYER_STATE_REST:
            EnterRestState();
            accepted = TRUE;
            break;
        case PLAYER_STATE_SECOND_POSE:
            EnterSecondPoseState();
            accepted = TRUE;
            break;
        case PLAYER_STATE_JUMP_DOWN:
        case 42: {
            // Keep the player where it is and make that spot the landing point.
            Vec3 position = *GetPosition();
            SetupJumpDown();
            if (state == PLAYER_STATE_JUMP_DOWN) {
                EnterJumpDownState();
            } else if (state == 42) {
                EnterState42();
            }
            mPos.x = position.x;
            mPos.y = position.y;
            mPos.z = position.z;
            position.y = 0;
            mLandingPos.x = position.x;
            mLandingPos.y = position.y;
            mLandingPos.z = position.z;
            accepted = TRUE;
            break;
        }
        case 43:
        case 44:
        case PLAYER_STATE_FALL: {
            Vec3 position = *GetPosition();
            SetupFall();
            SetCharacterHeading(this, RADIANS_HALF_TURN);
            if (state == 43) {
                EnterState43();
            } else if (state == 44) {
                EnterState44();
            } else if (state == PLAYER_STATE_FALL) {
                EnterFallState();
            }
            mPos.x = position.x;
            mPos.y = position.y;
            mPos.z = position.z;
            position.y = 0;
            mLandingPos.x = position.x;
            mLandingPos.y = position.y;
            mLandingPos.z = position.z;
            accepted = TRUE;
            break;
        }
        case PLAYER_STATE_DAMAGE: {
            // The next four states start with a knockback; only the last ignores the player's settings.
            Vec3 push;
            push = GetFacingVector(GetHeading());
            ScaleVec(&push, -((mPlayerParams->mKnockbackSpeed << 12) / 100));
            push.y = (mPlayerParams->mKnockbackRiseSpeed << 9) / 60;
            EnterDamageState(&push, (mPlayerParams->mKnockbackGravity << 9) / 3600);
            mUpdateHoldTimer = 0;
            accepted = TRUE;
            break;
        }
        case 49: {
            Vec3 push;
            push = GetFacingVector(GetHeading());
            ScaleVec(&push, -((mPlayerParams->mState49PushSpeed << 12) / 100));
            push.y = (mPlayerParams->mState49RiseSpeed << 9) / 60;
            EnterState49(&push);
            mUpdateHoldTimer = 0;
            accepted = TRUE;
            break;
        }
        case 48: {
            Vec3 push;
            push = GetFacingVector(GetHeading());
            ScaleVec(&push, -((mPlayerParams->mState48PushSpeed << 12) / 100));
            push.y = (mPlayerParams->mState48RiseSpeed << 9) / 60;
            EnterState48(&push);
            mUpdateHoldTimer = 0;
            accepted = TRUE;
            break;
        }
        case PLAYER_STATE_PUSH_BACK: {
            Vec3 push;
            push = GetFacingVector(GetHeading());
            ScaleVec(&push, -409);
            push.y = 0x300;
            EnterPushBackState(&push);
            mUpdateHoldTimer = 0;
            accepted = TRUE;
            break;
        }
        case PLAYER_STATE_ARRIVE_WAIT:
            EnterArriveWaitState();
            accepted = TRUE;
            break;
        case PLAYER_STATE_WALK_IN:
            EnterWalkInState();
            accepted = TRUE;
            break;
        case 54:
            EnterState54();
            accepted = TRUE;
            break;
        case PLAYER_STATE_SLIDE_IN:
            EnterSlideInState();
            accepted = TRUE;
            break;
        case PLAYER_STATE_FADE_OUT:
            EnterFadeOutState();
            accepted = TRUE;
            break;
        case PLAYER_STATE_FADE_IN:
            EnterFadeInState();
            accepted = TRUE;
            break;
        case PLAYER_STATE_SPIN_IN:
            EnterSpinInState();
            accepted = TRUE;
            break;
        case PLAYER_STATE_DELAYED_SLIDE_IN:
            EnterDelayedSlideInState(this, 0, 0);
            accepted = TRUE;
            break;
        case PLAYER_STATE_EXIT_WALK:
            EnterExitWalkState(this, GetPosition(), 0, 0, 0);
            accepted = TRUE;
            break;
        case PLAYER_STATE_SPIN_OUT:
            EnterSpinOutState();
            accepted = TRUE;
            break;
        case PLAYER_STATE_EXIT_WAIT:
            if (mState != PLAYER_STATE_CATCH_HOLD) {
                EnterExitWaitState();
            }
            accepted = TRUE;
            break;
        case PLAYER_STATE_POSE:
            EnterPoseState();
            accepted = TRUE;
            break;
        case PLAYER_STATE_HELD_POSE:
            EnterHeldPoseState();
            accepted = TRUE;
            break;
        case PLAYER_STATE_STAND_FACE_DOWN:
            EnterStandFaceDownState();
            accepted = TRUE;
            break;
        case PLAYER_STATE_RIDE_SPIN:
            EnterRideSpinState();
            accepted = TRUE;
            break;
        case PLAYER_STATE_HOVER:
            EnterHoverState();
            accepted = TRUE;
            break;
    }
    return accepted;
}

inline void SubtractStoredLookAt(Vec3 *vector, Player *character) {
    Vec3 lookAt;
    lookAt.x = character->mCameraLookAtX;
    lookAt.y = character->mCameraLookAtY;
    lookAt.z = character->mCameraLookAtZ;
    SubtractFromVec(vector, lookAt);
}

void Player::UpdateNoHitTimers() {
    if (mInvincibleTimer != 0) {
        mInvincible = TRUE;
        if (mInvincibleTimerPaused == 0) {
            mInvincibleTimer = mInvincibleTimer - 1;
        }
    } else {
        mInvincible = FALSE;
    }
    if (mNoHitTimer != 0) {
        mNoHitTimer = mNoHitTimer - 1;
    }
}

void Player::ClearToonShaded() {
    mToonShaded = 0;
}

// Counts down the hold timer; the rest of the character's update is skipped while it runs.
void Player::UpdateHoldTimer() {
    if (mUpdateHoldTimer != 0) {
        mUpdateHeld = TRUE;
        mUpdateHoldTimer = mUpdateHoldTimer - 1;
    } else {
        mUpdateHeld = FALSE;
    }
}

// Spawns the two step effects of the terrain, thrown back from the heading.
void SpawnStepEffects(Map *map, Vec3 *position, s32 heading) {
    TerrainStepEffects effects = GetMapTerrainStepEffects(map, GetMapTerrainAt(position));
    if (effects.mFirstEffectId != 0 || effects.mSecondEffectId != 0) {
        Vec3 start = *position;
        Vec3 velocity;
        Vec3 forward = GetFacingVector(heading);
        velocity = forward;
        EffectHandle first;
        EffectHandle second;
        ScaleVec(&velocity, -256);
        if (effects.mFirstEffectId != 0) {
            SetEffectHandle(&first, SpawnEffect(&map->mEffectMgr, effects.mFirstEffectId, 0, &start, &velocity, 0,
                                                0xffff, 0, 0, 6));
        }
        if (effects.mSecondEffectId != 0) {
            SetEffectHandle(&second, SpawnEffect(&map->mEffectMgr, effects.mSecondEffectId, 0, &start, &velocity, 0,
                                                 0xffff, 0, 0, 6));
        }
    }
}

void NopSpawnLandingEffects(Map *map, Vec3 *position) {}

// Spawns the surface effect of the terrain under a character.
void SpawnSurfaceEffect(EffectHandle *handle, Player *character, s32 height, BOOL isRiding) {
    Map *map = character->mAccessMap;
    Vec3 offset;
    SetVec(&offset, 0, height << 9, 1);
    SetEffectHandle(handle, SpawnEffect(&map->mEffectMgr, GetMapSurfaceEffectId(map, isRiding), character, 0, 0,
                                        &offset, 0xffff, 0, 0, 6));
}

// Heading of the camera movement since the stored look-at position; FALSE when there is none.
BOOL Player::TryGetCameraMoveHeading(s32 *heading) {
    if (mCameraLookAtSet != 0) {
        Vec3 movement;
        const Vec3 &lookAt = GetCameraLookAtInMap(gModeMgr->GetCamera(mPartyIndex), mAccessMap);
        movement = lookAt;
        SubtractStoredLookAt(&movement, this);
        if (GetVecLengthXZ(&movement) > 0) {
            movement.y = 0;
            NormalizeVec(&movement);
            *heading = FX_Atan2(-movement.x, -movement.z);
            return TRUE;
        }
    }
    return FALSE;
}

void Player::NopPlayerRide() {}

// TRUE near the screen edge or outside it, else whether the last move hit a wall.
BOOL Player::IsAtScreenEdgeOrHit() {
    ScreenPoint screenPos = GetMapScreenPosition(&mAccessMap, GetPosition());
    if (screenPos.mX < 8 || screenPos.mY < 8 || screenPos.mX > 248 || screenPos.mY > 184) {
        return TRUE;
    }
    return mHit;
}

BOOL Player::IsBusy() {
    s32 state = mState;
    if (state == PLAYER_STATE_ARRIVE_WAIT || state == PLAYER_STATE_WALK_IN || state == 0x2c || state == 0x2a ||
        state == PLAYER_STATE_SLIDE_IN || state == PLAYER_STATE_FADE_IN || state == PLAYER_STATE_SPIN_OUT ||
        state == PLAYER_STATE_DELAYED_SLIDE_IN || (u32) (state - PLAYER_STATE_CATCH_HOLD) <= 3) {
        return TRUE;
    }
    return FALSE;
}

void Player::ClearVelocity() {
    mVelocity.z = 0;
    mVelocity.y = mVelocity.z;
    mVelocity.x = mVelocity.y;
}

s32 Player::GetStepFgm(s32 terrain) {
    s32 fgm = GetTerrainStepFgm(&mAccessMap, terrain);
    switch (mRideKind) {
        case PLAYER_RIDE_KIND_DODO:
        case PLAYER_RIDE_KIND_DODORIO:
            if (fgm != SE_GLASS04) {
                fgm = SE_DOHDOH_STEP;
            }
    }
    return fgm;
}

BOOL Player::IsControlDone() {
    if (mState == PLAYER_STATE_POSE) {
        return FALSE;
    }
    if (mState == PLAYER_STATE_HELD_POSE) {
        return FALSE;
    }
    return Character::IsControlDone();
}

void Player::StopCondition4Timer() {
    mStatusValues.mCondition4Timer = 0;
    SetCondition4Effect(this, FALSE);
}

void Player::StopSlowTimer() {
    mStatusValues.mSlowTimer = 0;
    SetCondition8Effect(this, FALSE);
}

void Player::UpdateStatusTimers() {
    if (mStatusValues.mCondition4Timer != 0) {
        mStatusValues.mCondition4Timer = mStatusValues.mCondition4Timer - 1;
        if (mStatusValues.mCondition4Timer == 0) {
            StopCondition4Timer();
        } else if (mInputRotationTimer != 0) {
            mInputRotationTimer = mInputRotationTimer - 1;
        } else {
            SetRandomInputRotation();
        }
    }
    if (mStatusValues.mSlowTimer != 0) {
        mStatusValues.mSlowTimer = mStatusValues.mSlowTimer - 1;
        if (mStatusValues.mSlowTimer == 0) {
            StopSlowTimer();
        }
    }
}

BOOL HSN::FgmHandle::IsNotPlayingNumber(s32 number) {
    return IsPlayingNumber(number) == FALSE;
}

enum SoundVolumeScale { SOUND_VOLUME_SCALE = 10000 };

static inline BOOL PassesFrame(s32 prevFrame, s32 frame, s32 playRate, s32 mark) {
    BOOL passed;
    if (playRate == 0) {
        passed = FALSE;
    } else if (playRate > 0) {
        if (prevFrame <= frame) {
            passed = prevFrame < mark && frame + playRate > mark;
        } else {
            passed = FALSE;
        }
    } else {
        if (prevFrame >= frame) {
            passed = prevFrame > mark && frame + playRate < mark;
        } else {
            passed = FALSE;
        }
    }
    return passed;
}

// Sets the player's sound volume by distance from the screen centre and plays step and loop sounds.
void Player::UpdateSounds() {
    ScreenPoint screenPos = GetMapScreenPosition(&mAccessMap, GetPosition());
    s32 dist = screenPos.mX - 128;
    if (dist < 0) {
        dist = -dist;
    }
    s32 distY = screenPos.mY - 96;
    if (distY < 0) {
        distY = -distY;
    }
    if (dist <= distY) {
        dist = distY;
    }
    s32 volume;
    // Full volume near the centre, fading to silent farther out.
    if (dist < 80) {
        volume = 127;
    } else if (dist > 200) {
        volume = 0;
    } else {
        SoundVolumeScale scale = SOUND_VOLUME_SCALE;
        volume = (dist - 200) * 127 * scale / -1200000;
    }
    s32 angle;
    s32 i;
    for (i = 0; i < 2; i++) {
        mFgmHandles[i].SetVolume(volume);
    }
    if (volume == 0) {
        return;
    }
    if ((mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0) {
        return;
    }
    if (mKind != 1) {
        if (mKind != 2) {
            return;
        }
        if (mControl == NULL) {
            return;
        }
    }
    if (mTerrainEnabled == 0) {
        return;
    }
    s32 ground = GetProbeTerrainAt(*this, GetPosition());
    if (mRideKind == PLAYER_RIDE_KIND_NONE || mRideAnimator.mBillboard == 0) {
        s32 soundId;
        BOOL playStep;
        soundId = playStep = 0;
        if (mState != PLAYER_STATE_EXIT_WAIT) {
            // Steps sound when the animation passes set frames, which differ per motion.
            s32 prevFrame = mAnimator.mPrevFrameIndex << 12;
            s32 frame = mAnimator.mFrameIndex << 12;
            s32 motion = mMotion;
            s32 playRate = mAnimator.mPlayRate;
            if (motion == PLAYER_MOTION_WALK) {
                if (PassesFrame(prevFrame, frame, playRate, 0x9000) != FALSE ||
                    PassesFrame(prevFrame, frame, playRate, 0x1d000) != FALSE) {
                    playStep = TRUE;
                }
            } else if (motion == PLAYER_MOTION_RUN) {
                if (PassesFrame(prevFrame, frame, playRate, 0xc000) != FALSE ||
                    PassesFrame(prevFrame, frame, playRate, 0x20000) != FALSE) {
                    playStep = TRUE;
                }
            } else if (motion == PLAYER_MOTION_RIDE_WALK) {
                switch (*(s32 *) &mRideKind) {
                    case PLAYER_RIDE_KIND_DODO:
                    case PLAYER_RIDE_KIND_DODORIO:
                        if (PassesFrame(prevFrame, frame, playRate, 0xa000) != FALSE ||
                            PassesFrame(prevFrame, frame, playRate, 0x18000) != FALSE) {
                            playStep = TRUE;
                            soundId = GetStepFgm(ground);
                        }
                }
            } else if (motion == PLAYER_MOTION_LADDER) {
                if (PassesFrame(prevFrame, frame, playRate, 0x8000) != FALSE ||
                    PassesFrame(prevFrame, frame, playRate, 0x19000) != FALSE) {
                    soundId = GetLadderStepFgm(ground);
                    if (soundId != 0) {
                        playStep = TRUE;
                    }
                }
            }
        }
        if (playStep != 0) {
            if (soundId == 0) {
                soundId = GetStepFgm(ground);
            }
            if (soundId != 0) {
                mFgmHandles[0].Play(soundId);
            }
        }
    }
    MapFgmHandle *stateFgmHandle = &mFgmHandles[1];
    // A second channel holds the sound that goes with the current state.
    if (mState == PLAYER_STATE_AUTO_RUN) {
        if (stateFgmHandle->IsNotPlayingNumber(SE_SKATE) != FALSE) {
            stateFgmHandle->Stop(0);
            stateFgmHandle->Play(SE_SKATE);
            mStateFgmId = SE_SKATE;
        }
    } else if ((u32) (mState - PLAYER_STATE_TURN) <= 3) {
        // While moving on some terrain, a sound plays only when the movement is against the facing direction.
        if ((ground & 0x3800) != 0) {
            Vec3 facing;
            Vec3 move;
            angle = GetHeading();
            facing = GetFacingVector(angle);
            move = mVelocity;
            if (GetVecLengthXZ(&move) > 0) {
                move.y = 0;
                NormalizeVec(&move);
                if (VEC_DotProduct(&facing, &move) < 0) {
                    if (stateFgmHandle->IsNotPlayingNumber(SE_SLIPTURN) != FALSE) {
                        stateFgmHandle->Stop(0);
                        stateFgmHandle->Play(SE_SLIPTURN);
                        mStateFgmId = SE_SLIPTURN;
                    }
                } else if (stateFgmHandle->IsPlaying() != FALSE) {
                    stateFgmHandle->Stop(0);
                    mStateFgmId = 0;
                }
            }
        }
    } else if (stateFgmHandle->IsPlaying() != FALSE) {
        stateFgmHandle->Stop(0);
        mStateFgmId = 0;
    }
    // This kind of ride has its own looping sound, plus another sound every five seconds.
    if (mRideKind == PLAYER_RIDE_KIND_SUBMARINE) {
        MapFgmHandle *loopSound = &mFgmHandles[1];
        if (mStateFgmId == 0) {
            mStateFgmId = SE_SUBMARINE;
            loopSound->Play(mStateFgmId);
            mRideFgmFrames = 0;
        } else if (loopSound->IsPlayingNumber(mStateFgmId) == FALSE) {
            loopSound->Play(mStateFgmId);
            mRideFgmFrames = 0;
        }
        if (mRideFgmFrames++ == 300) {
            mFgmHandles[0].Play(SE_SONAR);
            mRideFgmFrames = 0;
        }
    }
}

// Picks what an NPC can hit; its collision is on only while it is nearly still and in no party.
void Player::UpdateNpcCollision() {
    u8 wasEnabled;
    s32 enable;
    s32 unused;
    Vec3 movement;
    if (mKind == 2) {
        if (mCharacterFlags & 0x80000) {
            mTargetMask = 1;
        } else {
            mTargetMask = 32;
        }
        if (mFlags & COLLISION_FLAG_ENABLED) {
            wasEnabled = 1;
        } else {
            wasEnabled = 0;
        }
        if (mCharacterFlags & CHARACTER_FLAG_NO_NPC_COLLISION) {
            enable = 0;
        } else if (GetMemberIndex() != 255) {
            enable = 0;
        } else {
            Vec3 *lastPosition = &mPrevPos;
            movement = *lastPosition;
            SubtractVecCopy(&movement, *GetPosition());
            enable = GetVecLengthXZ(&movement) < 512;
        }
        if (enable != 0) {
            if (wasEnabled == 0 && mControl == NULL) {
                mFlags = mFlags | COLLISION_FLAG_ENABLED;
            }
        } else if (wasEnabled != 0) {
            mFlags = mFlags & ~COLLISION_FLAG_ENABLED;
        }
    }
}

s32 PlayerPad::GetMoveX() {
    return mMoveX;
}

s32 PlayerPad::GetMoveY() {
    return mMoveY;
}

// Sets the move input: the leader reads the pad and the other party members steer to follow.
void Player::UpdateMoveInput() {
    s32 x;
    s32 y;
    if (mRideKind == PLAYER_RIDE_KIND_SUBMARINE) {
        SetCharacterTurnEnabled(this, FALSE);
    }
    if (mKind == 1) {
        s32 memberIndex = GetMemberIndex();
        if (memberIndex == 0) {
            if (mRideKind == PLAYER_RIDE_KIND_SUBMARINE) {
                y = 0;
                x = 0;
            } else {
                mPlayerPad.UpdateControl(this);
                x = mPlayerPad.GetMoveX();
                y = mPlayerPad.GetMoveY();
            }
            // While this timer runs the two axes are swapped or flipped by the chosen rotation.
            if (mStatusValues.mCondition4Timer != 0) {
                if (mInputRotation == 0) {
                    x = mPlayerPad.GetMoveY();
                    y = -mPlayerPad.GetMoveX();
                } else if (mInputRotation == 1) {
                    x = -mPlayerPad.GetMoveX();
                    y = -mPlayerPad.GetMoveY();
                } else if (mInputRotation == 2) {
                    x = -mPlayerPad.GetMoveY();
                    y = mPlayerPad.GetMoveX();
                }
            }
            mMoveInputX = x;
            mMoveInputY = y;
        } else if (memberIndex == -1) {
            mMoveInputX = 0;
            mMoveInputY = 0;
        } else {
            SteerToFollowPosition(&mPlayerPad, this, mPartyIndex, memberIndex);
            mMoveInputX = mPlayerPad.GetMoveX();
            mMoveInputY = mPlayerPad.GetMoveY();
        }
    } else if (mKind == 2 && mPartyIndex != -1) {
        s32 memberIndex = GetMemberIndex();
        if (memberIndex == 0) {
            mMoveInputX = 0;
            mMoveInputY = 0;
        } else if (memberIndex == -1) {
            mMoveInputX = 0;
            mMoveInputY = 0;
        } else {
            SteerToFollowPosition(&mPlayerPad, this, mPartyIndex, memberIndex);
            mMoveInputX = mPlayerPad.GetMoveX();
            mMoveInputY = mPlayerPad.GetMoveY();
        }
    } else {
        mPlayerPad.mUnk_28 = 1;
        mMoveInputX = 0;
        mMoveInputY = 0;
    }
}

// An NPC in the party that stays blocked for over 60 frames passes walls until the spot is free.
void UpdateNpcWallPass(Player *npc) {
    Vec3 movement;
    if (npc->GetMemberIndex() != 255 && npc->mKind == 2) {
        if (npc->mPassingWalls == 0) {
            u8 blocked = npc->mHit;
            movement = *npc->GetPosition();
            Vec3 *lastPosition = &npc->mPrevPos;
            SubtractVecCopy(&movement, *lastPosition);
            if (GetVecLengthXZ(&movement) > 1024) {
                blocked = 0;
            }
            if (blocked != 0) {
                if (npc->mWallPassTimer != 0) {
                    npc->mBlockedFrames = npc->mBlockedFrames + 1;
                }
                npc->mWallPassTimer = 5;
                if (npc->mBlockedFrames > 60) {
                    npc->mPassingWalls = TRUE;
                    npc->mWallPassTimer = 10;
                }
            } else if (npc->mWallPassTimer != 0) {
                npc->mWallPassTimer = npc->mWallPassTimer - 1;
                if (npc->mWallPassTimer == 0) {
                    npc->mBlockedFrames = 0;
                }
            }
        } else {
            if (npc->mWallPassTimer != 0) {
                npc->mWallPassTimer = npc->mWallPassTimer - 1;
            }
            if (npc->mWallPassTimer == 0) {
                if (IsProbeAreaFree(*npc, npc->GetPosition()) != FALSE) {
                    npc->mPassingWalls = FALSE;
                    npc->mBlockedFrames = 0;
                    npc->mWallPassTimer = 0;
                } else {
                    npc->mWallPassTimer = 10;
                }
            }
        }
    }
}

void ModeBase::SetHpGaugeEnabled(BOOL enabled) {}

void ModeMgr::SetHpGaugeEnabled(BOOL enabled) {
    if (mCurrentMode != NULL) {
        mCurrentMode->SetHpGaugeEnabled(enabled);
    }
}

void CopyPlayerVelocity(Vec3 *dest, Vec3 *source) {
    *dest = *source;
}

s32 GetPlayerVecDotProduct(Vec3 *left, Vec3 *right) {
    return VEC_DotProduct(left, right);
}

void CopyPlayerMoveVec(Vec3 *dest, Vec3 *source) {
    *dest = *source;
}

void SetScaledPlayerVec(Vec3 *dest, Vec3 *source, s32 scale) {
    *dest = *ScaleVec(source, scale);
}

// dest = from - amount; from is changed as well.
void SetPlayerVecDifference(Vec3 *dest, Vec3 *from, Vec3 *amount) {
    *dest = *SubtractFromVec(from, *amount);
}

s32 GetPlayerVecLength(Vec3 *vector) {
    return VEC_Mag(vector);
}

#include "Player/player.h"
#include "code_020c1734.h"
#include "fixed_vector_math_4.h"
#include "code_020c1b28.h"
#include "Character/control_remove.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Map/map.h"
#include "Script/script_commands.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Character/character_tint_and_velocity.h"
#include "types.h"
#include "Map/terrain_params_and_gene_lists.h"
#include "Mode/mode_mgr_classes.h"
#include "Math/sin_cos.h"

// Input length that separates no movement from movement.
#define PLAYER_INPUT_MIN_LENGTH 0x2aa

struct PlayerVec3 : public Vec3 {
    PlayerVec3(const Vec3 &source) {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

// Adds acceleration along the direction, brakes backward and sideways motion, and returns the new velocity.
static inline Vec3 ComputeSteeredVelocity(Player *character, Vec3 *direction, const s32 &accel, const s32 &decel,
                                          s32 accelScale, s32 decelScale) {
    Vec3 velocity;
    Vec3 forward;
    Vec3 sideways;
    Vec3 axis;
    Vec3 velocityCopy;
    Vec3 along;
    Vec3 axisAgain;
    s32 addition = MUL_FIXED12_ROUNDED(accel, accelScale);
    s32 brake = (decel * decelScale) >> 12;
    if (brake <= 0) {
        if (decel <= 0 || decelScale <= 0) {
            brake = 0;
        } else {
            brake = 1;
        }
    }
    CopyPlayerVelocity(&velocity, &character->mVelocity);
    s32 alongSpeed = GetPlayerVecDotProduct(&velocity, direction);
    CopyPlayerMoveVec(&axis, direction);
    SetScaledPlayerVec(&forward, &axis, alongSpeed);
    CopyPlayerMoveVec(&velocityCopy, &velocity);
    SetPlayerVecDifference(&sideways, &velocityCopy, &forward);
    if (alongSpeed < 0) {
        if (alongSpeed < -brake) {
            alongSpeed = alongSpeed + brake;
        } else {
            alongSpeed = 0;
        }
    }
    alongSpeed = alongSpeed + addition;
    CopyPlayerMoveVec(&axisAgain, direction);
    SetScaledPlayerVec(&along, &axisAgain, alongSpeed);
    CopyVec(&forward, &along);
    s32 sideSpeed = GetPlayerVecLength(&sideways);
    if (sideSpeed > brake) {
        sideSpeed -= brake;
        ResizeVec(&sideways, sideSpeed);
    } else if (sideSpeed >= -brake) {
        sideways.x = sideways.y = sideways.z = 0;
    } else {
        sideSpeed += brake;
        ResizeVec(&sideways, sideSpeed);
    }
    AddToVec(&forward, sideways);
    s32 speed = GetPlayerVecLength(&forward);
    if (speed <= 0) {
        velocity.x = velocity.y = velocity.z = 0;
    } else {
        Vec3 *result = ResizeVec(&forward, speed);
        CopyVec(&velocity, result);
    }
    return velocity;
}

static inline void CopyPlayerVecValue(Vec3 *dest, const PlayerVec3 &source) {
    CopyVec(dest, &source);
}

static inline void SubtractPlayerVecValue(Vec3 *vector, const PlayerVec3 &amount) {
    SubtractFromVec(vector, amount);
}

static inline Vec3 *ScalePlayerVecValue(const PlayerVec3 &vector, s32 scale) {
    return ScaleVec((Vec3 *) &vector, scale);
}

static inline Vec3 GetTidePointOrSame(Map *map, const Vec3 &position) {
    MapSpecial *special = map->mSpecial;
    return special == NULL ? position : special->GetTidePoint(&position);
}

// Runs once a frame: carries out the current state, then updates speed, sounds and the follow trail.
void Player::UpdateCurrentState() {
    s32 rideRate;
    s32 value;
    Vec3 input;
    s32 inputLength;
    s32 heading;
    s32 playRate;
    s32 decelOrSpeed;
    if (mKind == 1) {
        NopPlayerUpdate();
    }
    if (mControl != NULL) {
        mPlayerPad.mHeldInputIgnored = 1;
    }
    if (mControl != NULL && mKind == 1) {
        gModeMgr->SetHpGaugeEnabled(FALSE);
    }
    if (ShouldSkipUpdate(this) != FALSE) {
        return;
    }
    UpdateCharacterTintAndEffects(this);
    mUpdateFrames = mUpdateFrames + 1;
    UpdateNpcCollision();
    UpdateNoHitTimers();
    ClearToonShaded();
    UpdateHoldTimer();
    if (mUpdateHeld != 0) {
        return;
    }
    UpdateOccasionalMotion();
    mCollisionPush.z = 0;
    mCollisionPush.y = mCollisionPush.z;
    mCollisionPush.x = mCollisionPush.y;
    GetHeading();
    mCollisionBits = GetProbeNonFlowCollisionAt(*this, GetPosition());
    Character::UpdateVelocity();
    // Turn the move input into a flat direction, ignoring input that is too small.
    s32 moveX = GetCharacterMoveX(this);
    SetVec(&input, moveX, 0, -GetCharacterMoveY(this));
    inputLength = GetVecLengthXZ(&input);
    Vec3 direction;
    direction.x = direction.y = direction.z = 0;
    if (inputLength < PLAYER_INPUT_MIN_LENGTH) {
        direction.x = direction.y = direction.z = 0;
    } else {
        CopyVec(&direction, &input);
        NormalizeVecXZ(&direction);
    }
    if (mKind == 1) {
        mKindBits = 1;
    } else if (mKind == 2 && mPartyIndex != -1) {
        mKindBits = 4;
    } else {
        mKindBits = 2;
    }
    // One kind of ride steers by the camera when the camera gives a heading, and by the input otherwise.
    if (mRideKind == PLAYER_RIDE_KIND_SUBMARINE) {
        s32 moveHeading;
        if (TryGetCameraMoveHeading(&moveHeading) == FALSE) {
            moveHeading = GetMoveInputHeading();
        }
        TurnCharacterTowardHeading(this, moveHeading);
    }
    heading = mCharacterHeading;
    SetCharacterHeading(this, heading);
    if (mRideKind != PLAYER_RIDE_KIND_NONE && mRideAnimator.mBillboard != 0) {
        SetRideHeading(heading);
    }
    if (mControl != NULL && inputLength < PLAYER_INPUT_MIN_LENGTH) {
        ClearVelocity();
    }
    // Face the input direction at once, then restore the normal turn rate.
    if ((mCharacterFlags & CHARACTER_FLAG_ANIM_UPDATES) == 0 && inputLength > PLAYER_INPUT_MIN_LENGTH) {
        mTurnPerFrame = RADIANS_FULL_TURN;
        TurnCharacterTowardHeading(this, GetMoveInputHeading());
        mTurnPerFrame = mBaseTurnPerFrame;
    }
    playRate = 0x1000;
    rideRate = playRate;
    if (mRideKind == PLAYER_RIDE_KIND_NONE || mRideAnimator.mBillboard == 0) {
        // Try the ways of jumping, falling, climbing and sliding in turn; only the first that starts counts.
        if (TryStartJump() == FALSE && TryJumpDown() == FALSE && TryStartFall() == FALSE && TryUseLadder() == FALSE) {
            TryEnterAutoRunState();
        }
    }
    mSpawnedOnLadder = FALSE;
    s32 terrain = GetProbeTerrainAt(*this, GetPosition());
    s32 accelScale = GetTerrainAccelScale(&mAccessMap, terrain);
    decelOrSpeed = GetTerrainDecelScale(&mAccessMap, terrain);
    s32 prevState = mState;
    switch (prevState) {
        // Held still.
        case 0:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            break;
        // Standing: slow to a stop, then get on the ride, fall asleep or set off.
        case PLAYER_STATE_REST:
        case PLAYER_STATE_SECOND_POSE:
            SetCharacterTurnEnabled(this, TRUE);
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            value = VEC_Mag(&mVelocity);
            if (value > 0) {
                // Braking that rounds to nothing still takes off the smallest step.
                s32 decelAmount = (mWalkDecel * decelOrSpeed) >> 12;
                if (decelAmount <= 0) {
                    if (mWalkDecel <= 0 || decelOrSpeed <= 0) {
                        decelAmount = 0;
                    } else {
                        decelAmount = 1;
                    }
                }
                value = value - decelAmount;
                if (value < 0) {
                    value = 0;
                }
                ResizeVec(&mVelocity, value);
            }
            if (mRideKind != PLAYER_RIDE_KIND_NONE) {
                EnterRideStandState();
            } else if (mStatusValues.mSleepStatus != 0) {
                EnterSleepState();
            } else if (inputLength > PLAYER_INPUT_MIN_LENGTH) {
                EnterTurnState();
            }
            break;
        // Setting off: walking starts once the character has turned to face the input.
        case PLAYER_STATE_TURN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            value = VEC_Mag(&mVelocity);
            if (value > 0) {
                s32 decelAmount = (mWalkDecel * decelOrSpeed) >> 12;
                if (decelAmount <= 0) {
                    if (mWalkDecel <= 0 || decelOrSpeed <= 0) {
                        decelAmount = 0;
                    } else {
                        decelAmount = 1;
                    }
                }
                value = value - decelAmount;
                if (value < 0) {
                    value = 0;
                }
                ResizeVec(&mVelocity, value);
            }
            if (mRideKind != PLAYER_RIDE_KIND_NONE) {
                EnterRideStandState();
            } else if (mStatusValues.mSleepStatus != 0) {
                EnterSleepState();
            } else if (inputLength <= PLAYER_INPUT_MIN_LENGTH) {
                EnterRestState();
            } else {
                value = GetHeading();
                if (value == GetMoveInputHeading()) {
                    EnterWalkState();
                }
            }
            break;
        // Walking: a full push at top walking speed breaks into a run.
        case PLAYER_STATE_WALK:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            CopyPlayerVecValue(
                &mVelocity, ComputeSteeredVelocity(this, &direction, mWalkAccel, mWalkDecel, accelScale, decelOrSpeed));
            decelOrSpeed = VEC_Mag(&mVelocity);
            if (decelOrSpeed > 0 && decelOrSpeed > mWalkSpeedMax) {
                decelOrSpeed = mWalkSpeedMax;
                ResizeVec(&mVelocity, decelOrSpeed);
            }
            if (mRideKind != PLAYER_RIDE_KIND_NONE) {
                EnterRideWalkState();
            } else if (inputLength <= PLAYER_INPUT_MIN_LENGTH || mStatusValues.mSleepStatus != 0) {
                EnterRestState();
            } else if (inputLength >= 0x1000 && decelOrSpeed == mWalkSpeedMax) {
                EnterRunState();
            }
            break;
        // Running: steps throw up effects at regular intervals; easing off the input slows down.
        case PLAYER_STATE_RUN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            if ((mStateFrames & 15) == 0 && (mCharacterFlags & CHARACTER_FLAGS_HIDDEN) == 0) {
                Map *map = mAccessMap;
                Vec3 *position = GetPosition();
                SpawnStepEffects(map, position, GetHeading());
            }
            CopyPlayerVecValue(
                &mVelocity, ComputeSteeredVelocity(this, &direction, mRunAccel, mRunDecel, accelScale, decelOrSpeed));
            if (mRideKind != PLAYER_RIDE_KIND_NONE) {
                EnterRideWalkState();
            } else if (inputLength < 0x1000 || mStatusValues.mSleepStatus != 0) {
                EnterRunDecelState();
            } else {
                value = VEC_Mag(&mVelocity);
                if (value > 0) {
                    s32 speedCap = MUL_FIXED12_ROUNDED(mRunSpeedMax, inputLength);
                    if (value > speedCap) {
                        ResizeVec(&mVelocity, speedCap);
                    }
                }
            }
            break;
        // Slowing from a run: walk once slow enough, or run again on a full push.
        case PLAYER_STATE_RUN_DECEL:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            if (inputLength < 0x1000 || mStatusValues.mSleepStatus != 0) {
                value = VEC_Mag(&mVelocity);
                if (value > 0) {
                    s32 decelAmount = (mRunDecel * decelOrSpeed) >> 12;
                    if (decelAmount <= 0) {
                        if (mRunDecel <= 0 || decelOrSpeed <= 0) {
                            decelAmount = 0;
                        } else {
                            decelAmount = 1;
                        }
                    }
                    value = value - decelAmount;
                    if (value < 0) {
                        value = 0;
                    }
                    ResizeVec(&mVelocity, value);
                }
                if (value <= mWalkSpeedMax) {
                    EnterWalkState();
                }
            } else {
                EnterRunState();
            }
            break;
        // On a ladder: climb, or step off at either end.
        case PLAYER_STATE_LADDER:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            if (mStatusValues.mSleepStatus != 0) {
                break;
            }
            if (IsAtLadderTop() != FALSE) {
                ClearVelocity();
                EnterLadderUpState();
                break;
            }
            if (IsOffLadder(this) != FALSE) {
                ClearVelocity();
                if (mPrevPos.z < GetPosition()->z) {
                    SetCharacterHeading(this, 0);
                }
                if (mKind == 1) {
                    ReturnRecalledFollowers(&gGameData->mParties[mPartyIndex]);
                }
                EnterRestState();
                break;
            }
            if (inputLength <= PLAYER_INPUT_MIN_LENGTH) {
                ClearVelocity();
                playRate = 0;
                break;
            }
            value = (mPlayerParams->mLadderSpeed << 9) / 60;
            CopyPlayerVecValue(&mVelocity, *ScalePlayerVecValue(input, value));
            SetCharacterHeading(this, FX_Atan2(-input.x, -input.z));
            if (input.z > 0) {
                playRate = -((mPlayerParams->mLadderAnimRatePercent << 12) / 100);
            } else {
                playRate = (mPlayerParams->mLadderAnimRatePercent << 12) / 100;
            }
            break;
        // Getting off a ladder: move to the end spot once the animation finishes.
        case PLAYER_STATE_LADDER_UP:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mPos.x = mLadderEndPos.x;
                mPos.y = mLadderEndPos.y;
                mPos.z = mLadderEndPos.z;
                if (mKind == 1) {
                    ReturnRecalledFollowers(&gGameData->mParties[mPartyIndex]);
                }
                EnterRestState();
            }
            break;
        // Getting onto a ladder.
        case PLAYER_STATE_LADDER_DOWN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mPos.x = mLadderEndPos.x;
                mPos.y = mLadderEndPos.y;
                mPos.z = mLadderEndPos.z;
                EnterLadderState();
                mFgmHandles[0].Play(GetLadderStepFgm(GetProbeTerrainAt(*this, GetPosition())));
            }
            break;
        case PLAYER_STATE_LADDER_WAIT:
        case PLAYER_STATE_LADDER_DOWN_WAIT:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            break;
        // Jump wind-up.
        case PLAYER_STATE_JUMP_START:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames > mPlayerParams->mJumpData[mJumpKind].mStartDelayFrameCount) {
                mJumpHeight = 0;
                StartJumpFgm(mFgmHandles);
                EnterJumpState();
            }
            break;
        // In the air from a jump; some jumps pause on landing.
        case PLAYER_STATE_JUMP:
            mTerrainEnabled = FALSE;
            if (UpdateJump() != FALSE) {
                s32 waitFrames = mPlayerParams->mJumpData[mJumpKind].mLandingFrameCount;
                if (waitFrames > 0) {
                    EnterStandLandingState(waitFrames);
                } else {
                    EnterRestState();
                }
            }
            break;
        // Jumping down: fall straight onto the landing spot.
        case PLAYER_STATE_JUMP_DOWN:
        case 42:
            mTerrainEnabled = FALSE;
            ClearVelocity();
            value = mVerticalVelocity + GetPosition()->y;
            if (value > 0) {
                mVerticalVelocity = mVerticalVelocity - mJumpGravity;
                break;
            }
            mVerticalVelocity = 0;
            mPos.x = mLandingPos.x;
            mPos.y = mLandingPos.y;
            mPos.z = mLandingPos.z;
            EnterLandingState(mPlayerParams->mLandingFrameCount);
            break;
        // Falling: one of these states stops at the ground without landing.
        case 43:
        case 44:
        case PLAYER_STATE_FALL:
        case PLAYER_STATE_DAMAGE_FALL:
            mTerrainEnabled = FALSE;
            ClearVelocity();
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetMotion(PLAYER_MOTION_FLY);
            }
            value = mVerticalVelocity + GetPosition()->y;
            if (value > 0) {
                mVerticalVelocity = mVerticalVelocity - mJumpGravity;
                break;
            }
            mVerticalVelocity = 0;
            if (mState == PLAYER_STATE_FALL) {
                break;
            }
            mPos.x = mLandingPos.x;
            mPos.y = mLandingPos.y;
            mPos.z = mLandingPos.z;
            if (mState == PLAYER_STATE_DAMAGE_FALL && mKind == 1) {
                ReturnRecalledFollowers(&gGameData->mParties[mPartyIndex]);
            }
            EnterLandingState(mPlayerParams->mLandingFrameCount);
            break;
        // Landing: wait out the landing frames.
        case PLAYER_STATE_LANDING:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames == 1 && (mCharacterFlags & CHARACTER_FLAGS_HIDDEN) == 0) {
                StartLandingFgm(mFgmHandles);
                Map *map = mAccessMap;
                NopSpawnLandingEffects(map, GetPosition());
            }
            if (mStateFrames >= mLandingFrameCount) {
                EnterRestState();
            }
            break;
        // Thrown by a hit: fly until reaching the ground or running into something.
        case PLAYER_STATE_RIDE_DAMAGE:
        case PLAYER_STATE_DAMAGE:
        case 48:
        case 49:
        case PLAYER_STATE_PUSH_BACK:
            mTerrainEnabled = FALSE;
            mPushVelocityY = mPushVelocityY - mPushGravity;
            mVerticalVelocity = mPushVelocityY;
            mVelocity.x = mPushVelocityX;
            mVelocity.y = 0;
            mVelocity.z = mPushVelocityZ;
            // Keep only the collision bits that end the flight.
            value = mCollisionBits &
                    (MAP_ATTRS_BLOCKED | MAP_ATTR_LADDER | MAP_ATTR_JUMP_DOWN | MAP_ATTR_FALL | MAP_ATTR_RECALL_LADDER);
            if (mVerticalVelocity + GetPosition()->y > 0 && value == 0) {
                break;
            }
            SetCharacterTurnEnabled(this, TRUE);
            ClearVelocity();
            mVerticalVelocity = 0;
            {
                Vec3 ground = *GetPosition();
                ground.y = 0;
                mPos.x = ground.x;
                mPos.y = ground.y;
                mPos.z = ground.z;
            }
            if (value != 0) {
                if ((value & 64) != 0) {
                    // Running into something starts a fall; which kind depends on what was hit.
                    SetupFall();
                    EnterFallState();
                } else {
                    SetupFallPastCells();
                    EnterDamageFallState();
                }
            } else if (mState == PLAYER_STATE_PUSH_BACK) {
                EnterPushBackWaitState();
            } else {
                EnterRestState();
            }
            break;
        // Recovering on the ground.
        case PLAYER_STATE_PUSH_BACK_WAIT:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames > 60) {
                EnterRestState();
            }
            break;
        // Wait for the ride to be ready, for five seconds at most.
        case PLAYER_STATE_RIDE_WAIT: {
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            Character *ridden = mRideHandle.GetCharacter();
            if (ridden != NULL && ridden->IsControlDone() == FALSE && mStateFrames <= 300) {
                break;
            }
            if (ridden != NULL) {
                ridden->EnterOutOfPlayState();
                ridden->mCharacterFlags = ridden->mCharacterFlags | CHARACTER_FLAG_NOT_SHOWN_ON_MAP;
            }
            EnterRideMountState();
            break;
        }
        // Jumping onto the ride.
        case PLAYER_STATE_LAPLACE_JUMP_ON:
            mTerrainEnabled = FALSE;
            if (UpdateJump() != FALSE) {
                Character *ridden = mRideHandle.GetCharacter();
                if (ridden != NULL) {
                    ridden->EnterOutOfPlayState();
                    ridden->mCharacterFlags = ridden->mCharacterFlags | CHARACTER_FLAG_NOT_SHOWN_ON_MAP;
                }
                EnterRideMountState();
            }
            break;
        // Getting on: once the animation ends, free the mounting data and take over the ride.
        case PLAYER_STATE_RIDE_MOUNT:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mAnim.IsAnimEnding(mData) == FALSE && mAnimator.mAnimId != 1) {
                break;
            }
            SetCharacterTurnEnabled(this, TRUE);
            if (mRideDataFile != NULL) {
                ReleaseDataFileRef(mRideDataFile);
                mRideDataFile = NULL;
            }
            if (mExtraBillboard != NULL) {
                FreeBillboard(gBillboardPool, mExtraBillboard);
                mExtraBillboard = NULL;
            }
            ResetBillboardAnimator(&mRideAnimator);
            EnterRideStandState();
            break;
        case PLAYER_STATE_RIDE_JUMP_OFF:
            mTerrainEnabled = TRUE;
            if (UpdateJump() != FALSE) {
                EnterRestState();
            }
            break;
        case PLAYER_STATE_LAPLACE_JUMP_OFF:
            mTerrainEnabled = TRUE;
            if (UpdateJump() != FALSE) {
                SetCharacterTurnEnabled(this, TRUE);
                EnterRestState();
            }
            break;
        // Riding, not steering: slow down.
        case PLAYER_STATE_RIDE_STAND:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            playRate = 0x1000;
            rideRate = 0x1000;
            if (mRideKind == PLAYER_RIDE_KIND_SUBMARINE) {
                if (IsAtScreenEdgeOrHit() != FALSE) {
                    EnterRideSpinState();
                    MapSpecial *special = mAccessMap->mSpecial;
                    if (special != NULL) {
                        special->SlowDownScroll(1);
                    }
                } else {
                    MapParams *link = mAccessMap->mParams;
                    BOOL linkActive;
                    if (link != NULL) {
                        linkActive = link->mUseRide4 != 0 ? TRUE : FALSE;
                    } else {
                        linkActive = FALSE;
                    }
                    if (linkActive != 0) {
                        NopPlayerRide();
                    }
                }
            }
            value = VEC_Mag(&mVelocity);
            if (value > 0) {
                s32 decelAmount = (mWalkDecel * decelOrSpeed) >> 12;
                if (decelAmount <= 0) {
                    if (mWalkDecel <= 0 || decelOrSpeed <= 0) {
                        decelAmount = 0;
                    } else {
                        decelAmount = 1;
                    }
                }
                value = value - decelAmount;
                if (value < 0) {
                    value = 0;
                }
                ResizeVec(&mVelocity, value);
            }
            if (inputLength > PLAYER_INPUT_MIN_LENGTH) {
                EnterRideWalkState();
            }
            break;
        // Riding and steering: top speed depends on whether the input is pushed all the way.
        case PLAYER_STATE_RIDE_WALK:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            playRate = 0x1000;
            rideRate = 0x1000;
            if ((mStateFrames & 15) == 0 && (mCharacterFlags & CHARACTER_FLAGS_HIDDEN) == 0) {
                Map *map = mAccessMap;
                Vec3 *position = GetPosition();
                SpawnStepEffects(map, position, GetHeading());
            }
            CopyPlayerVecValue(
                &mVelocity, ComputeSteeredVelocity(this, &direction, mRunAccel, mRunDecel, accelScale, decelOrSpeed));
            if (mRideKind == PLAYER_RIDE_KIND_SUBMARINE) {
                if (IsAtScreenEdgeOrHit() != FALSE) {
                    EnterRideSpinState();
                } else {
                    MapParams *link = mAccessMap->mParams;
                    BOOL linkActive;
                    if (link != NULL) {
                        linkActive = link->mUseRide4 != 0 ? TRUE : FALSE;
                    } else {
                        linkActive = FALSE;
                    }
                    if (linkActive != 0) {
                        NopPlayerRide();
                    }
                }
            }
            if (inputLength >= 0x1000) {
                value = VEC_Mag(&mVelocity);
                if (value > 0) {
                    s32 speedCap = MUL_FIXED12_ROUNDED(mRunSpeedMax, inputLength);
                    if (value > speedCap) {
                        ResizeVec(&mVelocity, speedCap);
                        ResizeVec(&mVelocity, speedCap);
                    }
                }
            } else if (inputLength > PLAYER_INPUT_MIN_LENGTH) {
                value = VEC_Mag(&mVelocity);
                if (value > 0) {
                    s32 walkCap = mWalkSpeedMax;
                    if (value > walkCap) {
                        ResizeVec(&mVelocity, walkCap);
                        ResizeVec(&mVelocity, walkCap);
                    }
                }
            } else {
                EnterRideStandState();
            }
            break;
        // Spinning out: turn round and round, drifting back to where the camera looks for two seconds.
        case PLAYER_STATE_RIDE_SPIN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            value = WrapPlayerHeading(GetHeading() + 0x359);
            SetCharacterHeading(this, value);
            if (mCameraLookAtSet != 0) {
                value = 120 - mStateFrames;
                if (value < 1) {
                    EnterRideStandState();
                    break;
                }
                Vec3 toGoal;
                toGoal.x = mCameraLookAtX;
                toGoal.y = mCameraLookAtY;
                toGoal.z = mCameraLookAtZ;
                SubtractPlayerVecValue(&toGoal, *GetPosition());
                toGoal.x = toGoal.x / value;
                toGoal.y = toGoal.y / value;
                toGoal.z = toGoal.z / value;
                CopyVec(&mVelocity, &toGoal);
            } else {
                ClearVelocity();
            }
            break;
        // Asleep.
        case PLAYER_STATE_SLEEP:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStatusValues.mSleepStatus == 0) {
                EnterRestState();
            }
            break;
        // Striking a pose.
        case PLAYER_STATE_POSE:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                StopPose();
            }
            break;
        case PLAYER_STATE_HELD_POSE:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mAnim.mFlags = mAnim.mFlags | ANIM_FLAG_PAUSED;
            }
            break;
        // A short pause; with no ground underneath, the character falls instead.
        case PLAYER_STATE_ARRIVE_WAIT:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if ((mCollisionBits & MAP_ATTRS_BLOCKED) != 0) {
                StartFallPastCells();
                SetCharacterTurnEnabled(this, TRUE);
                EnterState43();
            } else if (mStateFrames > 5) {
                SetCharacterTurnEnabled(this, TRUE);
                EnterRestState();
            }
            break;
        // Walking straight ahead on its own for a second.
        case PLAYER_STATE_WALK_IN: {
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            value = GetHeading();
            CopyVec(&mVelocity, &PlayerVec3(GetFacingVector(value)));
            ScaleVec(&mVelocity, 0x222);
            if (mStateFrames > 60 || mStatusValues.mSleepStatus != 0) {
                SetCharacterTurnEnabled(this, TRUE);
                ClearVelocity();
                EnterRunDecelState();
            }
            break;
        }
        // Coming down into view after a short wait.
        case PLAYER_STATE_SLIDE_IN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames < 30) {
                SetHiddenByState(TRUE);
            } else {
                SetHiddenByState(FALSE);
                mRiseOffset -= 0x155;
                if (mRiseOffset < 0) {
                    mRiseOffset = 0;
                }
                mDrawOffsetZ = -mRiseOffset;
            }
            if (mRiseOffset == 0) {
                SetCharacterTurnEnabled(this, TRUE);
                EnterRunDecelState();
            }
            break;
        // Leaving: tint the character, then fade it out.
        case PLAYER_STATE_FADE_OUT:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames >= 0 && mStateFrames <= 20) {
                mColorBlend = (((mStateFrames << 12) / 20) * 30) >> 12;
            }
            if (mStateFrames >= 20 && mStateFrames <= 40) {
                value = ((0x1000 - (((mStateFrames - 20) << 12) / 20)) * 30) >> 12;
                if (value > 0) {
                    mAlpha = value;
                } else {
                    SetHiddenByState(TRUE);
                }
            }
            break;
        // Arriving: fade in, lose the tint, then walk down into place.
        case PLAYER_STATE_FADE_IN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames < 30) {
                SetHiddenByState(TRUE);
            } else {
                SetHiddenByState(FALSE);
                if (mStateFrames >= 50 && mStateFrames <= 70) {
                    mColorBlend = ((0x1000 - (((mStateFrames - 50) << 12) / 20)) * 30) >> 12;
                }
                if (mStateFrames >= 30 && mStateFrames <= 50) {
                    value = ((((mStateFrames - 30) << 12) / 20) * 30) >> 12;
                    if (value > 0) {
                        mAlpha = value;
                        SetHiddenByState(FALSE);
                    } else {
                        SetHiddenByState(TRUE);
                    }
                }
            }
            if (mStateFrames > 70) {
                SetMotion(PLAYER_MOTION_WALK);
                mRiseOffset -= 0x155;
                if (mRiseOffset < 0) {
                    mRiseOffset = 0;
                }
            }
            mDrawOffsetZ = -mRiseOffset;
            if (mRiseOffset == 0) {
                SetCharacterTurnEnabled(this, TRUE);
                EnterRunDecelState();
            }
            break;
        // Spinning, ever more slowly, until facing down the screen.
        case PLAYER_STATE_SPIN_IN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames < 120) {
                value = MUL_FIXED12_ROUNDED(DivideFixed(mStateFrames, 120), -1287) + 0x6b3;
            } else {
                value = 428;
            }
            heading = heading - value;
            SetCharacterHeading(this, heading);
            if (mStateFrames > 120) {
                value = WrapPlayerHeading(heading - RADIANS_HALF_TURN);
                if (value < 0) {
                    value = -value;
                }
                if (value < RADIANS_EIGHTH_TURN) {
                    SetCharacterTurnEnabled(this, TRUE);
                    SetCharacterHeading(this, RADIANS_HALF_TURN);
                    EnterRestState();
                }
            }
            break;
        // Spinning ever faster while the tide draws the player in.
        case PLAYER_STATE_SPIN_OUT: {
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames < 60) {
                value = MUL_FIXED12_ROUNDED(DivideFixed(mStateFrames, 60), 0x507) + 428;
            } else {
                value = 0x6b3;
            }
            SetCharacterHeading(this, heading - value);
            PlayerVec3 toTide(GetTidePointOrSame(mAccessMap, *GetPosition()));
            SubtractPlayerVecValue(&toTide, *GetPosition());
            if (GetVecLengthXZ(&toTide) > 0) {
                toTide.y = 0;
                ResizeVec(&toTide, 136);
                CopyVec(&mVelocity, &toTide);
            }
            break;
        }
        // Rising up and away: wait, climb, then hide, while leaning toward the target spot.
        case PLAYER_STATE_EXIT_WALK:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            SetCharacterHeading(this, 0);
            value = (mRiseHeight << 9) + 10240;
            if (mRiseOrEndDelayTimer != 0) {
                mRiseOrEndDelayTimer = mRiseOrEndDelayTimer - 1;
                if (mRiseOrEndDelayTimer == 0) {
                    SetMotion(PLAYER_MOTION_WALK);
                }
                mStateFrames = 0;
            } else if (mRiseOffset < value) {
                mRiseOffset = mRiseOffset + 0x155;
                if (mRiseOffset >= value) {
                    SetMotion(PLAYER_MOTION_STAND);
                }
            }
            if (mStateFrames == mHideOrStartDelay + 56) {
                SetHiddenByState(TRUE);
            }
            mDrawOffsetZ = -mRiseOffset;
            value = mTargetX - GetPosition()->x;
            if (value > mRiseOffset) {
                mDrawOffsetX = mRiseOffset;
            } else if (value < -mRiseOffset) {
                mDrawOffsetX = -mRiseOffset;
            } else {
                mDrawOffsetX = value;
            }
            break;
        // Coming back down after a delay, with another short wait before control returns.
        case PLAYER_STATE_DELAYED_SLIDE_IN:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mHideOrStartDelay != 0) {
                mHideOrStartDelay = mHideOrStartDelay - 1;
                mStateFrames = 0;
            }
            if (mStateFrames < 81) {
                SetHiddenByState(TRUE);
            } else {
                SetHiddenByState(FALSE);
                mRiseOffset -= 0x155;
                if (mRiseOffset < 0) {
                    mRiseOffset = 0;
                }
                mDrawOffsetZ = -mRiseOffset;
            }
            if (mRiseOffset == 0) {
                SetMotion(PLAYER_MOTION_STAND);
                if (mRiseOrEndDelayTimer != 0) {
                    mRiseOrEndDelayTimer = mRiseOrEndDelayTimer - 1;
                } else {
                    SetCharacterTurnEnabled(this, TRUE);
                    EnterRunDecelState();
                }
            }
            mDrawOffsetZ = -mRiseOffset;
            break;
        // Sliding: the heading is kept pointing down the screen and the slide picks up speed up to a limit.
        case PLAYER_STATE_AUTO_RUN: {
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            playRate = 0x2000;
            value = GetHeading();
            if (value > 0) {
                if (value < 0x1c47) {
                    value = 0x1c47;
                }
            } else if (value > -0x1c47) {
                value = -0x1c47;
            }
            // Without input the heading eases back to straight down.
            if (inputLength < PLAYER_INPUT_MIN_LENGTH) {
                if (value > 0) {
                    value = value + 214;
                } else {
                    value = value - 214;
                }
                if (value > RADIANS_HALF_TURN) {
                    value = RADIANS_HALF_TURN;
                } else if (value < -RADIANS_HALF_TURN) {
                    value = -RADIANS_HALF_TURN;
                }
            }
            SetCharacterHeading(this, value);
            CopyVec(&mVelocity, &PlayerVec3(GetFacingVector(value)));
            ScaleVec(&mVelocity, (mPlayerParams->mRunSpeedMax << 9) / 60);
            mAutoRunVelocityZ = mAutoRunVelocityZ + 142;
            if (mAutoRunVelocityZ > 1280) {
                mAutoRunVelocityZ = 1280;
            }
            mVelocity.z = mAutoRunVelocityZ;
            break;
        }
        // Vanishes after half a second.
        case PLAYER_STATE_FALL_HIDE:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames == 30) {
                SetHiddenByState(TRUE);
            }
            break;
        // Leaping to a set spot: speed drains away, and the arc is timed to end when the travel does.
        case PLAYER_STATE_LAUNCH:
            mTerrainEnabled = FALSE;
            mJumpMoveSpeed = mJumpMoveSpeed - (mPlayerParams->mJumpMoveDecel << 9) / 3600;
            if (mJumpMoveSpeed > 0) {
                CopyPlayerVecValue(&mVelocity, mLandingPos);
                SubtractPlayerVecValue(&mVelocity, *GetPosition());
                mVelocity.y = 0;
                ResizeVec(&mVelocity, mJumpMoveSpeed);
                // While rising, gravity is held back as long as the jump would land before the travel ends.
                if (mJumpRiseSpeed > 0) {
                    s32 leftRatio = DivideFixed(mJumpMoveSpeed, (mPlayerParams->mJumpMoveDecel << 9) / 3600);
                    s32 riseRatio = DivideFixed(mJumpRiseSpeed, mJumpGravity);
                    s32 lead = leftRatio - riseRatio;
                    if (lead < 0) {
                        mJumpRiseSpeed = mJumpRiseSpeed - mJumpGravity;
                        SetMotion(PLAYER_MOTION_FALL);
                    } else {
                        s32 gravity = mJumpGravity;
                        s32 halfGravity = gravity / 2;
                        s32 halfRise = mJumpRiseSpeed / 2;
                        s32 leadSquared = MUL_FIXED12_ROUNDED(lead, lead);
                        s32 fallDrop = MUL_FIXED12_ROUNDED(halfGravity, leadSquared);
                        s32 riseGain = MUL_FIXED12_ROUNDED(halfRise, riseRatio);
                        if (fallDrop <= mJumpHeight + riseGain) {
                            mJumpRiseSpeed = mJumpRiseSpeed - gravity;
                        }
                    }
                    if (mJumpHeight > 40960) {
                        SetMotion(PLAYER_MOTION_FALL);
                    }
                } else {
                    mJumpRiseSpeed = mJumpRiseSpeed - mJumpGravity;
                    if (mMotion == PLAYER_MOTION_FALL) {
                        SetMotion(PLAYER_MOTION_FLY);
                    }
                }
                mJumpHeight = mJumpHeight + mJumpRiseSpeed;
                if (mJumpHeight < 0) {
                    mJumpHeight = 0;
                }
                mVerticalVelocity = mJumpHeight - GetPosition()->y;
                Vec3 travel;
                travel.x = mVelocity.x;
                travel.y = mVelocity.y;
                travel.z = mVelocity.z;
                if (VEC_Mag(&travel) > 0) {
                    NormalizeVec(&travel);
                    if (mMotion == PLAYER_MOTION_DAMAGE) {
                        SetHeading(FX_Atan2(travel.x, travel.z));
                    } else {
                        SetHeading(FX_Atan2(-travel.x, -travel.z));
                    }
                }
            } else {
                // Arrived: land, with a short time of being safe from hits.
                mVerticalVelocity = 0;
                ClearVelocity();
                mPos.x = mLandingPos.x;
                mPos.y = mLandingPos.y;
                mPos.z = mLandingPos.z;
                s32 noHitFrames = mPlayerParams->mJumpMoveInvincibleFrameCount;
                mInvincibleTimer = noHitFrames;
                if (noHitFrames > 0) {
                    mInvincible = TRUE;
                } else {
                    mInvincible = FALSE;
                }
                EnterLandingState(mPlayerParams->mLandingFrameCount);
            }
            break;
        // Held in place off the ground.
        case PLAYER_STATE_STAND_HOLD:
            mTerrainEnabled = FALSE;
            mVerticalVelocity = 0;
            ClearVelocity();
            break;
        case 11:
        case PLAYER_STATE_CATCH_HOLD:
            mTerrainEnabled = FALSE;
            mVerticalVelocity = 0;
            ClearVelocity();
            break;
        // Wait to be lifted above the ground before falling.
        case PLAYER_STATE_DROP_WAIT:
            mTerrainEnabled = FALSE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (GetPosition()->y > 0) {
                EnterDropFallState();
            }
            break;
        // Fall back to the ground.
        case PLAYER_STATE_DROP_FALL:
            mTerrainEnabled = FALSE;
            value = mVerticalVelocity + GetPosition()->y;
            if (value > 0) {
                mVerticalVelocity = mVerticalVelocity - (mPlayerParams->mGravity << 9) / 3600;
                break;
            }
            mVerticalVelocity = 0;
            {
                Vec3 ground = *GetPosition();
                ground.y = 0;
                mPos.x = ground.x;
                mPos.y = ground.y;
                mPos.z = ground.z;
            }
            EnterDropLandState(mPlayerParams->mLandingFrameCount);
            break;
        case PLAYER_STATE_DROP_LAND:
            mTerrainEnabled = TRUE;
            mVerticalVelocity = 0;
            ClearVelocity();
            if (mStateFrames == 1 && (mCharacterFlags & CHARACTER_FLAGS_HIDDEN) == 0) {
                StartLandingFgm(mFgmHandles);
                Map *map = mAccessMap;
                NopSpawnLandingEffects(map, GetPosition());
            }
            if (mStateFrames >= mLandingFrameCount) {
                EnterDropWaitState();
            }
            break;
        case PLAYER_STATE_CHARACTER_JUMP:
            mTerrainEnabled = FALSE;
            mVerticalVelocity = 0;
            ClearVelocity();
            break;
    }
    mStateFrames = mStateFrames + 1;
    decelOrSpeed = VEC_Mag(&mVelocity);
    // Where terrain applies, scale the speed by it and ease toward the new value in steps.
    if (mTerrainEnabled != 0) {
        value = GetTerrainSpeedScale(&mAccessMap, terrain);
        // A slowed player moves at a quarter speed.
        if (mStatusValues.mSlowTimer != 0) {
            value = (value * 25) / 100;
        }
        if (value == 0x1000 && mMoveSpeedEasing == 0) {
            mMoveSpeed = decelOrSpeed;
        } else if (decelOrSpeed > 0) {
            s32 scaled = MUL_FIXED12_ROUNDED(decelOrSpeed, value);
            if (scaled < mSpeedEaseLimit) {
                mMoveSpeed = scaled;
            }
            s32 change = scaled - mMoveSpeed;
            if (change > 85) {
                mMoveSpeed = mMoveSpeed + 85;
                mMoveSpeedEasing = TRUE;
            } else if (change < -85) {
                mMoveSpeed = mMoveSpeed - 85;
                mMoveSpeedEasing = TRUE;
            } else {
                mMoveSpeed = scaled;
                mMoveSpeedEasing = FALSE;
            }
        } else {
            mMoveSpeed = 0;
        }
    } else {
        mMoveSpeed = decelOrSpeed;
    }
    mAnimator.mPlayRate = playRate;
    if (mRideKind != PLAYER_RIDE_KIND_NONE && mRideAnimator.mBillboard != 0) {
        mRideAnimator.mPlayRate = rideRate;
    }
    UpdateSounds();
    UpdateStatusTimers();
    value = GetPartyIndex();
    if (value == -1) {
        return;
    }
    // Only the party leader leaves a trail for the others to follow.
    if (GetMemberCharacter(&gGameData->mParties[value], 0) != this) {
        return;
    }
    // A jump or ladder counts if either this state or the one before it has the flag.
    BOOL isJumping = TRUE;
    if (gPlayerStateFlags[mState].mFlags[12] == 0 && gPlayerStateFlags[prevState].mFlags[12] == 0) {
        isJumping = FALSE;
    }
    BOOL isOnLadder = TRUE;
    if (gPlayerStateFlags[(u32) mState].mFlags[13] == 0 && gPlayerStateFlags[prevState].mFlags[13] == 0) {
        isOnLadder = FALSE;
    }
    Vec3 trailPosition = *GetPosition();
    // For two falling states the point is where the player is seen on screen, not straight below.
    if (mState == PLAYER_STATE_JUMP_DOWN || mState == PLAYER_STATE_DAMAGE_FALL) {
        if (trailPosition.y > 0) {
            trailPosition.z = trailPosition.z - trailPosition.y;
        }
    }
    trailPosition.y = 0;
    AddTrailPoint(&gGameData->mParties[value], &trailPosition, isJumping, isOnLadder, 0);
}

#pragma thumb on

#define MAP_CHANGE_AXIS_LIMIT 0xb50
#define MAP_CHANGE_HEADING_TOLERANCE 0x430
#include "Save/save_file_mgr_and_key_masks.h"

#pragma thumb off

// TRUE when movement and facing both point the given way; only the four straight directions can pass.
static inline BOOL IsMovingInEntryDirection(u8 direction, s32 moveY, s32 moveX, s32 heading) {
    s32 difference;
    if (direction == 0) {
        if (moveX < 0) {
            moveX = -moveX;
        }
        if (moveX < MAP_CHANGE_AXIS_LIMIT && moveY > MAP_CHANGE_AXIS_LIMIT) {
            difference = -heading;
            if (difference > RADIANS_HALF_TURN) {
                difference += -RADIANS_FULL_TURN;
            } else if (difference < -RADIANS_HALF_TURN) {
                difference += RADIANS_FULL_TURN;
            }
            if (difference < 0) {
                difference = -difference;
            }
            return difference < MAP_CHANGE_HEADING_TOLERANCE ? TRUE : FALSE;
        }
    } else if (direction == 2) {
        if (moveY < 0) {
            moveY = -moveY;
        }
        if (moveY < MAP_CHANGE_AXIS_LIMIT && moveX > MAP_CHANGE_AXIS_LIMIT) {
            difference = -RADIANS_QUARTER_TURN - heading;
            if (difference > RADIANS_HALF_TURN) {
                difference += -RADIANS_FULL_TURN;
            } else if (difference < -RADIANS_HALF_TURN) {
                difference += RADIANS_FULL_TURN;
            }
            if (difference < 0) {
                difference = -difference;
            }
            return difference < MAP_CHANGE_HEADING_TOLERANCE ? TRUE : FALSE;
        }
    } else if (direction == 4) {
        if (moveX < 0) {
            moveX = -moveX;
        }
        if (moveX < MAP_CHANGE_AXIS_LIMIT && moveY < -MAP_CHANGE_AXIS_LIMIT) {
            difference = RADIANS_HALF_TURN - heading;
            if (difference > RADIANS_HALF_TURN) {
                difference += -RADIANS_FULL_TURN;
            } else if (difference < -RADIANS_HALF_TURN) {
                difference += RADIANS_FULL_TURN;
            }
            if (difference < 0) {
                difference = -difference;
            }
            return difference < MAP_CHANGE_HEADING_TOLERANCE ? TRUE : FALSE;
        }
    } else if (direction == 6) {
        if (moveY < 0) {
            moveY = -moveY;
        }
        if (moveY < MAP_CHANGE_AXIS_LIMIT && moveX < -MAP_CHANGE_AXIS_LIMIT) {
            difference = RADIANS_QUARTER_TURN - heading;
            if (difference > RADIANS_HALF_TURN) {
                difference += -RADIANS_FULL_TURN;
            } else if (difference < -RADIANS_HALF_TURN) {
                difference += RADIANS_FULL_TURN;
            }
            if (difference < 0) {
                difference = -difference;
            }
            return difference < MAP_CHANGE_HEADING_TOLERANCE ? TRUE : FALSE;
        }
    }
    return FALSE;
}

static inline void SetPartyPositionFromVec(Party *party, const Vec3 &position) {
    party->mPosition.x = position.x;
    party->mPosition.y = position.y;
    party->mPosition.z = position.z;
}

static inline Vec3 FloorCharacterVecToPixel(const Vec3 &vec) {
    Vec3 floored;
    floored.x = vec.x & -0x200;
    floored.y = vec.y & -0x200;
    floored.z = vec.z & -0x200;
    return floored;
}

static inline void SetPartyCameraGoal(Party *party, const Vec3 &position) {
    party->mCameraGoal.x = position.x;
    party->mCameraGoal.y = position.y;
    party->mCameraGoal.z = position.z;
}

static inline Party *GetCharacterPlayerParty(s32 index) {
    return &gGameData->mParties[index];
}

static inline void SetFlooredPartyCameraGoal(Player *character, const Vec3 &position) {
    SetPartyCameraGoal(&gGameData->mParties[character->mPartyIndex], FloorCharacterVecToPixel(position));
}

static inline PartyMember *GetCharacterPartyMember(Party *party, s32 index) {
    return &party->mMembers[index];
}

void Player::UpdateAnim() {
    UpdateBillboardDirection(&mAnimator);
    if (mRideAnimator.mBillboard != NULL) {
        UpdateBillboardDirection(&mRideAnimator);
    }
    if (mUpdateHeld != 0) {
        return;
    }
    if (mKind == 2 && mState == PLAYER_STATE_REST && IsInView() == FALSE) {
        return;
    }
    AdvanceBillboardAnimator(&mAnimator);
    if (mRideAnimator.mBillboard != NULL) {
        AdvanceBillboardAnimator(&mRideAnimator);
    }
    mPrevMotion = mMotion;
}

// Step after movement: a player's position and distance go to the party and play stats; a follower is recalled when
// due.
void UpdateCharacterAfterMove(Player *character) {
    Vec3 position;
    Player *actor;
    actor = character;
    if (ShouldSkipUpdate(actor) != FALSE) {
        return;
    }
    (character)->Character::UpdateBillboardPosition();
    if (character->mUpdateHeld != 0) {
        return;
    }
    if (character->mKind == 1) {
        position = *character->GetPosition();
        SetPartyPositionFromVec(&gGameData->mParties[character->mPartyIndex], position);
        s32 state = character->mState;
        if (state != 11 && state != PLAYER_STATE_CATCH_HOLD && state != PLAYER_STATE_EXIT_WAIT) {
            if (state == PLAYER_STATE_JUMP_DOWN || state == 43 || state == PLAYER_STATE_FALL ||
                state == PLAYER_STATE_DAMAGE_FALL || state == PLAYER_STATE_DAMAGE || state == PLAYER_STATE_LAUNCH) {
                position.z = position.z - position.y;
                position.y = 0;
                Vec3 origin = GetMapOrigin(&character->mAccessMap);
                Vec3 mapEnd;
                mapEnd = GetMapSize(&character->mAccessMap);
                AddCopyToVec(&mapEnd, origin);
                if (position.z < origin.z + 0x800) {
                    position.z = origin.z + 0x800;
                } else if (position.z > mapEnd.z - 0x800) {
                    position.z = mapEnd.z - 0x800;
                }
            } else if ((u32) (state - PLAYER_STATE_LADDER_UP) > 1) {
                position.y = 0;
            } else {
                CopyVec(&position, &character->mLadderEndPos);
            }
            s32 length = VEC_Mag(&character->mLadderCameraOffset);
            if (length > 0) {
                s32 newLength = length - 0x200;
                if (newLength < 0) {
                    newLength = 0;
                }
                ResizeVec(&character->mLadderCameraOffset, newLength);
                if (newLength > 0) {
                    AddToVec(&position, character->mLadderCameraOffset);
                }
            }
            SetFlooredPartyCameraGoal(character, position);
        }
        if (character->mControl != NULL) {
            return;
        }
        Vec3 *previous = &character->mPrevPos;
        Vec3 moved;
        moved = *previous;
        SubtractVecCopy(&moved, *character->GetPosition());
        s32 distance = GetVecLengthXZ(&moved);
        if (distance <= 0) {
            return;
        }
        s32 rideKind = character->mRideKind;
        switch (rideKind) {
            case PLAYER_RIDE_KIND_DODO:
            case PLAYER_RIDE_KIND_DODORIO:
                AddSignedStat64(gPlayStats, 0x14000002, distance);
                break;
            case PLAYER_RIDE_KIND_NONE: {
                u8 hasFlag = character->mPlayerPad.mSteeredByTouch;
                AddSignedStat64(gPlayStats, 0x14000000, distance);
                if (hasFlag != 0) {
                    AddSignedStat64(gPlayStats, 0x14000001, distance);
                }
                break;
            }
        }
    } else if (character->mKind == 2) {
        if (actor->GetMemberIndex() == 255 || character->mControl != NULL || character->IsInView() != FALSE) {
            character->mRecallTimer = MEMBER_RECALL_DELAY_FRAMES;
            return;
        }
        if (character->mRecallTimer != 0) {
            character->mRecallTimer = character->mRecallTimer - 1;
        }
        if (character->mRecallTimer != 0) {
            return;
        }
        EnumInt stateId = (EnumInt) character->mState;
        if (gPlayerStateFlags[stateId].mFlags[14] == 0) {
            return;
        }
        Player *player = GetPlayerCharacter(&gGameData->mParties[character->mPartyIndex]);
        if (player == NULL) {
            return;
        }
        if (IsMemberRecallAllowed(player) == FALSE) {
            return;
        }
        s32 recalledIndex = actor->GetMemberIndex();
        RecallMember(&GetCharacterPlayerParty(character->mPartyIndex)->mMembers[recalledIndex]);
        s32 returnedIndex = actor->GetMemberIndex();
        ReturnRecalledMember(GetCharacterPartyMember(GetCharacterPlayerParty(character->mPartyIndex), returnedIndex),
                             player->GetPosition());
        character->mRecallTimer = MEMBER_RECALL_DELAY_FRAMES;
    }
}

// Draw alpha, 0..30: cut to a third while hits are ignored, flickering back to full as that time runs out.
s32 GetCharacterDrawAlpha(Player *character) {
    s32 alpha;
    BOOL isDimmed;
    u16 timer;
    alpha = character->mAlpha;
    if (character->mInvincible != 0) {
        isDimmed = TRUE;
        timer = character->mInvincibleTimer;
        if (timer < 30) {
            if ((character->mUpdateFrames & 1) == 0) {
                isDimmed = FALSE;
            }
        } else if (timer < 60) {
            if ((character->mUpdateFrames & 3) == 0) {
                isDimmed = FALSE;
            }
        }
        if (isDimmed != 0) {
            alpha = (((alpha * 10) << 12) / 30) >> 12;
        }
    }
    if (alpha < 0) {
        alpha = 0;
    } else if (alpha > 30) {
        alpha = 30;
    }
    return alpha;
}

MapCamera *ModeBase::GetCamera(s32 playerIndex) {
    return NULL;
}

MapCamera *ModeMgr::GetCamera(s32 playerIndex) {
    if (mCurrentMode == NULL) {
        return NULL;
    }
    return mCurrentMode->GetCamera(playerIndex);
}

// Sweeps a move against walls, shifting to the free side of a wall that faces -z. TRUE when it hit.
BOOL MoveAndSlideToFreeSide(Player *character, Vec3 pos, Vec3 target, Vec3 *result) {
    Vec3 start = pos;
    Vec3 sweepEnd;
    Vec3 normal;
    Vec3 direction;
    Vec3 cross;
    s32 height;
    BOOL blocked;
    s32 tries;
    s32 distance;
    s32 j;
    sweepEnd = target;
    height = sweepEnd.y;
    blocked = FALSE;
    if (SetProbeCurrentMap(*character) != FALSE) {
        tries = blocked;
        while (SweepProbeAgainstWalls(*character, &start, &sweepEnd) != FALSE) {
            blocked = TRUE;
            if (tries > 20) {
                Vec3 startCopy;
                startCopy = pos;
                CopyVec(&sweepEnd, &startCopy);
                break;
            }
            Vec3 hitPos = character->mHitPos;
            start = hitPos;
            HitNormal hitNormal = GetHitNormal(*character);
            normal = hitNormal;
            Vec3 reflectPos = character->mReflectPos;
            direction = reflectPos;
            Vec3 fromCopy;
            fromCopy = start;
            SubtractFromVec(&direction, fromCopy);
            distance = VEC_Mag(&direction);
            if (distance == 0) {
                Vec3 stuckPos;
                stuckPos = start;
                CopyVec(&sweepEnd, &stuckPos);
                break;
            }
            direction.y = 0;
            direction.x = 0;
            direction.z = 0x1000;
            Vec3 crossTemp;
            crossTemp = normal;
            VEC_CrossProduct(&crossTemp, &direction, &crossTemp);
            cross = crossTemp;
            j = VEC_Mag(&cross);
            ScaleVec(&direction, -0x1000);
            if (normal.z <= -0xf9c) {
                j = FindFreeSide(character, &start, &direction);
                if (j == 0) {
                    Vec3 blockedPos;
                    blockedPos = start;
                    CopyVec(&sweepEnd, &blockedPos);
                } else {
                    Vec3 shiftPos;
                    shiftPos = start;
                    CopyVec(&sweepEnd, &shiftPos);
                    sweepEnd.x = start.x + MUL_FIXED12_ROUNDED(j, distance);
                }
            } else {
                if (j == 0) {
                    if (FindSidestepDirection(*character, &start, &direction, &direction) != FALSE) {
                        Vec3 sideResult;
                        Vec3 sideStart;
                        Vec3 sideStep;
                        Vec3 sideDirection;
                        sideDirection = direction;
                        sideStep = *ScaleVec(&sideDirection, distance);
                        sideStart = start;
                        sideResult = *AddToVec(&sideStart, sideStep);
                        CopyVec(&sweepEnd, &sideResult);
                    } else {
                        Vec3 lastPos;
                        lastPos = start;
                        CopyVec(&sweepEnd, &lastPos);
                        break;
                    }
                } else {
                    Vec3 slideCrossCopy;
                    Vec3 slideCross;
                    Vec3 slideResult;
                    Vec3 slideStart;
                    Vec3 slideStep;
                    Vec3 slideDirection;
                    NormalizeVec(&cross);
                    slideCross = cross;
                    VEC_CrossProduct(&slideCross, &normal, &slideCross);
                    slideCrossCopy = slideCross;
                    CopyVec(&direction, &slideCrossCopy);
                    NormalizeVec(&direction);
                    slideDirection = direction;
                    slideStep = *ScaleVec(&slideDirection, distance);
                    slideStart = start;
                    slideResult = *AddToVec(&slideStart, slideStep);
                    CopyVec(&sweepEnd, &slideResult);
                }
            }
            tries++;
        }
        NopMapCollProbe(*character);
    }
    sweepEnd.y = height;
    *result = sweepEnd;
    return blocked;
}

// Keeps the last three positions, dropping the oldest.
void PushRecentPosition(Player *character, Vec3 *position) {
    s32 i;
    u8 count;
    if (character->mKind != 1) {
        return;
    }
    count = character->mRecentPositionCount;
    if (count != 0 && position->x == character->mRecentPositions[count - 1].mX &&
        position->z == character->mRecentPositions[count - 1].mZ) {
        return;
    }
    if (count < 3) {
        character->mRecentPositions[count].mX = position->x;
        character->mRecentPositions[character->mRecentPositionCount].mZ = position->z;
        character->mRecentPositionCount = character->mRecentPositionCount + 1;
        return;
    }
    for (i = 0; i < 2; i++) {
        character->mRecentPositions[i].mX = character->mRecentPositions[i + 1].mX;
        character->mRecentPositions[i].mZ = character->mRecentPositions[i + 1].mZ;
    }
    character->mRecentPositions[2].mX = position->x;
    character->mRecentPositions[2].mZ = position->z;
}

BOOL PopRecentPosition(Player *character, Vec3 *position) {
    if (character->mRecentPositionCount == 0) {
        return FALSE;
    }
    character->mRecentPositionCount = character->mRecentPositionCount - 1;
    position->x = character->mRecentPositions[character->mRecentPositionCount].mX;
    position->z = character->mRecentPositions[character->mRecentPositionCount].mZ;
    position->y = 0;
    return TRUE;
}

BOOL PushPlayerOutOfCharacters(Player *character, Vec3 *newPosition, Vec3 *pushedPosition) {
    if (character->mKind == 1) {
        if (PushOutOfCharacters(*character, newPosition, pushedPosition) != FALSE) {
            return TRUE;
        }
    }
    return FALSE;
}

// Moves a player one frame, stopping at characters and walls and firing map triggers.
void Player::UpdateMovement() {
    BOOL flag;
    s32 state;
    s32 collision;
    BOOL skipsCollision;
    BOOL isStill;
    BOOL isSameXz;
    BOOL check;
    BOOL isMember;
    Vec3 *position;
    if (mKind == 2) {
        UpdateNpcWallPass(this);
    }
    mHit = 0;
    if (ShouldSkipUpdate(this) != FALSE) {
        return;
    }
    if (mUpdateHeld != 0) {
        return;
    }
    position = GetPosition();
    mPrevPos.x = position->x;
    mPrevPos.y = position->y;
    mPrevPos.z = position->z;
    Vec3 oldPos = *GetPosition();
    Vec3 nextPos = ComputeCharacterNextPos(this);
    Vec3 wantedPos = nextPos;
    Vec3 resultPos;
    Vec3 pushedPos;
    Vec3 recentPos;
    mPushedByCharacter = PushPlayerOutOfCharacters(this, &nextPos, &wantedPos);
    // Walls are skipped for a non-player character standing still outside the party, or a stuck member.
    flag = FALSE;
    if (mKind == 2) {
        skipsCollision = TRUE;
        isStill = FALSE;
        isSameXz = FALSE;
        check = FALSE;
        isMember = GetMemberIndex() != 255 ? TRUE : FALSE;
        if (isMember == 0) {
            if (oldPos.x == wantedPos.x) {
                check = TRUE;
            }
        }
        if (check != 0) {
            if (oldPos.z == wantedPos.z) {
                isSameXz = TRUE;
            }
        }
        if (isSameXz != 0) {
            if (oldPos.y == wantedPos.y) {
                isStill = TRUE;
            }
        }
        if (isStill == 0) {
            check = FALSE;
            isMember = GetMemberIndex() != 255 ? TRUE : FALSE;
            if (isMember != 0) {
                if (mPassingWalls != 0) {
                    check = TRUE;
                }
            }
            if (check == 0) {
                skipsCollision = FALSE;
            }
        }
        if (skipsCollision != 0) {
            flag = TRUE;
        }
    }
    if (flag != 0) {
        MoveWithoutCollision(*this, &oldPos, &wantedPos, &resultPos);
    } else {
        // How walls are handled depends on the state: slide, step around, stop, or ignore them.
        state = mState;
        if (state == PLAYER_STATE_REST || state == PLAYER_STATE_TURN || state == PLAYER_STATE_WALK ||
            state == PLAYER_STATE_RUN || state == PLAYER_STATE_RUN_DECEL || state == PLAYER_STATE_LADDER ||
            state == 8 || state == PLAYER_STATE_ARRIVE_WAIT || state == PLAYER_STATE_WALK_IN || state == 0x36 ||
            state == PLAYER_STATE_SLIDE_IN || (u32) (state - PLAYER_STATE_RIDE_MOUNT) <= 2) {
            collision =
                GetProbeCollisionBitsAt(*this, &oldPos, (MAP_ATTR_FLOW | MAP_ATTR_FLOW_KIND | MAP_ATTR_FLOW_DIR));
            collision = (collision & MAP_ATTR_FLOW) != 0 ? collision : 0;
            if ((collision & MAP_ATTR_FLOW) != 0) {
                mHit = MoveAndSlideAlongWalls(*this, &oldPos, &wantedPos, &resultPos);
            } else {
                mHit = MoveAndSidestepAtWalls(*this, &oldPos, &wantedPos, &resultPos);
            }
        } else if (state == PLAYER_STATE_DAMAGE || state == PLAYER_STATE_RIDE_DAMAGE || (u32) (state - 48) <= 2) {
            mHit = MoveAndStopAtHit(*this, &oldPos, &wantedPos, &resultPos);
        } else if (state == PLAYER_STATE_AUTO_RUN) {
            mHit = MoveAndSlideToFreeSide(this, oldPos, wantedPos, &resultPos);
        } else {
            MoveWithoutCollision(*this, &oldPos, &wantedPos, &resultPos);
        }
    }
    // Squeezed between a wall and a character: stay put, or step back if not moving anyway.
    flag = PushPlayerOutOfCharacters(this, &oldPos, &pushedPos);
    if (mHit != 0 && (mPushedByCharacter != 0 || flag != 0)) {
        if (oldPos.x == nextPos.x && oldPos.z == nextPos.z && PopRecentPosition(this, &recentPos) != FALSE) {
            resultPos.x = recentPos.x;
            resultPos.y = wantedPos.y;
            resultPos.z = recentPos.z;
        } else {
            resultPos.x = oldPos.x;
            resultPos.y = wantedPos.y;
            resultPos.z = oldPos.z;
        }
    } else if (flag == 0) {
        PushRecentPosition(this, &resultPos);
    }
    EnumInt stateId = (EnumInt) mState;
    if (gPlayerStateFlags[stateId].mFlags[2] != 0) {
        if (TryPassTriggersAndMapEntries(this, &oldPos, &resultPos) == FALSE) {
            resultPos.x = oldPos.x;
            resultPos.y = wantedPos.y;
            resultPos.z = oldPos.z;
        }
    }
    mPos.x = resultPos.x;
    mPos.y = resultPos.y;
    mPos.z = resultPos.z;
}

BOOL ModeBase::RequestMapChangeByEntry(s32 playerIndex, s32 mapId, s32 recordIndex) {
    return FALSE;
}

BOOL ModeMgr::RequestMapChangeByEntry(s32 playerIndex, s32 mapId, s32 recordIndex) {
    if (mCurrentMode == NULL) {
        return FALSE;
    }
    return mCurrentMode->RequestMapChangeByEntry(playerIndex, mapId, recordIndex);
}

// Runs move triggers and map entries for a player's move; FALSE when one of them stops the move.
BOOL TryPassTriggersAndMapEntries(Player *character, Vec3 *oldPos, Vec3 *newPos) {
    s32 moveY;
    s32 moveX;
    Map *map;
    u8 mayChangeMap;
    u8 mayChangeKind100;
    u8 fireTriggers;
    s32 entryIndex;
    MapCollEntry *entry;
    s32 heading;
    BOOL isEntryDirection;
    map = character->mAccessMap;
    if (character->mKind != 1) {
        return TRUE;
    }
    if (character->mControl != NULL) {
        return TRUE;
    }
    mayChangeMap = gPlayerStateFlags[character->mState].mFlags[4];
    mayChangeKind100 = gPlayerStateFlags[character->mState].mFlags[5];
    fireTriggers = gPlayerStateFlags[character->mState].mFlags[3];
    if (CheckMoveTriggers(gMissionState, character->mPartyIndex, map, oldPos, newPos, fireTriggers) != FALSE) {
        return FALSE;
    }
    if (map != NULL) {
        if (IsProbeCellOverridden(*character, oldPos) == FALSE) {
            entryIndex = GetMapCollEntryIndexAt(oldPos);
            if (entryIndex != 0) {
                entry = map->GetMapCollEntry(entryIndex);
                if (entry->mKind != 0x69 && entry->mVariant != 0x69) {
                    moveY = GetCharacterMoveY(character);
                    moveX = GetCharacterMoveX(character);
                    heading = character->GetHeading();
                    isEntryDirection = IsMovingInEntryDirection(entry->mDirection, moveY, moveX, heading);
                    if (isEntryDirection != 0) {
                        if (mayChangeMap == 0) {
                            return FALSE;
                        }
                        return gModeMgr->RequestMapChangeByEntry(character->mPartyIndex, map->mMapId, entryIndex);
                    }
                }
            }
        }
        if (IsProbeCellOverridden(*character, newPos) == FALSE) {
            entryIndex = GetMapCollEntryIndexAt(newPos);
            if (entryIndex != 0) {
                entry = map->GetMapCollEntry(entryIndex);
                if (entry->mKind == 0x69 || entry->mVariant == 0x69) {
                    if (GetVariable(gMissionState, 0x100000) > 0) {
                        if (mayChangeMap != 0) {
                            gModeMgr->RequestMapChangeByEntry(character->mPartyIndex, map->mMapId, entryIndex);
                        }
                        return FALSE;
                    }
                } else if (entry->mDirection == 8) {
                    if (mayChangeMap != 0 || (mayChangeKind100 != 0 && entry->mKind == 100)) {
                        return gModeMgr->RequestMapChangeByEntry(character->mPartyIndex, map->mMapId, entryIndex) !=
                                       FALSE
                                   ? TRUE
                                   : FALSE;
                    }
                    return FALSE;
                }
            }
        }
    }
    return TRUE;
}

// Reports each overlap with an enabled hit area of another owner that targets this character.
void Player::CollideWithHitAreas() {
    if (mHitAreaEnabled == 0) {
        return;
    }
    if (mInvincible != 0) {
        return;
    }
    if (mHitDisabled != 0) {
        return;
    }
    if (mNoHitTimer != 0) {
        return;
    }
    HitAreaList *hitAreas = &gMapMgr->mCurrentMap->mHitAreas.mActiveList;
    if (hitAreas == NULL) {
        return;
    }
    if (mKind == 1) {
        HitArea *area;
        for (area = hitAreas->mHead; area != NULL; area = GetNextHitArea(area)) {
            if ((area->mFlags & HIT_AREA_FLAG_ENABLED) != 0) {
                Character *owner = area->mOwner.GetCharacter();
                if (owner != this) {
                    if ((area->mTargetMask & HIT_AREA_TARGET_PLAYER) != 0) {
                        RefreshCollisionShape(*this);
                        if (DoShapesOverlap(area, &mShape) != FALSE) {
                            CallOwnerOnHit(area, this);
                            ApplyHitArea(area);
                        }
                    }
                }
            }
        }
    } else if (mKind == 2) {
        HitArea *area;
        for (area = hitAreas->mHead; area != NULL; area = GetNextHitArea(area)) {
            if ((area->mFlags & HIT_AREA_FLAG_ENABLED) != 0) {
                Character *owner = area->mOwner.GetCharacter();
                if (owner != this) {
                    if ((area->mTargetMask & HIT_AREA_TARGET_NPC) != 0) {
                        RefreshCollisionShape(*this);
                        if (DoShapesOverlap(area, &mShape) != FALSE) {
                            CallOwnerOnHit(area, this);
                            ApplyHitArea(area);
                        }
                    }
                }
            }
        }
    }
}

s32 Player::StopAndEnterState11() {
    mVerticalVelocity = 0;
    ClearVelocity();
    EnterState11();
    return 1;
}

BOOL ModeBase::RequestMapChangeWithArrival(s32 playerIndex, s32 mapId, const char *recordName, s32 arrivalKind) {
    return FALSE;
}

BOOL ModeMgr::RequestMapChangeWithArrival(s32 playerIndex, s32 mapId, const char *recordName, s32 arrivalKind) {
    if (mCurrentMode == NULL) {
        return FALSE;
    }
    return mCurrentMode->RequestMapChangeWithArrival(playerIndex, mapId, recordName, arrivalKind);
}

BOOL ModeBase::RequestIndexedMapChange(s32 playerIndex, s32 mapIndex, s32 recordIndex, bool usesRecord) {
    return FALSE;
}

BOOL ModeMgr::RequestIndexedMapChange(s32 playerIndex, s32 mapIndex, s32 recordIndex, bool usesRecord) {
    if (mCurrentMode == NULL) {
        return FALSE;
    }
    return mCurrentMode->RequestIndexedMapChange(playerIndex, mapIndex, recordIndex, usesRecord);
}

s32 Player::RequestSpawnMapChange(s32 spawnId) {
    Map *map = mAccessMap;
    s32 requested = 0;
    if (spawnId != -1) {
        MapChangeSpawnView *spawn = (MapChangeSpawnView *) GetObjectSpawn(map->mSpawnMgr, spawnId);
        if (spawn != NULL) {
            MapChangeOption *option = spawn->mOption;
            if (option != NULL && option->mMapId != 0 && option->mRecordName != NULL) {
                requested = gModeMgr->RequestMapChangeWithArrival(mPartyIndex, option->mMapId, option->mRecordName, 1);
            }
        }
    }
    if (requested == 0) {
        requested = gModeMgr->RequestIndexedMapChange(mPartyIndex, map->mMapId, 1, 0);
    }
    if (requested != 0) {
        gModeMgr->StartMainFadeToBlack(10);
    }
    return requested;
}

// Stops and holds until a later call ends the hold.
s32 Player::HoldInStandState() {
    mVerticalVelocity = 0;
    ClearVelocity();
    EnterStandHoldState();
    mStateHeld = TRUE;
    return 1;
}

s32 Player::HoldInCatchState() {
    mVerticalVelocity = 0;
    ClearVelocity();
    EnterCatchHoldState();
    mStateHeld = TRUE;
    return 1;
}

s32 Player::StopAndEnterDropWaitState() {
    mVerticalVelocity = 0;
    ClearVelocity();
    EnterDropWaitState();
    return 1;
}

s32 Player::EndStateHoldAndRemove(Character *character) {
    EnterRestState();
    character->mCharacterFlags |= CHARACTER_FLAG_DELETE_REQUESTED;
    mStateHeld = FALSE;
    return 1;
}

s32 Player::EndStateHold(Character *character) {
    mStateHeld = FALSE;
    return 1;
}

// TRUE once a hold has ended.
BOOL Player::IsStateHoldOver() {
    return mStateHeld == 0 ? TRUE : FALSE;
}

s32 Player::StopAndEnterFallHideState() {
    mVerticalVelocity = 0;
    ClearVelocity();
    EnterFallHideState();
    return 1;
}

// The jump gravity is capped at twice the deceleration that the move speed is derived from.
s32 Player::StartLaunchToward(Vec3 *goal) {
    mVerticalVelocity = 0;
    ClearVelocity();
    Vec3 offset;
    offset.x = goal->x;
    offset.y = goal->y;
    offset.z = goal->z;
    SubtractVec(&offset, GetPosition());
    offset.y = 0;
    s32 distance = VEC_Mag(&offset);
    s32 deceleration = (mPlayerParams->mJumpMoveDecel << 9) / 3600;
    mJumpMoveSpeed = FX_Sqrt(MUL_FIXED12_ROUNDED(distance << 1, deceleration));
    mLandingPos.x = goal->x;
    mLandingPos.y = goal->y;
    mLandingPos.z = goal->z;
    mJumpRiseSpeed = mJumpMoveSpeed;
    PlayerParams *params = mPlayerParams;
    s32 maxGravity = (params->mJumpMoveDecel << 9) / 3600 * 2;
    s32 gravity = (params->mJumpMoveGravityMax << 9) / 3600;
    if (gravity >= maxGravity) {
        mJumpGravity = maxGravity;
    } else {
        mJumpGravity = gravity;
    }
    mJumpHeight = 0;
    SetDamageFlash(TRUE);
    EnterLaunchState(goal);
    return 1;
}

BOOL Player::StartRide(Character *pokemon) {
    s32 rideKind;
    s32 pokemonId = pokemon->GetCharacterId();
    if (pokemonId == SPECIES_DODO) {
        rideKind = PLAYER_RIDE_KIND_DODO;
    } else if (pokemonId == SPECIES_DODORIO) {
        rideKind = PLAYER_RIDE_KIND_DODORIO;
    } else if (pokemonId == SPECIES_LAPLACE) {
        rideKind = PLAYER_RIDE_KIND_LAPLACE;
    } else {
        rideKind = PLAYER_RIDE_KIND_NONE;
    }
    SetCharacterHandle(&mRideHandle, pokemon);
    if (rideKind != PLAYER_RIDE_KIND_LAPLACE) {
        Vec3 position = *GetPosition();
        position.z -= 0x200;
        SetRunControl(gCharacterMgr, pokemon, &position);
        pokemon->mDisabled = 1;
        pokemon->mFlags &= ~COLLISION_FLAG_SOLID;
    }
    mVerticalVelocity = 0;
    ClearVelocity();
    s32 heading;
    if (mAnimator.mAngle > 0) {
        heading = 0x25b3;
    } else {
        heading = -0x25b3;
    }
    if (rideKind != PLAYER_RIDE_KIND_LAPLACE) {
        EnterRideWaitState();
    } else {
        EnterLaplaceJumpOnState();
    }
    SetupRide(rideKind, TRUE);
    SetCharacterHeading(this, heading);
    SetRideHeading(heading);
    return TRUE;
}

Character *Player::PlaceRidePokemon() {
    Character *pokemon;
    pokemon = mRideHandle.GetCharacter();
    if (pokemon) {
        s32 index = FindMemberIndex(&gGameData->mParties[mPartyIndex], pokemon);
        Party *party = &gGameData->mParties[mPartyIndex];
        if (party->mMembers[index].mKind == 1) {
            party->mMembers[index].mData.mRidden = 0;
        }
        pokemon->LeaveOutOfPlayState();
        pokemon->SetPosition(GetPosition());
    } else {
        PokemonSpawnParams spawn;
        switch (mRideKind) {
            case PLAYER_RIDE_KIND_DODO:
                spawn.mSpecies = SPECIES_DODO;
                break;
            case PLAYER_RIDE_KIND_DODORIO:
                spawn.mSpecies = SPECIES_DODORIO;
                break;
        }
        spawn.mKind = POKEMON_KIND_FIELD;
        spawn.mPokemonFlags = 0;
        spawn.mPosition = *GetPosition();
        spawn.mPosition.z += 0x200;
        spawn.mHeading = 0;
        spawn.mSpawnMapId = 0;
        spawn.mSpawnId = -1;
        spawn.mPartyIndex = 0;
        spawn.mSourcePokemon = NULL;
        pokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&spawn, mAccessMap);
        SetWaitControl(gCharacterMgr, pokemon);
    }
    return pokemon;
}

static inline BOOL IsMemberRidden(Party *party, s32 index) {
    s32 found = 0;
    if (party->mMembers[index].mKind == 1 && party->mMembers[index].mData.mRidden != 0) {
        found = 1;
    }
    return found;
}

BOOL Player::StopRide(Vec3 *goal, BOOL isAnimated, s32 ridePokemonLeaves) {
    mRidePokemonLeaves = ridePokemonLeaves;
    SetCharacterHandle(&mRideHandle, NULL);
    if (mKind == 1) {
        Party *party = &gGameData->mParties[mPartyIndex];
        s32 count = party->mMemberCount;
        s32 i;
        for (i = 0; i < count; i++) {
            if (IsMemberRidden(&gGameData->mParties[mPartyIndex], i)) {
                SetCharacterHandle(&mRideHandle, GetMemberCharacter(party, i));
                break;
            }
        }
    }
    if (isAnimated) {
        if (mRideKind == PLAYER_RIDE_KIND_LAPLACE) {
            EnterLaplaceJumpOffState(goal);
        } else {
            EnterRideJumpOffState();
        }
    } else {
        PlaceRidePokemon();
        ReleaseRide();
        EnterRestState();
    }
    return TRUE;
}

void Player::StartPose(BOOL isHeld) {
    EnumInt state = (EnumInt) mState;
    if (gPlayerStateFlags[state].mFlags[11] != 0) {
        if (isHeld) {
            TryEnterState(PLAYER_STATE_HELD_POSE);
        } else {
            TryEnterState(PLAYER_STATE_POSE);
        }
    }
}

void Player::StopPose() {
    if ((u32) (mState - PLAYER_STATE_POSE) > 1) {
        return;
    }
    ReleaseExtraBillboard();
    mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
    EnterRestState();
}

void Player::SetSecondPose(BOOL isOn) {
    if (isOn) {
        TryEnterState(PLAYER_STATE_SECOND_POSE);
    } else {
        TryEnterState(PLAYER_STATE_REST);
    }
}

s32 Player::StartCharacterJump() {
    return EnterCharacterJumpState();
}

void Player::StopCharacterJump() {
    EnterLandingState(10);
}

BOOL Player::HasMapIcon() {
    if (mKind == 1) {
        return TRUE;
    }
    if (mKind == 2) {
        if (GetMemberIndex() == 0xff) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL Player::StartHover(s32 param_1) {
    if (param_1 == 0) {
        param_1 = 0x2000;
    }
    EnterHoverState();
    mUnk_6e8 = param_1;
    return TRUE;
}

void Player::StartPendingLadderClimb() {
    s32 state = mState;
    if (state == PLAYER_STATE_LADDER_WAIT) {
        FaceDownAndDisableTurn();
        EnterLadderState();
        mFgmHandles[0].Play(GetLadderStepFgm(GetProbeTerrainAt(*this, GetPosition())));
    } else if (state == PLAYER_STATE_LADDER_DOWN_WAIT) {
        FaceDownAndDisableTurn();
        EnterLadderDownState();
    }
}

BOOL ModeBase::TryRequestCaptureAt(s32 player, Vec3 *position, Character *character) {
    return FALSE;
}

BOOL ModeMgr::TryRequestCaptureAt(s32 player, Vec3 *position, Character *character) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->TryRequestCaptureAt(player, position, character);
    }
    return FALSE;
}

BOOL ModeBase::ForceCaptureAt(s32 player, Vec3 *position, Character *character) {
    return FALSE;
}

BOOL ModeMgr::ForceCaptureAt(s32 player, Vec3 *position, Character *character) {
    if (mCurrentMode != NULL) {
        return mCurrentMode->ForceCaptureAt(player, position, character);
    }
    return FALSE;
}

// Reacts to a shape that touches the player; what happens depends on the attack's hit kind.
void Player::OnCollide(CollCommon *other) {
    Player *self = this;
    u8 type = other->mKindBits;
    s32 knockbackSpeed;
    Vec3 push;
    Vec3 midpoint;
    Vec3 selfPos;
    Vec3 hitPos;
    if (self->mKind == 1) {
        if (self->mInvincible != 0) {
            return;
        }
        if (self->mHitDisabled != 0) {
            return;
        }
        if (self->mNoHitTimer != 0) {
            return;
        }
        // Only an attack shape that is allowed to hit players counts.
        if (type == 2) {
            if (other->CanCollideWithPlayer() != FALSE) {
                return;
            }
        }
        if (type != 32) {
            return;
        }
        if (other->CanCollideWithPlayer() == FALSE) {
            return;
        }
        if (self->mAccessMap == NULL) {
            return;
        }
        MapParams *mapRecord = self->mAccessMap->mParams;
        s32 isHitIgnored;
        if (mapRecord) {
            isHitIgnored = mapRecord->mPlayerActionsDisabled != 0;
        } else {
            isHitIgnored = 0;
        }
        if (isHitIgnored) {
            return;
        }
        u8 hitKind = other->mHitKind;
        Character *source = other->mOwner;
        // Each kind of hit is taken only in the states that allow it.
        if (hitKind == HIT_KIND_CAPTURE) {
            EnumInt state = (EnumInt) self->mState;
            if (gPlayerStateFlags[state].mFlags[7] == 0) {
                return;
            }
            if (self->mCharacterFlags & 0x80000) {
                return;
            }
            if (source->mCharacterFlags & 0x80000) {
                return;
            }
            Party *party = &gGameData->mParties[self->mPartyIndex];
            gModeMgr->TryRequestCaptureAt(self->mPartyIndex, &party->mCameraGoal, source);
            self->mNoHitTimer = 60;
        } else if (hitKind == HIT_KIND_KNOCKBACK) {
            EnumInt state = (EnumInt) self->mState;
            if (gPlayerStateFlags[state].mFlags[8] == 0) {
                return;
            }
            push.z = 0;
            push.y = 0;
            push.x = 0;
            // Push away along the attacker's direction, or from the shape when there is no attacker.
            if (source) {
                source->GetStoredOrPlayerDirection(&push, &knockbackSpeed);
                knockbackSpeed =
                    MUL_FIXED12_ROUNDED(knockbackSpeed, (self->mPlayerParams->mKnockbackScalePercent << 12) / 100);
            } else {
                Vec3 *selfShapePos = self->GetShapePosition();
                selfPos.x = selfShapePos->x;
                selfPos.y = selfShapePos->y;
                selfPos.z = selfShapePos->z;
                CopyVec(&push, &selfPos);
                Vec3 *otherShapePos = other->GetShapePosition();
                hitPos.x = otherShapePos->x;
                hitPos.y = otherShapePos->y;
                hitPos.z = otherShapePos->z;
                SubtractFromVec(&push, hitPos);
                push.y = 0;
                knockbackSpeed = (self->mPlayerParams->mKnockbackSpeed << 12) / 100;
            }
            if (IsZeroVec(&push) == FALSE) {
                ResizeVec(&push, knockbackSpeed);
                push.y = (self->mPlayerParams->mKnockbackRiseSpeed << 9) / 60;
                if (self->mRideKind != PLAYER_RIDE_KIND_NONE) {
                    self->EnterRideDamageState(&push, (self->mPlayerParams->mKnockbackGravity << 9) / 3600);
                } else {
                    self->EnterDamageState(&push, (self->mPlayerParams->mKnockbackGravity << 9) / 3600);
                }
            } else {
                if (self->mRideKind != PLAYER_RIDE_KIND_NONE) {
                    self->EnterRideDamageStateStill();
                } else {
                    self->EnterDamageStateStill();
                }
            }
            self->SetDamageFlash(TRUE);
            self->mUpdateHoldTimer = self->mPlayerParams->mKnockbackHoldFrameCount;
            s32 invincibleFrameCount = self->mPlayerParams->mKnockbackInvincibleFrameCount;
            self->mInvincibleTimer = invincibleFrameCount;
            if (invincibleFrameCount > 0) {
                self->mInvincible = TRUE;
            } else {
                self->mInvincible = FALSE;
            }
        } else if (hitKind == HIT_KIND_FORCED_CAPTURE) {
            EnumInt state = (EnumInt) self->mState;
            if (gPlayerStateFlags[state].mFlags[9] == 0) {
                return;
            }
            if (source == NULL) {
                return;
            }
            Vec3 *selfShapePos = self->GetShapePosition();
            midpoint.x = selfShapePos->x;
            midpoint.y = selfShapePos->y;
            midpoint.z = selfShapePos->z;
            // Start the capture halfway between the player and the shape.
            AddCopyToVec(&midpoint, *other->GetShapePosition());
            ScaleVec(&midpoint, 0x800);
            gModeMgr->ForceCaptureAt(self->mPartyIndex, &midpoint, source);
            self->mNoHitTimer = 3;
        } else if (hitKind == HIT_KIND_PLAYER_LAUNCH) {
            EnumInt state = (EnumInt) self->mState;
            if (gPlayerStateFlags[state].mFlags[10] == 0) {
                return;
            }
            if (source == NULL) {
                return;
            }
            if (source->TryStartPlayerLaunch(self) != FALSE) {
                self->StopAndEnterFallHideState();
            }
        }
    } else if (self->mKind == 2) {
        // A non-player character only starts captures, and only when flagged for it.
        if ((self->mCharacterFlags & 0x80000) == 0) {
            return;
        }
        if (self->mInvincible != 0) {
            return;
        }
        if (self->mHitDisabled != 0) {
            return;
        }
        if (self->mNoHitTimer != 0) {
            return;
        }
        if (type != 32) {
            return;
        }
        if (other->CanCollideWithPlayer() == FALSE) {
            return;
        }
        u8 hitKind = other->mHitKind;
        Character *source = other->mOwner;
        if (hitKind != HIT_KIND_CAPTURE) {
            if (hitKind != HIT_KIND_KNOCKBACK) {
                return;
            }
        }
        {
            EnumInt state = (EnumInt) self->mState;
            if (gPlayerStateFlags[state].mFlags[7] != 0) {
                ModeMgr *modeMgr = gModeMgr;
                modeMgr->TryRequestCaptureAt(self->mPartyIndex, self->GetPosition(), source);
            }
        }
    }
}
