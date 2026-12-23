#include "main/code_020655e0.h"
#include "main/code_0206e34c.h"

#pragma thumb off

u32 GetHitEffectBonus(Unk020655e0 *area) {
    if (area->mUnk_34 != NULL) {
        return area->mUnk_34->mHitBonus;
    }
    return 0;
}

u8 IsHitEffectKept(Unk020655e0 *area) {
    if (area->mUnk_34 != NULL) {
        return area->mUnk_34->mKeptOnHit;
    }
    return 0;
}
