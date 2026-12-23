#include "types.h"
#include "fixed_arctangent.h"
#include "Graphics/shadow_settings.h"
#include "Capture/line_end_map_positions.h"
#include "Math/wrap_radians.h"
#include "Player/player_position.h"
#include "Math/vector_arithmetic.h"
#include "Character/character.h"
#include "Pokemon/pokemon.h"
#include "Math/sin_cos.h"
#include "Character/spawns_from_character.h"
#include "Sound/stream_and_waza_sound.h"
#include "Pokemon/pokemon_facing_and_animation.h"
#include "Pokemon/move_target_and_line_search.h"
#include "Pokemon/pokemon_movement.h"
#include "Capture/capture_line_class.h"
#include "Pokemon/state_captured_end.h"
#include "Pokemon/remove_and_sight_pick.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Pokemon/pokemon_record_values.h"
#include "Map/map.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Mode/mode_mgr_classes.h"
#include "Sound/sound_mgr.h"
#include "Pokemon/states_hit_reactions.h"
#include "Menu/hp_gauge.h"
#include "Pokemon/pokemon_state_set.h"
#include "Pokemon/pokemon_hit.h"
#include "Pokemon/hit_state_effects.h"
#include "Effect/effect_handle.h"
#include "Effect/effect_emitter.h"
#include "Pokemon/pokemon_speeds_and_rest_times.h"
#include "Pokemon/pokemon_effect_spawns.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Character/character_mgr.h"
#include "Weather/map_weather_layers.h"
#include "Menu/menu_screens.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Collision/coll_common.h"

// Fly in to the player, pick up the other object there and carry it off
void Pokemon::UpdateCarryAwayState(Vec3 *velocity) {
    Vec3 position;
    switch (mStep) {
        case 0:
            SetAnimation(POKEMON_ANIM_FLY);
            if (IsInView()) {
                velocity->y = velocity->y + 0x600;
            } else {
                Vec3 *playerPosition = GetPlayerPosition();
                position.x = playerPosition->x;
                position.y = playerPosition->y;
                position.z = playerPosition->z;
                position.y = position.y + 0x4000;
                position.x = position.x - 0x20000;
                SetPosition(&position);
                playerPosition = GetPlayerPosition();
                mTarget.x = playerPosition->x;
                mTarget.y = playerPosition->y;
                mTarget.z = playerPosition->z;
                mTargetHeight = mTarget.y;
                ResetMoveState();
                mHeading = GetTargetHeading();
                SetFacing(GetPokemonHeadingQuadrant(mHeading));
                mStep = 1;
            }
            break;
        case 1:
            if (AdvanceMove(velocity, 0x600)) {
                mOtherObject.GetPokemon()->HoldInCatchState();
                Vec3 *playerPosition = GetPlayerPosition();
                position.x = playerPosition->x;
                position.y = playerPosition->y;
                position.z = playerPosition->z;
                position.x = position.x + 0x20000;
                mTarget.x = position.x;
                mTarget.y = position.y;
                mTarget.z = position.z;
                mTargetHeight = mTarget.y + 0x4000;
                ResetMoveState();
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(velocity, 0x600) || !IsInView()) {
                mOtherObject.GetPokemon()->EndStateHold(this);
                mCharacterFlags &= ~CHARACTER_FLAG_IN_PLAY;
                SetState(POKEMON_STATE_OUT_OF_PLAY);
            } else {
                position.x = GetPosition()->x;
                position.y = GetPosition()->y - 0x2000;
                position.z = GetPosition()->z + 1;
                mOtherObject.GetCharacter()->SetPosition(&position);
            }
            break;
    }
}

