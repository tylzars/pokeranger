#include "code_020c6950.h"
#include "code_020c6ad0.h"

static u32 OSi_ConsoleTypeCache = -1;
s32 OS_GetLockID(void);
u16 OS_ReadOwnerOfLockWord(OSLockWord *lockp);
s32 UnlockCartridge(u16 lockID);
u32 OS_RestoreInterrupts(u32 a);
u32 OS_DisableInterrupts(void);
s32 TryLockCartridge(u16 lockID);

u32 OS_GetConsoleType(void) {
    u32 a;
    u32 b;

    if (OSi_ConsoleTypeCache == -1) {
        a = OSi_GetDeviceType();
        if (IsRunOnEmulator() != 0) {
            b = a | 0x10000000;
        } else if (OSi_IsRunOnDebugger() != 0) {
            b = a | 0x40000000;
        } else if ((a & 0x1000000) != 0) {
            b = a | 0x20000000;
        } else {
            b = a | 0x80000000;
        }
        OSi_ConsoleTypeCache = b | ((OSSystemWork *) 0x027ffc00)->mMmemCheckerSub;
    }
    return OSi_ConsoleTypeCache;
}

// Repeats, each pass between OS_DisableInterrupts and OS_RestoreInterrupts, until UnlockCartridge has been called
// (it is when TryLockCartridge returns 0). The result has bit 24 set when two words at fixed addresses are
// 0x544e494e and 0x4f444e45, else bit 25.
u32 OSi_GetDeviceType(void) {
    u32 deviceType;
    s32 isDone;
    u16 cartLockId;
    s32 lockResult;
    u32 savedInterrupts;

    isDone = 0;
    cartLockId = OS_GetLockID();
    deviceType = 0;
    do {
        lockResult = -1;
        savedInterrupts = OS_DisableInterrupts();
        if ((OS_ReadOwnerOfLockWord(&SYSTEM_WORK_PTR->mLockCartridge) & 0x40) != 0 ||
            (lockResult = TryLockCartridge(cartLockId)) == 0) {
            if (*(u32 *) 0x8000000 == 0x544e494e && *(u32 *) 0x8000004 == 0x4f444e45) {
                deviceType = 0x1000000;
            } else {
                deviceType = 0x2000000;
            }
            if (lockResult == 0) {
                UnlockCartridge(cartLockId);
                isDone = 1;
            }
        }
        OS_RestoreInterrupts(savedInterrupts);
    } while (isDone == 0);
    return deviceType;
}

// 1 when a halfword is 1; which of two fixed addresses it is read from depends on whether another halfword is 0.
u32 OSi_IsRunOnDebugger(void) {
    u16 *address;

    if (*HW_CHECK_DEBUGGER_SW == 0) {
        address = HW_CHECK_DEBUGGER_BUF1;
    } else {
        address = HW_CHECK_DEBUGGER_BUF2;
    }
    return *address == 1;
}
