#include "main/code_020655e0.h"
#include "main/code_0206e34c.h"

#pragma thumb off

u32 GetHitEffectBonus(HitArea *area) {
    if (area->mEffect != NULL) {
        return area->mEffect->mHitBonus;
    }
    return 0;
}

BOOL IsHitEffectKept(HitArea *area) {
    if (area->mEffect != NULL) {
        return area->mEffect->mKeptOnHit;
    }
    return FALSE;
}
