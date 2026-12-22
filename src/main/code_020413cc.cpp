#include "main/code_020413cc.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"

s32 ComputeFallAccel(void *a, s32 value) {
    return (value * -409) >> 12;
}

s32 func_020413cc(void *a, s32 b) {
    return (b * data_020f18ac->mUnk_7478) >> 12;
}
