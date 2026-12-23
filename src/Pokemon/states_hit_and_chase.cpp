#include "Pokemon/states_hit_and_chase.h"
#include "types.h"
#include "Graphics/screen_point.h"
#include "Sprite/anim_player.h"
#include "Character/character.h"
#include "Pokemon/pokemon.h"
#include "Math/sin_cos.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/player_distance.h"
#include "Pokemon/footstep_and_pair_effects.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Pokemon/state_retreat.h"
#include "Pokemon/capture_blocked_clear.h"
#include "Effect/effect_handle.h"
#include "Pokemon/state_record_effect.h"
#include "Pokemon/pokemon_hit.h"
#include "Pokemon/action_fields_reset.h"
#include "Pokemon/fall_accel_and_speed_rate.h"
#include "Math/map_random.h"
#include "Math/wrap_radians.h"
#include "Sound/stream_and_waza_sound.h"
#include "Capture/capture_line_class.h"
#include "Pokemon/sized_effect_14e.h"
#include "Character/character_mgr.h"
#include "Pokemon/condition2_effect.h"
#include "Pokemon/facing_get.h"
#include "Pokemon/facing_set.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Pokemon/effect_152_set.h"
#include "Pokemon/pokemon_movement.h"
#include "Pokemon/focus_position.h"
#include "Map/map_screen_position.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/pokemon_speeds.h"
#include "Pokemon/pokemon_headings.h"
#include "Pokemon/face_heading.h"
#include "Pokemon/anim_get.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/overhead_effect.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Pokemon/state_set.h"
#include "Player/player_position.h"
#include "Math/vector_arithmetic.h"
#include "fixed_arctangent.h"
#include "Map/map.h"
#include "Sound/sound_mgr.h"

#pragma thumb on

// Runs a chase: a short wind-up, then a run at the player or the line.
void Pokemon::UpdateChaseState(Vec3 *move) {
    s32 heading;
    s32 distance;
    Vec3 targetPos;
    Vec3 selfPos;
    Vec3 goalPos;
    BOOL outsideHomeArea = FALSE;
    Vec3 *playerPos;
    Vec3 *goal;
    s32 value;
    s32 moveResult;
    // Keep facing the target during the wind-up.
    if ((s32) mStep > 0 && (s32) mStep < 10) {
        if (mKind == POKEMON_KIND_FIELD) {
            TurnTowardPlayer();
        } else {
            if (mChaseEndsInEffect == 0 && FindLineEndInSight(this, &targetPos, &heading, &distance) != FALSE) {
                mTarget.x = targetPos.x;
                mTarget.y = targetPos.y;
                mTarget.z = targetPos.z;
            }
            TurnTowardTarget();
        }
    }
    switch (mStep) {
        case 0:
            mStateCounter = 0;
            SpawnOverheadEffect();
            PlaySpeciesStreamSound();
            ResetMoveState();
            // The wind-up animation depends on how the Pokemon moves.
            switch (mMoveKind) {
                case 15:
                    if (mChaseEndsInEffect != 0) {
                        SetMoveAnimation();
                        mStep = 10;
                    } else {
                        SetAnimation(POKEMON_ANIM_ABILITY);
                        mStateTimer = 60;
                        mStep = 1;
                    }
                    break;
                case 3:
                case POKEMON_MOVE_KIND_SLOWING:
                case 38:
                    if (mChaseEndsInEffect != 0) {
                        SetAnimation(POKEMON_ANIM_ABILITY);
                        mStep = 10;
                    } else if (mStandAbilityDesc != 0) {
                        SetAnimation(POKEMON_ANIM_STAND_ABILITY);
                        mStep = 2;
                    } else {
                        SetAnimation(POKEMON_ANIM_ABILITY);
                        mStep = 10;
                    }
                    break;
                default:
                    if (mChaseEndsInEffect != 0) {
                        SetMoveAnimation();
                        mStep = 10;
                    } else if (mAbilityDesc != 0) {
                        SetAnimation(POKEMON_ANIM_ABILITY);
                        mStep = 3;
                    } else {
                        SetMoveAnimation();
                        mStep = 10;
                    }
                    break;
            }
            break;
        case 1:
            if (mStateTimer == 0) {
                SetMoveAnimation();
                mStep = 10;
            }
            break;
        case 2:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_ABILITY);
                mStep = 10;
            }
            break;
        case 3:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetMoveAnimation();
                mStep = 10;
            }
            break;
        case 10:
            value = mStateValue;
            if (value != 0) {
                mStateTimer = value;
            } else {
                mStateTimer = 180;
            }
            mStep = 11;
        case 11:
            // Run at the target; a chase of the player stops outside the home area, unless that is ignored.
            if (mKind == POKEMON_KIND_FIELD) {
                playerPos = GetPlayerPosition();
                mTarget.x = playerPos->x;
                mTarget.y = playerPos->y;
                mTarget.z = playerPos->z;
                distance = GetPlayerDistance();
                if (mIgnoresHomeArea == 0) {
                    selfPos = *GetPosition();
                    if (IsInHomeArea(&selfPos) == FALSE) {
                        outsideHomeArea = TRUE;
                    }
                    goal = &mTarget;
                    goalPos = *goal;
                    if (IsInHomeArea(&goalPos) == FALSE) {
                        outsideHomeArea = TRUE;
                    }
                }
            } else if (mChaseEndsInEffect == 0 && FindLineEndInSight(this, &targetPos, &heading, &distance) != FALSE) {
                mTarget.x = targetPos.x;
                mTarget.y = targetPos.y;
                mTarget.z = targetPos.z;
            } else {
                distance = GetTargetDistance();
            }
            moveResult = AdvanceMove(move, GetRunSpeed());
            mStateCounter++;
            // A chase that ends in an effect counts as arrived from farther away the longer it has run.
            if (mChaseEndsInEffect != 0) {
                value = (mStateCounter >> 5) << 9;
                value = value + (GetShapeExtent() + 0x2000);
                if (distance < value) {
                    SetState(POKEMON_STATE_RECORD_EFFECT);
                    break;
                }
            }
            if (mStateTimer == 0 || moveResult != 0 || outsideHomeArea != 0) {
                if (moveResult != 0) {
                    if ((s32) mNoActionTimer < 120) {
                        mNoActionTimer = 120;
                    }
                }
                if (mChaseEndsInEffect != 0) {
                    SetState(POKEMON_STATE_RECORD_EFFECT);
                } else if (mAbilityStandDesc != 0) {
                    SetAnimation(POKEMON_ANIM_ABILITY_STAND);
                    mStep = 100;
                } else {
                    SetState((u16) GetUnreactingRestState());
                }
            }
            break;
        case 100:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetState((u16) GetUnreactingRestState());
            }
            break;
    }
    // Some move kinds leave a trail of effects while chasing.
    if ((s32) mStep < 100) {
        if (mMoveKind == 3 || mMoveKind == 38) {
            if ((mUpdateFrames & 0x1f) == 0) {
                SpawnEffect78();
            }
        }
    }
}

