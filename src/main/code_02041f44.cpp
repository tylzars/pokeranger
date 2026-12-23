#include "main/code_02040018.h"
#include "main/code_02041f44.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"
#include "main/code_0206efd8.h"
#include "main/code_0206b4ac.h"

#pragma thumb on

// Turns the effect on the ground under the object on or off.
void UnkStruct_020346f0::SetGroundEffect(int enable) {
    if (enable) {
        Vec3 position;
        Unk0206a318C d;
        Unk0206a318C e;
        Unk0206a318C f;
        Vec3 *p = vfunc_76();
        Vec3 *q = vfunc_76();
        func_020b1468(&position, p->x, 0, q->z);
        if (IsLargeSize() != 0) {
            if (func_0206efd8(&mGroundEffect) == 0) {
                SpawnPlainEffect(&d, this, 0xc1, &position, 0, 0, 0xffff);
                mGroundEffect = d;
            }
        } else if (IsSmallSize() != 0) {
            if (func_0206efd8(&mGroundEffect) == 0) {
                SpawnPlainEffect(&e, this, 0xbf, &position, 0, 0, 0xffff);
                mGroundEffect = e;
            }
        } else if (func_0206efd8(&mGroundEffect) == 0) {
            SpawnPlainEffect(&f, this, 0xc0, &position, 0, 0, 0xffff);
            mGroundEffect = f;
        }
    } else if (func_0206efd8(&mGroundEffect) != 0) {
        StopEffectBySerial(&mUnk_2f8->mUnk_19b0, &mGroundEffect);
    }
}
