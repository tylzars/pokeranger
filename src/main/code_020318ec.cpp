#include "main/code_020318ec.h"
#include "main/code_0203a618.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203041c.h"
#include "main/code_020414fc.h"
#include "main/code_02044934.h"
#include "main/code_020446f0.h"
#include "main/code_020b132c.h"
#include "main/code_020413f0.h"

#pragma thumb on

void UnkStruct_020346f0::func_020318ec(Vec3 *b) {
    Vec3 c;
    Vec3 d;
    s32 e;
    c.z = 0;
    c.y = 0;
    c.x = 0;
    switch (mStep) {
        case 0:
            d = *func_02044934();
            func_020b144c(&c, &d);
            c.x = (c.x + vfunc_76()->x) / 2;
            c.z = (c.z + vfunc_76()->z) / 2;
            mTargetX = c.x;
            mTargetY = c.y;
            mTargetZ = c.z;
            mStep = 1;
            break;
        case 1:
            e = GetTargetHeading();
            TurnTowardHeading(e);
            e = func_02044728(mHeading, e, 0x3243);
            if (e < 0) {
                e = -e;
            }
            if (e < 0x47) {
                ResetMoveState();
                mStep = 2;
            }
            break;
        case 2:
            if (AdvanceMove(b, GetRunSpeed()) != 0) {
                SetState(2);
            }
            break;
    }
}
