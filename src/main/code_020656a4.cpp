#include "main/code_020656a4.h"
#include "main/code_0206e29c.h"

#pragma thumb off

void StopHitEffect(HitArea *area) {
    if (area->mEffect != NULL) {
        StopActiveEffect(area->mEffect);
        area->mEffect = NULL;
    }
}
