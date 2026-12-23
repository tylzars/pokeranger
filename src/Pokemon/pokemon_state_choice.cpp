#include "Pokemon/pokemon_state_choice_and_reactions.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/polygon_effect.h"
#include "Pokemon/pokemon_fade.h"
#include "Pokemon/pokemon.h"
#include "Input/input_mgr_and_random_player_id.h"
#include "Character/character.h"
#include "Player/player_states_and_movement.h"
#include "types.h"
#include "Character/character_mgr.h"
#include "Weather/pulse_kiri_switch.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Menu/menu_screens.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/state_set.h"
#include "Pokemon/rest_state_get.h"
#include "Pokemon/body_shape.h"
#include "Pokemon/facing_point_position.h"
#include "Pokemon/pokemon_speeds.h"
#include "Pokemon/facing_set.h"
#include "Pokemon/anim_get.h"
#include "Pokemon/facing_get.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Party/party_and_map_shake_calls.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Player/player_position.h"
#include "Math/map_random.h"
#include "Pokemon/state_record_effect.h"
#include "Math/vector_arithmetic.h"
#include "fixed_divide_and_square_root.h"
#include "Pokemon/record_effect_stop.h"
#include "Pokemon/action_fields_reset.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Map/map.h"
#include "Sound/sound_mgr.h"
#include "Pokemon/pick_other_target.h"
#include "Effect/effect_handle.h"
#include "Pokemon/player_distance.h"
#include "Pokemon/rest_time_and_home_extent.h"
#include "Pokemon/states_group_follow.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/pokemon_headings.h"
#include "Pokemon/fall_accel_and_speed_rate.h"
#include "Character/character_handle.h"
#include "Pokemon/state_retreat.h"
#include "Pokemon/overhead_effect.h"
#include "Math/sin_cos.h"

