#include "main/code_02040018.h"
#include "main/code_02041f44.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"
#include "main/code_0206efd8.h"
#include "main/code_0206b4ac.h"
#include "main/code_02047210.h"

#pragma thumb on

// Turns the effect on the ground under the object on or off.
void UnkStruct_020346f0::SetGroundEffect(int enable) {
    if (enable) {
        Vec3 position;
        Unk0206a318C largeEffect;
        Unk0206a318C smallEffect;
        Unk0206a318C effect;
        Vec3 *xSource = vfunc_76();
        Vec3 *zSource = vfunc_76();
        SetVec(&position, xSource->x, 0, zSource->z);
        if (IsLargeSize() != 0) {
            if (IsEffectAlive(&mGroundEffect) == 0) {
                SpawnPlainEffect(&largeEffect, this, 0xc1, &position, 0, 0, 0xffff);
                mGroundEffect = largeEffect;
            }
        } else if (IsSmallSize() != 0) {
            if (IsEffectAlive(&mGroundEffect) == 0) {
                SpawnPlainEffect(&smallEffect, this, 0xbf, &position, 0, 0, 0xffff);
                mGroundEffect = smallEffect;
            }
        } else if (IsEffectAlive(&mGroundEffect) == 0) {
            SpawnPlainEffect(&effect, this, 0xc0, &position, 0, 0, 0xffff);
            mGroundEffect = effect;
        }
    } else if (IsEffectAlive(&mGroundEffect) != 0) {
        StopEffectBySerial(&mUnk_2f8->mUnk_19b0, &mGroundEffect);
    }
}
