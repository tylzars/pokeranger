#include "code_020cf338.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
extern Unk020cebfc rtcWork;
BOOL RTCi_ReadRawTimeAsync(void);

s32 RTC_GetTimeAsync(void *time, void (*callback)(s32 time), s32 arg) {
    u32 d = OS_DisableInterrupts();

    if (rtcWork.mUnk_00 != 0) {
        OS_RestoreInterrupts(d);
        return 1;
    }
    rtcWork.mUnk_00 = 1;
    OS_RestoreInterrupts(d);
    rtcWork.mUnk_14 = 1;
    rtcWork.mUnk_18 = 0;
    rtcWork.mUnk_08 = time;
    rtcWork.mUnk_04 = callback;
    rtcWork.mUnk_10 = arg;
    if (RTCi_ReadRawTimeAsync() != 0) {
        return 0;
    }
    return 3;
}
