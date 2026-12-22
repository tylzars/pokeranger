#include "code_020cddc0.h"
#include "code_020cdc48.h"
#include "code_020cdee0.h"

u32 OS_RestoreInterrupts(u32 a);
u32 OS_DisableInterrupts(void);
void func_020cdc20(void);

s32 StartMicSample(s32 a, void *b, void (*c)(u32, u32), u32 d) {
    u32 e;
    u32 f;

    if (a >= 6) {
        return 2;
    }
    switch (a) {
        case 0:
            e = 0;
            break;
        case 1:
            e = 1;
            break;
        case 2:
            e = 2;
            break;
        case 3:
            e = 3;
            break;
        default:
            return 2;
    }
    f = OS_DisableInterrupts();
    if (micWork.mLock != 0) {
        OS_RestoreInterrupts(f);
        return 1;
    }
    micWork.mLock = 1;
    OS_RestoreInterrupts(f);
    micWork.mCallback = c;
    micWork.mCallbackArg = d;
    micWork.mDstBuf = b;
    if (SendMicCommand(e) != 0) {
        return 0;
    }
    return 3;
}

s32 ReadMicSample(s32 a, void *b) {
    micWork.mCommonResult = StartMicSample(a, b, MicGetResultCallback, 0);
    if (micWork.mCommonResult == 0) {
        func_020cdc20();
    }
    return micWork.mCommonResult;
}
