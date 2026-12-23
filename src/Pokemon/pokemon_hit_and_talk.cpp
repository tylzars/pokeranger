#include "Pokemon/pokemon_hit_and_talk.h"
#include "Pokemon/pokemon_apply_hit.h"
#include "Pokemon/state_set.h"
#include "Pokemon/overhead_effect.h"
#include "Collision/hit_area_effect_id.h"
#include "Math/vector_arithmetic.h"
#include "Map/map.h"
#include "Character/outline_and_character_defaults.h"
#include "Player/player_states_and_movement.h"
#include "Pokemon/pokemon_data.h"
#include "Character/character_destructors.h"
#include "Graphics/line_scroll_and_shape_overlap.h"
#include "Collision/shape_refresh_and_pushing.h"
#include "Collision/hit_area_pool.h"
#include "Collision/hit_area_owner_call.h"
#include "Math/arc_cosine.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Collision/hit_area_find.h"
#include "Pokemon/states_spawn_shake_and_effects.h"
#include "Mode/mode_mgr_classes.h"

#pragma thumb on

BOOL Pokemon::TryStartTalkOrScript(s32 playerIndex) {
    if (Character::TryStartTalkOrScript(playerIndex) != FALSE) {
        return TRUE;
    }
    switch (mKind) {
        case POKEMON_KIND_FIELD:
        case POKEMON_KIND_FOLLOWER:
        case POKEMON_KIND_CAPTURE:
            break;
        case POKEMON_KIND_ASSIST:
            switch (mState) {
                case POKEMON_STATE_FLY_AWAY:
                case POKEMON_STATE_ASSIST_CENTER_EFFECT:
                case POKEMON_STATE_LEAVE_CENTER_EFFECT:
                case POKEMON_STATE_HEAL:
                case POKEMON_STATE_HP_TO_LINE_TYPE:
                case POKEMON_STATE_HOLD_OTHERS:
                    break;
                case POKEMON_STATE_MOVE_TO_POINT:
                case POKEMON_STATE_CARRY_AWAY:
                case POKEMON_STATE_DELIVER:
                case POKEMON_STATE_CHASE_LINE_TAIL:
                case POKEMON_STATE_CIRCLE_POINT:
                case 106:
                case 107:
                case POKEMON_STATE_ATTACK_ANIM_HOLD:
                default:
                    if (gModeMgr->PickLineupPokemon(playerIndex, this) != FALSE) {
                        return TRUE;
                    }
                    break;
            }
            break;
    }
    return FALSE;
}

void Pokemon::OnCollide(CollCommon *other) {
    Vec3 push;
    Vec3 difference;
    Vec3 position;
    switch (other->mKindBits) {
        case 1:
        case 16:
        case 32:
        case 64:
            push = *other->GetShapePosition();
            position = *GetShapePosition();
            difference = *SubtractFromVec(&position, push);
            CopyVec(&push, &difference);
            if (IsZeroVec(&push) == FALSE) {
                NormalizeVec(&push);
                ScaleVec(&push, 0x800);
                mCollisionPush.x = push.x;
                mCollisionPush.y = push.y;
                mCollisionPush.z = push.z;
            }
            break;
    }
}

s32 CollidePokemonWithHitAreas(Pokemon *pokemon) {
    s32 count;
    HitArea *area;
    s32 isOwner;
    Pokemon *noOwner;
    s32 notOwner;
    u8 targetMask;
    if ((pokemon->mFlags & COLLISION_FLAG_ENABLED) == 0) {
        return 0;
    }
    if (pokemon->mCaptureOrder != 0) {
        return 0;
    }
    if (pokemon->mKind == POKEMON_KIND_ASSIST) {
        return 0;
    }
    count = 0;
    noOwner = NULL;
    notOwner = 0;
    if (&gMapMgr->mCurrentMap->mHitAreas.mActiveList != NULL) {
        for (area = gMapMgr->mCurrentMap->mHitAreas.mActiveList.mHead; area != NULL; area = GetNextHitArea(area)) {
            if ((area->mFlags & HIT_AREA_FLAG_ENABLED) != 0) {
                isOwner = ((area->mOwner.GetCharacter()) == pokemon) ? (1) : (notOwner);
                targetMask = area->mTargetMask;
                if (isOwner != 0 && (targetMask & HIT_AREA_TARGET_OWNER) != 0 ||
                    isOwner == 0 && (targetMask & HIT_AREA_TARGET_OTHER_POKEMON) != 0) {
                    RefreshCollisionShape(*pokemon);
                    count++;
                    if (DoShapesOverlap(area, &pokemon->CollCommon::mShape) != FALSE) {
                        CallOwnerOnHit(area, pokemon);
                        pokemon->ApplyHitArea(area);
                    }
                }
            }
        }
    }
    return count;
}

void Pokemon::ApplyHitArea(HitArea *area) {
    ApplyHit(area->mKindBits, area);
}

void Pokemon::RunTowardHitSource(HitArea *area, Character *source) {
    if (source->GetCharacterKind() == 1) {
        if (GetHitEffectId(area) == 29) {
            SpawnOverheadEffect();
            Vec3 *sourcePos = source->GetPosition();
            mTarget.x = sourcePos->x;
            mTarget.y = sourcePos->y;
            mTarget.z = sourcePos->z;
            mTargetSet = 1;
            mRunning = 1;
            SetState(POKEMON_STATE_MOVE);
        }
    }
}
