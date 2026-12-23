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

void UnkStruct_020346f0::UpdateRunHalfwayState(Vec3 *step) {
    Vec3 halfway;
    Vec3 playerPos;
    s32 angle;
    halfway.z = 0;
    halfway.y = 0;
    halfway.x = 0;
    switch (mStep) {
        case 0:
            playerPos = *GetPlayerPosition();
            func_020b144c(&halfway, &playerPos);
            halfway.x = (halfway.x + vfunc_76()->x) / 2;
            halfway.z = (halfway.z + vfunc_76()->z) / 2;
            mTargetX = halfway.x;
            mTargetY = halfway.y;
            mTargetZ = halfway.z;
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
                SetState(2);
            }
            break;
    }
}
