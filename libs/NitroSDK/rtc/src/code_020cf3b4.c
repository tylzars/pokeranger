#include "code_020cf3b4.h"
#include "code_020cf470.h"

void WaitRtcRequestDone(void);

s32 GetDate(void *date) {
    rtcWork.mCommonResult = RTC_GetDateAsync(date, RtcGetResultCallback, 0);
    if (rtcWork.mCommonResult == 0) {
        WaitRtcRequestDone();
    }
    return rtcWork.mCommonResult;
}
