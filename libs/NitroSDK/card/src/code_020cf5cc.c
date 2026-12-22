#include "code_020cf5cc.h"
#include "code_020cf694.h"
#include "callees_020ca000.h"
#include "code_020c6258.h"

void EnableCard(u32 a) {
    gCardEnabled = a;
}

u32 WaitCardAsync(void) {
    CARDiCommon *const b = &gAccessState;
    u32 a;

    a = OS_DisableInterrupts();
    while ((b->mFlag & 4) != 0) {
        SleepThread(&b->mBusyQ);
    }
    OS_RestoreInterrupts(a);
    return b->mCmd->mResult == 0 ? 1 : 0;
}

u32 IsCardInitialized(void) {
    return gAccessState.mFlag != 0 ? 1 : 0;
}

CARDResult CARD_GetResultCode(void) {
    return (CARDResult) gAccessState.mCmd->mResult;
}