// Readies a newly placed Pokemon: collision, species timers, first animation and state.
void SetupInitialState(Pokemon *pokemon) {
    if (pokemon->mCanHide != 0 && pokemon->mHidden != 0 && pokemon->mKind == POKEMON_KIND_CAPTURE) {
        pokemon->SetCollisionEnabled(FALSE);
    } else {
        pokemon->SetCollisionEnabled(TRUE);
    }
    // Some species start a timer or a special state.
    switch (pokemon->GetNoInKind()) {
        case SPECIES_NO_LIZAADON:
            if (pokemon->mKind == POKEMON_KIND_CAPTURE) {
                pokemon->mSpeciesTimer = 1;
            }
            if (pokemon->GetCharacterId() == 7) {
                pokemon->mSpeciesTimerExpired = TRUE;
            }
            break;
        case SPECIES_NO_BOOMANDA:
            if (pokemon->mKind == POKEMON_KIND_CAPTURE) {
                pokemon->mFlying = FALSE;
                pokemon->mSpeciesTimer = MapRandomBelow(300) + 0x708;
            }
            break;
        case SPECIES_NO_RAIKOU:
            if (pokemon->mKind == POKEMON_KIND_CAPTURE) {
                pokemon->mSpeciesTimer = MapRandomBelow(300) + 0x2d0;
                if (pokemon->GetCharacterId() == SPECIES_RAIKOU_SERIES_OFF) {
                    u16 *timerField = &pokemon->mEffectSeriesTimer;
                    *timerField = 0;
                    pokemon->mEffectSeriesInterval = *timerField;
                    SetPokemonSpecies(pokemon, SPECIES_RAIKOU_SERIES_ON);
                    pokemon->SetState(POKEMON_STATE_START_EFFECT_SERIES);
                }
            }
            break;
        case SPECIES_NO_ENTEI:
            if (pokemon->mKind == POKEMON_KIND_CAPTURE) {
                switch (pokemon->GetCharacterId()) {
                    case SPECIES_ENTEI_SPAWN_FLANKS:
                        pokemon->SetState(POKEMON_STATE_SPAWN_FLANKS);
                        break;
                    case SPECIES_ENTEI_ORBIT:
                        pokemon->SetState(POKEMON_STATE_AIMED_EFFECT);
                        break;
                }
            }
            break;
        case SPECIES_NO_DEOXYS_N:
            if (pokemon->mKind == POKEMON_KIND_CAPTURE) {
                if (pokemon->GetCharacterId() == SPECIES_DEOXYS_N) {
                    pokemon->mStateValue = 0;
                    pokemon->SetState(POKEMON_STATE_NEW_SPECIES);
                } else {
                    pokemon->mSpeciesTimer = 0x528;
                }
            }
            break;
        default:
            if ((s32) pokemon->mNoActionTimer < 0) {
                pokemon->mNoActionTimer = 0;
            }
            break;
    }
    if (pokemon->mMoveKind == POKEMON_MOVE_KIND_ABILITY_ANIM) {
        pokemon->SetAnimation(POKEMON_ANIM_ABILITY);
    } else if (pokemon->mFlying != 0 && pokemon->GetPosition()->y > 0) {
        pokemon->SetAnimation(POKEMON_ANIM_HOVER);
    } else {
        pokemon->SetAnimation(POKEMON_ANIM_STAND);
    }
    if (pokemon->mKind == POKEMON_KIND_FIELD || pokemon->mKind == POKEMON_KIND_CAPTURE) {
        if (pokemon->GetIdleAction() == POKEMON_IDLE_ACTION_FADE) {
            pokemon->mActionEffectTimer = 1;
            pokemon->mAlpha = 2;
            pokemon->AdvanceFade();
        }
    }
    if (pokemon->mKind == POKEMON_KIND_CAPTURE && pokemon->mMoveKind == POKEMON_MOVE_KIND_HARMFUL_BODY) {
        pokemon->mAttackStrength = pokemon->mRecord->mAttackParams->mAttackStrength;
        pokemon->mHitKind = HIT_KIND_KNOCKBACK;
    }
    pokemon->ApplyPokemonFlags(pokemon->mPokemonFlags);
    // A Pokemon still without a state gets its starting one, partly chosen by its record.
    if (pokemon->mState == POKEMON_STATE_INITIAL) {
        if (pokemon->mKind == POKEMON_KIND_CAPTURE) {
            switch (pokemon->mRecord->mCaptureParams->mStartStateKind) {
                case POKEMON_START_MOVE:
                    pokemon->SetState(POKEMON_STATE_MOVE);
                    return;
                case POKEMON_START_REST:
                    pokemon->SetState((u16) pokemon->GetRestState());
                    return;
                case POKEMON_START_SPECIES:
                    if (TryStartSpeciesState(pokemon) == FALSE) {
                        pokemon->SetCaptureIdleState();
                    }
                    return;
                default:
                    pokemon->SetState(POKEMON_STATE_DECIDE);
                    return;
            }
        } else {
            pokemon->SetState(POKEMON_STATE_DECIDE);
        }
    }
}

// Chooses what comes next: leaving, a species special, outside control, a condition or the usual idling.
void UpdateDecideState(Pokemon *pokemon) {
    if (pokemon->mHidden != 0 && (pokemon->mDrawFlags & BILLBOARD_FLAG_HIDDEN) == 0) {
        pokemon->SpawnEffectPairBelow();
    }
    pokemon->ResetActionFields();
    if (pokemon->mKind == POKEMON_KIND_CAPTURE && ShouldLeaveMap(pokemon) != FALSE) {
        pokemon->SetCollisionEnabled(FALSE);
        pokemon->ResetCaptureCount();
        pokemon->SetState(POKEMON_STATE_LEAVE);
        return;
    }
    if (TryStartSpeciesState(pokemon) != FALSE) {
        return;
    }
    if (gGameData->mTuningValues.mSteerPokemonByKeys != 0 || pokemon->mControl != NULL ||
        pokemon->mScriptThread != NULL || pokemon->mScriptControl != NULL) {
        if (pokemon->mState != POKEMON_STATE_STEERED) {
            pokemon->SetState(POKEMON_STATE_STEERED);
        }
        return;
    }
    if (pokemon->mHiddenInObject != 0 && pokemon->mHiddenInObjectTimer == 0) {
        pokemon->StartFadeOut();
        return;
    }
    u32 conditions = pokemon->mPokemonFlags;
    if ((conditions & POKEMON_FLAG_CONDITION2) != 0) {
        pokemon->ApplyCondition2();
        return;
    }
    if ((conditions & POKEMON_FLAG_CAPTURE_BLOCKED) != 0) {
        pokemon->SetState(POKEMON_STATE_BLOCK_CAPTURE);
        return;
    }
    if (pokemon->mKind == POKEMON_KIND_ASSIST) {
        pokemon->SetState(0x63);
    } else if (pokemon->mKind == POKEMON_KIND_FOLLOWER) {
        // A follower rests once it has reached the spot it keeps to.
        s32 followX = pokemon->mFollowPoint.x;
        s32 followZ = pokemon->mFollowPoint.z;
        Vec3 *posForX = pokemon->GetPosition();
        Vec3 *posForZ = pokemon->GetPosition();
        if (ComputeLength2D(posForX->x - followX, posForZ->z - followZ) < 0x2000) {
            pokemon->SetState((u16) pokemon->GetRestState());
        } else {
            pokemon->SetState(POKEMON_STATE_MOVE);
        }
    } else if (pokemon->mKind == POKEMON_KIND_CAPTURE) {
        pokemon->SetCaptureIdleState();
    } else if (pokemon->mKind == POKEMON_KIND_FIELD) {
        pokemon->SetFieldIdleState();
    }
}

