#include "types.h"
#include "fixed_arctangent.h"
#include "Graphics/shadow_settings.h"
#include "Capture/line_end_map_positions.h"
#include "Math/wrap_radians.h"
#include "Player/player_position.h"
#include "Math/vector_arithmetic.h"
#include "Character/character.h"
#include "Pokemon/pokemon.h"
#include "Math/sin_cos.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Sound/stream_and_waza_sound.h"
#include "Pokemon/face_heading.h"
#include "Pokemon/focus_position.h"
#include "Effect/kind_flag_effect_spawn.h"
#include "Pokemon/pokemon_movement.h"
#include "Capture/capture_line_class.h"
#include "Pokemon/state_captured_end.h"
#include "Pokemon/remove_and_sight_pick.h"
#include "Pokemon/pokemon_scripted_actions.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Map/map.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Mode/mode_mgr_classes.h"
#include "Sound/sound_mgr.h"

// Leave the map and report the character as gone
void Pokemon::UpdateFlyAwayState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetRecordAnim();
            PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_HEAL));
            switch (GetNoInKind()) {
                case SPECIES_NO_DIGDA:
                case SPECIES_NO_DAGTRIO:
                    mStateTimer = 30;
                    mStep = 2;
                    break;
                default:
                    mAfterimageSpacing = 4;
                    mStep = 1;
                    break;
            }
            break;
        case 1:
            velocity->y = velocity->y + 0x800;
            if (HasRisenOutOfView(this)) {
                mStep = 10;
            } else {
                mHidden = IsInView() == FALSE ? 1 : 0;
            }
            break;
        case 2:
            if (mStateTimer == 0) {
                SetAnimation(POKEMON_ANIM_STAND_WALK);
                mStep = 3;
            }
            break;
        case 3:
            if (mAnim.IsAnimEnding(mData)) {
                mHidden = 1;
                mDrawFlags = mDrawFlags | BILLBOARD_FLAG_HIDDEN;
                mShadow.mHidden = 1;
                mStep = 10;
            }
            break;
        case 10: {
            ModeMgr *modeMgr = gModeMgr;
            modeMgr->ShowMenuCapturePokemon(GetCharacterPartyIndex(), this);
            mHidden = 1;
            mDrawFlags = mDrawFlags | BILLBOARD_FLAG_HIDDEN;
            mShadow.mHidden = 1;
            SetCollisionEnabled(FALSE);
            mCharacterFlags &= ~CHARACTER_FLAG_IN_PLAY;
            SetState(POKEMON_STATE_OUT_OF_PLAY);
            break;
        }
    }
}

void Pokemon::UpdateFadeOutState(Vec3 *velocity) {
    if ((mUpdateFrames & 3) == 0) {
        u8 alpha = mAlpha;
        u8 *alphaPointer = &mAlpha;
        if (alpha > 1) {
            *alphaPointer = alpha - 1;
            SetShadowAlphaRate(&mShadow, alpha - 1);
        } else {
            RemoveFromPlay();
        }
    }
}

void Pokemon::UpdateWarpState(Vec3 *velocity) {
    switch (mStep) {
        case 0:
            SetAnimation(POKEMON_ANIM_ABILITY);
            PickMoveTarget(this);
            mStep = 1;
            break;
        case 1:
            if (mAnim.IsAnimEnding(mData)) {
                if (mKind == POKEMON_KIND_FIELD || mKind == POKEMON_KIND_CAPTURE) {
                    PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_WARP_ON));
                }
                Vec3 destination;
                Vec3 *position = GetPosition();
                destination.x = position->x;
                destination.y = position->y;
                destination.z = position->z;
                destination.x = mTarget.x;
                destination.z = mTarget.z;
                SetPosition(&destination);
                SetAnimation(POKEMON_ANIM_ABILITY_STAND);
                mStep = 2;
            }
            break;
        case 2:
            if (mAnim.IsAnimEnding(mData)) {
                SetAnimation(POKEMON_ANIM_STAND);
                SetState(POKEMON_STATE_GROUND_REST);
            }
            break;
    }
}
