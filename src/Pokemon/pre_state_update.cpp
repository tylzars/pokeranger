#include "Pokemon/pre_state_update.h"
#include "Save/game_data.h"
#include "Sprite/billboard.h"
#include "Pokemon/hit_rate.h"
#include "Character/slow_condition_effect.h"
#include "Character/condition4_effect.h"
#include "Character/character_mgr.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Weather/smoke_starts.h"
#include "Pokemon/pokemon_state_choice_and_reactions.h"
#include "Pokemon/condition2_effect.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/face_heading.h"
#include "Pokemon/state_set.h"
#include "Pokemon/pokemon_headings.h"
#include "Pokemon/time_limit_seconds.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Math/wrap_radians.h"
#include "Player/player_position.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Party/party_and_map_shake_calls.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "fixed_divide_and_square_root.h"
#include "Player/player_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Map/map.h"
#include "Mode/mode_mgr_classes.h"

#pragma thumb on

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
