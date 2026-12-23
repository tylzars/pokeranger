#include "code_020cddc0.h"
#include "code_020cdc48.h"
#include "code_020cdee0.h"
#include "callees_020ca000.h"

void WaitMicRequestDone(void);

s32 StartMicSample(s32 a, void *b, void (*c)(u32, u32), u32 d) {
    u32 typeCode;
    u32 enabled;

    if (a >= 6) {
        return 2;
    }
    switch (a) {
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
    micWork.mCallback = c;
    micWork.mCallbackArg = d;
    micWork.mDstBuf = b;
    if (SendMicCommand(typeCode) != 0) {
        return 0;
    }
    return 3;
}

s32 ReadMicSample(s32 a, void *b) {
    micWork.mCommonResult = StartMicSample(a, b, MicGetResultCallback, 0);
    if (micWork.mCommonResult == 0) {
        WaitMicRequestDone();
    }
    return micWork.mCommonResult;
}
