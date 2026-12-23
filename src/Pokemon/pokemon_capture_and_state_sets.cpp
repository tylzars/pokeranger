#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Math/vector_arithmetic.h"
#include "code_020c1504.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Character/character_mgr.h"
#include "Pokemon/pokemon.h"
#include "Save/game_data.h"
#include "Pokemon/ground_effect_set.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/state_set.h"
#include "Effect/plain_effect_spawn.h"
#include "Player/player_position.h"
#include "Effect/effect_handle.h"
#include "Effect/effect_alive_test.h"
#include "Sound/stream_and_waza_sound.h"
#include "Capture/capture_line_class.h"
#include "Player/player_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Effect/effect_position_read.h"
#include "Pokemon/pre_state_update.h"
#include "Pokemon/pokemon_hit.h"
#include "Pokemon/fgm_kind_and_species_test.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Math/map_random_below.h"
#include "Effect/effect_spawn.h"
#include "Character/character_handle_set.h"
#include "Pokemon/pokemon_touchable.h"
#include "Pokemon/facing_set.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/ground_and_fade_effects.h"
#include "Pokemon/record_effect_stop.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Party/party_and_map_shake_calls.h"
#include "Pokemon/facing_get.h"
#include "Map/terrain_params_and_gene_lists.h"
#include "Player/player_states_and_movement.h"
#include "Math/wrap_radians.h"
#include "Character/condition4_effect.h"
#include "Character/slow_condition_effect.h"
#include "Character/character_handle_position.h"
#include "Pokemon/condition2_effect.h"
#include "fixed_vector_math.h"
#include "Pokemon/target_distance.h"
#include "Pokemon/pokemon_data.h"
#include "Yakumono/yakumono_spawns_and_extras.h"
#include "Map/map.h"
#include "Sound/sound_mgr.h"

s32 gFacingHeadings[4] = {9651, RADIANS_EIGHTH_TURN, -RADIANS_EIGHTH_TURN, -9651};

s32 GetPokemonHeadingQuadrant(s32 heading) {
    if (heading <= -RADIANS_QUARTER_TURN) {
        return 3;
    }
    if (heading < 0) {
        return 2;
    }
    if (heading < RADIANS_QUARTER_TURN) {
        return 1;
    }
    return 0;
}

s32 GetFacingHeading(s32 facing) {
    return gFacingHeadings[facing & 3];
}

// Unit vector (-sin, 0, -cos) of an fx32 radian angle.
Vec3 GetAngleVector(s32 angle) {
    Vec3 direction;
    s32 sine;
    s32 cosine;

    cosine = gSinCosTable[RADIANS_SIN_COS_INDEX((angle < 0) ? -angle : angle) + 1];
    sine = LookupSin(angle);
    SetVec(&direction, -sine, 0, -cosine);
    return direction;
}

// Signed step from one angle toward another by the shorter way, at most the given size.
s32 ComputeTurnStep(s32 fromAngle, s32 toAngle, s32 maxStep) {
    s32 difference;

    if (((fromAngle < 0) ? -fromAngle : fromAngle) >= RADIANS_FULL_TURN) {
        fromAngle = fromAngle % RADIANS_FULL_TURN;
    }
    if (((toAngle < 0) ? -toAngle : toAngle) >= RADIANS_FULL_TURN) {
        toAngle = toAngle % RADIANS_FULL_TURN;
    }
    if (fromAngle < 0) {
        fromAngle += RADIANS_FULL_TURN;
    }
    if (toAngle < 0) {
        toAngle += RADIANS_FULL_TURN;
    }
    difference = toAngle - fromAngle;
    if (difference >= 0) {
        if (difference < RADIANS_HALF_TURN) {
            if (maxStep > difference) {
                maxStep = difference;
            }
        } else {
            difference = RADIANS_FULL_TURN - difference;
            if (maxStep > difference) {
                maxStep = difference;
            }
            maxStep = -maxStep;
        }
    } else if (difference > -RADIANS_HALF_TURN) {
        maxStep = -maxStep;
        if (maxStep < difference) {
            maxStep = difference;
        }
    } else {
        difference = -RADIANS_FULL_TURN - difference;
        if (-maxStep < difference) {
            maxStep = -difference;
        }
    }
    return maxStep;
}

s32 ComputeLength2D(s32 sideX, s32 sideZ) {
    s64 wideX;
    s64 wideZ;

    wideX = sideX;
    wideZ = sideZ;
    return FX_Sqrt(((wideX * wideX) >> 12) + ((wideZ * wideZ) >> 12));
}

// True when x and z lie in the 0x100 by 0xc0 box at the view origin, widened by margin.
BOOL IsPointNearView(Vec3 *point, s32 margin) {
    const Vec3 &viewOrigin = GetViewOrigin();
    s32 x = viewOrigin.x;
    s32 z = viewOrigin.z;
    if (point->x > x - margin && point->x < x + margin + 0x100 && point->z > z - margin &&
        point->z < z + margin + 0xc0) {
        return TRUE;
    }
    return FALSE;
}

void Pokemon::GetMemberFollowPosition(s32 player, s32 member, Vec3 *output) {
    if (mFlying != 0) {
        GetFlyingSidePosition(&gGameData->mParties[player], member, output);
    } else {
        GetGroundSidePosition(&gGameData->mParties[player], member, output);
    }
}

