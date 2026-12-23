#include "code_020cf220.h"
#include "code_020cf4f8.h"
#include "code_020cf55c.h"
#include "code_020cf470.h"
#include "callees_020ca000.h"

void WaitRtcRequestDone(void);

s32 GetTime(void *a) {
    rtcWork.mCommonResult = RTC_GetTimeAsync(a, RtcGetResultCallback, 0);
    if (rtcWork.mCommonResult == 0) {
        WaitRtcRequestDone();
    }
    return rtcWork.mCommonResult;
}

s32 GetDateAndTimeAsync(void *a, void *b, RTCCallback c, void *d) {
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
    rtcWork.mBuffer[0] = a;
    rtcWork.mBuffer[1] = b;
    rtcWork.mCallback = c;
    rtcWork.mCallbackArg = d;
    if (SendReadDateTimeCommand() != 0) {
        return RTC_RESULT_SUCCESS;
    }
    return RTC_RESULT_SEND_ERROR;
}

s32 GetDateAndTime(void *a, void *b) {
    rtcWork.mCommonResult = GetDateAndTimeAsync(a, b, RtcGetResultCallback, 0);
    if (rtcWork.mCommonResult == 0) {
        WaitRtcRequestDone();
    }
    return rtcWork.mCommonResult;
}
