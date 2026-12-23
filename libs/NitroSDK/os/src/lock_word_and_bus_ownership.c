#include "lock_word_and_bus_ownership.h"
#include "interrupt_and_copy_declarations.h"
#include "console_type_detection.h"

void FillWords(u32 data, void *destp, u32 size);
static s32 gLockInitialized;

void OS_InitLock(void) {
    OSLockWord *lockWord;
    volatile u32 zero;

    if (gLockInitialized != 0) {
        return;
    }
    gLockInitialized = 1;
    SYSTEM_WORK->mLockInit.mLockFlag = 0;
    LockByWord(0x7e, &SYSTEM_WORK->mLockInit, 0);
    lockWord = &SYSTEM_WORK->mLockInit;
    if (lockWord->mExtension != 0) {
        do {
            OSi_WaitByLoop();
        } while (lockWord->mExtension != 0);
    }
    SYSTEM_WORK->mLockIdFlagMain[0] = 0xffffffff;
    SYSTEM_WORK->mLockIdFlagMain[1] = 0xffff0000;
    zero = 0;
    FillWords(zero, &SYSTEM_WORK->mLockVramC, 0x28);
    reg_MI_EXMEMCNT |= 0x800;
    reg_MI_EXMEMCNT |= 0x80;
    UnlockByWord(0x7e, &SYSTEM_WORK->mLockInit, 0);
    LockByWord(0x7f, &SYSTEM_WORK->mLockInit, 0);
}

s32 OSi_DoLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), s32 disableFiq) {
    s32 previousFlag;

    previousFlag = OSi_DoTryLockByWord(lockID, lockp, ctrlFuncp, disableFiq);
    while (previousFlag > 0) {
        OSi_WaitByLoop();
        previousFlag = OSi_DoTryLockByWord(lockID, lockp, ctrlFuncp, disableFiq);
    }
    return previousFlag;
}

s32 LockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void)) {
    return OSi_DoLockByWord(lockID, lockp, ctrlFuncp, 0);
}

u32 OS_RestoreInterrupts_IrqAndFiq(u32 a);
u32 OS_DisableInterrupts_IrqAndFiq(void);

s32 OSi_DoUnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), s32 disableFiq) {
    u32 savedIrqState;

    if (lockID != lockp->mOwnerID) {
        return -2;
    }
    if (disableFiq != 0) {
        savedIrqState = OS_DisableInterrupts_IrqAndFiq();
    } else {
        savedIrqState = OS_DisableInterrupts();
    }
    lockp->mOwnerID = 0;
    if (ctrlFuncp != 0) {
        ctrlFuncp();
    }
    lockp->mLockFlag = 0;
    if (disableFiq != 0) {
        OS_RestoreInterrupts_IrqAndFiq(savedIrqState);
    } else {
        OS_RestoreInterrupts(savedIrqState);
    }
    return 0;
}

s32 UnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void)) {
    return OSi_DoUnlockByWord(lockID, lockp, ctrlFuncp, 0);
}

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

s32 LockCartridge(u16 lockId) {
    return OSi_DoLockByWord(lockId, &SYSTEM_WORK->mLockCartridge, OSi_AllocateCartridgeBus, 1);
}

s32 UnlockCartridge(u16 lockId) {
    return OSi_DoUnlockByWord(lockId, &SYSTEM_WORK->mLockCartridge, OSi_FreeCartridgeBus, 1);
}

s32 TryLockCartridge(u16 lockId) {
    return OSi_DoTryLockByWord(lockId, &SYSTEM_WORK->mLockCartridge, OSi_AllocateCartridgeBus, 1);
}

void OSi_AllocateCartridgeBus(void) {
    reg_MI_EXMEMCNT &= ~0x80;
}

void OSi_FreeCartridgeBus(void) {
    reg_MI_EXMEMCNT |= 0x80;
}

s32 LockCard(u16 lockId) {
    return LockByWord(lockId, &SYSTEM_WORK->mLockCard, OSi_AllocateCardBus);
}

s32 UnlockCard(u16 lockId) {
    return UnlockByWord(lockId, &SYSTEM_WORK->mLockCard, OSi_FreeCardBus);
}

void OSi_AllocateCardBus(void) {
    reg_MI_EXMEMCNT &= ~0x800;
}

void OSi_FreeCardBus(void) {
    reg_MI_EXMEMCNT |= 0x800;
}

u16 OS_ReadOwnerOfLockWord(OSLockWord *lockp) {
    return lockp->mOwnerID;
}

void OS_SpinWait(u32 a);

void OSi_WaitByLoop(void) {
    OS_SpinWait(0x1000u);
}
