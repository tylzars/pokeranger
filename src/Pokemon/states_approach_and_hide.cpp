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

// Runs up to the object it was sent to and waits there to be told to act.
void Pokemon::UpdateApproachState(Vec3 *velocity) {
    if (IsCharacterHandleValid(&mApproachTarget) == FALSE || mApproachCancelled != 0) {
        SetState(POKEMON_STATE_DECIDE);
        return;
    }
    switch (mStep) {
        case 0:
            // One kind of move acts from where the Pokemon stands.
            if (GetWazaKind() == 14) {
                mStep = 10;
            } else {
                PickApproachPoint();
                mStep = 1;
            }
            break;
        case 1:
            SetMoveAnimation();
            SetFacing(GetPokemonHeadingQuadrant(GetTargetHeading()));
            mAnim.mStepsPerCall = 2;
            mStep = 2;
            break;
        case 2: {
            s32 heading = GetTargetHeading();
            s32 runSpeed = GetRunSpeed();
            if (GetTargetDistance() < runSpeed * 2) {
                mStep = 10;
            } else {
                AddHeadingStep(velocity, runSpeed, heading);
            }
            break;
        }
        case 10: {
            mApproachFinished = 1;
            Vec3 *targetPosition = GetCharacterHandlePosition(&mApproachTarget);
            mTarget.x = targetPosition->x;
            mTarget.y = targetPosition->y;
            mTarget.z = targetPosition->z;
            mHeading = GetTargetHeading();
            FaceHeading();
            mAnim.mStepsPerCall = 1;
            mStep = 11;
            break;
        }
        case 11:
            if (mApproachActionRequested != 0) {
                SetTouchable(FALSE);
                switch (GetWazaKind()) {
                    case WAZA_KIND_HEAL:
                        SetState(POKEMON_STATE_HEAL);
                        break;
                    case 14:
                        SetState(POKEMON_STATE_POLYGON_EFFECT);
                        break;
                    default:
                        SetState(POKEMON_STATE_RECORD_EFFECT);
                        break;
                }
            }
            break;
    }
}

