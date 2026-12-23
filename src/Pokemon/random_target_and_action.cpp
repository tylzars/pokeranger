#include "Pokemon/random_target_and_action.h"
#include "Pokemon/follow_hide_and_rest.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Math/map_random_below.h"
#include "Pokemon/pokemon_hit.h"
#include "Pokemon/state_set.h"
#include "Pokemon/rest_state_get.h"
#include "Map/map.h"

#pragma thumb on

s32 Pokemon::TryPickRandomTarget() {
    if (mState != POKEMON_STATE_RANDOM_TARGET_MOVE) {
        const Vec3 &targetPos = PickOffViewPoint(this);
        mTarget.x = targetPos.x;
        mTarget.y = targetPos.y;
        mTarget.z = targetPos.z;
        mTargetSet = TRUE;
        mRunning = TRUE;
        return POKEMON_STATE_RANDOM_TARGET_MOVE;
    }
    return 0;
}

// Enters a state picked by group number and record action; TRUE when handled.
BOOL Pokemon::TryStartActionState() {
    s32 state = 0;
    u32 action = GetCaptureAction();
    switch (GetCharacterId()) {
        case SPECIES_LIZAADON_A:
            if (mCaptureCount != 0 || mState == POKEMON_STATE_CAPTURED) {
                SetPokemonSpecies(this, 6);
                state = POKEMON_STATE_RANDOM_EFFECT;
            }
            break;
        case SPECIES_BOOMANDA:
            if (mFlying == 0) {
                mFlying = 1;
                state = POKEMON_STATE_DROP_SHAKE;
            }
            break;
        case SPECIES_RAIKOU_SERIES_OFF:
            mSpeciesTimerExpired = state;
            mSpeciesTimer = MapRandomBelow(0xb4) + 0xe10;
            mEffectSeriesInterval = (mEffectSeriesTimer = state);
            SetPokemonSpecies(this, SPECIES_RAIKOU_SERIES_ON);
            state = POKEMON_STATE_START_EFFECT_SERIES;
            break;
        case SPECIES_RAIKOU_SERIES_ON:
            if (mCaptureCount != 0 || mState == POKEMON_STATE_CAPTURED) {
                mSpeciesTimerExpired = 0;
                mSpeciesTimer = MapRandomBelow(300) + 0x2d0;
                mEffectSeriesInterval = (mEffectSeriesTimer = 0);
                SetPokemonSpecies(this, SPECIES_RAIKOU_SERIES_OFF);
            }
            break;
        case SPECIES_RAYQUAZA:
            if (mState != POKEMON_STATE_CAPTURED) {
                return TRUE;
            }
            break;
    }
    if (state == 0) {
        switch (action) {
            case POKEMON_ACTION_TIMED_REST:
                mRestOverrideState = 1;
                mStateValue = GetCaptureActionTime();
                state = (u16) GetRestState();
                break;
            case POKEMON_ACTION_RANDOM_TARGET_MOVE:
                state = TryPickRandomTarget();
                break;
            case POKEMON_ACTION_RECORD_EFFECT:
                mRepeatsEffect = 1;
                state = GetRecordEffectState();
                break;
            case POKEMON_ACTION_SMOKE_EFFECT:
                state = GetRecordEffectState();
                if (state == POKEMON_STATE_RECORD_EFFECT) {
                    state = POKEMON_STATE_SMOKE_EFFECT;
                }
                break;
            case POKEMON_ACTION_SPAWN_PAIR:
                if (mHiddenInObject == 0 && mState != POKEMON_STATE_SPAWN_PAIR) {
                    state = POKEMON_STATE_SPAWN_PAIR;
                }
                break;
            case POKEMON_ACTION_JUMP_RUN_OFF_EFFECT:
                mSpawnsEffect7a = 1;
                mJumpStreamSoundEnabled = 0;
                mStateValue = GetCaptureActionTime();
                state = POKEMON_STATE_JUMP_THEN_RUN_OFF;
                break;
            case POKEMON_ACTION_JUMP_RUN_OFF:
                mSpawnsEffect7a = 0;
                mJumpStreamSoundEnabled = 0;
                mStateValue = GetCaptureActionTime();
                state = POKEMON_STATE_JUMP_THEN_RUN_OFF;
                break;
            case POKEMON_ACTION_BLOCK_CAPTURE:
                state = POKEMON_STATE_BLOCK_CAPTURE;
                break;
            case POKEMON_ACTION_SHAKE:
                state = POKEMON_STATE_SHAKE;
                break;
            case POKEMON_ACTION_HIDDEN_RUN:
                state = POKEMON_STATE_HIDDEN_RUN;
                break;
            case POKEMON_ACTION_WARP:
                state = POKEMON_STATE_WARP;
                break;
            case POKEMON_ACTION_STREAM_SOUND:
                if (mState != POKEMON_STATE_STREAM_SOUND) {
                    state = POKEMON_STATE_STREAM_SOUND;
                }
                break;
            case POKEMON_ACTION_POLYGON_EFFECT:
                if (mState != POKEMON_STATE_POLYGON_EFFECT) {
                    state = mHeading;
                    Vec3 *position = GetPosition();
                    s32 x = position->x;
                    s32 y = position->y;
                    s32 z = position->z;
                    s32 distance = GetIdleActionValue() << 9;
                    s32 sine;
                    sine = LookupSin(state);
                    x += -(distance * sine) >> 12;
                    distance *= LookupCos(state);
                    z += -distance >> 12;
                    mTarget.x = x;
                    mTarget.y = y;
                    mTarget.z = z;
                    state = POKEMON_STATE_POLYGON_EFFECT;
                }
                break;
        }
    }
    if (state == 0 && GetCharacterId() == SPECIES_TIRUTARISU_PULSE_KIRI_OFF && mAccessMap->mWeather.mPulseKiriOn == 0) {
        SetPokemonSpecies(this, SPECIES_TIRUTARISU_PULSE_KIRI_ON);
        mSpeciesTimer = 0x30c;
        state = POKEMON_STATE_PULSE_KIRI_ON;
    }
    if (state != 0) {
        mLineHitReaction = 0;
        StopEffects();
        mAnim.mStepsPerCall = 1;
        if (state != POKEMON_STATE_RANDOM_TARGET_MOVE) {
            mTargetSet = FALSE;
        }
        SetState(state);
        return TRUE;
    }
    return FALSE;
}
