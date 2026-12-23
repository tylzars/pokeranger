#include "microphone_sampling_requests.h"
#include "arm_fifo_messaging.h"
#include "microphone_result_store_callback.h"
#include "processor_fifo_link_init.h"
#include "interrupt_and_copy_declarations.h"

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

void WaitMicRequestDone(void);

s32 StartMicSample(s32 samplingType, void *dstBuf, void (*callback)(u32, u32), u32 callbackArg) {
    u32 typeCode;
    u32 enabled;

    if (samplingType >= 6) {
        return 2;
    }
    switch (samplingType) {
        case 0:
            typeCode = 0;
            break;
        case 1:
            typeCode = 1;
            break;
        case 2:
            typeCode = 2;
            break;
        case 3:
            typeCode = 3;
            break;
        default:
            return 2;
    }
    enabled = OS_DisableInterrupts();
    if (micWork.mLock != 0) {
        OS_RestoreInterrupts(enabled);
        return 1;
    }
    micWork.mLock = 1;
    OS_RestoreInterrupts(enabled);
    micWork.mCallback = callback;
    micWork.mCallbackArg = callbackArg;
    micWork.mDstBuf = dstBuf;
    if (SendMicCommand(typeCode) != 0) {
        return 0;
    }
    return 3;
}

s32 ReadMicSample(s32 samplingType, void *dstBuf) {
    micWork.mCommonResult = StartMicSample(samplingType, dstBuf, MicGetResultCallback, 0);
    if (micWork.mCommonResult == 0) {
        WaitMicRequestDone();
    }
    return micWork.mCommonResult;
}

void MicCommonCallback(u32 tag, u32 data, u32 err) {
    u32 command;
    u32 status;
    u32 result;
    void (*callback)(u32, u32);
    if (err != 0) {
        if (micWork.mLock != 0) {
            micWork.mLock = 0;
        }
        callback = micWork.mCallback;
        if (callback != 0) {
            micWork.mCallback = 0;
            callback(6, micWork.mCallbackArg);
        }
    }
    status = (u16) (data & 0xff);
    command = (u16) ((data & 0x7f00) >> 8);
    switch (status) {
        case 0:
            result = 0;
            break;

        case 1:
            result = 4;
            break;

        case 2:
            result = 2;
            break;

        case 3:
            result = 5;
            break;

        case 4:
            result = 1;
            break;

        default:
            result = 6;
            break;
    }

    if (command == 0x51) {
        if (micWork.mFull != 0) {
            micWork.mFull(result, micWork.mFullArg);
        }
        return;
    }
    if (command == 0x40) {
        if (micWork.mDstBuf != 0) {
            *micWork.mDstBuf = ((OSSystemWork *) 0x027ffc00)->mMicSamplingData;
        }
    }
    if (micWork.mLock != 0) {
        micWork.mLock = 0;
    }
    callback = micWork.mCallback;
    if (callback != 0) {
        micWork.mCallback = 0;
        callback(result, micWork.mCallbackArg);
    }
}

s32 SendMicCommand(u32 samplingType) {
    return PXI_SendWordByFifo(9, samplingType | 0x03004000, 0) >= 0 ? 1 : 0;
}
