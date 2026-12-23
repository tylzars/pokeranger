#include "Pokemon/move_target_view_and_spawn.h"
#include "Pokemon/ground_effect_set.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Effect/plain_effect_spawn.h"
#include "Math/vector_arithmetic.h"
#include "Effect/effect_alive_test.h"
#include "Effect/effect_stop_by_serial.h"
#include "Map/map.h"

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
