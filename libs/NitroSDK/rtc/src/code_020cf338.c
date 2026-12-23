#include "code_020cf338.h"
#include "code_020cf470.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
BOOL RTCi_ReadRawTimeAsync(void);

s32 RTC_GetTimeAsync(void *time, RTCCallback callback, void *arg) {
    u32 enabled = OS_DisableInterrupts();

    if (rtcWork.mLock != 0) {
        OS_RestoreInterrupts(enabled);
        return 1;
    }
    rtcWork.mLock = 1;
    OS_RestoreInterrupts(enabled);
    rtcWork.mSequence = 1;
    rtcWork.mIndex = 0;
    rtcWork.mBuffer[0] = time;
    rtcWork.mCallback = callback;
    rtcWork.mCallbackArg = arg;
    if (RTCi_ReadRawTimeAsync() != 0) {
        return 0;
    }
    return 3;
}
