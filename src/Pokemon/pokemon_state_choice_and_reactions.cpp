#include "Pokemon/pokemon_state_choice_and_reactions.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/polygon_effect_mgr.h"
#include "Pokemon/post_state_update_and_decide.h"
#include "Pokemon/reactions_by_kind.h"
#include "Pokemon/idle_set_capture_kind.h"
#include "Pokemon/pokemon_fade.h"
#include "Pokemon/pokemon.h"
#include "Input/input_key_getters.h"
#include "Character/character_tint_and_velocity.h"
#include "types.h"
#include "Character/turning_and_obj_desc_load.h"
#include "Character/character_move_input.h"
#include "Character/character_obj_desc.h"
#include "Weather/pulse_kiri_switch.h"
#include "Effect/effect_finish_by_owner.h"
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
#include "Math/map_random_below.h"
#include "Pokemon/state_record_effect.h"
#include "Math/vector_arithmetic.h"
#include "fixed_divide_and_square_root.h"
#include "Pokemon/record_effect_stop.h"
#include "Pokemon/action_fields_reset.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Character/control_remove.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Map/map.h"
#include "Input/input_mgr_and_random_player_id.h"
#include "Sound/sound_mgr.h"
#include "Pokemon/idle_pick_record_effect.h"
#include "Pokemon/idle_pick_nop.h"
#include "Pokemon/idle_pick_capture_kind.h"
#include "Pokemon/pick_other_target.h"
#include "Effect/effect_alive_test.h"
#include "Pokemon/player_distance.h"
#include "Pokemon/rest_time_and_home_extent.h"
#include "Pokemon/states_group_follow.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/pokemon_headings.h"
#include "Pokemon/fall_accel_and_speed_rate.h"
#include "Character/character_in_view.h"
#include "Pokemon/state_retreat.h"
#include "Pokemon/overhead_effect.h"
#include "Math/sin_cos.h"

static const s32 gMoveDirectionByKeys[16] = {-1, 6, 2, -1, 4, 5, 3, -1, 0, 7, 1, -1, -1, -1, -1, -1};

void UpdateToonBlinkAndResetScale(Pokemon *pokemon) {
    pokemon->mToonShaded = FALSE;
    if (pokemon->mLoopFlashPending != 0) {
        pokemon->mLoopFlashPending = FALSE;
        pokemon->mToonShaded = TRUE;
        return;
    }
    if (pokemon->mCaptureCount != 0) {
        s32 count = pokemon->mCaptureCount;
        s32 limit = pokemon->mCaptureCountNeeded;
        if (count >= limit) {
            pokemon->mToonShaded = TRUE;
        } else if (count >= limit - 1) {
            if ((pokemon->mUpdateFrames & 1) == 0) {
                pokemon->mToonShaded = TRUE;
            }
        } else if (count >= limit - 2) {
            if ((pokemon->mUpdateFrames & 3) == 0) {
                pokemon->mToonShaded = TRUE;
            }
        } else if (count >= limit - 3) {
            if ((pokemon->mUpdateFrames & 7) == 0) {
                pokemon->mToonShaded = TRUE;
            }
        }
        if (pokemon->mCaptureStarted != 0) {
            Vec3 countScale;
            SetVec(&countScale, 0x10000, 0x10000, 0x1000);
            pokemon->mScale.x = countScale.x;
            pokemon->mScale.y = countScale.y;
            pokemon->mScale.z = countScale.z;
        }
    } else {
        Vec3 restScale;
        SetVec(&restScale, 0x10000, 0x10000, 0x1000);
        pokemon->mScale.x = restScale.x;
        pokemon->mScale.y = restScale.y;
        pokemon->mScale.z = restScale.z;
    }
}