// Runs at the player or the end of the line until it gets there or time is up, then rests.
void Pokemon::UpdateRunToTargetState(Vec3 *move) {
    s32 heading;
    s32 distance;
    Vec3 targetPos;
    s32 reach;
    BOOL reached = FALSE;
    Vec3 *playerPos;
    s32 moveResult;
    switch (mStep) {
        case 0:
            ResetMoveState();
            SetMoveAnimation();
            mStateTimer = 180;
            mStep = 10;
            break;
        case 10:
            reach = (mRecord->mBodyRadius << 10) + 0x2000;
            if (mKind == POKEMON_KIND_FIELD) {
                playerPos = GetPlayerPosition();
                mTarget.x = playerPos->x;
                mTarget.y = playerPos->y;
                mTarget.z = playerPos->z;
                distance = GetPlayerDistance();
                if (distance < reach) {
                    reached = TRUE;
                }
            } else if (FindLineEndInSight(this, &targetPos, &heading, &distance) != FALSE) {
                mTarget.x = targetPos.x;
                mTarget.y = targetPos.y;
                mTarget.z = targetPos.z;
                if (distance < reach) {
                    reached = TRUE;
                }
            } else {
                SetState(POKEMON_STATE_DECIDE);
            }
            moveResult = AdvanceMove(move, GetRunSpeed());
            if (mStateTimer == 0 || moveResult != 0 || reached != 0) {
                if ((s32) mNoActionTimer < 600) {
                    mNoActionTimer = 600;
                }
                SetState(POKEMON_STATE_UNREACTING_GROUND_REST);
            }
            break;
    }
}

