#include "Pokemon/states_spawn_shake_and_effects.h"
#include "Pokemon/pokemon_data.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/focus_position.h"
#include "Pokemon/pokemon_touchable.h"
#include "Pokemon/facing_point_position.h"
#include "Pokemon/facing_point_offset.h"
#include "Pokemon/pokemon_speeds.h"
#include "Pokemon/face_heading.h"
#include "Pokemon/pokemon_headings.h"
#include "Pokemon/facing_get.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/overhead_effect.h"
#include "Pokemon/record_effect_stop.h"
#include "Pokemon/jump_velocity.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Pokemon/rest_state_get.h"
#include "Pokemon/state_set.h"
#include "Effect/plain_effect_spawn.h"
#include "Effect/kind_flag_effect_spawn.h"
#include "Pokemon/pokemon_movement.h"
#include "Pokemon/record_effect_spawn.h"
#include "Pokemon/state_record_effect.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Math/wrap_radians.h"
#include "Math/map_random.h"
#include "Map/map_origin_get.h"
#include "Map/map_screen_position.h"
#include "Weather/pulse_kiri_switch.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Sound/stream_and_waza_sound.h"
#include "Sprite/anim_player.h"
#include "Character/character.h"
#include "Pokemon/state_record_effect.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Message/text_printer.h"
#include "Pokemon/no_action_time.h"
#include "Map/map.h"
#include "Math/vector_arithmetic.h"
#include "Input/tp_target_mgr.h"
#include "Sound/sound_mgr.h"

#pragma thumb on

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

#pragma thumb off
