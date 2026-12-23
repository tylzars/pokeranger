#include "main/code_0203ce74.h"
#include "main/code_020148d4.h"
#include "main/code_02007010.h"
#include "main/code_0203f27c.h"
#include "main/code_02005008.h"
#include "main/code_02004f14.h"
#include "main/code_02003260.h"
#include "main/code_02040018.h"
#include "main/code_0205f51c.h"
#include "main/code_0203bfa4.h"
#include "main/code_02041ce8.h"
#include "main/code_02041724.h"
#include "main/code_02041584.h"
#include "main/code_0203fd6c.h"
#include "main/code_020414fc.h"
#include "main/code_02042b98.h"
#include "main/code_02042d84.h"
#include "main/code_0204487c.h"
#include "main/code_02044934.h"
#include "main/code_0204307c.h"
#include "main/code_020448bc.h"
#include "main/code_0206bd20.h"
#include "fixed_vector_math.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"
#include "main/code_02047210.h"
#include "main/code_0201dba4.h"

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

int IsActionEffectActive(Pokemon *object) {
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
                SetCondition8Effect(object, 0);
            }
            if (*(s32 *) &object->mPokemonFlags & POKEMON_FLAG_CONDITION2) {
                object->mPokemonFlags &= ~POKEMON_FLAG_CONDITION2;
            }
            if (*(s32 *) &object->mPokemonFlags & POKEMON_FLAG_CONDITION4) {
                object->mPokemonFlags &= ~POKEMON_FLAG_CONDITION4;
                SetCondition4Effect(object, 0);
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
    if (object->mKind == 2) {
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
    } else if (object->mKind == 1) {
        UpdateFollowPoint(object);
        if (object->mViewWarpDisabled == 0 && TryWarpOffView(object) != 0) {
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
                angle = 0x1922;
                break;

            case 2:
                angle = 0x4b66;
                break;
        }

    } else {
        angle = WrapRadians(0x6488 / (count - 1) * (member - 1));
    }
    sine = LookupSin(angle);
    point->x += sine * 0x1400 >> 12;
    point->z +=
        gSinCosTable[(((((angle < 0) ? (-angle) : (angle)) << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 0x1400 >> 12;
    for (s32 step = 0; step < count; step++) {
        if (angle >= 0) {
            sine = *((s16 *) ((u8 *) gSinCosTable + (((angle << 16) / 0x6488 & 0xffff) >> 4) * 4));
        } else {
            sine = -*((s16 *) ((u8 *) gSinCosTable + (((-angle << 16) / 0x6488 & 0xffff) >> 4) * 4));
        }
        point->x += sine * 0xa00 >> 12;
        point->z +=
            gSinCosTable[(((((angle < 0) ? (-angle) : (angle)) << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 0xa00 >> 12;
        if (object->IsBlockedPosition(point) != FALSE) {
            if (step <= 2) {
                object->mFollowsAtSide = 1;
                object->GetMemberFollowPosition(player, member, point);
                return;
            }
            if (angle >= 0) {
                sine = *((s16 *) ((s32) gSinCosTable + (((angle << 16) / 0x6488 & 0xffff) >> 4) * 4));
            } else {
                sine = -*((s16 *) ((s32) gSinCosTable + (((-angle << 16) / 0x6488 & 0xffff) >> 4) * 4));
            }
            point->x -= sine * 0xa00 >> 12;
            point->z -=
                gSinCosTable[(((((angle < 0) ? (-angle) : (angle)) << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * 0xa00 >>
                12;
            return;
        }
    }
}

// When off view and allowed to skip ahead, moves the member to its skip spot if that is off view too.
int TryWarpOffView(Pokemon *object) {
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
