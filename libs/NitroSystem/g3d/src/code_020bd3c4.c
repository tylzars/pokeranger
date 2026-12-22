#include "code_020bd3c4.h"
#include "code_020bd43c.h"
#include "code_020c8de4.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

// Sleep callback after waking: refills the blocks and restarts the timer.
void RestartStrmAfterSleep(NNSSndStrm *stream) {
    u32 enabled;

    if (!stream->mStartFlag) {
        return;
    }
    while (stream->mCurBuffer != 0) {
        enabled = OS_DisableInterrupts();
        FillStrmBuffer(stream, STRM_STATUS_INTERRUPT);
        OS_RestoreInterrupts(enabled);
    }
    SND_StartTimer(stream->mChBitMask, 0, 1 << stream->mAlarmNo, 0);
}
