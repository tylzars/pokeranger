#include "Pokemon/state_remove_follower.h"
#include "Pokemon/pokemon.h"
#include "Effect/plain_effect_spawn.h"
#include "Pokemon/move_target_and_line_search.h"
#include "Pokemon/growth_position_vanish_and_hop.h"
#include "Pokemon/rest_time_and_home_extent.h"
#include "Pokemon/pokemon_turn.h"
#include "Pokemon/ground_and_fade_effects.h"
#include "Pokemon/jump_velocity.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Pokemon/follow_hide_and_rest.h"
#include "Pokemon/pokemon_movement_part.h"
#include "Pokemon/record_effect_spawn.h"
#include "Pokemon/state_record_effect.h"
#include "Pokemon/hop_hit_start.h"
#include "Math/wrap_radians.h"
#include "fixed_arctangent.h"
#include "Math/map_random.h"
#include "Pokemon/pre_state_update_part.h"
#include "Character/character_handle.h"
#include "Math/wrap_radians.h"
#include "Map/map_origin_get.h"
#include "Map/map_screen_position.h"
#include "Weather/pulse_kiri_switch.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Pokemon/segment_chain.h"
#include "Character/character_mgr.h"
#include "Message/message_window.h"
#include "Sprite/billboard.h"
#include "Effect/effect_handle.h"
#include "Pokemon/hit_rate.h"
#include "Pokemon/state_retreat.h"
#include "Pokemon/pokemon_scripted_actions.h"

#pragma thumb on

// Stays near the target while it leads the group.
void Pokemon::UpdateFollowLeaderState(Vec3 *velocity) {
    s32 spacing = mRecord->mGroupSpacing << 9;
    Vec3 *position;
    switch (mStep) {
        case 0:
            ResetMoveState();
            mStateTimer = 0;
            mStep = 1;
        case 1:
            SetMoveAnimation();
            if (IsCharacterHandleValid(&mOtherObject) != FALSE && mOtherObject.GetPokemon()->mLeadsGroup != 0) {
                if (mStateTimer == 0) {
                    mStateTimer = 120;
                    Vec3 point = *GetCharacterHandlePosition(&mOtherObject);
                    point.x += MapRandomSigned(spacing);
                    point.z += MapRandomSigned(spacing);
                    mTarget.x = point.x;
                    mTarget.y = point.y;
                    mTarget.z = point.z;
                }
                if (AdvanceMove(velocity, GetRunSpeed()) != 0) {
                    StopActionEffect(this);
                    mStep = 2;
                }
            } else {
                SetCharacterHandle(&mOtherObject, NULL);
                SetState(POKEMON_STATE_MOVE);
            }
            break;
        case 2:
            SetAnimation(POKEMON_ANIM_STAND);
            if (IsCharacterHandleValid(&mOtherObject) != FALSE && mOtherObject.GetPokemon()->mLeadsGroup != 0) {
                Vec3 point2 = *GetCharacterHandlePosition(&mOtherObject);
                position = GetPosition();
                if (ComputeLength2D(position->x - point2.x, GetPosition()->z - point2.z) > spacing) {
                    point2.x += MapRandomSigned(spacing);
                    point2.z += MapRandomSigned(spacing);
                    mTarget.x = point2.x;
                    mTarget.y = point2.y;
                    mTarget.z = point2.z;
                    mStep = 1;
                    if (GetIdleAction() == POKEMON_IDLE_ACTION_ACTION_EFFECT && mActionEffectTimer == 0) {
                        if (mOtherObject.GetPokemon()->mActionEffectTimer != 0) {
                            SetState(POKEMON_STATE_ACTION_EFFECT);
                        }
                    }
                }
            } else {
                SetCharacterHandle(&mOtherObject, NULL);
                SetState(POKEMON_STATE_GROUND_REST);
            }
            break;
    }
}

// Joins a nearby leader of the same species or becomes the leader.
void Pokemon::UpdateGroupLeadership() {
    Pokemon *leader;
    Pokemon *other;
    Vec3 *position;
    s32 x;
    s32 z;
    if (mRecord->mGroupSpacing == 0) {
        return;
    }
    if (mLeadsGroup != 0) {
        if (MapRandomBelow(100) < 1) {
            mLeadsGroup = 0;
        }
        return;
    }
    leader = NULL;
    for (other = mList->mFirst; other != NULL; other = other->mNext) {
        if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 && other->mLeadsGroup != 0 &&
            GetCharacterId() == other->GetCharacterId()) {
            position = other->GetPosition();
            x = position->x;
            z = position->z;
            if (ComputeLength2D(GetPosition()->x - x, GetPosition()->z - z) < 0xc000) {
                leader = other;
                break;
            }
        }
    }
    if (leader != NULL) {
        FollowGroupLeader(leader);
        return;
    }
    mLeadsGroup = 1;
    for (other = mList->mFirst; other != NULL; other = other->mNext) {
        if (other != this && (other->mCharacterFlags & CHARACTER_FLAG_IN_PLAY) != 0 &&
            (other->mKind == POKEMON_KIND_FIELD || other->mKind == POKEMON_KIND_CAPTURE) &&
            GetCharacterId() == other->GetCharacterId()) {
            position = other->GetPosition();
            x = position->x;
            z = position->z;
            if (ComputeLength2D(GetPosition()->x - x, GetPosition()->z - z) < 0xc000) {
                other->FollowGroupLeader(this);
            }
        }
    }
}
