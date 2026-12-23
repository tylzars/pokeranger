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
#include "Pokemon/move_target_view_and_spawn.h"
#include "Sound/stream_and_waza_sound.h"
#include "Pokemon/face_heading.h"
#include "Pokemon/focus_position.h"
#include "Effect/kind_flag_effect_spawn.h"
#include "Pokemon/pokemon_movement.h"
#include "Capture/capture_line_class.h"
#include "Pokemon/state_captured_end.h"
#include "Pokemon/remove_and_sight_pick.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Map/map.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Mode/mode_mgr_classes.h"
#include "Sound/sound_mgr.h"

// Leave the map and report the character as gone
void Pokemon::UpdateFlyAwayState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetRecordAnim();
            PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_HEAL));
            switch (GetNoInKind()) {
                case SPECIES_NO_DIGDA:
                case SPECIES_NO_DAGTRIO:
                    mStateTimer = 30;
                    mStep = 2;
                    break;
                default:
                    mAfterimageSpacing = 4;
                    mStep = 1;
                    break;
            }
            break;
        case 1:
            velocity->y = velocity->y + 0x800;
            if (HasRisenOutOfView(this)) {
                mStep = 10;
            } else {
                mHidden = IsInView() == FALSE ? 1 : 0;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                SetAnimation(POKEMON_ANIM_STAND_WALK);
                mStep = 3;
            }
            break;
        case 3:
            if (mAnim.IsAnimEnding(mData)) {
                mHidden = 1;
                mDrawFlags = mDrawFlags | BILLBOARD_FLAG_HIDDEN;
                mShadow.mHidden = 1;
                mStep = 10;
            }
            break;
        case 10: {
            ModeMgr *modeMgr = gModeMgr;
            modeMgr->ShowMenuCapturePokemon(GetCharacterPartyIndex(), this);
            mHidden = 1;
            mDrawFlags = mDrawFlags | BILLBOARD_FLAG_HIDDEN;
            mShadow.mHidden = 1;
            SetCollisionEnabled(FALSE);
            mCharacterFlags &= ~CHARACTER_FLAG_IN_PLAY;
            SetState(POKEMON_STATE_OUT_OF_PLAY);
            break;
        }
    }
}

void Pokemon::UpdateFadeOutState(Vec3 *velocity) {
    if ((mUpdateFrames & 3) == 0) {
        u8 alpha = mAlpha;
        u8 *alphaPointer = &mAlpha;
        if (alpha > 1) {
            *alphaPointer = alpha - 1;
            SetShadowAlphaRate(&mShadow, alpha - 1);
        } else {
            RemoveFromPlay();
        }
    }
}

void Pokemon::UpdateWarpState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetAnimation(POKEMON_ANIM_ABILITY);
            PickMoveTarget(this);
            mStep = 1;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData)) {
                if (mKind == POKEMON_KIND_FIELD || mKind == POKEMON_KIND_CAPTURE) {
                    PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_WARP_ON));
                }
                Vec3 destination;
                Vec3 *position = GetPosition();
                destination.x = position->x;
                destination.y = position->y;
                destination.z = position->z;
                destination.x = mTarget.x;
                destination.z = mTarget.z;
                SetPosition(&destination);
                SetAnimation(POKEMON_ANIM_ABILITY_STAND);
                mStep = 2;
            }
            break;
        case 2:
            if (mAnim.IsAnimEnding(mData)) {
                SetAnimation(POKEMON_ANIM_STAND);
                SetState(POKEMON_STATE_GROUND_REST);
            }
            break;
    }
}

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
