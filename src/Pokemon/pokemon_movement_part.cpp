#include "Pokemon/states_rest.h"
#include "Sprite/anim_player.h"
#include "Pokemon/pokemon_movement.h"
#include "Pokemon/state_set.h"
#include "Pokemon/action_fields_reset.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/pokemon_speeds.h"
#include "Pokemon/face_heading.h"
#include "Pokemon/anim_get.h"
#include "Pokemon/anim_set.h"
#include "Pokemon/turn_speed.h"
#include "Pokemon/random_height.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Math/map_random.h"
#include "Math/wrap_radians.h"
#include "Sound/stream_and_waza_sound.h"
#include "Character/character.h"
#include "types.h"
#include "Pokemon/pokemon.h"
#include "fixed_arctangent.h"
#include "Math/sin_cos.h"
#include "Sound/sound_mgr.h"

#pragma thumb on

// Keeps the sight action 48 target point beyond the found target.
void Pokemon::UpdateOvershootTargetAndClearCount() {
    s32 heading;
    s32 distance;
    Vec3 targetPos;
    s32 angle;
    s32 deltaZ;

    if (mKind == POKEMON_KIND_CAPTURE && GetSightAction() == POKEMON_ACTION_OVERSHOOT) {
        if (FindLineEndInSight(this, &targetPos, &heading, &distance)) {
            angle = GetPosition()->x - targetPos.x;
            deltaZ = GetPosition()->z - targetPos.z;
            angle = WrapRadians(FX_Atan2(angle, deltaZ));
            Vec3 position = targetPos;
            MoveAlongHeading(&position, 0xa000, angle);
            mTarget.x = position.x;
            mTarget.y = position.y;
            mTarget.z = position.z;
            TurnTowardTarget();
        }
    }
    if (mMoveKind == 36 && mKind == POKEMON_KIND_CAPTURE && mState == POKEMON_STATE_MOVE_ATTACK) {
        mCaptureFrames = 0;
    }
}
