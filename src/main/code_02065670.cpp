#include "main/code_02065670.h"
#include "main/code_0206e34c.h"

#pragma thumb off

u16 GetHitEffectAliveFrames(HitArea *area) {
    if (area->mEffect != NULL) {
        return area->mEffect->mAliveFrames;
    }
    return 0;
}