void Pokemon::ApplyPokemonFlags(u32 flags) {
    Vec3 unused;
    SetVec(&unused, 0, 0, 0);
    if ((flags & POKEMON_FLAG_HIDDEN_WAIT) != 0 && mKind == POKEMON_KIND_FIELD) {
        if (mUsesSpawnHeading != 0) {
            SetHiddenWaitStateWithAngle(mSpawnHeading);
        } else {
            SetHiddenWaitState();
        }
    } else if ((flags & POKEMON_FLAG_CAPTURE_BLOCKED) != 0) {
        mPokemonFlags &= ~POKEMON_FLAG_CAPTURE_BLOCKED;
    } else if ((flags & POKEMON_FLAG_CONDITION2) != 0) {
        ApplyCondition2();
    } else if ((flags & POKEMON_FLAG_CONDITION4) != 0) {
        ApplyCondition4();
    } else if ((flags & POKEMON_FLAG_CONDITION8) != 0) {
        ApplyCondition8();
    } else if ((flags & POKEMON_FLAG_RUN_TO_PLAYER) != 0 && mKind == POKEMON_KIND_FIELD) {
        Vec3 *playerPosition = GetPlayerPosition();
        mTarget.x = playerPosition->x;
        mTarget.y = playerPosition->y;
        mTarget.z = playerPosition->z;
        mTargetSet = 1;
        mRunning = 1;
        SetState(POKEMON_STATE_MOVE);
    } else if ((flags & POKEMON_FLAG_HIDING) != 0) {
        mHidden = 1;
        mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
        mShadow.mHidden = 1;
        SetGroundEffect(TRUE);
    }
}

s32 Pokemon::GetSpeciesId() {
    return GetCharacterId();
}

BOOL Pokemon::IsCapturableNow() {
    if (mCanHide != 0 && mHidden != 0) {
        return FALSE;
    }
    return mCapturable;
}

// Takes a new loop count while capturing: reaction, experience bonuses and circling effects.
void Pokemon::SetCaptureCount(s32 loopCount, s32 loopCharacterCount) {
    u8 previousCount;
    if (mCaptureOrder != 0) {
        return;
    }
    previousCount = mCaptureCount;
    if (mHiddenInObject != 0) {
        mHiddenInObjectTimer = 0;
        SetState(POKEMON_STATE_DECIDE);
    }
    if (loopCount > 255) {
        loopCount = 255;
    }
    mCaptureCount = loopCount;
    if (mCaptureCount != 0) {
        mLoopFlashPending = 1;
    }
    switch (mState) {
        case POKEMON_STATE_HOP_THEN_RUN:
        case POKEMON_STATE_HOP_BACK:
        case 0x3b:
        case 0x3c:
        case 0x3d:
        case POKEMON_STATE_ORBITING_EFFECT:
        case 0x3f:
        case 0x40:
        case POKEMON_STATE_FLOAT:
        case POKEMON_STATE_KNOCKBACK:
        case POKEMON_STATE_PAUSED:
        case POKEMON_STATE_HIT_BOUNCE:
        case POKEMON_STATE_HELD:
        case POKEMON_STATE_HIT_SPIN:
            break;
        default:
            switch (GetCaptureAction()) {
                case POKEMON_ACTION_GROW:
                    mGrowsByStretching = 0;
                    SetState(POKEMON_STATE_GROW);
                    break;
                case POKEMON_ACTION_STRETCH_GROW:
                    mGrowsByStretching = 1;
                    SetState(POKEMON_STATE_GROW);
                    break;
            }
    }
    // Loops beyond the number needed add a percentage of the spare experience.
    PokemonRecord *record = mRecord;
    s32 baseExperience = record->mBaseExperience;
    if (loopCount > 0) {
        if (previousCount < loopCount) {
            s32 surplusExperience = record->mSurplusExperience;
            if (surplusExperience > 0) {
                s32 experienceCurve = record->mSurplusExperienceRow;
                s32 extraLoops = loopCount - GetRecordCaptureCountNeeded();
                if (extraLoops > 0) {
                    s32 percent;
                    PokemonDataTable *table = gPokemonDataTable;
                    extraLoops--;
                    if ((u32) extraLoops > 31) {
                        extraLoops = 31;
                    }
                    percent = *(experienceCurve * 32 + (table->mExperienceData + extraLoops));
                    if (percent > 0) {
                        surplusExperience = surplusExperience * percent;
                        mSurplusExperienceBonus += surplusExperience / 100;
                    }
                }
            }
            // More characters looped together give a bigger bonus.
            s32 bonus;
            switch (loopCharacterCount) {
                case 0:
                case 1:
                    bonus = 0;
                    break;
                case 2:
                    bonus = baseExperience * 50 / 100;
                    break;
                case 3:
                    bonus = baseExperience * 70 / 100;
                    break;
                default:
                    bonus = baseExperience * 100 / 100;
                    break;
            }
            mTargetCountExperienceBonus = bonus;
        }
    } else {
        mSurplusExperienceBonus = 0;
        mTargetCountExperienceBonus = 0;
    }
    // Each new loop removes one circling effect.
    if (mOrbitEffectCount != 0 && previousCount < loopCount) {
        s32 offset = mOrbitEffectCount - 1;
        if (IsEffectAlive(&mOrbitEffects[offset]) != FALSE) {
            Vec3 position = *GetEffectPos(&mOrbitEffects[offset]);
            EffectHandle newEffect;
            StopEffect(&mOrbitEffects[offset]);
            EffectEmitter *cleared = 0;
            mOrbitEffects[offset].mEmitter = cleared;
            if (cleared != NULL) {
                mOrbitEffects[offset].mSerial = cleared->mSerial;
            } else {
                mOrbitEffects[offset].mSerial = 0;
            }
            PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_POUDER));
            SpawnPlainEffect(&newEffect, this, 0x129, &position, 0, 0, 0xffff);
        }
        // One species changes form when the last is gone.
        mOrbitEffectCount--;
        if (mOrbitEffectCount == 0) {
            if (GetCharacterId() == SPECIES_ENTEI_ORBIT) {
                mSpeciesTimer = 1;
                SetPokemonSpecies(this, SPECIES_ENTEI_NO_ORBIT);
            }
        }
    }
}

