#include "code_020c5ee4.h"
#include "callees_020ca000.h"

u32 OS_RestoreInterrupts_IrqAndFiq(u32 a);
u32 OS_DisableInterrupts_IrqAndFiq(void);
s32 MI_SwapWord(u16 a, OSLockWord *b);

s32 OSi_DoTryLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), s32 disableFiq) {
    u32 enabled;
    s32 prevValue;

    if (disableFiq != 0) {
        enabled = OS_DisableInterrupts_IrqAndFiq();
    } else {
        enabled = OS_DisableInterrupts();
    }
    prevValue = MI_SwapWord(lockID, lockp);
    if (prevValue == 0) {
        if (ctrlFuncp != 0) {
            ctrlFuncp();
        }
        lockp->mOwnerID = lockID;
    }
    if (disableFiq != 0) {
        OS_RestoreInterrupts_IrqAndFiq(enabled);
    } else {
        OS_RestoreInterrupts(enabled);
    }
    return prevValue;
}
