#include "code_020cf5cc.h"
#include "code_020cf694.h"
#include "callees_020ca000.h"
#include "code_020c6258.h"

void EnableCard(u32 enabled) {
    gCardEnabled = enabled;
}

u32 WaitCardAsync(void) {
    CARDiCommon *const common = &gAccessState;
    u32 enabled;

    enabled = OS_DisableInterrupts();
    while ((common->mFlag & 4) != 0) {
        SleepThread(&common->mBusyQ);
    }
    OS_RestoreInterrupts(enabled);
    return common->mCmd->mResult == 0 ? 1 : 0;
}

u32 IsCardInitialized(void) {
    return gAccessState.mFlag != 0 ? 1 : 0;
}

CARDResult CARD_GetResultCode(void) {
    return (CARDResult) gAccessState.mCmd->mResult;
}