void Pokemon::ResetCaptureCount() {
    Map *map;

    if (mCaptureOrder != 0) {
        return;
    }
    mCaptureCount = 0;
    if (mKind == POKEMON_KIND_CAPTURE) {
        map = gMapMgr->mCurrentMap;
        if (map != NULL && map->mCaptureLine != NULL) {
            RemoveLineCharacter(map->mCaptureLine, this);
        }
    }
    mLineLoopCount = 0;
    mSurplusExperienceBonus = 0;
    mTargetCountExperienceBonus = 0;
}

void Pokemon::ReactToLineBreak() {
    if (mCaptureOrder != 0) {
        return;
    }
    if (mCaptureCount == 0) {
        return;
    }
    switch (GetCharacterId()) {
        case SPECIES_LIZAADON_A:
            if (mState == POKEMON_STATE_RANDOM_EFFECT) {
                return;
            }
            mLineHitReaction = 0;
            StopEffects();
            SetPokemonSpecies(this, 6);
            SetState(POKEMON_STATE_RANDOM_EFFECT);
            return;
        case SPECIES_BOOMANDA:
            if (GetPosition()->y != 0) {
                return;
            }
            mLineHitReaction = 0;
            StopEffects();
            mSpeciesTimer = MapRandomBelow(0x3c) + 0x258;
            mFlying = 1;
    }
}

void Pokemon::SetCaptureRoll(s32 roll) {
    if (mCaptureOrder == 0) {
        mCaptureRoll = roll;
    }
}

void Pokemon::CountDrawnLoop() {
    mLineLoopCount++;
    mTotalLoopCount++;
    if (mLineLoopCount > mBestLineLoopCount) {
        mBestLineLoopCount = mLineLoopCount;
    }
    if (GetCapturePercent() >= 100) {
        if (mLineLoopCount <= 1) {
            mExtraLoopCount = 1;
        } else {
            mExtraLoopCount++;
        }
    } else {
        mExtraLoopCount = 0;
    }
}

BOOL Pokemon::IsNotInFallOrJumpState() {
    switch (mState) {
        case POKEMON_STATE_FALL:
        case 0x10:
        case POKEMON_STATE_JUMP:
        case POKEMON_STATE_JUMP_AHEAD:
            return FALSE;
    }
    return TRUE;
}

BOOL Pokemon::IsMovingToPoint() {
    if (mState == POKEMON_STATE_MOVE_TO_POINT) {
        return TRUE;
    }
    return FALSE;
}

BOOL Pokemon::IsInSteeredState() {
    if (mState == POKEMON_STATE_STEERED) {
        return TRUE;
    }
    return FALSE;
}

// True when a line loop adds nothing to the count.
s32 Pokemon::IgnoresLoops() {
    if ((mPokemonFlags & POKEMON_FLAG_CAPTURE_BLOCKED) != 0) {
        return 1;
    }
    return mIgnoresHits;
}

BOOL Pokemon::IsIgnoringHits() {
    return mIgnoresHits;
}
// Always false.
BOOL Pokemon::IsCapturedInstantly() {
    return FALSE;
}

s32 Pokemon::GetCapturePercent() {
    if ((s32) mCaptureCount >= mCaptureCountNeeded) {
        return 100;
    }
    return 0;
}

s32 Pokemon::GetRecordCaptureCountNeeded() {
    return mRecord->mCaptureCountNeeded;
}

void Pokemon::SpawnCaptureFullEffect() {
    Vec3 position;
    Vec3 *current = GetShapePosition();
    position.x = current->x;
    position.y = current->y;
    position.z = current->z;
    EffectHandle effect;
    s32 effectId;
    if (IsLargeSize() != FALSE) {
        effectId = 0xeb;
    } else if (IsSmallSize() != FALSE) {
        effectId = 0xe9;
    } else {
        effectId = 0xea;
    }
    SetEffectHandle(&effect,
                    SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, effectId, 0, &position, 0, 0, 0xffff, 0, 0, 6));
}