// Carry the other object to the target point, drop it and leave
void Pokemon::UpdateDeliverState(Vec3 *velocity) {
    Vec3 position;
    switch (mStep) {
        case 0:
            SetAnimation(POKEMON_ANIM_FLY);
            mHeading = GetTargetHeading();
            SetFacing(GetPokemonHeadingQuadrant(mHeading));
            mTargetHeight = mTarget.y;
            ResetMoveState();
            mStep = 1;
            break;
        case 1:
            if (AdvanceMove(velocity, 0x600)) {
                mOtherObject.GetPokemon()->StopAndEnterDropWaitState();
                Vec3 *playerPosition = GetPlayerPosition();
                position.x = playerPosition->x;
                position.y = playerPosition->y;
                position.z = playerPosition->z;
                position.x = position.x + 0x20000;
                mTarget.x = position.x;
                mTarget.y = position.y;
                mTarget.z = position.z;
                mTargetHeight = mTarget.y + 0x4000;
                ResetMoveState();
                mStep = 2;
            } else {
                position.x = GetPosition()->x;
                position.y = GetPosition()->y - 0x2000;
                position.z = GetPosition()->z + 1;
                mOtherObject.GetCharacter()->SetPosition(&position);
            }
            break;
        case 2:
            if (AdvanceMove(velocity, 0x600) || !IsInView()) {
                mOtherObject.GetPokemon()->EndStateHoldAndRemove(this);
                mCharacterFlags &= ~CHARACTER_FLAG_IN_PLAY;
                SetState(POKEMON_STATE_OUT_OF_PLAY);
            }
            break;
    }
}

// Chases the tail of the line in circles; once the line is gone it circles on for eight seconds.
void Pokemon::UpdateChaseLineTailState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            ResetMoveState();
            mMoveStarting = 0;
            mRetargetTimer = 0;
            mSteersToTarget = 0;
            mStep = 1;
        case 1: {
            Vec3 tailPosition;
            if (GetLineTailMapPos(&tailPosition)) {
                mTarget.x = tailPosition.x;
                mTarget.y = tailPosition.y;
                mTarget.z = tailPosition.z;
                Vec3 *positionForX = GetPosition();
                Vec3 *positionForZ = GetPosition();
                int heading;
                if (ComputeLength2D(positionForX->x - tailPosition.x, positionForZ->z - tailPosition.z) > 0) {
                    heading = GetCirclingHeading();
                } else {
                    int deltaZ = GetPosition()->z - tailPosition.z;
                    heading = WrapRadians(FX_Atan2(GetPosition()->x - tailPosition.x, deltaZ));
                }
                mHeading = heading;
                mTargetHeading = mHeading;
                AdvanceMove(velocity, GetRunSpeed());
                FaceHeading();
            } else {
                mStateTimer = 0x1e0;
                mStep = 2;
            }
            break;
        }
        case 2:
            mHeading = GetCirclingHeading();
            mTargetHeading = mHeading;
            AdvanceMove(velocity, GetRunSpeed());
            FaceHeading();
            if (mStateTimer == 0) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

void Pokemon::UpdateCirclePointState(Vec3 *velocity) {
    switch (mStep) {
        case 0: {
            ResetMoveState();
            mMoveStarting = 0;
            mRetargetTimer = 0;
            mSteersToTarget = 0;
            const Vec3 &wanderPoint = PickWanderPoint(this);
            mTarget.x = wanderPoint.x;
            mTarget.y = wanderPoint.y;
            mTarget.z = wanderPoint.z;
            mStateTimer = 0x1e0;
            mStep = 1;
        }
        case 1:
            if (GetTargetDistance() > GetCircleRadius() << 10) {
                mStateTimer = 0x1e0;
            }
            mHeading = GetCirclingHeading();
            mTargetHeading = mHeading;
            AdvanceMove(velocity, GetRunSpeed());
            FaceHeading();
            if (mStateTimer == 0) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
        case 2:
            break;
    }
}

// Aim beside the target so that the character circles it
s32 Pokemon::GetCirclingHeading() {
    s32 angle = WrapRadians(GetTargetHeading() + 0x3ebf);
    s16 cosine = LookupCos(angle);
    s32 sine;
    sine = LookupSin(angle);
    Vec3 offset;
    SetVec(&offset, -sine, 0, -cosine);
    ScaleVec(&offset, GetCircleRadius() << 9);
    Vec3 offsetTarget;
    offsetTarget.x = mTarget.x;
    offsetTarget.y = mTarget.y;
    offsetTarget.z = mTarget.z;
    Vec3 *result = AddToVec(&offsetTarget, offset);
    s32 x = result->x;
    s32 y = result->y;
    s32 z = result->z;
    mTarget.x = x;
    mTarget.y = y;
    mTarget.z = z;
    s32 heading = GetTargetHeading();
    Vec3 restoredTarget;
    restoredTarget.x = mTarget.x;
    restoredTarget.y = mTarget.y;
    restoredTarget.z = mTarget.z;
    result = SubtractFromVec(&restoredTarget, offset);
    s32 restoredX = result->x;
    s32 restoredY = result->y;
    s32 restoredZ = result->z;
    mTarget.x = restoredX;
    mTarget.y = restoredY;
    mTarget.z = restoredZ;
    return heading;
}

