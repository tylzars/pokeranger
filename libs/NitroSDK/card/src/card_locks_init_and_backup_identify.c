#include "card_locks_init_and_backup_identify.h"
#include "console_type_detection.h"
#include "Runtime/game_startup_stubs.h"
#include "build_info.h"
#include "thread_creation_and_scheduling.h"
#include "card_request_thread_and_cache.h"
#include "arm_fifo_messaging.h"
#include "card_backup_requests_and_access_init.h"
#include "interrupt_and_copy_declarations.h"
#include "terminate_by_endless_halt.h"
#include "cpu_copy_fill.h"
#include "processor_copy_and_fill_loops.h"
#include "cache_flush_and_invalidate.h"
#include "lock_word_and_bus_ownership.h"

static CardCommandArg gCardCommandBlock __attribute__((aligned(32)));

s32 gCardEnabled;
CARDiCommon gAccessState;
u64 gCardThreadStack[0x80];

u32 GetBackupPageSize(void *backup) {
    return gAccessState.mCmd->mPageSize;
}

u32 IdentifyBackup(u32 type) {
    CARDiCommon *common = &gAccessState;
    u32 enabled;
    u32 unused;
    void (*callback)(void *);
    void *callbackArg;

    KeepStringReferenced(BuildInfo.mBackup);
    if (type == 0) {
        OS_Terminate();
    }
    CARD_CheckEnabled();
    enabled = OS_DisableInterrupts();
    while ((common->mFlag & 4) != 0) {
        SleepThread(&common->mBusyQ);
    }
    common->mFlag |= 4;
    common->mCallback = 0;
    common->mCallbackArg = 0;
    OS_RestoreInterrupts(enabled);
    IdentifyBackupCore(type);
    gAccessState.mCurTh = gThreadSystem.mCurrent;
    RequestCardCommand(common, 2, 1);
    common->mCmd->mUnk_0c = 0;
    common->mCmd->mUnk_10 = common->mBackupCachePageBuf;
    common->mCmd->mLength = 1;
    RequestCardCommand(common, 6, 1);
    callback = common->mCallback;
    callbackArg = common->mCallbackArg;
    enabled = OS_DisableInterrupts();
    common->mFlag &= ~0xc;
    WakeupThread(&common->mBusyQ);
    if ((common->mFlag & 0x10) != 0) {
        OS_WakeupThreadDirect(&common->mThread);
    }
    OS_RestoreInterrupts(enabled);
    if (callback != 0) {
        callback(callbackArg);
    }
    return common->mCmd->mResult == 0 ? 1 : 0;
}

void WaitBackupAsync(void) {
    WaitCardAsync();
}

void IdentifyBackupCore(s32 type) {
    CardCommandArg *command;
    u32 totalSize;

    command = gAccessState.mCmd;
    MI_CpuFill8(&command->mTotalSize, 0, 0x28);
    command->mType = type;
    if (type != 0) {
        totalSize = 1 << ((type >> 8) & 0xff);
        command->mTotalSize = totalSize;
        if ((type & 0xff) == 1) {
            switch (totalSize) {
                case 0x200:
                    command->mPageSize = 0x10;
                    command->mAddrWidth = 1;
                    command->mUnk_28 = 5;
                    return;
                case 0x2000:
                    command->mPageSize = 0x20;
                    command->mAddrWidth = 2;
                    command->mUnk_28 = 5;
                    return;
                case 0x10000:
                    command->mPageSize = 0x80;
                    command->mAddrWidth = 2;
                    command->mUnk_28 = 10;
                    return;
                default:
                    goto fail;
            }
        } else if ((type & 0xff) == 2) {
            switch (totalSize) {
                case 0x40000:
                    command->mUnk_2c = 25;
                    command->mUnk_30 = 300;
                    command->mUnk_3c = 300;
                    command->mUnk_38 = 5000;
                    command->mUnk_34 = 5000;
                    break;
                case 0x80000:
                case 0x100000:
                    command->mUnk_2c = 25;
                    command->mUnk_30 = 0;
                    command->mUnk_3c = 300;
                    command->mUnk_38 = 5000;
                    break;
                default:
                    goto fail;
            }
            command->mSectSize = 0x10000;
            command->mPageSize = 0x100;
            command->mAddrWidth = 3;
            command->mUnk_28 = 5;
            return;
        } else if ((type & 0xff) == 3) {
            if (totalSize == 0x2000 || totalSize == 0x8000) {
                command->mPageSize = totalSize;
                command->mAddrWidth = 2;
                return;
            }
        }
    fail:
        command->mType = 0;

        command->mTotalSize = 0;
        gAccessState.mCmd->mResult = 3;
        return;
    }
}

