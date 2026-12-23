#include "code_020cddc0.h"
#include "code_020cdc48.h"
#include "code_020cdee0.h"
#include "callees_020ca000.h"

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
