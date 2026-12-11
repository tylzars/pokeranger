#include "code_020c5ee4.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts_IrqAndFiq(u32 a);
u32 OS_RestoreInterrupts(u32 a);
u32 OS_DisableInterrupts_IrqAndFiq(void);
s32 MI_SwapWord(u16 a, OSLockWord *b);

s32 OSi_DoTryLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), s32 disableFiq) {
    u32 e;
    s32 r;

    if (disableFiq != 0) {
        e = OS_DisableInterrupts_IrqAndFiq();
    } else {
        e = OS_DisableInterrupts();
    }
    r = MI_SwapWord(lockID, lockp);
    if (r == 0) {
        if (ctrlFuncp != 0) {
            ctrlFuncp();
        }
        lockp->mOwnerID = lockID;
    }
    if (disableFiq != 0) {
        OS_RestoreInterrupts_IrqAndFiq(e);
    } else {
        OS_RestoreInterrupts(e);
    }
    return r;
}
