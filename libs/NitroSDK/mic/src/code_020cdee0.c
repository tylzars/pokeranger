#include "code_020cdee0.h"
#include "code_020ca19c.h"
#include "microphone_sampling_2.h"
#include "microphone_start_stop_and_sleep_callbacks.h"
#include "code_020c9fb8.h"

static u16 micInitialized;

MICWork micWork;

void MIC_Init(void) {
    if (micInitialized != 0) {
        return;
    }
    micInitialized = 1;
    micWork.mLock = 0;
    micWork.mCallback = 0;
    InitFifoLink();
    while (PXI_IsCallbackReady(9, 1) == 0) {
    }
    ((OSSystemWork *) 0x027ffc00)->mMicLastAddress = 0;
    PXI_SetFifoRecvCallback(9, (void (*)(u32 a, u32 b))MicCommonCallback);
}
