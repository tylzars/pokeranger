#include "Effect/polygon_effect_spawn_and_list.h"
#include "Sound/stream_and_waza_sound.h"
#include "Effect/polygon_effect.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Pokemon/record_effect_spawn.h"
#include "Pokemon/face_heading.h"
#include "Effect/kind_flag_effect_spawn.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/pokemon_movement.h"
#include "Pokemon/remove_and_sight_pick.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Character/character_handle.h"
#include "Pokemon/hit_rate.h"
#include "Save/game_data.h"
#include "Pokemon/pokemon_data.h"
#include "Yakumono/yakumono.h"
#include "Pokemon/facing_point_offset.h"
#include "Pokemon/ground_and_fade_effects.h"
#include "Pokemon/no_action_time.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Math/vector_arithmetic.h"
#include "Mode/mode_mgr_classes.h"
#include "Sound/sound_mgr.h"
#include "Effect/polygon_effect_set_ref.h"
#include "types.h"
#include "Player/player_position.h"
#include "Character/character.h"
#include "Pokemon/pokemon.h"

// Attacks once: plays its animation and sound, shows any effect and can do harm until the animation ends.
void Pokemon::UpdateAttackState(Vec3 *velocity) {
    switch (mStep) {
        case 0: {
            EffectHandle effect;
            Vec3 position;
            Vec3 direction;
            int effectId;
            SetAnimation(POKEMON_ANIM_ATTACK1);
            PlaySpeciesStreamSound();
            SpawnOverheadEffect();
            effectId = GetIdleActionValue();
            if (effectId) {
                position = GetFacingPointPosition(GetFacing());
                direction = GetAngleVector(mHeading);
                Vec3 offset = GetFacingPointOffset(GetFacing());
                offset.z = 0;
                offset.x = 0;
                SpawnKindFlagOffsetEffect(&effect, this, effectId, &position, &direction, &offset, 0xffff);
            }
            if (mKind == POKEMON_KIND_FIELD) {
                Vec3 playerDirection;
                Vec3 *selfPosition = GetPosition();
                s32 deltaX = selfPosition->x - GetPlayerPosition()->x;
                Vec3 *selfPositionForZ = GetPosition();
                s32 deltaZ = selfPositionForZ->z - GetPlayerPosition()->z;
                SetVec(&playerDirection, -deltaX, 0, -deltaZ);
                NormalizeVec(&playerDirection);
                mAttackDirection.x = playerDirection.x;
                mAttackDirection.y = playerDirection.y;
                mAttackDirection.z = playerDirection.z;
                mAttackStrength = 0x1000;
            } else if (mKind == POKEMON_KIND_CAPTURE) {
                mAttackStrength = mRecord->mAttackParams->mAttackStrength;
            }
            mHitKind = HIT_KIND_KNOCKBACK;
            mStep = 1;
            break;
        }
        case 1:
            if (mAnim.IsAnimEnding(mData)) {
                if ((s32) mNoActionTimer < 240) {
                    mNoActionTimer = 240;
                }
                mHitKind = HIT_KIND_NONE;
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

void Pokemon::UpdateActionEffectState(Vec3 *velocity) {
    EffectHandle effect;
    Vec3 direction;
    Vec3 position;
    PlaySpeciesStreamSound();
    mActionEffectTimer = 300;
    int effectId = GetIdleActionValue();
    SetVec(&direction, 0, 0, 0);
    Vec3 *effectPosition = GetShapePosition();
    position.x = effectPosition->x;
    position.y = effectPosition->y;
    position.z = effectPosition->z;
    SpawnKindFlagEffect(&effect, this, effectId, &position, &direction, 0xffff);
    SetState(POKEMON_STATE_DECIDE);
}

// The point it runs to is kept ahead along the heading, so only the timer ends the run.
void Pokemon::UpdateRunAheadState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetAnimation(POKEMON_ANIM_ATTACK1);
            PlaySpeciesStreamSound();
            SpawnOverheadEffect();
            mStateTimer = 180;
            mStep = 1;
            break;
        case 1: {
            Vec3 direction;
            direction = GetAngleVector(mHeading);
            s32 directionX = direction.x;
            s32 directionZ = direction.z;
            Vec3 point = *GetPosition();
            point.x += directionX << 3;
            point.z += directionZ << 3;
            mTarget.x = point.x;
            mTarget.y = point.y;
            mTarget.z = point.z;
            if ((mUpdateFrames & 0x3f) == 0) {
                EffectHandle effect;
                effect.mEmitter = NULL;
                effect.mSerial = 0;
                SpawnRecordEffect(&effect, GetFacing(), 0, 0);
            }
            AdvanceMove(velocity, GetRunSpeed());
            if (mStateTimer == 0) {
                int noActionTime = GetNoActionTime();
                if (mNoActionTimer < noActionTime) {
                    mNoActionTimer = noActionTime;
                }
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
        }
    }
}

void Pokemon::UpdateStreamSoundState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetAnimation(POKEMON_ANIM_ABILITY);
            PlaySpeciesStreamSound();
            mStep = 1;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData)) {
                if ((s32) mNoActionTimer < 60) {
                    mNoActionTimer = 60;
                }
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

void Pokemon::UpdateAheadEffectState(Vec3 *velocity) {
    switch (mStep) {
        case 0: {
            Vec3 direction;
            EffectHandle effect;
            SetAnimation(POKEMON_ANIM_ABILITY);
            PlaySpeciesStreamSound();
            SpawnOverheadEffect();
            direction = GetAngleVector(mHeading);
            Vec3 position = GetFacingPointPosition(GetFacing());
            SpawnKindFlagEffect(&effect, this, GetIdleActionValue(), &position, &direction, 0xffff);
            mStep = 1;
            break;
        }
        case 1:
            if (mAnim.IsAnimEnding(mData)) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}

// Winds up, shoots a curved beam at the target and waits for it to finish before deciding again.
void Pokemon::UpdatePolygonEffectState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            if (mStandAttack1Desc) {
                SetAnimation(POKEMON_ANIM_STAND_ATTACK1);
                mStep = 1;
            } else {
                SetAnimation(POKEMON_ANIM_ATTACK1);
                mStep = 2;
            }
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData)) {
                SetAnimation(POKEMON_ANIM_ATTACK1);
                mStep = 2;
            }
            break;
        case 2: {
            PolygonEffectRef ref;
            PlaySpeciesStreamSound();
            SpawnOverheadEffect();
            Vec3 position = GetFacingPointPosition(GetFacing());
            Vec3 targetPoint = mTarget;
            PolygonEffectMgr *effectMgr = gPolygonEffectMgr;
            SpawnCurveBeamEffect(&ref, effectMgr, &position, &targetPoint, this, 16, GetCharacterEffectFlags(this), 0,
                                 10);
            mPolygonEffect.mEffect = ref.mEffect;
            mPolygonEffect.mId = ref.mId;
            mStep = 3;
            break;
        }
        case 3: {
            PolygonEffect *polygonEffect = mPolygonEffect.mEffect;
            if (!(polygonEffect != NULL && mPolygonEffect.mId == polygonEffect->mId && polygonEffect->mPresent != 0)) {
                polygonEffect = NULL;
            }
            if (polygonEffect != NULL) {
                if (IsCurveBeamComplete(&mPolygonEffect) == FALSE) {
                    break;
                }
            }
            if (mKind != POKEMON_KIND_FOLLOWER) {
                PolygonEffect *liveEffect = mPolygonEffect.mEffect;
                if (!(liveEffect != NULL && mPolygonEffect.mId == liveEffect->mId && liveEffect->mPresent != 0)) {
                    liveEffect = NULL;
                }
                if (liveEffect != NULL) {
                    RemovePolygonEffectByRef(&mPolygonEffect);
                }
            }
            if (mAttack1StandDesc) {
                SetAnimation(POKEMON_ANIM_ATTACK1_STAND);
                mStep = 4;
            } else {
                int noActionTime = GetNoActionTime();
                if (mNoActionTimer < noActionTime) {
                    mNoActionTimer = noActionTime;
                }
                SetAnimation(POKEMON_ANIM_STAND);
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
        }
        case 4:
            if (mAnim.IsAnimEnding(mData)) {
                int noActionTime = GetNoActionTime();
                if (mNoActionTimer < noActionTime) {
                    mNoActionTimer = noActionTime;
                }
                SetAnimation(POKEMON_ANIM_STAND);
                SetState(POKEMON_STATE_DECIDE);
// The flag that guards the spawn is always off, so it never runs.
            }
            break;
    }
}

