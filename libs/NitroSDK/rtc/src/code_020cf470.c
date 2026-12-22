#include "code_020cf470.h"
#include "clock_chip_access.h"
#include "code_020ca19c.h"
#include "code_020c9fb8.h"

static u16 gRtcInitialized;

RTCWork rtcWork;

void RTC_Init(void) {
    if (gRtcInitialized != 0) {
        return;
    }
    gRtcInitialized = 1;
    rtcWork.mLock = 0;
    rtcWork.mCallback = 0;
    rtcWork.mInterrupt = 0;
    rtcWork.mBuffer[0] = 0;
    rtcWork.mBuffer[1] = 0;
    InitFifoLink();
    while (PXI_IsCallbackReady(5, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(5, (void (*)(u32 a, u32 b)) RtcCommonCallback);
}
