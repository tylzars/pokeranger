#include "main/code_020413cc.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02001afc.h"

s32 ComputeFallAccel(void *object, s32 value) {
    return (value * -409) >> 12;
}

// Scales a step length by the global speed rate.
s32 ScaleBySpeedRate(void *object, s32 speed) {
    return (speed * gGameData->mTuningValues.mSpeedRate) >> 12;
}
