#include "main/code_020318ec.h"
#include "main/code_0203a618.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203041c.h"
#include "main/code_020414fc.h"
#include "main/code_02044934.h"
#include "main/code_0204307c.h"
#include "main/code_020b132c.h"
#include "main/code_020413f0.h"

#pragma thumb on

void Pokemon::UpdateRunHalfwayState(Vec3 *step) {
    Vec3 halfway;
    Vec3 playerPos;
    s32 angle;
    halfway.z = 0;
    halfway.y = 0;
    halfway.x = 0;
    switch (mStep) {
        case 0:
            playerPos = *GetPlayerPosition();
            CopyVec(&halfway, &playerPos);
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