// Runs a charge: aim at a point past the player or line, rush it, then rest.
void Pokemon::UpdateRunPastState(Vec3 *move) {
    s32 heading;
    s32 distance;
    Vec3 targetPos;
    Vec3 goal;
    Vec3 direction;
    s32 value;
    s32 deltaZ;
    s32 sineOrAngle;
    Vec3 *goalPtr;
    targetPos.z = 0;
    targetPos.y = 0;
    targetPos.x = 0;
    goal.z = 0;
    goal.y = 0;
    goal.x = 0;
    switch (mStep) {
        case 0:
            SpawnOverheadEffect();
            // The aim point lies past the player, on the side away from the Pokemon.
            if (mKind == POKEMON_KIND_FIELD) {
                value = GetPosition()->x - GetPlayerPosition()->x;
                deltaZ = GetPosition()->z - GetPlayerPosition()->z;
                heading = WrapRadians(FX_Atan2(value, deltaZ));
                CopyPosition(&goal, GetPlayerPosition());
                sineOrAngle = LookupSin(heading);
                goal.x = goal.x - sineOrAngle * 4;
                goal.z = goal.z - LookupCos(heading) * 4;
                mTarget.x = goal.x;
                mTarget.y = goal.y;
                mTarget.z = goal.z;
                SetVec(&direction, -value, 0, -deltaZ);
                NormalizeVec(&direction);
                // The idle action's value sets how strong the hit is, never below one.
                value = (u32) GetIdleActionValue() / 10 << 12;
                if (value < 0x1000) {
                    value = 0x1000;
                }
                mAttackDirection.x = direction.x;
                mAttackDirection.y = direction.y;
                mAttackDirection.z = direction.z;
                mAttackStrength = value;
                mHeading = GetTargetHeading();
                FaceHeading();
            }
            mFootstepsEnabled = TRUE;
            if (mWalkStandDesc != 0 && GetAnimation() == POKEMON_ANIM_WALK) {
                SetAnimation(POKEMON_ANIM_WALK_STAND);
                mStep = 1;
                break;
            }
            if (mStandAbilityDesc != 0) {
                SetAnimation(POKEMON_ANIM_STAND_ABILITY);
                PlaySpeciesStreamSound();
                mStep = 1;
            } else {
                SetAnimation(POKEMON_ANIM_ABILITY);
                PlaySpeciesStreamSound();
                mStep = 10;
            }
            break;
        case 1:
            if (mKind != POKEMON_KIND_FIELD) {
                if (FindLineEndInSight(this, &targetPos, &heading, &distance) != FALSE) {
                    TurnTowardHeading(heading);
                } else {
                    TurnTowardTarget();
                }
            }
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                switch (GetAnimation()) {
                    case POKEMON_ANIM_WALK_STAND:
                        if (mStandAbilityDesc != 0) {
                            SetAnimation(POKEMON_ANIM_STAND_ABILITY);
                            PlaySpeciesStreamSound();
                        } else {
                            SetAnimation(POKEMON_ANIM_ABILITY);
                        }
                        break;
                    case POKEMON_ANIM_STAND_ABILITY:
                        SetAnimation(POKEMON_ANIM_ABILITY);
                        break;
                }
                if (GetAnimation() == POKEMON_ANIM_ABILITY) {
                    mStep = 10;
                }
            }
            break;
        case 10:
            PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_TACKLE_CHARGE));
            if (mKind != POKEMON_KIND_FIELD) {
                if (FindLineEndInSight(this, &targetPos, &heading, &distance) == FALSE) {
                    goalPtr = &mTarget;
                    CopyPosition(&targetPos, goalPtr);
                    value = GetPosition()->x - targetPos.x;
                    deltaZ = GetPosition()->z - targetPos.z;
                    heading = WrapRadians(FX_Atan2(value, deltaZ));
                }
                CopyVec(&goal, &targetPos);
                sineOrAngle = LookupSin(heading);
                goal.x = goal.x - sineOrAngle * 4;
                goal.z = goal.z - LookupCos(heading) * 4;
                mTarget.x = goal.x;
                mTarget.y = goal.y;
                mTarget.z = goal.z;
            }
            ResetMoveState();
            mHitKind = HIT_KIND_KNOCKBACK;
            mStep = 11;
            break;
        case 11:
            value = GetRunSpeed();
            distance = GetTargetDistance();
            // Close to the goal, ease down to walking speed and start the closing animation, if there is one.
            if (distance < 0x4000) {
                value = GetRunSpeed();
                value -= GetWalkSpeed();
                value *= distance;
                value = value / 0x4000;
                value += GetWalkSpeed();
                if (GetAnimation() == POKEMON_ANIM_ABILITY && mAbilityStandDesc != 0) {
                    if (mKind == POKEMON_KIND_FIELD) {
                        mHitKind = HIT_KIND_CAPTURE;
                    } else {
                        mHitKind = HIT_KIND_NONE;
                    }
                    SetAnimation(POKEMON_ANIM_ABILITY_STAND);
                }
            }
            if (AdvanceMove(move, value) != 0) {
                if (mMoveKind == 3) {
                    mStep = 12;
                } else {
                    mStep = 20;
                }
            }
            break;
        case 12:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mStep = 20;
            }
            break;
        case 20:
            if ((s32) mNoActionTimer < 0x78) {
                mNoActionTimer = 0x78;
            }
            SetState(POKEMON_STATE_DECIDE);
            break;
    }
}
