#include "main/code_02065658.h"
#include "main/code_0206e34c.h"

#pragma thumb off

u16 GetHitEffectId(HitArea *area) {
    if (area->mEffect != NULL) {
        return area->mEffect->mEffectId;
    }
    return 0;
}