BOOL Pokemon::IsCaptureRollWon() {
    u8 roll;
    if (IsDeoxysOtherThanN() != FALSE) {
        return FALSE;
    }
    roll = mCaptureRoll;
    if (GetCapturePercent() > roll) {
        return TRUE;
    }
    return FALSE;
}

// Flags a reaction to a line hit, unless the Pokemon is already reacting, protected or busy.
void Pokemon::RequestLineHitReaction() {
    if ((s32) mLineHitReaction > 0) {
        return;
    }
    if ((mPokemonFlags & POKEMON_FLAG_CAPTURE_BLOCKED) != 0) {
        return;
    }
    if (mIgnoresHits != 0) {
        return;
    }
    if (IsActionEffectActive(this) != FALSE) {
        return;
    }
    switch (mState) {
        case POKEMON_STATE_RECORD_EFFECT:
        case POKEMON_STATE_KEPT_RECORD_EFFECT:
        case POKEMON_STATE_TURN_TO_FOCUS:
        case POKEMON_STATE_MOVE_ATTACK:
        case POKEMON_STATE_FALL:
        case 0x10:
        case POKEMON_STATE_JUMP:
        case POKEMON_STATE_PEEK_OUT:
        case POKEMON_STATE_CHASE:
        case POKEMON_STATE_RUN_PAST:
        case POKEMON_STATE_ATTACK:
        case POKEMON_STATE_ACTION_EFFECT:
        case POKEMON_STATE_STREAM_SOUND:
        case POKEMON_STATE_AHEAD_EFFECT:
        case POKEMON_STATE_SINK:
        case POKEMON_STATE_EMERGE:
        case POKEMON_STATE_LEAP_OUT:
        case POKEMON_STATE_PULSE_KIRI_ON:
        case POKEMON_STATE_PULSE_KIRI_OFF:
        case POKEMON_STATE_TURNING_EFFECT:
        case POKEMON_STATE_SPAWN_PAIR:
        case POKEMON_STATE_CIRCLING:
        case POKEMON_STATE_OUT_AND_BACK:
        case POKEMON_STATE_HOP_THEN_RUN:
        case POKEMON_STATE_HOP_BACK:
        case 0x3b:
        case 0x3c:
        case 0x3d:
        case POKEMON_STATE_ORBITING_EFFECT:
        case 0x3f:
        case 0x40:
        case 0x41:
        case POKEMON_STATE_CONDITION_WAIT:
        case POKEMON_STATE_FLOAT:
        case POKEMON_STATE_KNOCKBACK:
        case POKEMON_STATE_PAUSED:
        case POKEMON_STATE_PUSH_SPIN:
        case POKEMON_STATE_HIT_BOUNCE:
        case 0x48:
        case POKEMON_STATE_LOOK_AROUND:
        case POKEMON_STATE_HELD:
        case POKEMON_STATE_SHAKE:
        case POKEMON_STATE_DROP_SHAKE:
        case POKEMON_STATE_SPIN:
        case POKEMON_STATE_HIT_SPIN:
        case POKEMON_STATE_LEAVE:
        case POKEMON_STATE_CAPTURED:
        case POKEMON_STATE_SHRINK_RING:
        case POKEMON_STATE_NEW_SPECIES:
        case POKEMON_STATE_RANDOM_EFFECT:
        case POKEMON_STATE_START_EFFECT_SERIES:
        case POKEMON_STATE_SPAWN_FLANKS:
        case POKEMON_STATE_AIMED_EFFECT:
            return;
    }
    // One species only reacts while off the ground.
    if (GetCharacterId() == SPECIES_BOOMANDA) {
        if (GetPosition()->y == 0) {
            return;
        }
    }
    mLineHitReaction = 1;
}

// The capture number is shown only with no orbit effects and while not hidden in an object.
BOOL Pokemon::ShouldShowCaptureNumber() {
    if (mOrbitEffectCount != 0) {
        return FALSE;
    }
    if (mHiddenInObject == 0) {
        return TRUE;
    }
    return FALSE;
}

// The stored direction if one is set, else the unit vector toward the player.
void Pokemon::GetStoredOrPlayerDirection(Vec3 *direction, s32 *scale) {
    Vec3 toPlayer;
    s32 offsetX;
    s32 offsetZ;
    if (mAttackStrength != 0) {
        direction->x = mAttackDirection.x;
        direction->y = mAttackDirection.y;
        direction->z = mAttackDirection.z;
        *scale = mAttackStrength;
    } else {
        offsetX = GetPosition()->x - GetPlayerPosition()->x;
        offsetZ = GetPosition()->z - GetPlayerPosition()->z;
        SetVec(&toPlayer, -offsetX, 0, -offsetZ);
        NormalizeVec(&toPlayer);
        direction->x = toPlayer.x;
        direction->y = toPlayer.y;
        direction->z = toPlayer.z;
        *scale = 0x1000;
    }
}

s32 Pokemon::GetNearDistance() {
    if (mKind == POKEMON_KIND_FIELD) {
        return mRecord->mFieldParams->mNearDistance << 9;
    }
    return 0;
}

