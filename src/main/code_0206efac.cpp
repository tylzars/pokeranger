#include "main/code_0206efac.h"
#include "main/code_0206b90c.h"

#pragma thumb off

s32 func_0206efac(Unk0206a318C *a) {
    if (a->mUnk_00 == 0) {
        return 0;
    }
    return IsEffectFinishingBySerial(a->mUnk_00->mUnk_58_p, a);
}