// Runs a species' own special behaviour or change of form; TRUE if it set a state.
BOOL TryStartSpeciesState(Pokemon *pokemon) {
    // These happen when the species timer runs out.
    if (pokemon->mSpeciesTimerExpired != 0) {
        pokemon->mSpeciesTimerExpired = FALSE;
        switch (pokemon->GetCharacterId()) {
            case 6:
                RequestEffectFinishByOwner(&pokemon->mAccessMap->mEffectMgr, pokemon);
                SetPokemonSpecies(pokemon, SPECIES_LIZAADON_A);
                pokemon->mSpeciesTimer = MapRandomBelow(60) + 0xe10;
                return FALSE;
            case 7:
                if (pokemon->mKind == POKEMON_KIND_CAPTURE) {
                    pokemon->SetState(POKEMON_STATE_RANDOM_EFFECT);
                    return TRUE;
                }
                return FALSE;
            case SPECIES_LIZAADON_A:
                SetPokemonSpecies(pokemon, 6);
                pokemon->SetState(POKEMON_STATE_RANDOM_EFFECT);
                return TRUE;
            case SPECIES_BOOMANDA: {
                if (pokemon->mFlying != 0) {
                    if (pokemon->mSpeciesTimer == 0) {
                        pokemon->mSpeciesTimer = 1;
                    }
                    return FALSE;
                }
                pokemon->mFlying = TRUE;
                pokemon->SetState(POKEMON_STATE_DROP_SHAKE);
                return TRUE;
            }
            case SPECIES_DEOXYS_N:
            case SPECIES_DEOXYS_A_TO_N:
            case SPECIES_DEOXYS_D_TO_N:
            case SPECIES_DEOXYS_S_TO_N:
                if (pokemon->mKind == POKEMON_KIND_CAPTURE) {
                    if (pokemon->IsInView() == FALSE) {
                        pokemon->mSpeciesTimer = 30;
                        break;
                    }
                    pokemon->mStateValue = 0;
                    pokemon->SetState(POKEMON_STATE_NEW_SPECIES);
                    return TRUE;
                }
                break;
            case SPECIES_TIRUTARISU_PULSE_KIRI_ON:
                SetPokemonSpecies(pokemon, SPECIES_TIRUTARISU_PULSE_KIRI_OFF);
                if (pokemon->mAccessMap->mWeather.mPulseKiriOn != 0) {
                    pokemon->SetState(POKEMON_STATE_PULSE_KIRI_OFF);
                    return TRUE;
                }
                return FALSE;
            case SPECIES_RAIKOU_SERIES_OFF:
                if (IsFullyInView(pokemon) != FALSE) {
                    u16 *timerField;
                    pokemon->mSpeciesTimer = MapRandomBelow(180) + 0xe10;
                    timerField = &pokemon->mEffectSeriesTimer;
                    *timerField = 0;
                    pokemon->mEffectSeriesInterval = *timerField;
                    SetPokemonSpecies(pokemon, SPECIES_RAIKOU_SERIES_ON);
                    pokemon->SetState(POKEMON_STATE_START_EFFECT_SERIES);
                    return TRUE;
                }
                if (pokemon->mSpeciesTimer == 0) {
                    pokemon->mSpeciesTimer = 1;
                }
                return FALSE;
            case SPECIES_RAIKOU_SERIES_ON: {
                u16 *timerField;
                pokemon->mSpeciesTimer = MapRandomBelow(300) + 0x2d0;
                timerField = &pokemon->mEffectSeriesTimer;
                *timerField = 0;
                pokemon->mEffectSeriesInterval = *timerField;
                SetPokemonSpecies(pokemon, SPECIES_RAIKOU_SERIES_OFF);
                return FALSE;
            }
            case SPECIES_ENTEI_ORBIT:
            case SPECIES_ENTEI_NO_ORBIT:
                pokemon->StopRecordEffect();
                pokemon->SetState(POKEMON_STATE_AIMED_EFFECT);
                return TRUE;
        }
    }
    // These do not wait for the timer.
    if (pokemon->IsInView() != FALSE && pokemon->mMoveKind == POKEMON_MOVE_KIND_LEAP_OUT) {
        pokemon->SetState(POKEMON_STATE_LEAP_OUT);
        return TRUE;
    }
    if (pokemon->mKind == POKEMON_KIND_CAPTURE) {
        switch (pokemon->GetCharacterId()) {
            case SPECIES_TIRUTARISU_PULSE_KIRI_OFF: {
                MapWeatherLayers *weather = &pokemon->mAccessMap->mWeather;
                if (weather->mPulseKiriOn != 0) {
                    SetMapWeatherPulseKiri(weather, FALSE, 60);
                }
                return FALSE;
            }
            case SPECIES_TIRUTARISU_PULSE_KIRI_ON:
                if (pokemon->mAccessMap->mWeather.mPulseKiriOn == 0) {
                    SetPokemonSpecies(pokemon, SPECIES_TIRUTARISU_PULSE_KIRI_OFF);
                }
                return FALSE;
        }
    }
    return FALSE;
}

