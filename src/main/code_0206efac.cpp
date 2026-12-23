#include "main/code_0206efac.h"
#include "main/code_0206b90c.h"

#pragma thumb off

s32 IsEffectFinishing(Unk0206a318C *handle) {
    if (handle->mUnk_00 == NULL) {
        return 0;
    }
    return IsEffectFinishingBySerial(handle->mUnk_00->mUnk_58_p, handle);
}
