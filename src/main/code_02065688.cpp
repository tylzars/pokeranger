#include "main/code_02065688.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void RequestHitEffectFinish(HitArea *area) {
    if (area->mEffect != NULL) {
        area->mEffect->mFinishRequested = EFFECT_FINISH_REQUESTED;
    }
}
