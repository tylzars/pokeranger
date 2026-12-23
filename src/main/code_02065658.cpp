#include "main/code_02065658.h"
#include "main/code_0206e34c.h"

#pragma thumb off

u16 GetHitEffectId(Unk020655e0 *area) {
    if (area->mUnk_34 != NULL) {
        return area->mUnk_34->mEffectId;
    }
    return 0;
}
