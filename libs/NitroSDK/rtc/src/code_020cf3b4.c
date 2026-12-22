#include "code_020cf3b4.h"
#include "code_020cf470.h"

void func_020cebe4(void);

s32 func_020cf3b4(void *a) {
    rtcWork.mCommonResult = RTC_GetDateAsync(a, (RTCCallback) RtcGetResultCallback, 0);
    if (rtcWork.mCommonResult == 0) {
        func_020cebe4();
    }
    return rtcWork.mCommonResult;
}
