#include "Pokemon/states_heal_and_hold.h"
#include "Menu/hp_gauge.h"
#include "Pokemon/capture_blocked_clear.h"
#include "Pokemon/pokemon_hit.h"
#include "Pokemon/state_set.h"
#include "Effect/plain_effect_spawn.h"
#include "Pokemon/face_heading.h"
#include "Pokemon/effects_c9_ca.h"
#include "Pokemon/facing_get.h"
#include "Pokemon/facing_set.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Math/wrap_radians.h"
#include "Effect/effect_handle.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Pokemon/effect_d7_set.h"
#include "Pokemon/effect_e0_set.h"
#include "Effect/effect_emitter.h"
#include "Pokemon/fall_accel_and_speed_rate.h"
#include "Pokemon/pokemon_headings.h"
#include "Pokemon/pokemon_speeds.h"
#include "Pokemon/sized_effect_fb.h"
#include "Pokemon/pokemon_movement.h"
#include "Pokemon/focus_position.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/pokemon.h"
#include "Capture/capture_line_class.h"
#include "Sound/stream_and_waza_sound.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Character/character_mgr.h"
#include "Map/map.h"
#include "Weather/map_weather_layers.h"
#include "Menu/menu_screens.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Collision/coll_common.h"
#include "Mode/mode_mgr_classes.h"
#include "Sound/sound_mgr.h"

#pragma thumb on

// Hops once, then runs between picked points until the count ends.
void Pokemon::UpdateHopThenRunState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            mStateCounter = mStateValue;
            if (ShouldSkipHop() != FALSE) {
                mStep = 2;
            } else {
                mVelocityY = 0x1000;
                velocity->y = velocity->y + mVelocityY;
                mStep = 1;
            }
            break;
        case 1:
            mVelocityY = mVelocityY - 0x199;
            velocity->y = mVelocityY;
            if (velocity->y + GetPosition()->y <= 0) {
                velocity->y = -GetPosition()->y;
                if (mStateCounter == 0) {
                    mHopHitIgnoreTimer = 60;
                    SetAnimation(POKEMON_ANIM_STAND);
                    SetState(POKEMON_STATE_DECIDE);
                } else {
                    mStateTimer = 30;
                    ResetMoveState();
                    PickMoveTarget(this);
                    mStep = 2;
                }
            } else if ((mUpdateFrames & 7) == 0) {
                SpawnSizedEffectfb();
            }
            break;
        case 2:
            if (AdvanceMove(velocity, ScaleBySpeedRate(0x300)) != 0) {
                mStateTimer = 0;
            }
            if (mStateTimer == 0) {
                mStep = 1;
            }
            mHeading = GetTargetHeading();
            FaceHeading();
            break;
    }
    mToonShaded = (mUpdateFrames & 3) == 0 ? 1 : 0;
    if (mStateCounter != 0) {
        mStateCounter--;
    }
}

// Turns away and hops back, or slides back where it should not hop, flickering as it goes.
void Pokemon::UpdateHopBackState(Vec3 *velocity) {
    s32 speed = ScaleBySpeedRate(0x100);
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            mHeading = WrapRadians(mHeading + RADIANS_HALF_TURN);
            FaceHeading();
            if (ShouldSkipHop() != FALSE) {
                mStep = 10;
            } else {
                mVelocityY = 0xbb8;
                velocity->y = velocity->y + mVelocityY;
                mStep = 1;
            }
            break;
        case 1:
            mVelocityY = mVelocityY - 0x190;
            AddHeadingStep(velocity, speed, mHeading);
            velocity->y = mVelocityY;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                mStep = 100;
            } else if ((mUpdateFrames & 7) == 0) {
                SpawnSizedEffectfb();
            }
            break;
        case 10:
            AddHeadingStep(velocity, speed, mHeading);
            if (mStateTimer == 0) {
                velocity->y = -GetPosition()->y;
                mStep = 100;
            } else if ((mUpdateFrames & 7) == 0) {
                SpawnSizedEffectfb();
            }
            break;
        case 100:
            if (*(const u32 *) &mPokemonFlags & 0x800) {
                mPokemonFlags &= ~0x800;
                mConditionTimer = 0;
            }
            mHopHitIgnoreTimer = 40;
            SetAnimation(POKEMON_ANIM_STAND);
            SetState(POKEMON_STATE_DECIDE);
            break;
    }
    mToonShaded = (mUpdateFrames & 3) == 0 ? 1 : 0;
}

