#include "main/code_020656a4.h"
#include "main/code_0206e29c.h"

#pragma thumb off

void StopHitEffect(Unk020655e0 *area) {
    if (area->mUnk_34 != NULL) {
        StopActiveEffect(area->mUnk_34);
        area->mUnk_34 = NULL;
    }
}