void Pokemon::SetCaptureIdleState() {
    u16 state = 0;
    NopPickIdleState();
    PickRecordEffectState(&state);
    if (state == 0) {
        state = PickCaptureIdleState();
    }
    if (state == 0) {
        state = POKEMON_STATE_MOVE;
    }
    if (mMoveKind == POKEMON_MOVE_KIND_STAY_PUT && state == POKEMON_STATE_MOVE) {
        state = POKEMON_STATE_GROUND_REST;
    }
    SetState(state);
}

// Picks an idle Pokemon's next state from its idle action and chance; zero means no change.
u16 Pokemon::PickCaptureIdleState() {
    u32 chance = GetIdleActionChance();
    u32 noActionTimer = mNoActionTimer;
    // A newly set up Pokemon always acts; outside a capture it never does.
    if (mState == POKEMON_STATE_INITIAL) {
        chance = 100;
        noActionTimer = 0;
    } else if (mAccessMap->IsCaptureActive() == FALSE) {
        chance = 0;
    }
    // Two actions only change how the Pokemon rests or runs.
    switch (GetIdleAction()) {
        case POKEMON_IDLE_ACTION_TIMED_REST:
            if (IsFullyInView(this) != FALSE) {
                if (MapRandomBelow(100) < chance) {
                    if (mRestOverrideState == 0) {
                        mRestOverrideState = 1;
                        mStateValue = GetIdleActionValue();
                        return GetRestState();
                    }
                    mRestOverrideState = 0;
                }
            }
            break;
        case POKEMON_IDLE_ACTION_RUN:
            if (IsFullyInView(this) != FALSE) {
                if (MapRandomBelow(100) < chance) {
                    mRunning = TRUE;
                }
            }
            break;
    }
    // The other actions wait until the no-action time is over.
    if (noActionTimer == 0) {
        if (GetIdleAction() == POKEMON_IDLE_ACTION_FADE) {
            if (IsFullyInView(this) != FALSE && MapRandomBelow(100) < chance) {
                mActionEffectTimer = 1;
            } else {
                mActionEffectTimer = 2;
            }
        }
        if (chance > MapRandomBelow(100)) {
            if (GetIdleAction() == POKEMON_IDLE_ACTION_MOVE_ATTACK) {
                return POKEMON_STATE_MOVE_ATTACK;
            }
            if (IsInView() != FALSE) {
                switch (GetIdleAction()) {
                    case POKEMON_IDLE_ACTION_RECORD_EFFECT:
                        if (IsFullyInView(this) != FALSE) {
                            mRepeatsEffect = TRUE;
                            return POKEMON_STATE_RECORD_EFFECT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_RECORD_EFFECT_HEADING_IN_VIEW:
                        if (IsFullyInView(this) != FALSE && IsHeadingOutOfView(this) == FALSE) {
                            mRepeatsEffect = TRUE;
                            return POKEMON_STATE_RECORD_EFFECT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_RECORD_EFFECT_OR_TURN:
                        if (IsFullyInView(this) != FALSE && IsHeadingOutOfView(this) == FALSE) {
                            mRepeatsEffect = TRUE;
                            return POKEMON_STATE_RECORD_EFFECT;
                        }
                        return POKEMON_STATE_TURN_TO_FOCUS;
                    case POKEMON_IDLE_ACTION_SMOKE_EFFECT:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_SMOKE_EFFECT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_WEIGHTED_SMOKE_EFFECT:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_WEIGHTED_SMOKE_EFFECT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_BLOCK_CAPTURE:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_BLOCK_CAPTURE;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_LANDING:
                        return POKEMON_STATE_LANDING;
                    case POKEMON_IDLE_ACTION_SPAWN_PAIR:
                        if (mHiddenInObject == 0 && IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_SPAWN_PAIR;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_CIRCLING:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_CIRCLING;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_HIDDEN_RUN:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_HIDDEN_RUN;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_TARGET_OTHER:
                        return PickOtherAsTarget();
                    case POKEMON_IDLE_ACTION_ATTACK:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_ATTACK;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_STREAM_SOUND:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_STREAM_SOUND;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_REACTING_STREAM_SOUND:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_REACTING_STREAM_SOUND;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_PEEK_OUT:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_PEEK_OUT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_SHAKE:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_SHAKE;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_ACTION_EFFECT:
                        if (mActionEffectTimer == 0 && IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_ACTION_EFFECT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_AHEAD_EFFECT:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_AHEAD_EFFECT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_WARP:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_WARP;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_POLYGON_EFFECT:
                        // Aim for a point straight ahead at the action's distance.
                        if (IsFullyInView(this) != FALSE) {
                            s32 heading = mHeading;
                            Vec3 *position = GetPosition();
                            s32 pointX = position->x;
                            s32 pointY = position->y;
                            s32 pointZ = position->z;
                            s32 reach = GetIdleActionValue() << 9;
                            s32 sine;
                            sine = LookupSin(heading);
                            pointX += -(reach * sine) >> 12;
                            reach *= LookupCos(heading);
                            pointZ += -reach >> 12;
                            mTarget.x = pointX;
                            mTarget.y = pointY;
                            mTarget.z = pointZ;
                            return POKEMON_STATE_POLYGON_EFFECT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_CIRCLE_POINT:
                        if (IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_CIRCLE_POINT;
                        }
                        break;
                    case POKEMON_IDLE_ACTION_DROP_SHAKE:
                        if (mFlying == 0 && IsFullyInView(this) != FALSE) {
                            return POKEMON_STATE_DROP_SHAKE;
                        }
                        break;
                }
            }
        }
    }
    return 0;
}

void Pokemon::NopPickIdleState() {}

void Pokemon::PickRecordEffectState(u16 *state) {
    switch (GetNoInKind()) {
        case SPECIES_NO_REGIROCK:
        case SPECIES_NO_REGICE:
        case SPECIES_NO_REGISTEEL:
        case SPECIES_NO_KYOGRE:
            if (IsEffectAlive(&mRecordEffect) == FALSE) {
                if (IsFullyInView(this) != FALSE) {
                    *state = POKEMON_STATE_KEPT_RECORD_EFFECT;
                }
            }
            break;
    }
}

void Pokemon::SetFieldIdleState() {
    int state;
    if (mNoActionTimer == 0) {
        state = PickFieldIdleState();
        if (state == 0) {
            state = POKEMON_STATE_MOVE;
        }
    } else {
        state = POKEMON_STATE_MOVE;
    }
    if ((mMoveKind == POKEMON_MOVE_KIND_FIELD_STAY_PUT || mMoveKind == POKEMON_MOVE_KIND_STAY_PUT) &&
        state == POKEMON_STATE_MOVE) {
        state = POKEMON_STATE_GROUND_REST;
    }
    SetState(state);
}

// Chooses a state from the idle action, a random target or the record; 0 for none.
s32 Pokemon::PickFieldIdleState() {
    u32 chance = GetIdleActionChance();
    u32 targetChance;
    if (MapRandomBelow(100) < chance) {
        switch (GetIdleAction()) {
            case POKEMON_IDLE_ACTION_TIMED_REST:
                if (mRestOverrideState == 0) {
                    mRestOverrideState = 1;
                    mStateValue = GetIdleActionValue();
                    return (u16) GetRestState();
                }
                mRestOverrideState = 0;
                break;
            case POKEMON_IDLE_ACTION_RUN:
                mRunning = TRUE;
                break;
            case POKEMON_IDLE_ACTION_TARGET_OTHER:
                return PickOtherAsTarget();
            case POKEMON_IDLE_ACTION_ACTION_EFFECT:
                if (mActionEffectTimer == 0) {
                    return POKEMON_STATE_ACTION_EFFECT;
                }
                break;
            case POKEMON_IDLE_ACTION_BLOCK_CAPTURE:
                return POKEMON_STATE_BLOCK_CAPTURE;
            case POKEMON_IDLE_ACTION_SPAWN: {
                s32 distance = GetPlayerDistance();
                if (distance < GetFarDistance()) {
                    if ((s32) mSpawnsRemaining > 0) {
                        distance = GetHomeDistance();
                        if (distance > 0x2000) {
                            if (distance < GetFarDistance()) {
                                return POKEMON_STATE_SPAWN;
                            }
                        }
                    }
                }
            } break;
            case POKEMON_IDLE_ACTION_ATTACK:
                return POKEMON_STATE_ATTACK;
            case POKEMON_IDLE_ACTION_STREAM_SOUND:
                return POKEMON_STATE_STREAM_SOUND;
            case POKEMON_IDLE_ACTION_REACTING_STREAM_SOUND:
                return POKEMON_STATE_REACTING_STREAM_SOUND;
            case POKEMON_IDLE_ACTION_RETURN_HOME: {
                s32 distance = GetHomeDistance();
                if (distance > GetNearDistance()) {
                    Vec3 *home = &mHomePosition;
                    mTarget.x = home->x;
                    mTarget.y = home->y;
                    mTarget.z = home->z;
                    mTargetSet = TRUE;
                    mRunning = TRUE;
                    return POKEMON_STATE_MOVE;
                }
            } break;
            case POKEMON_IDLE_ACTION_PEEK_OUT:
                return POKEMON_STATE_PEEK_OUT;
            case POKEMON_IDLE_ACTION_RECORD_EFFECT:
                return POKEMON_STATE_RECORD_EFFECT;
            case POKEMON_IDLE_ACTION_SMOKE_EFFECT:
                return POKEMON_STATE_SMOKE_EFFECT;
            case POKEMON_IDLE_ACTION_LANDING:
                return POKEMON_STATE_LANDING;
            case POKEMON_IDLE_ACTION_SPAWN_PAIR:
                if (mHiddenInObject == 0) {
                    return POKEMON_STATE_SPAWN_PAIR;
                }
                break;
            case POKEMON_IDLE_ACTION_CIRCLING:
                return POKEMON_STATE_CIRCLING;
            case POKEMON_IDLE_ACTION_HIDDEN_RUN:
                return POKEMON_STATE_HIDDEN_RUN;
            case POKEMON_IDLE_ACTION_WARP:
                return POKEMON_STATE_WARP;
        }
    }
    targetChance = GetRandomTargetChance();
    if (targetChance != 0 && MapRandomBelow(100) < targetChance) {
        Vec3 *playerForX = GetPlayerPosition();
        Vec3 *playerForZ = GetPlayerPosition();
        s32 distance = ComputeLength2D(playerForX->x - mHomePosition.x, playerForZ->z - mHomePosition.z);
        if (distance < GetHomeAreaExtent()) {
            s32 state = TryPickRandomTarget();
            if (state != 0) {
                return state;
            }
        }
    }
    if (mRecord->mYakumonoId != 0) {
        if (MapRandomBelow(100) < chance) {
            return POKEMON_STATE_BECOME_YAKUMONO;
        }
    }
    UpdateGroupLeadership();
    return 0;
}
