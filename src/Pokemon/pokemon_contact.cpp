#include "Pokemon/pokemon_contact.h"
#include "Pokemon/pokemon_data_table.h"
#include "Pokemon/pokemon.h"
#include "Character/spawns_from_character.h"
#include "Pokemon/move_target_and_line_search.h"
#include "Pokemon/pokemon_position_and_distance.h"
#include "Pokemon/pokemon_speeds_and_rest_times.h"
#include "Pokemon/pokemon_facing_and_animation.h"
#include "Pokemon/pokemon_effect_spawns.h"
#include "Pokemon/pokemon_record_values.h"
#include "Pokemon/states_attack_and_spawn.h"
#include "Pokemon/pokemon_state_set.h"
#include "Pokemon/pokemon_movement.h"
#include "Pokemon/record_effect_spawn.h"
#include "Pokemon/state_record_effect.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Math/wrap_radians.h"
#include "Math/map_random.h"
#include "Map/map_origin_get.h"
#include "Map/map_screen_position.h"
#include "Weather/pulse_kiri_switch.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Sound/stream_and_waza_sound.h"
#include "Sprite/anim_player.h"
#include "Character/character.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Message/text_printer.h"
#include "Map/map.h"
#include "Math/vector_arithmetic.h"
#include "Input/tp_target_mgr.h"
#include "Sound/sound_mgr.h"
#include "Pokemon/pokemon_hit.h"
#include "Collision/hit_area.h"
#include "Player/player_states_and_movement.h"
#include "Collision/coll_common.h"
#include "Graphics/line_scroll_and_shape_overlap.h"
#include "Math/arc_cosine.h"
#include "types.h"
#include "Collision/hit_area_class.h"
#include "Mode/mode_mgr_classes.h"

BOOL Pokemon::TryTouch(s32 playerIndex, s32 mode) {
    if (mKind == POKEMON_KIND_CAPTURE) {
        return FALSE;
    }
    if (Character::TryTouch(playerIndex, mode) != FALSE) {
        return TRUE;
    }
    switch (mState) {
        case POKEMON_STATE_HIDDEN_WAIT:
        case POKEMON_STATE_JUMP_SPIN:
        case POKEMON_STATE_APPROACH:
        case POKEMON_STATE_FORCED_LEAVE:
        case POKEMON_STATE_HOP_THEN_REMOVE:
            return FALSE;
    }
    return TRUE;
}

// Places the touch circle on the screen where the Pokemon is drawn.
void Pokemon::UpdateTouchArea() {
    s32 x;
    Vec3 touchPoint;
    Vec3 position;
    s32 y;
    s32 z;
    s32 extent;
    if (MapAccess::mAccessMap == NULL) {
        return;
    }
    // A hidden one that can hide itself has a plain circle at its own position, sized by its size class.
    if (mCanHide != 0 && mHidden != 0) {
        x = 0;
        y = 0;
        z = 0;
        if (IsLargeSize() != FALSE) {
            extent = 24;
        } else if (IsSmallSize() != FALSE) {
            extent = 10;
        } else {
            extent = 16;
        }
        TPTarget::mTouchShape = TOUCH_SHAPE_ROUND;
        TPTarget::mTouchExtent = extent;
    } else {
        s32 offsetX = mRecord->mTouchOffsetX;
        s32 offsetY = mRecord->mTouchOffsetY;
        s32 offsetZ = mRecord->mTouchOffsetZ;
        z = offsetZ;
        if (GetFacing() >= POKEMON_FACING_UP_RIGHT) {
            offsetX = -offsetX;
        }
        x = offsetX + (Billboard::mAnim.mOffsetX >> 8) << 9;
        y = offsetY - (Billboard::mAnim.mOffsetY >> 8) << 9;
        z <<= 9;
        extent = mRecord->mSize;
        TPTarget::mTouchShape = TOUCH_SHAPE_ROUND;
        TPTarget::mTouchExtent = extent;
    }
    SetVec(&touchPoint, x, y, z);
    AddCopyToVec(&touchPoint, *GetPosition());
    ScreenPoint screenPosition = GetMapScreenPosition(&this->MapAccess::mAccessMap, &touchPoint);
    TPTarget::mScreenX = screenPosition.mX;
    TPTarget::mScreenY = screenPosition.mY;
    TPTarget::mTouchDepth = touchPoint.z;
}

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
    if (source->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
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