s32 Pokemon::GetCircleRadius() {
    return GetNoInKind() == SPECIES_NO_HAGANEIL ? 0x38 : 0;
}

void Pokemon::UpdateState106(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            mAnim.mStepsPerCall = 1;
            SetAnimation(POKEMON_ANIM_ABILITY);
            mStateCounter = 3;
            mStep = 1;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData)) {
                mStateCounter = mStateCounter - 1;
                if (mStateCounter <= 0) {
                    SetAnimation(POKEMON_ANIM_STAND);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
}

void Pokemon::UpdateState107(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            PlaySpeciesStreamSound();
            mAnim.mStepsPerCall = 1;
            SetAnimation(POKEMON_ANIM_HOVER);
            mStateCounter = 2;
            mStep = 1;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData)) {
                mStateCounter = mStateCounter - 1;
                if (mStateCounter <= 0) {
                    SetAnimation(POKEMON_ANIM_STAND);
                    SetState(POKEMON_STATE_DECIDE);
                }
            }
            break;
    }
}

void Pokemon::UpdateAttackAnimHoldState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            mAnim.mStepsPerCall = 1;
            SetAnimation(POKEMON_ANIM_ATTACK1);
            mStep = 1;
            break;
        case 1:
            break;
    }
}

// Move to the middle of the view, set off the effect for mStateValue and leave
void Pokemon::UpdateCenterEffectState(Vec3 *velocity) {
    EffectHandle effect;
    Vec3 centerPosition;
    Vec3 effectPosition;
    s32 speed = GetRunSpeed() * 2;
    switch (mStep) {
        case 0: {
            mAnim.mStepsPerCall = 2;
            const Vec3 &focusPosition = GetFocusPosition(this);
            mTarget.x = focusPosition.x;
            mTarget.y = focusPosition.y;
            mTarget.z = focusPosition.z;
            mTargetSet = 1;
            mHeading = GetTargetHeading();
            FaceHeading();
            ResetMoveState();
            mStep = 1;
            break;
        }
        case 1:
            AdvanceMove(velocity, speed);
            if (GetPosition()->y > 0) {
                ApplyFall(velocity);
            } else {
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(velocity, speed)) {
                mHeading = -RADIANS_QUARTER_TURN;
                FaceHeading();
                mStep = 10;
            }
            break;
        case 10: {
            int effectId;
            mAnim.mStepsPerCall = 1;
            const Vec3 &focusPosition = GetFocusPosition(this);
            s32 x = focusPosition.x;
            x = (s64) x;
            SetVec(&centerPosition, x, GetPosition()->y, focusPosition.z);
            SetPosition(&centerPosition);
            switch (mStateValue) {
                case 0:
                case 1:
                    effectId = 0x19c;
                    break;
                case 2:
                    effectId = 0x19d;
                    break;
                case 3:
                    effectId = 0x19e;
                    break;
                case 4:
                    effectId = 0x19f;
                    break;
                case 5:
                    effectId = 0x1a0;
                    break;
                default:
                    effectId = 0x1a1;
                    break;
            }
            Vec3 *position = GetPosition();
            effectPosition.x = position->x;
            effectPosition.y = position->y;
            effectPosition.z = position->z;
            SpawnKindFlagEffect(&effect, this, effectId, &effectPosition, 0, 0xffff);
            SetAnimation(POKEMON_ANIM_ATTACK1);
            mStep = 11;
            break;
        }
        case 11:
            if (mAnim.IsAnimEnding(mData)) {
                SetAnimation(POKEMON_ANIM_STAND);
                mStep = 20;
            }
            break;
        case 20: {
            mAnim.mStepsPerCall = 2;
            const Vec3 &sidePoint = GetViewSidePoint(this, TRUE);
            mTarget.x = sidePoint.x;
            mTarget.y = sidePoint.y;
            mTarget.z = sidePoint.z;
            ResetMoveState();
            mStep = 21;
            break;
        }
        case 21:
            AdvanceMove(velocity, speed);
            if (IsNearViewSide(this)) {
                mStep = 22;
            }
            break;
        case 22:
            velocity->y = velocity->y + 0x800;
            AddHeadingStep(velocity, speed, mHeading);
            if (HasRisenOutOfView(this)) {
                if (mState == POKEMON_STATE_ASSIST_CENTER_EFFECT) {
                    gModeMgr->HideMenuCapturePokemon(0);
                    Map *map = gMapMgr->mCurrentMap;
                    if (map) {
                        if (map->mCaptureLine) {
                            SetLineType(map->mCaptureLine, LINE_TYPE_NORMAL, 0, 0);
                        }
                    }
                }
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Restores HP one point at a time.
void Pokemon::UpdateHealState(Vec3 *velocity) {
    s32 speed = GetRunSpeed() * 2;
    EffectHandle effectHandle;
    Vec3 effectPosition;
    switch (mStep) {
        case 0:
            if (mKind == POKEMON_KIND_FOLLOWER) {
                mStep = 10;
            } else {
                mAnim.mStepsPerCall = 2;
                const Vec3 &focus = GetFocusPosition(this);
                mTarget.x = focus.x;
                mTarget.y = focus.y;
                mTarget.z = focus.z;
                mTargetSet = 1;
                mHeading = GetTargetHeading();
                FaceHeading();
                ResetMoveState();
                mStep = 1;
            }
            break;
        case 1:
            AdvanceMove(velocity, speed);
            if (GetPosition()->y > 0) {
                ApplyFall(velocity);
            } else {
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(velocity, speed) != 0) {
                mStep = 10;
            }
            break;
        case 10: {
            s32 facing;
            mAnim.mStepsPerCall = 1;
            facing = GetFacing();
            if (facing == POKEMON_FACING_UP_LEFT) {
                facing = POKEMON_FACING_DOWN_LEFT;
            }
            if (facing == POKEMON_FACING_UP_RIGHT) {
                facing = POKEMON_FACING_DOWN_RIGHT;
            }
            mHeading = GetFacingHeading(facing);
            FaceHeading();
            if (mStandAbilityDesc != 0) {
                SetAnimation(POKEMON_ANIM_STAND_ABILITY);
                mStep = 11;
            } else {
                SetAnimation(POKEMON_ANIM_ABILITY);
                mStep = 12;
            }
            break;
        }
        case 11:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                mStep = 12;
            }
            break;
        case 12: {
            Vec3 *position = GetPosition();
            effectPosition.x = position->x;
            effectPosition.y = position->y;
            effectPosition.z = position->z;
            SpawnPlainEffect(&effectHandle, this, 0x1a2, &effectPosition, NULL, NULL, 0xffff);
            mStateEffect.mEmitter = effectHandle.mEmitter;
            mStateEffect.mSerial = effectHandle.mSerial;
            mStateCounter = GetLineTypeValue();
            mStateValue = 0;
            mStateTimer = 10;
            mStep = 13;
            break;
        }
        case 13:
            if (mStateTimer == 0) {
                if (mStateCounter > 0 && gMenuMgr->mHp < gMenuMgr->mHpGauge.mHpMax) {
                    IncrementMenuHpGaugeHp(gMenuMgr);
                    mFgmHandle[0].Play(SE_ICON_HEAL);
                    mStateCounter--;
                } else {
                    mStateCounter = 0;
                }
                if (mStateCounter <= 0) {
                    SetHpGaugeEffectVisible(&gMenuMgr->mHpGauge, FALSE);
                    mStep = 14;
                } else {
                    if (mStateValue == 0) {
                        mStateValue = 1;
                        SetHpGaugeEffectVisible(&gMenuMgr->mHpGauge, TRUE);
                    }
                    mStateTimer = 10;
                }
            }
            break;
        case 14:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                StopEffects();
                StopAllEffectsByOwner(&mAccessMap->mEffectMgr, this);
                if (mAbilityStandDesc != 0) {
                    SetAnimation(POKEMON_ANIM_ABILITY_STAND);
                    mStep = 15;
                } else {
                    SetAnimation(POKEMON_ANIM_STAND);
                    mStep = 16;
                }
            }
            break;
        case 15:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                mStep = 16;
            }
            break;
        case 16:
            if (mKind == POKEMON_KIND_FOLLOWER) {
                SetState(POKEMON_STATE_DECIDE);
            } else {
                mStep = 20;
            }
            break;
        case 20: {
            mAnim.mStepsPerCall = 2;
            const Vec3 &sidePoint = GetViewSidePoint(this, TRUE);
            mTarget.x = sidePoint.x;
            mTarget.y = sidePoint.y;
            mTarget.z = sidePoint.z;
            mHeading = GetTargetHeading();
            FaceHeading();
            ResetMoveState();
            mStep = 21;
            break;
        }
        case 21:
            AdvanceMove(velocity, speed);
            if (IsNearViewSide(this) != FALSE) {
                mStep = 22;
            }
            break;
        case 22:
            velocity->y = velocity->y + 0x800;
            AddHeadingStep(velocity, speed, mHeading);
            if (HasRisenOutOfView(this) != FALSE) {
                gModeMgr->HideMenuCapturePokemon(0);
                if (gMapMgr->mCurrentMap != NULL && gMapMgr->mCurrentMap->mCaptureLine != NULL) {
                    SetLineType(gMapMgr->mCurrentMap->mCaptureLine, LINE_TYPE_NORMAL, 0, 0);
                }
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// The share of the current HP that setting the line type takes.
s32 Pokemon::GetLineTypeHpCost() {
    s16 costKind = GetLineTypeValue();
    s32 cost = gMenuMgr->mHp;
    if (cost <= 1) {
        return 0;
    }
    switch (costKind) {
        case 1:
            cost = cost / 3;
            break;
        case 2:
            cost = cost / 4;
            break;
        default:
            cost = cost / 2;
            break;
    }
    if (cost <= 0) {
        cost = 1;
    }
    return cost;
}

void Map::StartHoldOthers(Pokemon *exceptPokemon) {}

// Spends HP and gives the line type a matching duration.
void Pokemon::UpdateHpToLineTypeState(Vec3 *velocity) {
    s32 speed = GetRunSpeed() * 2;
    switch (mStep) {
        case 0: {
            mAnim.mStepsPerCall = 2;
            if (gMapMgr->mCurrentMap != NULL) {
                gMapMgr->mCurrentMap->StartHoldOthers(this);
            }
            const Vec3 &targetPoint = GetFocusPosition(this);
            mTarget.x = targetPoint.x;
            mTarget.y = targetPoint.y;
            mTarget.z = targetPoint.z;
            mTargetSet = 1;
            mHeading = GetTargetHeading();
            FaceHeading();
            ResetMoveState();
            mStep = 1;
            break;
        }
        case 1:
            AdvanceMove(velocity, speed);
            if (GetPosition()->y > 0) {
                ApplyFall(velocity);
            } else {
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(velocity, speed) != 0) {
                mStep = 10;
            }
            break;
        case 10:
            mAnim.mStepsPerCall = 1;
            SetAnimation(POKEMON_ANIM_ATTACK1);
            mStateValue = GetLineTypeHpCost();
            mStateExtraValue = 0;
            mStateTimer = 0;
            mStep = 11;
            break;
        case 11:
            if (mStateTimer == 0) {
                mStateTimer = 10;
                DecrementMenuHpGaugeHp(gMenuMgr);
                PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_EVIL_PEN03));
                mStateExtraValue = mStateExtraValue + 0x168;
                mStateValue = mStateValue - 1;
                if (mStateValue <= 0) {
                    s32 extraValue = GetLineTypeExtraValue();
                    s32 duration = mStateExtraValue;
                    s32 lineType = GetLineType();
                    if (gMapMgr->mCurrentMap != NULL && gMapMgr->mCurrentMap->mCaptureLine != NULL) {
                        SetLineType(gMapMgr->mCurrentMap->mCaptureLine, lineType, duration, extraValue);
                    }
                    mStep = 12;
                }
            }
            break;
        case 12:
            if (mStateTimer == 0) {
                PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_EVILL_PEN01));
                mStep = 13;
            }
            break;
        case 13:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                mStep = 20;
            }
            break;
        case 20: {
            mAnim.mStepsPerCall = 2;
            const Vec3 &targetPoint = GetViewSidePoint(this, TRUE);
            mTarget.x = targetPoint.x;
            mTarget.y = targetPoint.y;
            mTarget.z = targetPoint.z;
            mTargetSet = 1;
            mHeading = GetTargetHeading();
            FaceHeading();
            ResetMoveState();
            mStep = 21;
            break;
        }
        case 21:
            AdvanceMove(velocity, speed);
            if (IsNearViewSide(this) != FALSE) {
                mStep = 22;
            }
            break;
        case 22:
            velocity->y = velocity->y + 0x800;
            AddHeadingStep(velocity, speed, mHeading);
            if (HasRisenOutOfView(this) != FALSE) {
                if (gMapMgr->mCurrentMap != NULL) {
                    gMapMgr->mCurrentMap->StopHoldOthers();
                }
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

void Map::StartWhiteFlash() {}

void Map::StopHoldOthers() {}

// Holds other characters of kind 2 until the state ends.
void Pokemon::UpdateHoldOthersState(Vec3 *velocity) {
    s32 speed = GetRunSpeed() * 2;
    switch (mStep) {
        case 0: {
            mAnim.mStepsPerCall = 2;
            const Vec3 &targetPoint = GetFocusPosition(this);
            mTarget.x = targetPoint.x;
            mTarget.y = targetPoint.y;
            mTarget.z = targetPoint.z;
            mHeading = GetTargetHeading();
            FaceHeading();
            if (mMoveKind == POKEMON_MOVE_KIND_WARP) {
                SetPosition(&mTarget);
                SetAnimation(POKEMON_ANIM_ABILITY_STAND);
                mStep = 3;
            } else {
                mTargetSet = 1;
                ResetMoveState();
                mStep = 1;
            }
            break;
        }
        case 1:
            AdvanceMove(velocity, speed);
            if (GetPosition()->y > 0) {
                ApplyFall(velocity);
            } else {
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(velocity, speed) != 0) {
                mStep = 10;
            }
            break;
        case 3:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                mStep = 10;
            }
            break;
        case 10:
            mAnim.mStepsPerCall = 1;
            SetAnimation(POKEMON_ANIM_ATTACK1);
            PlaySpeciesStreamSound();
            mStep = 11;
            break;
        case 11:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                mAccessMap->StartWhiteFlash();
                mStep = 20;
            }
            break;
        case 20: {
            Pokemon *other;
            for (other = mList->mFirst; other != NULL; other = other->mNext) {
                if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) &&
                    other->mKind == POKEMON_KIND_CAPTURE && (other->mFlags & COLLISION_FLAG_ENABLED) &&
                    other->mCaptureOrder == 0) {
                    other->ApplyHit(HIT_AREA_KIND_HELD, NULL);
                }
            }
            if (mMoveKind == POKEMON_MOVE_KIND_WARP) {
                SetAnimation(POKEMON_ANIM_ABILITY);
                mStep = 23;
            } else {
                mAnim.mStepsPerCall = 2;
                const Vec3 &targetPoint = GetViewSidePoint(this, TRUE);
                mTarget.x = targetPoint.x;
                mTarget.y = targetPoint.y;
                mTarget.z = targetPoint.z;
                mTargetSet = 1;
                mHeading = GetTargetHeading();
                FaceHeading();
                ResetMoveState();
                mStep = 21;
            }
            break;
        }
        case 21:
            AdvanceMove(velocity, speed);
            if (IsNearViewSide(this) != FALSE) {
                mStep = 22;
            }
            break;
        case 22:
            velocity->y = velocity->y + 0x800;
            AddHeadingStep(velocity, speed, mHeading);
            if (HasRisenOutOfView(this) != FALSE) {
                mStep = 30;
            }
            break;
        case 23:
            if (mAnim.IsAnimEnding(mData) != FALSE) {
                SetAnimation(POKEMON_ANIM_STAND);
                mStep = 30;
            }
            break;
        case 30: {
            Pokemon *held;
            for (held = mList->mFirst; held != NULL; held = held->mNext) {
                if (held != this && (held->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) &&
                    (held->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) && held->mKind == POKEMON_KIND_CAPTURE) {
                    held->RequestHeldEnd();
                }
            }
            PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_VOICE));
            if (gMapMgr->mCurrentMap != NULL) {
                gMapMgr->mCurrentMap->StopHoldOthers();
            }
            gModeMgr->HideMenuCapturePokemon(0);
            if (gMapMgr->mCurrentMap != NULL && gMapMgr->mCurrentMap->mCaptureLine != NULL) {
                SetLineType(gMapMgr->mCurrentMap->mCaptureLine, LINE_TYPE_NORMAL, 0, 0);
            }
            SetState(POKEMON_STATE_DECIDE);
            break;
        }
    }
}

void Pokemon::UpdateAnimThenRestState(Vec3 *velocity) {
    if (mAnim.IsAnimEnding(mData) != FALSE) {
        SetAnimation(POKEMON_ANIM_STAND);
        SetState(POKEMON_STATE_DECIDE);
    }
}