// Is tossed up by a hit, lands, then thrashes from side to side until the time runs out.
void Pokemon::UpdateState59(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetAnimation(POKEMON_ANIM_STAND);
            SetMoveAnimation();
            mVelocityY = 0x555;
            velocity->y = velocity->y + mVelocityY;
            mStep = 1;
            break;
        case 1:
            mVelocityY = mVelocityY - 0x199;
            velocity->y = mVelocityY;
            velocity->x = mHitVelocity.x;
            velocity->z = mHitVelocity.z;
            if (velocity->y + GetPosition()->y < 0) {
                velocity->y = -GetPosition()->y;
                SetMoveAnimation();
                mAnim.mStepsPerCall = 2;
                mStateCounter = mStateValue;
                mStateTimer = 0;
                SetEffectca(TRUE);
                mStep = 10;
            }
            break;
        case 10:
            if (mStateTimer == 0) {
                s32 facing = GetFacing();
                mStateTimer = 30;
                s32 newFacing =
                    facing == POKEMON_FACING_DOWN_LEFT ? POKEMON_FACING_DOWN_RIGHT : POKEMON_FACING_DOWN_LEFT;
                SetFacing(newFacing);
                mHeading = GetFacingHeading(newFacing);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect7a();
            }
            if (mStateCounter != 0) {
                mStateCounter--;
                if (mStateCounter == 0) {
                    SetEffectca(FALSE);
                    SetAnimation(POKEMON_ANIM_STAND);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
    mToonShaded = (mUpdateFrames & 3) == 0 ? 1 : 0;
}

// Thrashes from side to side on the ground until the time runs out, without being tossed first.
void Pokemon::UpdateState60(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            velocity->y = -GetPosition()->y;
            mAnim.mStepsPerCall = 2;
            mStateCounter = mStateValue;
            mStateTimer = 0;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                s32 facing = GetFacing();
                mStateTimer = 30;
                s32 newFacing =
                    facing == POKEMON_FACING_DOWN_LEFT ? POKEMON_FACING_DOWN_RIGHT : POKEMON_FACING_DOWN_LEFT;
                SetFacing(newFacing);
                mHeading = GetFacingHeading(newFacing);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect7a();
            }
            if (mStateCounter != 0) {
                mStateCounter--;
                if (mStateCounter == 0) {
                    SetEffecte0(FALSE);
                    SetAnimation(POKEMON_ANIM_STAND);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
    if ((mStateCounter & 0x3f) == 0) {
        Vec3 position;
        Vec3 *source = GetShapePosition();
        position.x = source->x;
        position.y = source->y;
        position.z = source->z;
        EffectHandle effectHandle;
        SetEffectHandle(&effectHandle,
                        SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0xa5, 0, &position, 0, 0, 0xffff, 0, 0, 6));
    }
}

// Drops to the ground, swaps between two facings and ends after mStateValue frames, never when 0.
void Pokemon::UpdateState61(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            velocity->y = -GetPosition()->y;
            mAnim.mStepsPerCall = 2;
            mStateCounter = mStateValue;
            mStateTimer = 0;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                s32 facing = GetFacing();
                mStateTimer = 30;
                s32 newFacing =
                    facing == POKEMON_FACING_DOWN_LEFT ? POKEMON_FACING_DOWN_RIGHT : POKEMON_FACING_DOWN_LEFT;
                SetFacing(newFacing);
                mHeading = GetFacingHeading(newFacing);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect7a();
            }
            if (mStateCounter != 0) {
                mStateCounter--;
                if (mStateCounter == 0) {
                    SetEffectd7(FALSE);
                    SetAnimation(POKEMON_ANIM_STAND);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
}

// As UpdateState61, but with no drop to the ground and no animation reset at the end.
void Pokemon::UpdateState63(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            ClearCaptureBlockedFlag();
            SetMoveAnimation();
            mAnim.mStepsPerCall = 2;
            mStateCounter = mStateValue;
            mStateTimer = 0;
            mStep = 1;
            break;
        case 1:
            if (mStateTimer == 0) {
                s32 newFacing;
                s32 facing = GetFacing();
                mStateTimer = 30;
                newFacing = facing == POKEMON_FACING_DOWN_LEFT ? POKEMON_FACING_DOWN_RIGHT : POKEMON_FACING_DOWN_LEFT;
                SetFacing(newFacing);
                mHeading = GetFacingHeading(newFacing);
            }
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect7a();
            }
            if (mStateCounter != 0) {
                mStateCounter--;
                if (mStateCounter == 0) {
                    SetEffectc9(FALSE);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
}

// An effect circles the character while it turns.
void Pokemon::UpdateOrbitingEffectState(Vec3 *velocity) {
    Vec3 effectPosition;
    Vec3 *source = GetShapePosition();
    effectPosition.x = source->x;
    effectPosition.y = source->y;
    effectPosition.z = source->z;
    switch (mStep) {
        case 0: {
            SetAnimation(POKEMON_ANIM_STAND);
            ClearCaptureBlockedFlag();
            mAnim.mFlags |= ANIM_FLAG_PAUSED;
            mStateTimer = mStateValue;
            StopEffects();
            EffectHandle effectHandle;
            SpawnPlainEffect(&effectHandle, this, 0x172, &effectPosition, NULL, NULL, 0xffff);
            mStateEffect.mEmitter = effectHandle.mEmitter;
            mStateEffect.mSerial = effectHandle.mSerial;
            mStateExtraValue = GetFacingHeading(mFacing);
            mStep = 1;
            break;
        }
        case 1: {
            if (mStateTimer == 0) {
                StopEffects();
                mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
                SetState(POKEMON_STATE_DECIDE);
            } else {
                s32 angle = mStateExtraValue;
                s32 sine;
                sine = LookupSin(angle);
                effectPosition.x += -(sine * 0x3000) >> 12;
                s32 absAngle = angle < 0 ? -angle : angle;
                effectPosition.z += FROM_FIXED12(-(gSinCosTable[RADIANS_SIN_COS_INDEX(absAngle) + 1] * 0x1800));
                SetEffectPos(&mStateEffect, &effectPosition);
                mStateExtraValue = WrapRadians(angle + 0x359);
                mHeading = mStateExtraValue;
                FaceHeading();
            }
            break;
        }
    }
}

#pragma thumb off