void Pokemon::UpdateSpawnState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetAnimation(POKEMON_ANIM_ABILITY);
            PlaySpeciesStreamSound();
            mStep = 1;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData)) {
                EnumInt enabled = ENUM_INT_ZERO;
                if (enabled) {
                    if (mSpawnsRemaining != 0) {
                        mSpawnsRemaining = mSpawnsRemaining - 1;
                    }
                    Vec3 homePosition = mHomePosition;
                    Pokemon *spawned = SpawnPokemonFromCharacter(this, 0, &homePosition, mSpawnHeading);
                    spawned->StartJumpAheadStateWithAngle(mSpawnHeading);
                }
                SetState(POKEMON_STATE_UNREACTING_GROUND_REST);
            }
            break;
    }
}

void Pokemon::UpdateBecomeYakumonoState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            if (GetFacing() == POKEMON_FACING_DOWN_LEFT) {
                SetAnimation(POKEMON_ANIM_STAND_ABILITY);
                PlaySpeciesStreamSound();
                mStep = 1;
            } else {
                TurnTowardHeading(GetFacingHeading(POKEMON_FACING_DOWN_LEFT));
                SetMoveAnimation();
            }
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData)) {
                u16 yakumonoId = mRecord->mYakumonoId;
                if (yakumonoId != 0) {
                    SpawnYakumonoFromCharacter(this, yakumonoId, GetPosition());
                    RemoveFromPlay();
                } else {
                    SetState(POKEMON_STATE_UNREACTING_GROUND_REST);
                }
            }
            break;
    }
}

