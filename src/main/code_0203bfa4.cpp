#include "main/code_02066e28.h"
#include "main/code_02067a20.h"
#include "main/code_0203bfa4.h"
#include "main/code_0203b534.h"
#include "main/code_0203bf48.h"
#include "main/code_0203d61c.h"
#include "main/code_0202cb30.h"
#include "main/code_02001af4.h"
#include "main/code_02004768.h"
#include "types.h"
#include "main/code_020054e0.h"
#include "main/code_020051a8.h"
#include "main/code_020053c8.h"
#include "main/code_0205f738.h"
#include "main/code_0206bc64.h"
#include "main/code_0206fd84.h"
#include "main/code_02040018.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fcf4.h"
#include "main/code_02040efc.h"
#include "main/code_02041028.h"
#include "main/code_02041324.h"
#include "main/code_02041624.h"
#include "main/code_02041714.h"
#include "main/code_020415d8.h"
#include "main/code_02042d84.h"
#include "main/code_020448bc.h"
#include "main/code_0204307c.h"
#include "main/code_02044934.h"
#include "main/code_02044ab4.h"
#include "main/code_020378d0.h"
#include "main/code_020b132c.h"
#include "code_020c1504.h"
#include "main/code_02042acc.h"
#include "main/code_0203fe8c.h"
#include "main/code_0203041c.h"
#include "main/code_02002e6c.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02001afc.h"
#include "main/code_02047210.h"
#include "main/code_02001650.h"
#include "main/code_020b7ce0.h"

#pragma thumb on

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
