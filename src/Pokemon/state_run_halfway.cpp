#include "Pokemon/state_run_halfway.h"
#include "Pokemon/pokemon_movement.h"
#include "Pokemon/pokemon_state_set.h"
#include "Pokemon/states_attack_and_spawn.h"
#include "Pokemon/pokemon_facing_and_animation.h"
#include "Player/player_position.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Math/vector_arithmetic.h"

#pragma thumb on

// The point halfway to the player is taken once, at the start, and is not updated.
void Pokemon::UpdateRunHalfwayState(Vec3 *step) {
    Vec3 halfway;
    s32 angle;
    halfway.z = 0;
    halfway.y = 0;
    halfway.x = 0;
    switch (mStep) {
        case 0:
            CopyPosition(&halfway, GetPlayerPosition());
            halfway.x = (halfway.x + GetPosition()->x) / 2;
            halfway.z = (halfway.z + GetPosition()->z) / 2;
            mTarget.x = halfway.x;
            mTarget.y = halfway.y;
            mTarget.z = halfway.z;
            mStep = 1;
            break;
        case 1:
            angle = GetTargetHeading();
            TurnTowardHeading(angle);
            angle = ComputeTurnStep(mHeading, angle, 0x3243);
            if (angle < 0) {
                angle = -angle;
            }
            if (angle < 0x47) {
                ResetMoveState();
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(step, GetRunSpeed()) != 0) {
                SetState(POKEMON_STATE_DECIDE);
            }
            break;
    }
}
