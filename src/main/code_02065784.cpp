#include "main/code_02065784.h"

#pragma thumb on

// Starts a shake pattern unless a higher one is running; 0 stops, 5 to 8 repeat.
void StartShakePattern(ScreenShake *shake, s32 patternId) {
    if (patternId > 8) {
        return;
    }
    if (patternId == 0) {
        shake->mPatternId = 0;
        shake->mPatternOffsetX = 0;
        shake->mPatternOffsetZ = 0;
        shake->mPatternIndex = 0;
        return;
    }
    if (shake->mPatternId != 0 && shake->mPatternId > patternId) {
        return;
    }
    if ((u32) (patternId - 5) <= 3) {
        shake->mLoopPattern = 1;
    } else {
        shake->mLoopPattern = 0;
    }
    shake->mPatternId = patternId;
    shake->mPatternOffsetX = 0;
    shake->mPatternOffsetZ = 0;
    shake->mPatternIndex = 0;
}