s32 Pokemon::GetFarDistance() {
    s32 kind = mKind;
    if (kind == POKEMON_KIND_FIELD) {
        return mRecord->mFieldParams->mFarDistance << 9;
    } else if (kind == POKEMON_KIND_FOLLOWER) {
        return mRecord->mFollowerParams->mFarDistance << 9;
    } else if (kind == POKEMON_KIND_CAPTURE) {
        return mRecord->mCaptureParams->mFarDistance << 9;
    }
    return 0;
}

s32 Pokemon::GetSightAngle() {
    if (mKind == POKEMON_KIND_FIELD) {
        return mRecord->mFieldParams->mSightDegrees * 0x47;
    }
    if (mKind == POKEMON_KIND_CAPTURE) {
        return mRecord->mCaptureParams->mSightDegrees * 0x47;
    }
    return 0;
}

BOOL Pokemon::HasMapIcon() {
    if (mState == POKEMON_STATE_INITIAL || mState == POKEMON_STATE_HIDDEN_WAIT) {
        return FALSE;
    }
    return TRUE;
}

BOOL Pokemon::IsHidden() {
    if (mCanHide != 0 && mHidden != 0) {
        return TRUE;
    }
    if (mHiddenByTerrain != 0 && (mDrawFlags & BILLBOARD_FLAG_HIDDEN) != 0) {
        return TRUE;
    }
    return FALSE;
}

void Pokemon::StartCaptureReaction() {
    mFacesPlayer = 1;
}

void Pokemon::StopCaptureReaction(s32 damageKind) {
    mFacesPlayer = 0;
    s32 timer = mNoActionTimer;
    if (timer < 240) {
        mNoActionTimer = 240;
    }
    if (mMoveKind == POKEMON_MOVE_KIND_HIDE_WHILE_MOVING) {
        SetAnimation(POKEMON_ANIM_STAND);
    }
}

// Experience for this object, or 0 when it gives none.
s32 Pokemon::GetGrantedExperience() {
    if (IsCaptured()) {
        return GetExperienceReward();
    }
    return 0;
}

s32 Pokemon::GetExperienceReward() {
    return mTargetCountExperienceBonus + (mRecord->mBaseExperience + mSurplusExperienceBonus);
}

BOOL Pokemon::StartFollowerJumpSpin(Character *target) {
    if (mKind == POKEMON_KIND_FOLLOWER) {
        SetCharacterHandle(&mOtherObject, target);
        SetTouchable(FALSE);
        mClaimed = 1;
        SetState(POKEMON_STATE_JUMP_SPIN);
        return TRUE;
    }
    return FALSE;
}

BOOL Pokemon::DismissFollower(s32 unused) {
    if (mKind == POKEMON_KIND_FOLLOWER) {
        RemovePartyCharacter(GetCharacterPartyIndex(), this);
        SetCollisionEnabled(FALSE);
        SetState(POKEMON_STATE_FADE_OUT);
        return TRUE;
    }
    return FALSE;
}

void Pokemon::ClearFollowerTarget() {
    if (mKind == POKEMON_KIND_FOLLOWER) {
        SetCharacterHandle(&mOtherObject, NULL);
    }
}

void Pokemon::FollowGroupLeader(Character *leader) {
    if (mKind != POKEMON_KIND_FOLLOWER) {
        mLeadsGroup = 0;
        SetCharacterHandle(&mOtherObject, leader);
        if (mState != POKEMON_STATE_FOLLOW_LEADER) {
            SetState(POKEMON_STATE_FOLLOW_LEADER);
        }
    }
}

void Pokemon::SetState42() {
    if (mAbilityStandDesc != 0) {
        SetFacing(POKEMON_FACING_DOWN_LEFT);
        mHeading = GetFacingHeading(GetFacing());
        SetAnimation(POKEMON_ANIM_ABILITY_STAND);
        PlaySpeciesStreamSound();
        SetState(0x2a);
    }
}

void Pokemon::StartTurnToFocusState() {
    if (mState != POKEMON_STATE_TURN_TO_FOCUS) {
        if (mStandAttack1Desc != 0) {
            SetAnimation(POKEMON_ANIM_STAND_ATTACK1);
        }
        mLineHitReaction = 0;
        SetState(POKEMON_STATE_TURN_TO_FOCUS);
    }
}

// Only from moving or ground rest; aims at a line end in sight, else at the given position.
void Pokemon::StartChaseState(Vec3 *position) {
    s32 index;
    s32 index2;
    Vec3 point;
    switch (mState) {
        case POKEMON_STATE_MOVE:
        case POKEMON_STATE_GROUND_REST:
            mChaseEndsInEffect = 1;
            mStateValue = 0;
            SetState(POKEMON_STATE_CHASE);
            if (FindLineEndInSight(this, &point, &index, &index2) != FALSE) {
                mTarget.x = point.x;
                mTarget.y = point.y;
                mTarget.z = point.z;
            } else {
                mTarget.x = position->x;
                mTarget.y = position->y;
                mTarget.z = position->z;
            }
            break;
    }
}

void Pokemon::StartFadeOut() {
    if (mHiddenInObject != 0) {
        mHiddenInObject = 0;
        SpawnFadeOutEffect();
        mAlpha = 2;
    }
    StopRecordEffect();
    StopEffects();
    mHitKind = HIT_KIND_NONE;
    SetCollisionEnabled(FALSE);
    SetState(POKEMON_STATE_FADE_OUT);
}

