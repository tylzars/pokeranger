#include "Pokemon/pre_state_update.h"
#include "Save/game_data.h"
#include "Sprite/billboard.h"
#include "Pokemon/hit_rate.h"
#include "Character/character.h"
#include "Character/character_mgr.h"
#include "Character/spawns_from_character.h"
#include "Weather/smoke_starts.h"
#include "Pokemon/pokemon_reactions.h"
#include "Pokemon/hit_state_effects.h"
#include "Pokemon/pokemon_facing_and_animation.h"
#include "Pokemon/pokemon_state_set.h"
#include "Pokemon/pokemon_record_values.h"
#include "Math/wrap_radians.h"
#include "Player/player_position.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Party/party_and_map_shake_calls.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "fixed_divide_and_square_root.h"
#include "Player/player_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Map/map.h"
#include "Mode/mode_mgr_classes.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/polygon_effect.h"
#include "Pokemon/pokemon_effect_updates.h"
#include "Pokemon/pokemon.h"
#include "Input/input_mgr_and_random_player_id.h"
#include "Player/player_states_and_movement.h"
#include "types.h"
#include "Weather/pulse_kiri_switch.h"
#include "Menu/menu_screens.h"
#include "Pokemon/pokemon_position_and_distance.h"
#include "Pokemon/pokemon_speeds_and_rest_times.h"
#include "Math/map_random.h"
#include "Pokemon/state_record_effect.h"
#include "Math/vector_arithmetic.h"
#include "Pokemon/pokemon_effect_spawns.h"
#include "Pokemon/states_attack_and_spawn.h"
#include "Sound/sound_mgr.h"
#include "Pokemon/yakumono_target_pick.h"
#include "Effect/effect_handle.h"
#include "Pokemon/state_remove_follower.h"
#include "Character/character_handle.h"
#include "Pokemon/state_retreat.h"
#include "Math/sin_cos.h"

void DecrementActionEffectTimer(Pokemon *object) {
    s32 time = object->mActionEffectTimer - 1;
    object->mActionEffectTimer = time;
    if (time == 0) {
        StopActionEffect(object);
    }
}

void StopActionEffect(Pokemon *object) {
    if (object->GetIdleAction() == 9) {
        StopEffectByIdOwner(&object->mAccessMap->mEffectMgr, object->GetIdleActionValue(), object);
    }
    object->mActionEffectTimer = 0;
}

BOOL IsActionEffectActive(Pokemon *object) {
    if (object->GetIdleAction() == 9 && (s32) object->mActionEffectTimer > 0) {
        return TRUE;
    }
    return FALSE;
}

// A nonzero result skips this call's state handler.
BOOL UpdateBeforeState(Pokemon *object) {
    object->mHitsLineAnywhere = 0;
    object->mUnk_621++;
    if (object->mFacesPlayer != 0) {
        return UpdateFacingPlayer(object);
    }
    return UpdateTimersAndFollow(object);
}

BOOL UpdateFacingPlayer(Pokemon *object) {
    switch (object->mState) {
        case 15:
        case 16:
        case 17:
        case 32:
        case 75:
            return TRUE;
    }
    if (object->mMoveKind == 26) {
        object->SetAnimation(5);
        object->SetState(2);
    } else {
        object->SetMoveAnimation();
        object->SetState(2);
    }
    object->mHeading = object->GetPlayerHeading();
    object->FaceHeading();
    return TRUE;
}

