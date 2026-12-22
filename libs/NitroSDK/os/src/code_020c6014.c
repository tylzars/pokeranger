#include "code_020c6014.h"
#include "code_020c5ee4.h"

s32 func_020c5f64(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void));
void OSi_WaitByLoop(void);
void func_020c87c4(u32 data, void *destp, u32 size);
s32 func_020c6004(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void));
static s32 gLockInitialized;

void OS_InitLock(void) {
    OSLockWord *lockWord;
    volatile u32 zero;

    if (gLockInitialized != 0) {
        return;
    }
    gLockInitialized = 1;
    SYSTEM_WORK->mLockInit.mLockFlag = 0;
    func_020c6004(0x7e, &SYSTEM_WORK->mLockInit, 0);
    lockWord = &SYSTEM_WORK->mLockInit;
    if (lockWord->mExtension != 0) {
        do {
            OSi_WaitByLoop();
        } while (lockWord->mExtension != 0);
    }
    SYSTEM_WORK->mLockIdFlagMain[0] = 0xffffffff;
    SYSTEM_WORK->mLockIdFlagMain[1] = 0xffff0000;
    zero = 0;
    func_020c87c4(zero, &SYSTEM_WORK->mLockVramC, 0x28);
    reg_MI_EXMEMCNT |= 0x800;
    reg_MI_EXMEMCNT |= 0x80;
    func_020c5f64(0x7e, &SYSTEM_WORK->mLockInit, 0);
    func_020c6004(0x7f, &SYSTEM_WORK->mLockInit, 0);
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