// Asks every other active capture Pokemon to leave.
void Pokemon::RequestOtherCaptureLeave() {
    Pokemon *other;
    for (other = mList->mFirst; other != NULL; other = other->mNext) {
        if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 &&
            other->mKind == POKEMON_KIND_CAPTURE) {
            if (GetCharacterId() == SPECIES_BUUBAA_FLANK) {
                SetPokemonSpecies(this, 0x51);
            }
            other->mLeaveRequested = 1;
        }
    }
}

BOOL Pokemon::StartRiseAwayState(Character *target) {
    SetCharacterHandle(&mOtherObject, target);
    mHitKind = HIT_KIND_NONE;
    SetAnimation(POKEMON_ANIM_ABILITY);
    SetState(POKEMON_STATE_RISE_AWAY);
    return TRUE;
}

BOOL Pokemon::TryStartPlayerLaunch(Character *target) {
    if (mState == POKEMON_STATE_LAUNCH_PLAYER && mStep == 1) {
        SetCharacterHandle(&mOtherObject, target);
        mTarget = GetMapRecordOrCenter(&mAccessMap, GetSpawnId());
        mHitKind = HIT_KIND_NONE;
        if (mStandAbilityDesc != 0) {
            SetAnimation(POKEMON_ANIM_STAND_ABILITY);
        } else {
            SetAnimation(POKEMON_ANIM_ABILITY);
        }
        mFgmHandle[0].Play(SE_EAT03);
        mStep = 2;
        return TRUE;
    }
    return FALSE;
}

void Pokemon::SetHiddenWaitState() {
    PrepareHiddenWaitState();
    SetState(POKEMON_STATE_HIDDEN_WAIT);
}

void Pokemon::SetHiddenWaitStateWithAngle(s32 angle) {
    mUsesSpawnHeading = 1;
    mSpawnHeading = WrapRadians(angle);
    PrepareHiddenWaitState();
    SetState(POKEMON_STATE_HIDDEN_WAIT);
}

void Pokemon::SetHiddenWaitStateWithFall() {
    PrepareHiddenWaitState();
    mPokemonFlags |= POKEMON_FLAG_REVEAL_FALL;
    SetState(POKEMON_STATE_HIDDEN_WAIT);
}

void Pokemon::SetHiddenWaitStateWithFallAttack() {
    PrepareHiddenWaitState();
    mPokemonFlags |= POKEMON_FLAG_REVEAL_FALL_ATTACK;
    SetState(POKEMON_STATE_HIDDEN_WAIT);
}

void Pokemon::PrepareHiddenWaitState() {
    SetTouchable(FALSE);
    SetCollisionEnabled(FALSE);
    ResetCaptureCount();
    mHidden = 1;
    mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    mShadow.mHidden = 1;
    mHitKind = HIT_KIND_NONE;
    mPokemonFlags |= POKEMON_FLAG_HIDDEN_WAIT;
}

static s32 gIndexedAnimationIds[14] = {
    POKEMON_ANIM_STAND,         POKEMON_ANIM_WALK,          POKEMON_ANIM_ATTACK1,       POKEMON_ANIM_ABILITY,
    POKEMON_ANIM_STAND_WALK,    POKEMON_ANIM_WALK_STAND,    POKEMON_ANIM_STAND_ATTACK1, POKEMON_ANIM_ATTACK1_STAND,
    POKEMON_ANIM_STAND_ABILITY, POKEMON_ANIM_ABILITY_STAND, POKEMON_ANIM_HOVER,         POKEMON_ANIM_FLY,
    POKEMON_ANIM_FLY_STAND,     POKEMON_ANIM_STAND_FLY};

void Pokemon::StartJumpAheadState(s32 angle) {
    s32 aheadX;
    s32 aheadY;
    s32 selfZ;
    s32 sine;
    s32 aheadZ;
    Vec3 *position;
    mVelocityY = 0;
    position = GetPosition();
    aheadX = position->x;
    aheadY = position->y;
    selfZ = position->z;
    angle = WrapRadians(angle);
    sine = LookupSin(angle);
    aheadX -= sine;
    if (angle < 0) {
        angle = -angle;
    }
    aheadZ = selfZ - ((const s16 *) gSinCosTable)[RADIANS_SIN_COS_INDEX(angle) + 1];
    mTarget.x = aheadX;
    mTarget.y = aheadY;
    mTarget.z = aheadZ;
    SetState(POKEMON_STATE_JUMP_AHEAD);
}

void Pokemon::StartJumpAheadStateWithAngle(s32 angle) {
    mUsesSpawnHeading = 1;
    mSpawnHeading = WrapRadians(angle);
    mVelocityY = 0;
    SetCollisionEnabled(FALSE);
    mUsesFlyingCollision = 1;
    StartJumpAheadState(angle);
}

void Pokemon::SetFallState() {
    mVelocityY = 0;
    SetState(POKEMON_STATE_FALL);
}

void Pokemon::StartFallStateAhead(s32 angle) {
    mVelocityY = 0;
    SetCollisionEnabled(FALSE);
    mUsesFlyingCollision = 1;
    StartJumpAheadState(angle);
    SetState(POKEMON_STATE_FALL);
}

