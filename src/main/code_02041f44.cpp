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
void Pokemon::SetGroundEffect(BOOL enable) {
    if (enable) {
        Vec3 position;
        EffectHandle largeEffect;
        EffectHandle smallEffect;
        EffectHandle effect;
        Vec3 *xSource = GetPosition();
        Vec3 *zSource = GetPosition();
        SetVec(&position, xSource->x, 0, zSource->z);
        if (IsLargeSize() != FALSE) {
            if (IsEffectAlive(&mGroundEffect) == FALSE) {
                SpawnPlainEffect(&largeEffect, this, 0xc1, &position, 0, 0, 0xffff);
                mGroundEffect = largeEffect;
            }
        } else if (IsSmallSize() != FALSE) {
            if (IsEffectAlive(&mGroundEffect) == FALSE) {
                SpawnPlainEffect(&smallEffect, this, 0xbf, &position, 0, 0, 0xffff);
                mGroundEffect = smallEffect;
            }
        } else if (IsEffectAlive(&mGroundEffect) == FALSE) {
            SpawnPlainEffect(&effect, this, 0xc0, &position, 0, 0, 0xffff);
            mGroundEffect = effect;
        }
    } else if (IsEffectAlive(&mGroundEffect) != FALSE) {
        StopEffectBySerial(&mAccessMap->mEffectMgr, &mGroundEffect);
    }
}