// Shakes the map with a thud in time with the steps of a few species.
BOOL UpdateFootstepShake(Pokemon *pokemon) {
    BOOL isFootstepFrame = FALSE;
    u32 kind = pokemon->mKind;
    if (kind == POKEMON_KIND_FIELD || kind == POKEMON_KIND_CAPTURE) {
        switch (pokemon->GetNoInKind()) {
            case SPECIES_NO_GROUDON:
                if (pokemon->mFootstepShakeFrames == 1 || pokemon->mFootstepShakeFrames == 32) {
                    isFootstepFrame = TRUE;
                }
                break;
            case SPECIES_NO_LIZAADON:
                if (pokemon->mFootstepShakeFrames == 1 || pokemon->mFootstepShakeFrames == 25) {
                    isFootstepFrame = TRUE;
                }
                break;
            case SPECIES_NO_BANGIRASU:
                if (pokemon->mFootstepShakeFrames == 1 || pokemon->mFootstepShakeFrames == 38) {
                    isFootstepFrame = TRUE;
                }
                break;
            default:
                return FALSE;
        }
    }
    if (pokemon->GetAnimation() == POKEMON_ANIM_WALK) {
        pokemon->mFootstepShakeFrames = pokemon->mFootstepShakeFrames + 1;
        if (isFootstepFrame != 0) {
            if (pokemon->mKind == POKEMON_KIND_FIELD) {
                // In the field the thud gets quieter the farther the player is.
                Vec3 *playerPos = GetPlayerPosition();
                s32 deltaX = playerPos->x - pokemon->GetPosition()->x;
                playerPos = GetPlayerPosition();
                s32 deltaZ = playerPos->z - pokemon->GetPosition()->z;
                s32 distance = FX_Sqrt(MUL_FIXED12_ROUNDED(deltaX, deltaX) + MUL_FIXED12_ROUNDED(deltaZ, deltaZ));
                if (distance < 0x50000) {
                    s32 volume = (0x50000 - distance) * 127 / 0x48000;
                    if (volume > 127) {
                        volume = 127;
                    }
                    if (volume > 24) {
                        pokemon->mFgmHandle[0].Play(SE_POKE_FOOT02);
                        pokemon->mFgmHandle[0].SetVolume(volume);
                    }
                }
            } else {
                pokemon->mFgmHandle[0].Play(SE_CAP_POKE_FOOT02);
            }
            StartMapShake(1);
        }
        if (pokemon->mAnim.IsAnimEnding(pokemon->mData) != FALSE) {
            pokemon->mFootstepShakeFrames = 0;
        }
    } else {
        pokemon->mFootstepShakeFrames = 0;
    }
    return TRUE;
}

