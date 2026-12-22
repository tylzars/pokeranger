#include "code_020cdee0.h"
#include "code_020ca19c.h"
#include "microphone_sampling_2.h"

void MicCommonCallback(u32 tag, u32 data, u32 err);
void func_020c9fb8(void);
static u16 micInitialized;

MICWork micWork;

void MIC_Init(void) {
    if (micInitialized != 0) {
        return;
    }
    micInitialized = 1;
    micWork.mLock = 0;
    micWork.mCallback = 0;
    func_020c9fb8();
    while (PXI_IsCallbackReady(9, 1) == 0) {
    }
    ((OSSystemWork *) 0x027ffc00)->mMicLastAddress = 0;
    PXI_SetFifoRecvCallback(9, (void (*)(u32 a, u32 b))MicCommonCallback);
}
