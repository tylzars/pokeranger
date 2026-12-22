#include "code_020cf694.h"
#include "code_020cf5cc.h"
#include "code_020cf668.h"
#include "code_020c6950.h"
#include "main/code_02000b44.h"
#include "code_020c61a4.h"
#include "code_020c64f4.h"
#include "code_020c6258.h"
#include "code_020c615c.h"
#include "code_020d058c.h"
#include "code_020ca19c.h"
#include "card_backup_identify_and_requests.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void OS_Terminate(void);
void SleepThread(u16 *queue);
void WakeupThread(u16 *queue);
void MIi_CpuClearFast(u32 data, void *dstp, u32 size);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
void MI_CpuFill8(void *dstp, u32 b, u32 c);
void DC_FlushRange(const void *startAddr, u32 nBytes);
static CardCommandArg gCardCommandBlock __attribute__((aligned(32)));
extern u8 BuildInfo[];

s32 gCardEnabled;
CARDiCommon gAccessState;
u64 data_020f8c80[0x80];

u32 GetBackupPageSize(void *a) {
    return gAccessState.mCmd->mPageSize;
}

u32 IdentifyBackup(u32 a) {
    CARDiCommon *p = &gAccessState;
    u32 b;
    u32 c;
    void (*d)(void *);
    void *e;

    func_02000b44(BuildInfo + 0x24);
    if (a == 0) {
        OS_Terminate();
    }
    CARD_CheckEnabled();
    b = OS_DisableInterrupts();
    while ((p->mFlag & 4) != 0) {
        SleepThread(&p->mBusyQ);
    }
    p->mFlag |= 4;
    p->mCallback = 0;
    p->mCallbackArg = 0;
    OS_RestoreInterrupts(b);
    IdentifyBackupCore(a);
    gAccessState.mCurTh = gThreadSystem.mCurrent;
    RequestCardCommand(p, 2, 1);
    p->mCmd->mUnk_0c = 0;
    p->mCmd->mUnk_10 = p->mBackupCachePageBuf;
    p->mCmd->mLength = 1;
    RequestCardCommand(p, 6, 1);
    d = p->mCallback;
    e = p->mCallbackArg;
    b = OS_DisableInterrupts();
    p->mFlag &= ~0xc;
    WakeupThread(&p->mBusyQ);
    if ((p->mFlag & 0x10) != 0) {
        OS_WakeupThreadDirect(&p->mThread);
    }
    OS_RestoreInterrupts(b);
    if (d != 0) {
        d(e);
    }
    return p->mCmd->mResult == 0 ? 1 : 0;
}

void WaitBackupAsync(void) {
    WaitCardAsync();
}

void IdentifyBackupCore(s32 a) {
    CardCommandArg *b;
    u32 c;

    b = gAccessState.mCmd;
    MI_CpuFill8(&b->mTotalSize, 0, 0x28);
    b->mType = a;
    if (a != 0) {
        c = 1 << ((a >> 8) & 0xff);
        b->mTotalSize = c;
        if ((a & 0xff) == 1) {
            switch (c) {
                case 0x200:
                    b->mPageSize = 0x10;
                    b->mAddrWidth = 1;
                    b->mUnk_28 = 5;
                    return;
                case 0x2000:
                    b->mPageSize = 0x20;
                    b->mAddrWidth = 2;
                    b->mUnk_28 = 5;
                    return;
                case 0x10000:
                    b->mPageSize = 0x80;
                    b->mAddrWidth = 2;
                    b->mUnk_28 = 10;
                    return;
                default:
                    goto fail;
            }
        } else if ((a & 0xff) == 2) {
            switch (c) {
                case 0x40000:
                    b->mUnk_2c = 25;
                    b->mUnk_30 = 300;
                    b->mUnk_3c = 300;
                    b->mUnk_38 = 5000;
                    b->mUnk_34 = 5000;
                    break;
                case 0x80000:
                case 0x100000:
                    b->mUnk_2c = 25;
                    b->mUnk_30 = 0;
                    b->mUnk_3c = 300;
                    b->mUnk_38 = 5000;
                    break;
                default:
                    goto fail;
            }
            b->mSectSize = 0x10000;
            b->mPageSize = 0x100;
            b->mAddrWidth = 3;
            b->mUnk_28 = 5;
            return;
        } else if ((a & 0xff) == 3) {
            if (c == 0x2000 || c == 0x8000) {
                b->mPageSize = c;
                b->mAddrWidth = 2;
                return;
            }
        }
    fail:
        b->mType = 0;

        b->mTotalSize = 0;
        gAccessState.mCmd->mResult = 3;
        return;
    }
}

void StartCardTask(void (*a)(void *)) {
    CARDiCommon *const p = &gAccessState;
    SetThreadPriority(&p->mThread, p->mPriority);
    p->mCurTh = &p->mThread;
    p->mTaskFunc = a;
    p->mFlag |= 8;
    OS_WakeupThreadDirect(&p->mThread);
}

void LockResource(u32 a, u32 b) {
    CARDiCommon *const p = &gAccessState;
    u32 c;

    c = OS_DisableInterrupts();
    if (p->mLockOwner == a) {
        if (p->mLockTarget != b) {
            OS_Terminate();
        }
    } else {
        if (p->mLockOwner != -3) {
            do {
                SleepThread(&p->mLockQueue);
            } while (p->mLockOwner != -3);
        }
        p->mLockOwner = a;
        p->mLockTarget = b;
    }
    p->mLockRef++;
    p->mCmd->mResult = 0;
    OS_RestoreInterrupts(c);
}

void UnlockResource(u32 a, u32 b) {
    CARDiCommon *p = &gAccessState;
    u32 c;

    c = OS_DisableInterrupts();
    if (p->mLockOwner != a || p->mLockRef == 0) {
        OS_Terminate();
    } else {
        if (p->mLockTarget != b) {
            OS_Terminate();
        }
        p->mLockRef--;
        if (p->mLockRef == 0) {
            p->mLockOwner = -3;
            p->mLockTarget = 0;
            WakeupThread(&p->mLockQueue);
        }
    }
    p->mCmd->mResult = 0;
    OS_RestoreInterrupts(c);
}

void InitCommon(void) {
    CARDiCommon *p = &gAccessState;
    volatile u32 a;

    p->mLockOwner = -3;
    p->mLockRef = 0;
    a = 0;
    p->mLockTarget = 0;
    p->mCmd = &gCardCommandBlock;
    MIi_CpuClearFast(a, &gCardCommandBlock, 0x40);
    DC_FlushRange(&gCardCommandBlock, 0x40);
    if (((OSSystemWork *) 0x027ffc00)->mWmBootBuf.mBootType != 2) {
        MI_CpuCopy8((void *) 0x027ffe00, (void *) 0x027ffa80, 0x160);
    }
    p->mLockQueue = 0;
    p->mBusyQ = 0;
    p->mPriority = 4;
    CreateThread(&p->mThread, (void (*)(void *)) TaskThread, 0, &gCardThreadStack, 0x400, p->mPriority);
    OS_WakeupThreadDirect(&p->mThread);
    PXI_SetFifoRecvCallback(11, (void (*)(u32 a, u32 b)) OnFifoRecv);
    if (((OSSystemWork *) 0x027ffc00)->mWmBootBuf.mBootType != 2) {
        EnableCard(1);
    }
}

u32 IsEnabled(void) {
    return gCardEnabled;
}