// Picks where to stand before using a field move on an object; the object says which side.
void Pokemon::PickApproachPoint() {
    Vec3 point;
    Vec3 otherPoint;
    Vec3 minXCorner;
    Vec3 maxXCorner;
    Vec3 minZCorner;
    Vec3 maxZCorner;
    Vec3 minXMinZCorner;
    Vec3 maxXMinZCorner;
    Vec3 minXMaxZCorner;
    Vec3 maxXMaxZCorner;
    Vec3 sideMinXCorner;
    Vec3 sideMaxXCorner;
    point = *GetCharacterHandlePosition(&mApproachTarget);
    Character *character = mApproachTarget.GetCharacter();
    switch (character->GetReactionValue(GetWazaKind())) {
        // On the object's own spot.
        case YAKUMONO_REACTION_VALUE_ON_SPOT:
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        // Left of it.
        case YAKUMONO_REACTION_VALUE_LEFT: {
            minXCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(1);
            point.x = point.x + (minXCorner.x - 0x3000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        // Right of it.
        case YAKUMONO_REACTION_VALUE_RIGHT: {
            maxXCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(2);
            point.x = point.x + (maxXCorner.x + 0x4000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        // Above it on screen.
        case YAKUMONO_REACTION_VALUE_ABOVE: {
            minZCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(1);
            point.z = point.z + (minZCorner.z - 0x3000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        // Below it.
        case YAKUMONO_REACTION_VALUE_BELOW: {
            maxZCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(0);
            point.z = point.z + (maxZCorner.z + 0x4000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        // The four corners.
        case YAKUMONO_REACTION_VALUE_UPPER_LEFT: {
            minXMinZCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(1);
            point.x = point.x + (minXMinZCorner.x - 0x3000);
            point.z = point.z + (minXMinZCorner.z - 0x3000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        case YAKUMONO_REACTION_VALUE_UPPER_RIGHT: {
            maxXMinZCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(2);
            point.x = point.x + (maxXMinZCorner.x + 0x4000);
            point.z = point.z + (maxXMinZCorner.z - 0x3000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        case YAKUMONO_REACTION_VALUE_LOWER_LEFT: {
            minXMaxZCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(0);
            point.x = point.x + (minXMaxZCorner.x - 0x3000);
            point.z = point.z + (minXMaxZCorner.z + 0x4000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        case YAKUMONO_REACTION_VALUE_LOWER_RIGHT: {
            maxXMaxZCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(3);
            point.x = point.x + (maxXMaxZCorner.x + 0x4000);
            point.z = point.z + (maxXMaxZCorner.z + 0x4000);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
        }
        // Left or right, whichever is nearer.
        case YAKUMONO_REACTION_VALUE_NEARER_SIDE: {
            otherPoint = point;
            sideMinXCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(1);
            point.x = point.x + (sideMinXCorner.x - 0x3000);
            s32 distance = GetPointDistance(&point);
            sideMaxXCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(2);
            otherPoint.x = otherPoint.x + (sideMaxXCorner.x + 0x4000);
            if (distance <= GetPointDistance(&otherPoint)) {
                mTarget.x = point.x;
                mTarget.y = point.y;
                mTarget.z = point.z;
            } else {
                mTarget.x = otherPoint.x;
                mTarget.y = otherPoint.y;
                mTarget.z = otherPoint.z;
            }
            break;
        }
        default:
            FindSidePointNearPlayer(&point, APPROACH_FLAG_ALLOW_BLOCKED);
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            break;
    }
}

// Take the point beside the other character that is nearest the player
BOOL Pokemon::FindSidePointNearPlayer(Vec3 *point, s32 flags) {
    Vec3 candidates[4];
    candidates[0].z = 0;
    candidates[0].y = 0;
    candidates[0].x = 0;
    candidates[1].z = 0;
    candidates[1].y = 0;
    candidates[1].x = 0;
    candidates[2].z = 0;
    candidates[2].y = 0;
    candidates[2].x = 0;
    candidates[3].z = 0;
    candidates[3].y = 0;
    candidates[3].x = 0;
    s32 angle;
    s32 bestDistance = 0x7fffffff;
    s32 bestIndex = -1;
    s32 deltaX;
    s32 deltaZ;
    s32 isFromPoint = flags & 1;
    s32 cornerIndex;
    s32 edgeX;
    s32 unusedCornerOffset;
    s32 maxZCornerIndex = 0;
    s32 unusedPointOffset;
    s32 notBlocked = 0;
    s32 j;
    s32 blocked = -1;
    s32 i;
    int distances[4];
    int blockedFlags[4];
    Vec3 probePoint;
    Vec3 cornerCopy;
    Vec3 corner;
    Vec3 facingOffset;
    Vec3 maxZCorner;
    Vec3 minXCorner;
    Vec3 minZCorner;
    Vec3 maxXCorner;
    flags = flags & APPROACH_FLAG_ALLOW_BLOCKED;
    for (i = 0; i < 4; i++) {
        if (isFromPoint == 0) {
            corner = mApproachTarget.GetCharacter()->GetCellRectCorner(i & 3);
            cornerIndex = i & 3;
            cornerCopy = corner;
            unusedCornerOffset = i * 12;
            CopyVec(&candidates[i], &cornerCopy);
            facingOffset = GetFacingPointOffset((i + 2) & 3);
            edgeX = facingOffset.x + candidates[i].x;
            switch (i) {
                case 0:
                case 1:
                    if (edgeX > -0x1000) {
                        candidates[i].x = candidates[i].x - (edgeX + 0x1000);
                    }
                    break;
                case 2:
                case 3:
                    if (edgeX < 0x1000) {
                        candidates[i].x = candidates[i].x + (0x1000 - edgeX);
                    }
                    break;
            }
            AddToVec(&candidates[i], *point);
            switch (cornerIndex) {
                case 0:
                    candidates[i].x = candidates[i].x & 0xfffff000;
                    candidates[i].z = (candidates[i].z + 0x1000) & 0xfffff000;
                    break;
                case 1:
                    candidates[i].x = candidates[i].x & 0xfffff000;
                    candidates[i].z = candidates[i].z & 0xfffff000;
                    break;
                case 2:
                    candidates[i].x = (candidates[i].x + 0x1000) & 0xfffff000;
                    candidates[i].z = candidates[i].z & 0xfffff000;
                    break;
                case 3:
                    candidates[i].x = (candidates[i].x + 0x1000) & 0xfffff000;
                    candidates[i].z = (candidates[i].z + 0x1000) & 0xfffff000;
                    break;
            }
        } else {
            unusedCornerOffset = i * 12;
            CopyVec(&candidates[i], point);
            switch (i & 3) {
                case 0:
                    maxZCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(maxZCornerIndex);
                    candidates[i].z = candidates[i].z + maxZCorner.z;
                    candidates[i].z = (candidates[i].z + 0x1000) & 0xfffff000;
                    break;
                case 1:
                    minXCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(1);
                    candidates[i].x = candidates[i].x + minXCorner.x;
                    candidates[i].x = candidates[i].x & 0xfffff000;
                    break;
                case 2:
                    minZCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(2);
                    candidates[i].z = candidates[i].z + minZCorner.z;
                    candidates[i].z = candidates[i].z & 0xfffff000;
                    break;
                case 3:
                    maxXCorner = mApproachTarget.GetCharacter()->GetCellRectCorner(3);
                    candidates[i].x = candidates[i].x + maxXCorner.x;
                    candidates[i].x = (candidates[i].x + 0x1000) & 0xfffff000;
                    break;
            }
        }
        unusedPointOffset = i * 12;
        distances[i] =
            ComputeLength2D(GetPlayerPosition()->x - candidates[i].x, GetPlayerPosition()->z - candidates[i].z);
        blockedFlags[i] = notBlocked;
        if (flags == 0) {
            deltaX = candidates[i].x - GetPosition()->x;
            deltaZ = candidates[i].z - GetPosition()->z;
            angle = WrapRadians(FX_Atan2(deltaX, deltaZ));
            deltaX = (-LookupSin(angle)) / 2;
            deltaZ = (-LookupCos(angle)) / 2;
            probePoint.x = candidates[i].x;
            probePoint.y = candidates[i].y;
            probePoint.z = candidates[i].z;
            for (j = 0; j < 4; j++) {
                if (IsBlockedPosition(&probePoint) != FALSE) {
                    blockedFlags[i] = blocked;
                    break;
                }
                probePoint.x = probePoint.x + deltaX;
                probePoint.z = probePoint.z + deltaZ;
            }
        }
        if (blockedFlags[i] == 0) {
            if (distances[i] < bestDistance) {
                bestDistance = distances[i];
                bestIndex = i;
            }
        }
    }
    if (bestIndex >= 0) {
        CopyVec(point, &candidates[bestIndex]);
        return TRUE;
    }
    return FALSE;
}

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