void Pokemon::StartPushSpinState(Vec3 *velocity) {
    CopyVec(&mHitVelocity, velocity);
    SetState(POKEMON_STATE_PUSH_SPIN);
}

void Pokemon::EnterOutOfPlayState() {
    mPokemonFlags |= POKEMON_FLAG_HIDDEN_OUT_OF_PLAY;
    SetCollisionEnabled(FALSE);
    mHidden = 1;
    mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    mShadow.mHidden = 1;
    mCharacterFlags &= ~CHARACTER_FLAG_IN_PLAY;
    mHitKind = HIT_KIND_NONE;
    SetTouchable(FALSE);
    SetState(POKEMON_STATE_OUT_OF_PLAY);
}

void Pokemon::LeaveOutOfPlayState() {
    mPokemonFlags &= ~POKEMON_FLAG_HIDDEN_OUT_OF_PLAY;
    SetCollisionEnabled(TRUE);
    mHidden = 0;
    mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
    mShadow.mHidden = 0;
    mCharacterFlags |= CHARACTER_FLAG_IN_PLAY;
    SetState(POKEMON_STATE_INITIAL);
}

void Pokemon::StartMoveToPointState(Vec3 *position, s32 callCount) {
    s32 targetX = position->x;
    s32 targetZ = position->z;
    s32 targetHeight = position->y;
    mTargetHeight = targetHeight;
    mTarget.x = targetX;
    mTarget.y = 0;
    mTarget.z = targetZ;
    mMoveToSpeed = FX_DivS32(GetTargetDistance(), callCount);
    SetState(POKEMON_STATE_MOVE_TO_POINT);
}

void Pokemon::StartIndexedAction(s32 index) {
    if (index <= 13) {
        SetAnimation(gIndexedAnimationIds[index]);
        mHidden = 0;
        SetState(POKEMON_STATE_ANIM_THEN_REST);
    } else if (index == 14) {
        SetState(POKEMON_STATE_RANDOM_EFFECT);
    }
}

void Pokemon::SetRecordEffectState() {
    SetState(POKEMON_STATE_RECORD_EFFECT);
}

void Pokemon::SetState106() {
    if (mState != 0x6a) {
        SetState(0x6a);
    }
}

void Pokemon::SetState107() {
    if (mState != 0x6b) {
        SetState(0x6b);
    }
}

void Pokemon::SetAssistCenterEffectState(s32 value) {
    if (mState != POKEMON_STATE_ASSIST_CENTER_EFFECT) {
        mStateValue = value;
        SetState(POKEMON_STATE_ASSIST_CENTER_EFFECT);
    }
}

BOOL Pokemon::IsNotInAssistCenterEffectState() {
    if (mState != POKEMON_STATE_ASSIST_CENTER_EFFECT) {
        return TRUE;
    }
    return FALSE;
}

void Pokemon::SetLeaveCenterEffectState(s32 value) {
    if (mState != POKEMON_STATE_LEAVE_CENTER_EFFECT) {
        mStateValue = value;
        SetState(POKEMON_STATE_LEAVE_CENTER_EFFECT);
    }
}

BOOL Pokemon::IsNotInLeaveCenterEffectState() {
    if (mState != POKEMON_STATE_LEAVE_CENTER_EFFECT) {
        return TRUE;
    }
    return FALSE;
}

void Pokemon::SetHealState() {
    if (mState != POKEMON_STATE_HEAL) {
        SetState(POKEMON_STATE_HEAL);
    }
}

BOOL Pokemon::IsNotInHealState() {
    if (mState != POKEMON_STATE_HEAL) {
        return TRUE;
    }
    return FALSE;
}

void Pokemon::SetHpToLineTypeState() {
    if (mState != POKEMON_STATE_HP_TO_LINE_TYPE) {
        SetState(POKEMON_STATE_HP_TO_LINE_TYPE);
    }
}

BOOL Pokemon::IsNotInHpToLineTypeState() {
    if (mState != POKEMON_STATE_HP_TO_LINE_TYPE) {
        return TRUE;
    }
    return FALSE;
}

void Pokemon::SetHoldOthersState() {
    if (mState != POKEMON_STATE_HOLD_OTHERS) {
        SetState(POKEMON_STATE_HOLD_OTHERS);
    }
}

BOOL Pokemon::IsNotInHoldOthersState() {
    if (mState != POKEMON_STATE_HOLD_OTHERS) {
        return TRUE;
    }
    return FALSE;
}

void Pokemon::RequestHeldEnd() {
    if (mState == POKEMON_STATE_HELD) {
        mStep = 10;
    }
}

void Pokemon::SetAttackAnimHoldState() {
    if (mState != POKEMON_STATE_ATTACK_ANIM_HOLD) {
        SetState(POKEMON_STATE_ATTACK_ANIM_HOLD);
    }
}

void Pokemon::LeaveAttackAnimHoldState() {
    if (mState == POKEMON_STATE_ATTACK_ANIM_HOLD) {
        SetAnimation(POKEMON_ANIM_STAND);
        SetState(POKEMON_STATE_DECIDE);
    }
}

