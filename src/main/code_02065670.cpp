#include "main/code_02065670.h"
#include "main/code_0206e34c.h"

#pragma thumb off

u16 GetHitEffectAliveFrames(Unk020655e0 *area) {
    if (area->mUnk_34 != NULL) {
        return area->mUnk_34->mAliveFrames;
    }
    return 0;
}