BOOL UpdateTimersAndFollow(Pokemon *object) {
    object->mUpdateFrames++;
    if (object->mStateTimer != 0) {
        object->mStateTimer--;
    }
    if (object->mConditionTimer != 0) {
        object->mConditionTimer--;
        u32 timeLeft = object->mConditionTimer;
        if (timeLeft == 0) {
            if (*(s32 *) &object->mPokemonFlags & POKEMON_FLAG_CONDITION8) {
                object->mPokemonFlags &= ~POKEMON_FLAG_CONDITION8;
                SetCondition8Effect(object, FALSE);
            }
            if (*(s32 *) &object->mPokemonFlags & POKEMON_FLAG_CONDITION2) {
                object->mPokemonFlags &= ~POKEMON_FLAG_CONDITION2;
            }
            if (*(s32 *) &object->mPokemonFlags & POKEMON_FLAG_CONDITION4) {
                object->mPokemonFlags &= ~POKEMON_FLAG_CONDITION4;
                SetCondition4Effect(object, FALSE);
            }
            if (*(s32 *) &object->mPokemonFlags & 0x800) {
                object->mPokemonFlags &= 0xfffff7ff;
            }
        } else {
            if ((object->mPokemonFlags & POKEMON_FLAG_CONDITION2) && (timeLeft & 31) == 0) {
                object->SpawnCondition2Effect();
            }
            if (object->mPokemonFlags & POKEMON_FLAG_CONDITION4) {
                if ((s32) object->mNoActionTimer < 10) {
                    if ((s32) * (const u16 *) &object->mNoActionTimer < 10) {
                        object->mNoActionTimer = 10;
                    }
                }
            }
        }
    }
    if (object->mSpeciesTimer != 0) {
        object->mSpeciesTimer--;
        if (object->mSpeciesTimer == 0) {
            object->mSpeciesTimerExpired = 1;
        }
    }
    if (object->mSmoothTurnTimer != 0) {
        object->mSmoothTurnTimer--;
    }
    object->mPositionHistory[object->mHistoryIndex] = *object->GetPosition();
    object->mHistoryIndex++;
    if (object->mHistoryIndex >= 41) {
        object->mHistoryIndex = 0;
    }
    if (object->mFootstepShakeDisabled == 0 && UpdateFootstepShake(object) == FALSE) {
        object->mFootstepShakeDisabled = 1;
    }
    if (object->mKind == POKEMON_KIND_CAPTURE) {
        if (object->mAccessMap->IsCaptureActive() != FALSE) {
            if (object->mTimeLimitTimer != 0) {
                object->mTimeLimitTimer--;
            }
        }
        if (object->mTimeLimitTimer < 0x258 && object->GetTimeLimitSeconds() != 0) {
            switch (object->mState) {
                case 44:
                case 45:
                case 54:
                case 92:
                    break;
                default:
                    if ((object->mUpdateFrames & 31) == 0) {
                        if (gModeMgr->IsKeepingBestResults(0) == FALSE) {
                            object->SpawnTimeLimitEffect();
                        }
                    }
                    break;
            }
        }
        if (object->mHiddenInObject != 0) {
            if (object->mHiddenInObjectTimer != 0) {
                object->mHiddenInObjectTimer--;
            }
        }
        if (object->mCaptureCount != 0) {
            if (object->mCaptureFrames < 0x270f) {
                object->mCaptureFrames++;
            }
        } else {
            object->mCaptureFrames = 0;
        }
        UpdateToonBlinkAndResetScale(object);
        if (object->mCaptureStarted == 0) {
            if (object->mCaptureOrder != 0) {
                object->StartCapturedState();
            } else if (object->mLineHitReaction == 1) {
                object->StartSpinState();
            }
        }
        if (object->mState69HitIgnoreTimer != 0) {
            object->mState69HitIgnoreTimer--;
        }
        if (object->mHopHitIgnoreTimer != 0) {
            object->mHopHitIgnoreTimer--;
        }
        if (object->mIdleActionTimer != 0) {
            object->mIdleActionTimer--;
        }
    } else if (object->mKind == POKEMON_KIND_FOLLOWER) {
        UpdateFollowPoint(object);
        if (object->mViewWarpDisabled == 0 && TryWarpOffView(object) != FALSE) {
            return TRUE;
        }
    }
    if (object->mNoticeEffectTimer != 0) {
        object->mNoticeEffectTimer--;
    }
    return FALSE;
}

