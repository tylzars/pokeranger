#include "main/code_02065688.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void RequestHitEffectFinish(Unk020655e0 *area) {
    if (area->mUnk_34 != NULL) {
        area->mUnk_34->mUnk_339_3 = EFFECT_FINISH_REQUESTED;
    }
}
