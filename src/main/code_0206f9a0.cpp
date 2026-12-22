#include "main/code_0206f9a0.h"
#include "cpu_copy_fill_2.h"

#pragma thumb on

void ResetEffectSequence(EffectSequence *sequence) {
    sequence->mCommandIndex = 0;
    sequence->mWaitTimer = 0;
    sequence->mLoopsRemaining = 0;
    sequence->mLoopStartIndex = 0;
    sequence->mFlags = 0;
    MI_CpuFill8(&sequence->mPosition, 0, 0x20);
}