// Housekeeping after the state has run: timers, hiding, fading out, its beam and shrinking back.
void UpdateAfterState(Pokemon *pokemon) {
    pokemon->mUnk_656 = 0;
    pokemon->mUnk_657 = 0;
    pokemon->mSlowed = FALSE;
    pokemon->mUnk_659 = FALSE;
    switch (pokemon->mState) {
        case POKEMON_STATE_RECORD_EFFECT:
        case POKEMON_STATE_KEPT_RECORD_EFFECT:
        case POKEMON_STATE_SMOKE_EFFECT:
        case POKEMON_STATE_WEIGHTED_SMOKE_EFFECT:
            // These effect states hold the timers up instead of letting them run down.
            if ((s32) pokemon->mNoActionTimer < 60) {
                pokemon->mNoActionTimer = 60;
            }
            if ((s32) pokemon->mGroupTurnBlockTimer < 60) {
                pokemon->mGroupTurnBlockTimer = 60;
            }
            break;
        default:
            if ((s32) ((const Pokemon *) pokemon)->mNoActionTimer > 0) {
                pokemon->mNoActionTimer--;
            }
            if ((s32) ((const Pokemon *) pokemon)->mGroupTurnBlockTimer > 0) {
                pokemon->mGroupTurnBlockTimer--;
            }
            break;
    }
    if (pokemon->mCanHide != 0 && pokemon->mHidden != 0) {
        pokemon->mPokemonFlags |= POKEMON_FLAG_HIDING;
        pokemon->SetBodyOffsetAndRadius(FALSE);
    } else {
        pokemon->mPokemonFlags &= ~POKEMON_FLAG_HIDING;
        pokemon->SetBodyOffsetAndRadius(TRUE);
    }
    if ((pokemon->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0) {
        if (pokemon->mHiddenInObject != 0 && pokemon->mState != POKEMON_STATE_FADE_OUT) {
            if (IsCharacterHandleValid(&pokemon->mOtherObject) == FALSE ||
                (pokemon->mOtherObject.GetCharacter()->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) == 0) {
                pokemon->StartFadeOut();
            }
        }
        if (pokemon->IsCaptured() == FALSE) {
            pokemon->mUncapturedFrames = pokemon->mUncapturedFrames + 1;
        }
    } else {
        pokemon->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
        pokemon->mShadow.mHidden = TRUE;
    }
    PolygonEffect *effect = pokemon->mPolygonEffect.mEffect;
    if (effect == NULL || pokemon->mPolygonEffect.mId != effect->mId || effect->mPresent == 0) {
        effect = NULL;
    }
    if (effect != NULL) {
        Vec3 point = pokemon->GetFacingPointPosition(pokemon->GetFacing());
        SetCurveBeamStart(&pokemon->mPolygonEffect, &point);
    }
    pokemon->UpdateShrinkBack();
    u8 *flag = &pokemon->mUnk_65f;
    if (*flag != 0) {
        u16 state = pokemon->mState;
        if (state != POKEMON_STATE_SHAKE && state != POKEMON_STATE_DROP_SHAKE) {
            *flag = FALSE;
        }
    }
    if (pokemon->GetCharacterId() == SPECIES_ENTEI_SPAWN_FLANKS && pokemon->mKind == POKEMON_KIND_CAPTURE) {
        pokemon->StartOthersCaptureReaction();
    }
}

// Moves a steered Pokemon from the keys, its controller or a script, and picks its animation.
void UpdateSteeredState(Pokemon *pokemon, Vec3 *velocity) {
    s32 directionBits = 0;
    s32 inputX;
    s32 facing;
    s32 strength;
    s32 pressed = 0;
    s32 inputY;
    s32 direction;
    // With nothing steering it, it goes back to deciding.
    if (gGameData->mTuningValues.mSteerPokemonByKeys == 0 && pokemon->mControl == NULL &&
        pokemon->mScriptThread == NULL && pokemon->mScriptControl == NULL) {
        pokemon->SetState(POKEMON_STATE_DECIDE);
        return;
    }
    // Turn the movement input into direction bits and a strength.
    if (pokemon->mControl != NULL || pokemon->mScriptThread != NULL || pokemon->mScriptControl != NULL) {
        pokemon->Character::UpdateVelocity();
        inputX = GetCharacterMoveX(pokemon);
        inputY = GetCharacterMoveY(pokemon);
        if (inputX >= 227) {
            directionBits |= KEY_RIGHT >> 4;
        } else if (inputX <= -227) {
            directionBits |= KEY_LEFT >> 4;
        }
        if (inputY <= -227) {
            directionBits |= KEY_DOWN >> 4;
        } else if (inputY >= 227) {
            directionBits |= KEY_UP >> 4;
        }
        strength = FX_Sqrt(MUL_FIXED12_ROUNDED(inputX, inputX) + MUL_FIXED12_ROUNDED(inputY, inputY));
        if (strength < 0x2aa) {
            strength = 0;
        }
    } else {
        directionBits = (GetHeldKeys(&gInputMgr->mInput) >> 4) & 15;
        pressed = GetPressedKeys(&gInputMgr->mInput);
        strength = 0x955;
    }
    pressed &= KEY_B;
    // One button uses the attack instead of moving.
    if (pressed != 0) {
        if (pokemon->mAttack1Desc != 0) {
            pokemon->SetState(POKEMON_STATE_RECORD_EFFECT);
        }
    } else {
        // The table gives no direction when nothing is held or opposite directions cancel.
        facing = pokemon->mFacing;
        direction = gMoveDirectionByKeys[directionBits];
        if (direction >= 0) {
            s32 speed;
            s32 diagonalSpeed;
            if (strength <= 0) {
                if (pokemon->mFlying != 0 && pokemon->GetPosition()->y > 0) {
                    if (pokemon->GetAnimation() != POKEMON_ANIM_HOVER) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_HOVER);
                    }
                } else {
                    if (pokemon->GetAnimation() != POKEMON_ANIM_STAND) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_STAND);
                    }
                }
            } else if (strength < 0x1000) {
                if (pokemon->mFlying != 0) {
                    if (pokemon->GetAnimation() != POKEMON_ANIM_FLY) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_FLY);
                    }
                } else {
                    if (pokemon->GetAnimation() != POKEMON_ANIM_WALK) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_WALK);
                    }
                }
            } else {
                if (pokemon->GetAnimation() != POKEMON_ANIM_RUN) {
                    if (SetCharacterObjDesc(pokemon, POKEMON_ANIM_RUN) == FALSE) {
                        if (pokemon->mFlying != 0) {
                            if (pokemon->GetAnimation() != POKEMON_ANIM_FLY) {
                                SetCharacterObjDesc(pokemon, POKEMON_ANIM_FLY);
                            }
                        } else {
                            if (pokemon->GetAnimation() != POKEMON_ANIM_WALK) {
                                SetCharacterObjDesc(pokemon, POKEMON_ANIM_WALK);
                            }
                        }
                    }
                }
            }
            speed = pokemon->GetWalkSpeed();
            // Diagonals are slower on each axis so the pace stays even.
            diagonalSpeed = speed * 7 / 10;
            switch (direction) {
                case 0:
                    velocity->z = speed;
                    pokemon->SetFacing((facing == POKEMON_FACING_DOWN_LEFT || facing == POKEMON_FACING_UP_LEFT)
                                           ? POKEMON_FACING_DOWN_LEFT
                                           : POKEMON_FACING_DOWN_RIGHT);
                    break;
                case 1:
                    velocity->x = -diagonalSpeed;
                    velocity->z = diagonalSpeed;
                    pokemon->SetFacing(POKEMON_FACING_DOWN_LEFT);
                    break;
                case 2:
                    velocity->x = -speed;
                    pokemon->SetFacing((facing == POKEMON_FACING_DOWN_LEFT || facing == POKEMON_FACING_DOWN_RIGHT)
                                           ? POKEMON_FACING_DOWN_LEFT
                                           : POKEMON_FACING_UP_LEFT);
                    break;
                case 3:
                    velocity->x = -diagonalSpeed;
                    velocity->z = -diagonalSpeed;
                    pokemon->SetFacing(POKEMON_FACING_UP_LEFT);
                    break;
                case 4:
                    velocity->z = -speed;
                    pokemon->SetFacing((facing == POKEMON_FACING_DOWN_LEFT || facing == POKEMON_FACING_UP_LEFT)
                                           ? POKEMON_FACING_UP_LEFT
                                           : POKEMON_FACING_UP_RIGHT);
                    break;
                case 5:
                    velocity->x = diagonalSpeed;
                    velocity->z = -diagonalSpeed;
                    pokemon->SetFacing(POKEMON_FACING_UP_RIGHT);
                    break;
                case 6:
                    velocity->x = speed;
                    pokemon->SetFacing((facing == POKEMON_FACING_DOWN_LEFT || facing == POKEMON_FACING_DOWN_RIGHT)
                                           ? POKEMON_FACING_DOWN_RIGHT
                                           : POKEMON_FACING_UP_RIGHT);
                    break;
                case 7:
                    velocity->x = diagonalSpeed;
                    velocity->z = diagonalSpeed;
                    pokemon->SetFacing(POKEMON_FACING_DOWN_RIGHT);
                    break;
            }
            velocity->x = MUL_FIXED12_ROUNDED(velocity->x, strength);
            velocity->z = MUL_FIXED12_ROUNDED(velocity->z, strength);
        } else {
            // No direction: drop from a moving animation to standing or hovering.
            switch (pokemon->GetAnimation()) {
                case POKEMON_ANIM_STAND:
                case POKEMON_ANIM_HOVER:
                    break;
                case POKEMON_ANIM_FLY:
                case POKEMON_ANIM_FLY_STAND:
                case POKEMON_ANIM_STAND_FLY:
                    if (pokemon->mHoverDesc != 0) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_HOVER);
                    }
                    break;
                default:
                    if (pokemon->mStandDesc != 0) {
                        SetCharacterObjDesc(pokemon, POKEMON_ANIM_STAND);
                    }
                    break;
            }
        }
    }
    pokemon->mHeading = GetFacingHeading(pokemon->GetFacing());
}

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