// Picks the member's follow point around the player, stepping outward until it is blocked.
void UpdateFollowPoint(Pokemon *object) {
    s32 player = object->GetCharacterPartyIndex();
    s32 member = object->GetMemberIndex();
    Vec3 *point = &object->mFollowPoint;
    s32 count = GetPartyMemberCount(player);
    s32 angle;
    s32 sine;
    if (count < 3 || GetFirstPartyStillFrames() < 45 ||
        ((object->mAccessMap->mParams != NULL) ? ((object->mAccessMap->mParams->mUseSideFollowPoints != 0) ? (1) : (0))
                                               : (0)) != 0) {
        object->mFollowsAtSide = 1;
        object->mFollowPointPicked = 0;
        object->mUnk_664 = 0;
        object->GetMemberFollowPosition(player, member, point);
        return;
    }
    if (gGameData->mParties[player].IsMemberTrailClear(member) == FALSE) {
        return;
    }
    if (gGameData->mParties[player].CanMemberSkipAhead(member) != FALSE) {
        return;
    }
    object->mFollowsAtSide = 0;
    if (object->mFollowPointPicked != 0) {
        return;
    }
    object->mFollowPointPicked = 1;
    *point = *GetPlayerPosition();
    if (count == 3) {
        switch (member) {
            case 1:
                angle = RADIANS_QUARTER_TURN;
                break;

            case 2:
                angle = 0x4b66;
                break;
        }

    } else {
        angle = WrapRadians(RADIANS_FULL_TURN / (count - 1) * (member - 1));
    }
    sine = LookupSin(angle);
    point->x += sine * 0x1400 >> 12;
    point->z += gSinCosTable[RADIANS_SIN_COS_INDEX(angle < 0 ? -angle : angle) + 1] * 0x1400 >> 12;
    for (s32 step = 0; step < count; step++) {
        if (angle >= 0) {
            sine = *((s16 *) ((u8 *) gSinCosTable + (((angle << 16) / RADIANS_FULL_TURN & 0xffff) >> 4) * 4));
        } else {
            sine = -*((s16 *) ((u8 *) gSinCosTable + (((-angle << 16) / RADIANS_FULL_TURN & 0xffff) >> 4) * 4));
        }
        point->x += sine * 0xa00 >> 12;
        point->z += gSinCosTable[RADIANS_SIN_COS_INDEX(angle < 0 ? -angle : angle) + 1] * 0xa00 >> 12;
        if (object->IsBlockedPosition(point) != FALSE) {
            if (step <= 2) {
                object->mFollowsAtSide = 1;
                object->GetMemberFollowPosition(player, member, point);
                return;
            }
            if (angle >= 0) {
                sine = *((s16 *) ((s32) gSinCosTable + (((angle << 16) / RADIANS_FULL_TURN & 0xffff) >> 4) * 4));
            } else {
                sine = -*((s16 *) ((s32) gSinCosTable + (((-angle << 16) / RADIANS_FULL_TURN & 0xffff) >> 4) * 4));
            }
            point->x -= sine * 0xa00 >> 12;
            point->z -= gSinCosTable[RADIANS_SIN_COS_INDEX(angle < 0 ? -angle : angle) + 1] * 0xa00 >> 12;
            return;
        }
    }
}

// When off view and allowed to skip ahead, moves the member to its skip spot if that is off view too.
BOOL TryWarpOffView(Pokemon *object) {
    s32 range;
    if (object->IsInView() == FALSE) {
        int player = object->GetCharacterPartyIndex();
        s32 member = object->GetMemberIndex();
        if (gGameData->mParties[player].CanMemberSkipAhead(member) != FALSE) {
            Vec3 point = gGameData->mParties[player].GetMemberSkipPosition(member);
            s32 size = object->mRecord->mSize;
            s32 halfSize = size / 2;
            range = 0;
            range = (s32) (range + size);
            range += halfSize;
            if (IsPointNearView(&point, range) == FALSE) {
                object->SetPosition(&point);
                SetBillboardPosition(*object, point);
                gGameData->mParties[player].SkipMemberAhead(member);
                return TRUE;
            }
        }
    }
    return FALSE;
}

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
