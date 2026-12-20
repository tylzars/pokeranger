#include "code_020cf470.h"
#include "clock_chip_access.h"

void func_020c9fb8(void);
void PXI_SetFifoRecvCallback(s32 fifotag, void (*callback)(u32 fifotag, u32 callback));
s32 PXI_IsCallbackReady(s32 fifotag, s32 proc);
extern u16 data_020f89fc;
extern RTCWork rtcWork;

void RTC_Init(void) {
    if (data_020f89fc != 0) {
        return;
    }
    data_020f89fc = 1;
    rtcWork.mLock = 0;
    rtcWork.mCallback = 0;
    rtcWork.mInterrupt = 0;
    rtcWork.mBuffer[0] = 0;
    rtcWork.mBuffer[1] = 0;
    func_020c9fb8();
    while (PXI_IsCallbackReady(5, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(5, (void (*)(u32 a, u32 b)) RtcCommonCallback);
}