// Maps one numbering of kinds to another; 18 means that the kind is not listed.
s32 RemapKind(s32 kind) {
    switch (kind) {
        case LINE_TYPE_DOKU:
            return 0;
        case LINE_TYPE_HIKOU:
            return 1;
        case LINE_TYPE_GHOST:
            return 2;
        case LINE_TYPE_HONOO:
            return 3;
        case LINE_TYPE_MIZU:
            return 4;
        case LINE_TYPE_KUSA:
            return 6;
        case LINE_TYPE_KOORI:
            return 7;
        case LINE_TYPE_MUSI:
            return 11;
        case LINE_TYPE_JIMEN:
            return 12;
        case LINE_TYPE_IWA:
            return 13;
        case LINE_TYPE_ESP:
            return 15;
        case LINE_TYPE_KAKUTOU:
            return 14;
        case LINE_TYPE_DENKI:
            return 5;
        case 17:
            return 16;
        case 18:
            return 17;
        default:
            return 18;
    }
}

BOOL Pokemon::IsBestPercentOver100() {
    if (GetBestPercentAgainstSelf() > 100) {
        return TRUE;
    }
    return FALSE;
}

s32 Pokemon::GetBestPercentAgainstSelf() {
    s32 kind;
    s32 best;
    s32 percent;
    Pokemon *other;
    kind = GetLineType();
    if (RemapKind(kind) == 18) {
        return 100;
    }
    best = 0;
    other = mList->mFirst;
    while (other != NULL) {
        if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 &&
            other->mKind == POKEMON_KIND_CAPTURE) {
            percent = other->GetPercentAgainstKind(kind);
            if (percent > best) {
                best = percent;
            }
        }
        other = other->mNext;
    }
    return best;
}

s32 Pokemon::GetPercentAgainstKind(s32 kind) {
    s32 result = 0;
    s32 percent = 100;
    s32 remappedKind = RemapKind(kind);
    EnumInt column = (EnumInt) mRecord->mTypeIndex;
    EnumInt rowOffset = (EnumInt) (kind * 20);
    kind = rowOffset;
    u8 *table = gPokemonDataTable->mTypeLines;
    u8 value = (table + column)[kind];
    if (value == 0) {
        percent = 0;
    } else if ((table + kind)[18] != 0) {
        percent = FX_DivS32(value * percent, (table + kind)[18]);
    }
    if (remappedKind == 6 || remappedKind == 7 || remappedKind == 12) {
        if (mFlying == 0) {
            result = percent;
        }
    } else {
        result = percent;
    }
    return result;
}

void Pokemon::SetCarryAwayState(Character *object) {
    Vec3 *position;
    if (mState != POKEMON_STATE_CARRY_AWAY) {
        SetCharacterHandle(&mOtherObject, object);
        Vec3 copy;
        position = GetCharacterHandlePosition(&mOtherObject);
        copy = *position;
        mTargetHeight = copy.y;
        mTarget.x = copy.x;
        mTarget.y = copy.y;
        mTarget.z = copy.z;
        SetState(POKEMON_STATE_CARRY_AWAY);
    }
}

void Pokemon::SetDeliverState(Character *object, Vec3 *position) {
    if (mState != POKEMON_STATE_DELIVER) {
        SetCharacterHandle(&mOtherObject, object);
        mTarget.x = position->x;
        mTarget.y = position->y;
        mTarget.z = position->z;
        SetState(POKEMON_STATE_DELIVER);
    }
}

void Pokemon::SetShrinkRingState() {
    if (mState != POKEMON_STATE_SHRINK_RING) {
        SetCollisionEnabled(FALSE);
        StopRecordEffect();
        StopEffects();
        SetState(POKEMON_STATE_SHRINK_RING);
    }
}

void Pokemon::SetIgnoresHomeArea(u8 ignores) {
    mIgnoresHomeArea = ignores;
}

void Pokemon::ApplyCondition8() {
    s32 frames;
    if ((mPokemonFlags & POKEMON_FLAG_CONDITION8) == 0) {
        PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_POISON_PEN01));
    }
    SetAnimation(POKEMON_ANIM_STAND);
    mPokemonFlags |= POKEMON_FLAG_CONDITION8;
    SetCondition8Effect(this, TRUE);
    frames = (mRecord->mHitRates->mHitType2Rate * 240) / 100;
    if (mConditionTimer < frames) {
        mConditionTimer = frames;
    }
    SetState(POKEMON_STATE_GROUND_REST);
}

void Pokemon::ApplyCondition4() {
    s32 frames;
    SetAnimation(POKEMON_ANIM_STAND);
    mPokemonFlags |= POKEMON_FLAG_CONDITION4;
    SetCondition4Effect(this, TRUE);
    frames = (mRecord->mHitRates->mCondition4TimeRate * 300) / 100;
    if (mConditionTimer < frames) {
        mConditionTimer = frames;
    }
    SetState(POKEMON_STATE_GROUND_REST);
}

void Pokemon::ApplyCondition2() {
    s32 frames;
    SetAnimation(POKEMON_ANIM_STAND);
    mPokemonFlags |= POKEMON_FLAG_CONDITION2;
    frames = (mRecord->mHitRates->mCondition2TimeRate * 180) / 100;
    if (mConditionTimer < frames) {
        mConditionTimer = frames;
    }
    SpawnCondition2Effect();
    SetState(POKEMON_STATE_CONDITION_WAIT);
}
