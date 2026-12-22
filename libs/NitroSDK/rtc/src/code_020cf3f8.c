#include "code_020cf3f8.h"
#include "code_020cf470.h"

u32 OS_RestoreInterrupts(u32 a);
u32 OS_DisableInterrupts(void);
BOOL RTCi_ReadRawDateAsync(void);

// Reads the date into date; callback is called with the result and arg when the reply is in.
RTCResult RTC_GetDateAsync(RTCDate *date, RTCCallback callback, void *arg) {
    OSIntrMode enabled;

    enabled = OS_DisableInterrupts();
    if (rtcWork.mLock != 0) {
        OS_RestoreInterrupts(enabled);
        return RTC_RESULT_BUSY;
    }
    rtcWork.mLock = 1;
    OS_RestoreInterrupts(enabled);
    rtcWork.mSequence = RTC_SEQ_GET_DATE;
    rtcWork.mIndex = 0;
    rtcWork.mBuffer[0] = date;
    rtcWork.mCallback = callback;
    rtcWork.mCallbackArg = arg;
    return RTCi_ReadRawDateAsync() != 0 ? RTC_RESULT_SUCCESS : RTC_RESULT_SEND_ERROR;
}