BOOL Pokemon::TryReact(BOOL turnToPlayer) {
    BOOL result = FALSE;
    switch (mKind) {
        case POKEMON_KIND_FOLLOWER:
            if ((mStaggerNumber & 3) != (mUpdateFrames & 3)) {
                return result;
            }
            result = TryFollowerFollow(turnToPlayer);
            break;
        case POKEMON_KIND_CAPTURE:
            if ((mStaggerNumber & 3) != (mUpdateFrames & 3)) {
                return result;
            }
            result = TryCaptureReaction(turnToPlayer);
            break;
        case POKEMON_KIND_FIELD:
            if ((mStaggerNumber & 3) != (mUpdateFrames & 3)) {
                return result;
            }
            result = TryFieldReaction(turnToPlayer);
            break;
    }
    return result;
}

// Keeps a follower beside the player at its follow point.
BOOL Pokemon::TryFollowerFollow(BOOL turnToPlayer) {
    s32 followXOrDistance;
    s32 followZ;
    Vec3 *posForX;
    Vec3 *posForZ;
    if (gGameData->mTuningValues.mSteerPokemonByKeys != 0 || mControl != NULL || mScriptThread != NULL ||
        mScriptControl != NULL) {
        if (mFlying != 0 || GetPosition()->y <= 0) {
            if (mState != POKEMON_STATE_STEERED) {
                ResetActionFields();
                SetState(POKEMON_STATE_STEERED);
            }
            return TRUE;
        }
    }
    followXOrDistance = mFollowPoint.x;
    followZ = mFollowPoint.z;
    posForX = GetPosition();
    posForZ = GetPosition();
    followXOrDistance = ComputeLength2D(posForX->x - followXOrDistance, posForZ->z - followZ);
    if (mFollowSettled != 0 && mFollowsAtSide != 0) {
        if (followXOrDistance <= GetPlayerDistance()) {
            mFollowSettled = FALSE;
        }
    }
    if (mFollowSettled == 0 && followXOrDistance > 0x1800) {
        if (followXOrDistance > GetFarDistance()) {
            mAnim.mStepsPerCall = 2;
            mRunning = TRUE;
        }
        if (mState != POKEMON_STATE_MOVE) {
            SetState(POKEMON_STATE_MOVE);
            return TRUE;
        }
    } else {
        if (mFollowSettled == 0 && mFollowsAtSide == 0) {
            mFollowSettled = TRUE;
        }
        mAnim.mStepsPerCall = 1;
        mRunning = FALSE;
    }
    return FALSE;
}

