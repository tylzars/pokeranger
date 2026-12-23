#include "code_020cf220.h"
#include "code_020cf4f8.h"
#include "code_020cf55c.h"
#include "code_020cf470.h"
#include "callees_020ca000.h"

void WaitRtcRequestDone(void);

s32 GetTime(void *time) {
    rtcWork.mCommonResult = RTC_GetTimeAsync(time, RtcGetResultCallback, 0);
    if (rtcWork.mCommonResult == 0) {
        WaitRtcRequestDone();
    }
    return rtcWork.mCommonResult;
}

s32 GetDateAndTimeAsync(void *date, void *time, RTCCallback callback, void *callbackArg) {
    u32 enabled;

    enabled = OS_DisableInterrupts();
    if (rtcWork.mLock != 0) {
        OS_RestoreInterrupts(enabled);
        return RTC_RESULT_BUSY;
    }
    rtcWork.mLock = 1;
    OS_RestoreInterrupts(enabled);
    rtcWork.mSequence = 2;
    rtcWork.mIndex = 0;
    rtcWork.mBuffer[0] = date;
    rtcWork.mBuffer[1] = time;
    rtcWork.mCallback = callback;
    rtcWork.mCallbackArg = callbackArg;
    if (SendReadDateTimeCommand() != 0) {
        return RTC_RESULT_SUCCESS;
    }
    return RTC_RESULT_SEND_ERROR;
}

s32 GetDateAndTime(void *date, void *time) {
    rtcWork.mCommonResult = GetDateAndTimeAsync(date, time, RtcGetResultCallback, 0);
    if (rtcWork.mCommonResult == 0) {
        WaitRtcRequestDone();
    }
    return rtcWork.mCommonResult;
}
