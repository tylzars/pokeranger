#include "Effect/polygon_effect_spawn_and_list.h"
#include "Sound/stream_and_waza_sound.h"
#include "Effect/polygon_effect.h"
#include "Pokemon/states_grow_and_attack.h"
#include "Pokemon/record_effect_spawn.h"
#include "Pokemon/face_heading.h"
#include "Effect/kind_flag_effect_spawn.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/pokemon_movement.h"
#include "Pokemon/remove_and_sight_pick.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Character/character_handle.h"
#include "Pokemon/hit_rate.h"
#include "Save/game_data.h"
#include "Pokemon/pokemon_data.h"
#include "Yakumono/yakumono.h"
#include "Pokemon/facing_point_offset.h"
#include "Pokemon/ground_and_fade_effects.h"
#include "Pokemon/no_action_time.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Math/vector_arithmetic.h"
#include "Mode/mode_mgr_classes.h"
#include "Sound/sound_mgr.h"
#include "Effect/polygon_effect_set_ref.h"
#include "types.h"
#include "Player/player_position.h"
#include "Character/character.h"
#include "Pokemon/pokemon.h"

// Blocks capture for a few seconds, then lets the Pokemon decide what to do next.
void Pokemon::UpdateBlockCaptureState(Vec3 *velocity) {
    ApplyFall(velocity);
    switch (mStep) {
        case 0:
            mFallAccel = mBaseFallAccel;
            mPokemonFlags |= POKEMON_FLAG_CAPTURE_BLOCKED;
            SpawnFacingRecordEffect();
            if (mStandAbilityDesc) {
                SetAnimation(POKEMON_ANIM_STAND_ABILITY);
                mStep = 1;
            } else {
                SetAnimation(POKEMON_ANIM_ABILITY);
                mStep = 2;
            }
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData)) {
                SetAnimation(POKEMON_ANIM_ABILITY);
                mStep = 2;
            }
            break;
        case 2:
            mStateTimer = MapRandomBelow(120) + 180;
            mStep = 3;
            break;
        case 3:
            if (mStateTimer == 0) {
                if (mAbilityStandDesc) {
                    SetAnimation(POKEMON_ANIM_ABILITY_STAND);
                    mStep = 4;
                } else {
                    mStep = 10;
                }
            }
            break;
        case 4:
            if (mAnim.IsAnimEnding(mData)) {
                mStep = 10;
            }
            break;
        case 10:
            ClearCaptureBlockedFlag();
            if ((s32) mNoActionTimer < 240) {
                mNoActionTimer = 240;
            }
            SetState(POKEMON_STATE_DECIDE);
            break;
    }
}

// Swells a looped Pokemon up to its next size step.
void Pokemon::UpdateGrowState(Vec3 *velocity) {
    u8 amount = mCaptureCount;
    if (amount == 0) {
        SetState(POKEMON_STATE_DECIDE);
        return;
    }
    Vec3 *size = &mScale;
    s32 x = mScale.x;
    s32 y = size->y;
    s32 z = size->z;
    switch (mStep) {
        case 0:
            if (amount == 0) {
                SetState(POKEMON_STATE_DECIDE);
                return;
            }
            mGrown = 1;
            SetAnimation(POKEMON_ANIM_ATTACK1);
            mStateValue = GetNextGrowSize(x);
            mStep = 1;
            break;
        case 1:
            if (mGrowsByStretching) {
                // A species that stretches grows in width and height by turns.
                if (mUpdateFrames & 2) {
                    x += 0x8000;
                } else {
                    y += 0x8000;
                }
            } else {
                x += 0x1000;
                y += 0x1000;
            }
            if (x >= mStateValue) {
                x = mStateValue;
                y = mStateValue;
                SetState(POKEMON_STATE_DECIDE);
            }
            mScale.x = x;
            mScale.y = y;
            mScale.z = z;
            break;
    }
}

s32 Pokemon::GetGrowStepSize(s32 step) {
    if (mGrowsByStretching) {
        return 0x30000;
    }
    return (step << 14) + 0x10000;
}

s32 Pokemon::GetNextGrowSize(s32 size) {
    int i;
    s32 stepSize;
    if (mGrowsByStretching) {
        return GetGrowStepSize(0);
    }
    for (i = 1; i <= 8; i++) {
        stepSize = GetGrowStepSize(i);
        if (stepSize > size) {
            i++;
            if (i > 8) {
                i = 8;
            }
            return GetGrowStepSize(i);
        }
    }
    return stepSize;
}

void Pokemon::UpdateShrinkBack() {
    if (mGrown) {
        if (mState != POKEMON_STATE_GROW) {
            Vec3 *size = &mScale;
            s32 x = mScale.x;
            s32 y = size->y;
            s32 z = size->z;
            if (x > 0x10000) {
                if (mGrowsByStretching) {
                    if (mUpdateFrames & 2) {
                        x -= 0x2000;
                    } else {
                        y -= 0x2000;
                    }
                } else {
                    x -= 0x100;
                    y -= 0x100;
                }
                if (x <= 0x10000) {
                    ResetGrowth();
                } else {
                    mScale.x = x;
                    mScale.y = y;
                    mScale.z = z;
                }
            } else {
                ResetGrowth();
            }
        }
    }
}