void Pokemon::UpdateState42(Vec3 *velocity) {
    if (mAnim.IsAnimEnding(mData)) {
        if ((s32) mNoActionTimer < 240) {
            mNoActionTimer = 240;
        }
        SetAnimation(POKEMON_ANIM_STAND);
        SetState(POKEMON_STATE_DECIDE);
    }
}

// Runs up to the party follower it picked, holds it a while, then removes it from the party as both leave.
void Pokemon::UpdateFollowerTargetState(Vec3 *velocity) {
    if (mStopFollowingRequested) {
        if (IsCharacterHandleValid(&mOtherObject)) {
            mOtherObject.GetPokemon()->ClearFollowerTarget();
        }
        SetCharacterHandle(&mOtherObject, 0);
    }
    if (IsCharacterHandleValid(&mOtherObject) == FALSE) {
        SetCharacterHandle(&mOtherObject, 0);
        if ((s32) mNoActionTimer < 240) {
            mNoActionTimer = 240;
        }
        SetState(POKEMON_STATE_DECIDE);
        return;
    }
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            ResetMoveState();
            mStep = 1;
            break;
        case 1: {
            Pokemon *follower = mOtherObject.GetPokemon();
            if (follower->mClaimed) {
                SetCharacterHandle(&mOtherObject, 0);
                return;
            }
            Vec3 *followerPosition = GetCharacterHandlePosition(&mOtherObject);
            mTarget.x = followerPosition->x;
            mTarget.y = followerPosition->y;
            mTarget.z = followerPosition->z;
            if (GetTargetDistance() < (mRecord->mBodyRadius << 9) + 0x1000) {
                mOtherObject.GetPokemon()->StartFollowerJumpSpin(this);
                SetAnimation(POKEMON_ANIM_ATTACK1);
                PlaySpeciesStreamSound();
                mStateTimer = 300;
                mStep = 2;
            } else {
                AdvanceMove(velocity, GetRunSpeed());
            }
            break;
        }
        case 2:
            if (mStateTimer == 0) {
                mStep = 3;
            }
            break;
        case 3:
            if (IsCharacterHandleValid(&mOtherObject)) {
                Vec3 *followerPosition = GetCharacterHandlePosition(&mOtherObject);
                s32 y = followerPosition->y;
                s32 z = followerPosition->z;
                s32 x = followerPosition->x;
                mTarget.x = x;
                mTarget.y = y;
                mTarget.z = z + 0x1000;
                if (AdvanceMove(velocity, GetRunSpeed())) {
                    Pokemon *follower = mOtherObject.GetPokemon();
                    ModeMgr *modeMgr = gModeMgr;
                    modeMgr->AddMessagePair(GetCharacterPartyIndex(), this, follower);
                    PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_KIDNAPS));
                    mOtherObject.GetPokemon()->DismissFollower(0);
                    SetCharacterHandle(&mOtherObject, 0);
                    StartFadeOut();
                }
            }
            break;
    }
}
