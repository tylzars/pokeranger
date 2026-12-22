#include "code_020cf220.h"
#include "code_020cf4f8.h"
#include "code_020cf55c.h"
#include "code_020cf470.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void func_020cebe4(void);

s32 GetTime(void *a) {
    rtcWork.mCommonResult = RTC_GetTimeAsync(a, RtcGetResultCallback, 0);
    if (rtcWork.mCommonResult == 0) {
        func_020cebe4();
    }
    return rtcWork.mCommonResult;
}

s32 GetDateAndTimeAsync(void *a, void *b, void (*c)(s32), s32 d) {
    u32 e;

    e = OS_DisableInterrupts();
    if (rtcWork.mLock != 0) {
        OS_RestoreInterrupts(e);
        return RTC_RESULT_BUSY;
    }
    rtcWork.mLock = 1;
    OS_RestoreInterrupts(e);
    rtcWork.mSequence = 2;
    rtcWork.mIndex = 0;
    rtcWork.mBuffer[0] = a;
    rtcWork.mBuffer[1] = b;
    rtcWork.mCallback = (RTCCallback) c;
    rtcWork.mCallbackArg = (void *) d;
    if (SendReadDateTimeCommand() != 0) {
        return RTC_RESULT_SUCCESS;
    }
    return RTC_RESULT_SEND_ERROR;
}

s32 GetDateAndTime(void *a, void *b) {
    rtcWork.mCommonResult = GetDateAndTimeAsync(a, b, RtcGetResultCallback, 0);
    if (rtcWork.mCommonResult == 0) {
        func_020cebe4();
    }
    return rtcWork.mCommonResult;
}