// Tries the reactions to others and to the drawn line in order of priority; TRUE once one starts.
BOOL Pokemon::TryCaptureReaction(BOOL turnToPlayer) {
    Vec3 targetPos;
    s32 angle;
    s32 distance;
    if (mAccessMap->IsCaptureActive() == FALSE) {
        return FALSE;
    }
    if (IsFlyingOrGrounded(this) == FALSE) {
        return FALSE;
    }
    if (GetCharacterId() == SPECIES_SUIKUN_SPAWNER && mHiddenInObject == 0) {
        if (TryGroupReaction() != FALSE) {
            return TRUE;
        }
    }
    if (mNoActionTimer == 0) {
        if (TryReactToOtherInSight() != FALSE) {
            return TRUE;
        }
    }
    if (FindLineEndInSight(this, &targetPos, &angle, &distance) != FALSE) {
        if (TryTimedReaction(&targetPos) != FALSE) {
            return TRUE;
        }
        if (TryCloseReaction(distance) != FALSE) {
            return TRUE;
        }
        if (distance < GetFarDistance()) {
            if (IsHeadingInView(angle) != FALSE) {
                if (TryUrgentTargetSightAction(&targetPos) != FALSE) {
                    return TRUE;
                }
                if (mNoActionTimer == 0) {
                    if (TryTargetSightAction(distance, &targetPos, angle) != FALSE) {
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

// Turns the group to its focus once the others are all in view; alone, enters the spawn pair state.
BOOL Pokemon::TryGroupReaction() {
    int groupCount;
    int notState52Count;
    int inViewCount;
    Pokemon *other;
    if (IsFullyInView(this) != FALSE) {
        groupCount = 0;
        notState52Count = 0;
        inViewCount = 0;
        for (other = mList->mFirst; other != NULL; other = other->mNext) {
            if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 &&
                other->mKind == POKEMON_KIND_CAPTURE && other->mHiddenInObject != 0) {
                int group = GetNoInKind();
                if (group == other->GetNoInKind()) {
                    groupCount++;
                    if (other->mState != POKEMON_STATE_SPAWN_PAIR) {
                        notState52Count++;
                        if (IsFullyInView(other) != FALSE) {
                            inViewCount++;
                        }
                    }
                }
            }
        }
        if (mGroupTurnBlockTimer == 0 && notState52Count >= 1 && groupCount == inViewCount) {
            for (other = mList->mFirst; other != NULL; other = other->mNext) {
                if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 &&
                    other->mKind == POKEMON_KIND_CAPTURE && other->mHiddenInObject != 0) {
                    int ownGroup = GetNoInKind();
                    if (ownGroup == other->GetNoInKind()) {
                        if (other->mState != POKEMON_STATE_SPAWN_PAIR) {
                            other->StartTurnToFocusState();
                        }
                    }
                }
            }
            StartTurnToFocusState();
            return TRUE;
        }
        if (groupCount == 0 && mState != POKEMON_STATE_SPAWN_PAIR) {
            SetState(POKEMON_STATE_SPAWN_PAIR);
            return TRUE;
        }
    }
    return FALSE;
}

// Sight action 62: aims at another object in sight and enters the state for it.
BOOL Pokemon::TryReactToOtherInSight() {
    int state;

    if (GetSightAction() == POKEMON_ACTION_REACT_TO_OTHER && mState != POKEMON_STATE_TRANSFORM) {
        state = PickOtherInSightState();
        if (state != 0) {
            SetState(state);
            return TRUE;
        }
    }
    return FALSE;
}

BOOL Pokemon::TryTimedReaction(Vec3 *targetPos) {
    switch (GetCaptureAction()) {
        case POKEMON_ACTION_JUMP:
            if (mState != POKEMON_STATE_JUMP) {
                if (mCaptureFrames > GetCaptureActionTime()) {
                    mTarget.x = targetPos->x;
                    mTarget.y = targetPos->y;
                    mTarget.z = targetPos->z;
                    mCaptureFrames = 0;
                    SetState(POKEMON_STATE_JUMP);
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_OUT_AND_BACK:
            if (mState != POKEMON_STATE_OUT_AND_BACK) {
                if (mCaptureFrames > GetCaptureActionTime()) {
                    mCaptureFrames = 0;
                    SetState(POKEMON_STATE_OUT_AND_BACK);
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_TURNING_EFFECT:
            if (mState != POKEMON_STATE_TURNING_EFFECT) {
                if (mCaptureFrames > GetCaptureActionTime()) {
                    mCaptureFrames = 0;
                    SetState(POKEMON_STATE_TURNING_EFFECT);
                    return TRUE;
                }
            }
            break;
    }
    return FALSE;
}

// When its counter is non-zero, clears it and passes this position to the other active objects.
void Pokemon::StartOthersCaptureReaction() {
    Pokemon *other;
    Vec3 position;
    Vec3 *source;

    if (mCaptureFrames != 0) {
        mCaptureFrames = 0;
        for (other = mList->mFirst; other != NULL; other = other->mNext) {
            if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0) {
                source = GetPosition();
                position.x = source->x;
                position.y = source->y;
                position.z = source->z;
                other->StartChaseState(&position);
            }
        }
    }
}

BOOL Pokemon::TryCloseReaction(s32 distance) {
    if (GetSightAction() == POKEMON_ACTION_PEEK_DELAY && distance < (mRecord->mBodyRadius << 9)) {
        SetState(POKEMON_STATE_PEEK_DELAY);
        return TRUE;
    }
    return FALSE;
}

// Starts the sight actions that cut in on other behaviour; a jump is aimed at the point. TRUE if one began.
BOOL Pokemon::TryUrgentTargetSightAction(Vec3 *targetPos) {
    int state;

    switch (GetSightAction()) {
        case POKEMON_ACTION_RETREAT_EFFECT:
            if (mState != POKEMON_STATE_RETREAT) {
                mSpawnsEffect7a = TRUE;
                SetState(POKEMON_STATE_RETREAT);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_RETREAT:
            if (mState != POKEMON_STATE_RETREAT) {
                mSpawnsEffect7a = FALSE;
                SetState(POKEMON_STATE_RETREAT);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_JUMP:
            if (mState != POKEMON_STATE_JUMP) {
                mTarget.x = targetPos->x;
                mTarget.y = targetPos->y;
                mTarget.z = targetPos->z;
                SetState(POKEMON_STATE_JUMP);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_RANDOM_TARGET_MOVE:
            state = TryPickRandomTarget();
            if (state != 0) {
                SetState(state);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_FADE_MOVE:
            if (mState != POKEMON_STATE_FADE_MOVE) {
                SetState(POKEMON_STATE_FADE_MOVE);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_HIDDEN_RUN:
            if (mState != POKEMON_STATE_HIDDEN_RUN) {
                SetState(POKEMON_STATE_HIDDEN_RUN);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_WARP:
            if (mState != POKEMON_STATE_WARP) {
                SetState(POKEMON_STATE_WARP);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

// Reacts to a sighted target with this Pokemon's sight action; TRUE when it changes state.
BOOL Pokemon::TryTargetSightAction(s32 distance, Vec3 *targetPos, s32 angle) {
    Vec3 point;
    Vec3 *source;
    s32 state;
    s32 reach;

    switch (GetSightAction()) {
        case POKEMON_ACTION_RECORD_EFFECT:
            state = GetRecordEffectState();
            if (state != 0) {
                if (IsFullyInView(this) != FALSE) {
                    mRepeatsEffect = TRUE;
                    mHeading = angle;
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    SetState(state);
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_SMOKE_EFFECT:
            if (mState != POKEMON_STATE_SMOKE_EFFECT) {
                if (IsFullyInView(this) != FALSE) {
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    SetState(POKEMON_STATE_SMOKE_EFFECT);
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_WEIGHTED_SMOKE_EFFECT:
            if (mState != POKEMON_STATE_WEIGHTED_SMOKE_EFFECT) {
                if (IsFullyInView(this) != FALSE) {
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    SetState(POKEMON_STATE_WEIGHTED_SMOKE_EFFECT);
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_CHASE:
            if (mState != POKEMON_STATE_CHASE) {
                mTarget.x = targetPos->x;
                mTarget.y = targetPos->y;
                mTarget.z = targetPos->z;
                mChaseEndsInEffect = FALSE;
                mStateValue = 0;
                SetState(POKEMON_STATE_CHASE);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_CHASE_TO_EFFECT:
            if (mState != POKEMON_STATE_CHASE) {
                if (mCanHide == 0 || mHidden == 0) {
                    mTarget.x = targetPos->x;
                    mTarget.y = targetPos->y;
                    mTarget.z = targetPos->z;
                    mChaseEndsInEffect = TRUE;
                    mStateValue = GetSightActionTime();
                    SetState(POKEMON_STATE_CHASE);
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_RUN_PAST:
            if (mState != POKEMON_STATE_RUN_PAST) {
                if (mCanHide == 0 || mHidden == 0) {
                    mAttackStrength = mRecord->mAttackParams->mAttackStrength;
                    mHeading = angle;
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    SpawnOverheadEffect();
                    mTarget.x = targetPos->x;
                    mTarget.y = targetPos->y;
                    mTarget.z = targetPos->z;
                    SetState(POKEMON_STATE_RUN_PAST);
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_RUN_TO_TARGET:
            if (mState != POKEMON_STATE_RUN_TO_TARGET) {
                mTarget.x = targetPos->x;
                mTarget.y = targetPos->y;
                mTarget.z = targetPos->z;
                SetState(POKEMON_STATE_RUN_TO_TARGET);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_LANDING:
            if (mState != POKEMON_STATE_LANDING) {
                mTarget.x = targetPos->x;
                mTarget.y = targetPos->y;
                mTarget.z = targetPos->z;
                SetState(POKEMON_STATE_LANDING);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_JUMP_RUN_OFF_EFFECT:
            mSpawnsEffect7a = TRUE;
            mJumpStreamSoundEnabled = TRUE;
            mStateValue = GetSightActionTime();
            SetState(POKEMON_STATE_JUMP_THEN_RUN_OFF);
            return TRUE;
        case POKEMON_ACTION_JUMP_RUN_OFF:
            mSpawnsEffect7a = FALSE;
            mJumpStreamSoundEnabled = TRUE;
            mStateValue = GetSightActionTime();
            SetState(POKEMON_STATE_JUMP_THEN_RUN_OFF);
            return TRUE;
        case POKEMON_ACTION_SPAWN_PAIR:
            if (mHiddenInObject == 0) {
                if (mState != POKEMON_STATE_SPAWN_PAIR) {
                    if (IsFullyInView(this) != FALSE) {
                        SetState(POKEMON_STATE_SPAWN_PAIR);
                        return TRUE;
                    }
                }
            }
            break;
        // This action's beam reaches the target, or further when the action's own reach is longer.
        case POKEMON_ACTION_POLYGON_EFFECT:
            if (mState != POKEMON_STATE_POLYGON_EFFECT) {
                if (IsFullyInView(this) != FALSE) {
                    mHeading = angle;
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    reach = GetIdleActionValue() << 9;
                    if (distance > reach) {
                        reach = distance;
                    }
                    source = GetPosition();
                    point.x = source->x;
                    point.y = source->y;
                    point.z = source->z;
                    MoveAlongHeading(&point, reach, angle);
                    mTarget.x = point.x;
                    mTarget.y = point.y;
                    mTarget.z = point.z;
                    SetState(POKEMON_STATE_POLYGON_EFFECT);
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_BLOCK_CAPTURE:
            if (mState != POKEMON_STATE_BLOCK_CAPTURE) {
                if (IsFullyInView(this) != FALSE) {
                    SetState(POKEMON_STATE_BLOCK_CAPTURE);
                    return TRUE;
                }
            }
            break;
    }
    return FALSE;
}

// Reacts to the player inside the sight range and angle; returns TRUE after a state change.
BOOL Pokemon::TryFieldReaction(BOOL turnToPlayer) {
    s32 groundOrDistance;
    s32 homeOrNear;
    BOOL isFadedIdle;
    Vec3 position;
    Vec3 playerPos;
    Vec3 *source;

    mHoldRest = FALSE;
    groundOrDistance = IsFlyingOrGrounded(this);
    if (groundOrDistance != 0 && TryReactToFollower()) {
        return TRUE;
    }
    if (groundOrDistance != 0 && IsHeadingInView(GetPlayerHeading()) != FALSE) {
        groundOrDistance = GetPlayerDistance();
        homeOrNear = 1;
        if (mIgnoresHomeArea == 0) {
            source = GetPosition();
            position.x = source->x;
            position.y = source->y;
            position.z = source->z;
            if (IsInHomeArea(&position) == FALSE) {
                homeOrNear = 0;
            }
            source = GetPlayerPosition();
            playerPos.x = source->x;
            playerPos.y = source->y;
            playerPos.z = source->z;
            if (IsInHomeArea(&playerPos) == FALSE) {
                homeOrNear = 0;
            }
        }
        if (homeOrNear != 0 && groundOrDistance < GetFarDistance()) {
            if (turnToPlayer != 0) {
                TurnTowardPlayer();
            }
            if (GetIdleAction() == POKEMON_IDLE_ACTION_FADE && mActionEffectTimer == 1) {
                isFadedIdle = TRUE;
            } else {
                isFadedIdle = FALSE;
            }
            if (mHidden == 0 && mNoticedPlayer == 0 && isFadedIdle == 0) {
                mNoticedPlayer = TRUE;
                SpawnNoticeEffect();
            }
            homeOrNear = GetNearDistance();
            if (groundOrDistance < homeOrNear) {
                if (TryUrgentSightAction()) {
                    return TRUE;
                }
            }
            if (mNoActionTimer == 0) {
                if (TryAnyRangeSightAction()) {
                    return TRUE;
                }
                if (groundOrDistance < homeOrNear) {
                    if (TryNearSightAction()) {
                        return TRUE;
                    }
                }
                if (TryHoldOrEnterRest()) {
                    return TRUE;
                }
            }
        } else {
            mNoticedPlayer = FALSE;
        }
    } else {
        mNoticedPlayer = FALSE;
    }
    return FALSE;
}

BOOL Pokemon::TryReactToFollower() {
    int state;

    if (GetSightAction() == POKEMON_ACTION_FOLLOWER_TARGET && mNoActionTimer == 0) {
        state = PickFollowerTargetState();
        if (state != 0) {
            SetState(state);
            return TRUE;
        }
    }
    return FALSE;
}

// Starts the sight actions that cut in on other behaviour; a jump is aimed at the player. TRUE if one began.
BOOL Pokemon::TryUrgentSightAction() {
    Vec3 *playerPos;

    switch (GetSightAction()) {
        case POKEMON_ACTION_RETREAT_EFFECT:
            if (mState != POKEMON_STATE_RETREAT) {
                mSpawnsEffect7a = TRUE;
                SetState(POKEMON_STATE_RETREAT);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_RETREAT:
            if (mState != POKEMON_STATE_RETREAT) {
                mSpawnsEffect7a = FALSE;
                SetState(POKEMON_STATE_RETREAT);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_RETURN_HOME:
            // Only from the ground: home when free to act, otherwise a retreat.
            if (GetPosition()->y == 0) {
                if (mState != POKEMON_STATE_RETREAT && mState != POKEMON_STATE_RETURN_HOME) {
                    if (mNoActionTimer == 0) {
                        SetState(POKEMON_STATE_RETURN_HOME);
                    } else {
                        SetState(POKEMON_STATE_RETREAT);
                    }
                    return TRUE;
                }
            }
            break;
        case POKEMON_ACTION_JUMP:
            if (mState != POKEMON_STATE_JUMP) {
                playerPos = GetPlayerPosition();
                mTarget.x = playerPos->x;
                mTarget.y = playerPos->y;
                mTarget.z = playerPos->z;
                SetState(POKEMON_STATE_JUMP);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_FADE_MOVE:
            if (mState != POKEMON_STATE_FADE_MOVE) {
                SetState(POKEMON_STATE_FADE_MOVE);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_HIDDEN_RUN:
            if (mState != POKEMON_STATE_HIDDEN_RUN) {
                SetState(POKEMON_STATE_HIDDEN_RUN);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_WARP:
            if (mState != POKEMON_STATE_WARP) {
                SetState(POKEMON_STATE_WARP);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

BOOL Pokemon::TryAnyRangeSightAction() {
    if (GetSightAction() == POKEMON_ACTION_REMOVE_FOLLOWER && mState != POKEMON_STATE_REMOVE_FOLLOWER) {
        SetState(POKEMON_STATE_REMOVE_FOLLOWER);
        return TRUE;
    }
    return FALSE;
}

// Starts the state that the sight action calls for at close range. TRUE if one began.
BOOL Pokemon::TryNearSightAction() {
    switch (GetSightAction()) {
        case POKEMON_ACTION_CHASE:
            if (mState != POKEMON_STATE_CHASE) {
                mChaseEndsInEffect = FALSE;
                mStateValue = 0;
                SetState(POKEMON_STATE_CHASE);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_CHASE_TO_EFFECT:
            if (mState != POKEMON_STATE_CHASE) {
                mChaseEndsInEffect = TRUE;
                mStateValue = 0;
                SetState(POKEMON_STATE_CHASE);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_RUN_TO_TARGET:
            if (mState != POKEMON_STATE_RUN_TO_TARGET) {
                SetState(POKEMON_STATE_RUN_TO_TARGET);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_RUN_PAST:
            if (mState != POKEMON_STATE_RUN_PAST) {
                SetState(POKEMON_STATE_RUN_PAST);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_RECORD_EFFECT:
            if (mState != POKEMON_STATE_RECORD_EFFECT) {
                SetState(POKEMON_STATE_RECORD_EFFECT);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_SMOKE_EFFECT:
            if (mState != POKEMON_STATE_SMOKE_EFFECT) {
                SetState(POKEMON_STATE_SMOKE_EFFECT);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_LANDING:
            if (mState != POKEMON_STATE_LANDING) {
                SetState(POKEMON_STATE_LANDING);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_LAUNCH_PLAYER:
            if (mState != POKEMON_STATE_LAUNCH_PLAYER) {
                SetState(POKEMON_STATE_LAUNCH_PLAYER);
                return TRUE;
            }
            break;
        case POKEMON_ACTION_RUN_TO_PLAYER:
            if (mState != POKEMON_STATE_RUN_TO_PLAYER) {
                SetState(POKEMON_STATE_RUN_TO_PLAYER);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

// Some sight actions only set the rest hold; the others enter the rest state when they can.
BOOL Pokemon::TryHoldOrEnterRest() {
    s32 state;

    switch (GetSightAction()) {
        case POKEMON_ACTION_RECORD_EFFECT:
        case POKEMON_ACTION_RETURN_HOME:
        case POKEMON_ACTION_SMOKE_EFFECT:
        case POKEMON_ACTION_LAUNCH_PLAYER:
        case POKEMON_ACTION_RUN_TO_TARGET:
        case POKEMON_ACTION_RETREAT_EFFECT:
        case POKEMON_ACTION_RETREAT:
        case POKEMON_ACTION_CHASE:
        case POKEMON_ACTION_CHASE_TO_EFFECT:
        case POKEMON_ACTION_RUN_PAST:
            if (GetFirstPartyStillFrames() > 300) {
                break;
            }
            if (mState == POKEMON_STATE_INITIAL) {
                break;
            }
        case 4:
        case 5:
            mHoldRest = TRUE;
            break;
        default:
            state = GetRestState();
            if (state == POKEMON_STATE_AIR_REST || GetPosition()->y == 0) {
                SetState((u16) state);
                return TRUE;
            }
            break;
    }
    return FALSE;
}