void StartCardTask(void (*taskFunc)(void *)) {
    CARDiCommon *const p = &gAccessState;
    SetThreadPriority(&p->mThread, p->mPriority);
    p->mCurTh = &p->mThread;
    p->mTaskFunc = taskFunc;
    p->mFlag |= 8;
    OS_WakeupThreadDirect(&p->mThread);
}

void LockResource(u32 lockId, u32 target) {
    CARDiCommon *const common = &gAccessState;
    u32 enabled;

    enabled = OS_DisableInterrupts();
    if (common->mLockOwner == lockId) {
        if (common->mLockTarget != target) {
            OS_Terminate();
        }
    } else {
        if (common->mLockOwner != -3) {
            do {
                SleepThread(&common->mLockQueue);
            } while (common->mLockOwner != -3);
        }
        common->mLockOwner = lockId;
        common->mLockTarget = target;
    }
    common->mLockRef++;
    common->mCmd->mResult = 0;
    OS_RestoreInterrupts(enabled);
}

void UnlockResource(u32 lockId, u32 target) {
    CARDiCommon *common = &gAccessState;
    u32 enabled;

    enabled = OS_DisableInterrupts();
    if (common->mLockOwner != lockId || common->mLockRef == 0) {
        OS_Terminate();
    } else {
        if (common->mLockTarget != target) {
            OS_Terminate();
        }
        common->mLockRef--;
        if (common->mLockRef == 0) {
            common->mLockOwner = -3;
            common->mLockTarget = 0;
            WakeupThread(&common->mLockQueue);
        }
    }
    common->mCmd->mResult = 0;
    OS_RestoreInterrupts(enabled);
}

void InitCommon(void) {
    CARDiCommon *common = &gAccessState;
    volatile u32 zero;

    common->mLockOwner = -3;
    common->mLockRef = 0;
    zero = 0;
    common->mLockTarget = 0;
    common->mCmd = &gCardCommandBlock;
    MIi_CpuClearFast(zero, &gCardCommandBlock, 0x40);
    DC_FlushRange(&gCardCommandBlock, 0x40);
    if (((OSSystemWork *) 0x027ffc00)->mWmBootBuf.mBootType != 2) {
        MI_CpuCopy8((void *) 0x027ffe00, (void *) 0x027ffa80, 0x160);
    }
    common->mLockQueue = 0;
    common->mBusyQ = 0;
    common->mPriority = 4;
    CreateThread(&common->mThread, (void (*)(void *)) TaskThread, 0, &gCardThreadStack[0x80], sizeof(gCardThreadStack),
                 common->mPriority);
    OS_WakeupThreadDirect(&common->mThread);
    PXI_SetFifoRecvCallback(11, (void (*)(u32 zero, u32 b)) OnFifoRecv);
    if (((OSSystemWork *) 0x027ffc00)->mWmBootBuf.mBootType != 2) {
        EnableCard(1);
    }
}

u32 IsEnabled(void) {
    return gCardEnabled;
}

void CARD_CheckEnabled(void) {
    if (IsEnabled() != 0) {
        return;
    }
    OS_Terminate();
}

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

void CARD_LockRom(u16 lockId) {
    LockResource(lockId, 1);
    LockCard(lockId);
}

void CARD_UnlockRom(u16 lockId) {
    UnlockCard(lockId);
    UnlockResource(lockId, 1);
}
