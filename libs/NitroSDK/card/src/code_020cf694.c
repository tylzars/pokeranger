#include "code_020cf694.h"
#include "code_020cf5cc.h"
#include "code_020cf668.h"
#include "code_020c6950.h"
#include "main/code_02000b44.h"
#include "code_020c61a4.h"
#include "code_020c64f4.h"
#include "thread_scheduler_2.h"
#include "code_020c615c.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void func_020c80ec(void);
void func_020c6418(u16 *queue);
void func_020c63a4(u16 *queue);
void MIi_CpuClearFast(u32 data, void *dstp, u32 size);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
void MI_CpuFill8(void *dstp, u32 b, u32 c);
void DC_FlushRange(const void *startAddr, u32 nBytes);
void PXI_SetFifoRecvCallback(s32 fifotag, void (*callback)(u32 fifotag, u32 callback));
u32 func_020d0624(CARDiCommon *a, u32 b, u32 c);
void func_020d0778(void *a);
void func_020d07d4(u32 a, u32 b);
extern CARDiCommon gAccessState;
extern Unk020cfc5c data_020f8a40;
extern u8 BuildInfo[];

u32 func_020cfc48(void *a) {
    return gAccessState.mCmd->mUnk_20;
}

u32 func_020cfb00(u32 a) {
    CARDiCommon *p = &gAccessState;
    u32 b;
    u32 c;
    void (*d)(void *);
    void *e;

    func_02000b44(BuildInfo + 0x24);
    if (a == 0) {
        func_020c80ec();
    }
    CARD_CheckEnabled();
    b = OS_DisableInterrupts();
    while ((p->mFlag & 4) != 0) {
        func_020c6418(&p->mBusyQ);
    }
    p->mFlag |= 4;
    p->mCallback = 0;
    p->mCallbackArg = 0;
    OS_RestoreInterrupts(b);
    func_020cf924(a);
    gAccessState.mCurTh = data_020f699c.mUnk_08;
    func_020d0624(p, 2, 1);
    p->mCmd->mUnk_0c = 0;
    p->mCmd->mUnk_10 = p->mBackupCachePageBuf;
    p->mCmd->mUnk_14 = 1;
    func_020d0624(p, 6, 1);
    d = p->mCallback;
    e = p->mCallbackArg;
    b = OS_DisableInterrupts();
    p->mFlag &= ~0xc;
    func_020c63a4(&p->mBusyQ);
    if ((p->mFlag & 0x10) != 0) {
        OS_WakeupThreadDirect(&p->mThread);
    }
    OS_RestoreInterrupts(b);
    if (d != 0) {
        d(e);
    }
    return p->mCmd->mUnk_00 == 0 ? 1 : 0;
}

void func_020cfaf4(void) {
    func_020cf5fc();
}

// non-matching: order: tail of the failure path: ldr r0 (pool) after str r1, [r4, #24] vs ldr r0 (pool) before it; 4
// words differ
void func_020cf924(s32 a) {
    Unk020cfc5c *b;
    u32 c;

    b = gAccessState.mCmd;
    MI_CpuFill8(&b->mUnk_18, 0, 0x28);
    b->mUnk_04 = a;
    if (a == 0) {
        return;
    }
    c = 1 << ((a >> 8) & 0xff);
    b->mUnk_18 = c;
    if ((a & 0xff) == 1) {
        switch (c) {
            case 0x200:
                b->mUnk_20 = 0x10;
                b->mUnk_24 = 1;
                b->mUnk_28 = 5;
                return;
            case 0x2000:
                b->mUnk_20 = 0x20;
                b->mUnk_24 = 2;
                b->mUnk_28 = 5;
                return;
            case 0x10000:
                b->mUnk_20 = 0x80;
                b->mUnk_24 = 2;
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
        b->mUnk_1c = 0x10000;
        b->mUnk_20 = 0x100;
        b->mUnk_24 = 3;
        b->mUnk_28 = 5;
        return;
    } else if ((a & 0xff) == 3) {
        if (c == 0x2000 || c == 0x8000) {
            b->mUnk_20 = c;
            b->mUnk_24 = 2;
            return;
        }
    }
fail:
    b->mUnk_04 = 0;
    b->mUnk_18 = 0;
    gAccessState.mCmd->mUnk_00 = 3;
}

// non-matching: frame, regs, order: no r5 push and no sub sp, #4 vs r5 push and sub sp, #4; the +0x40 address: its own
// pool word vs add r0, r4, #64 off one base register; 14 words differ
void func_020cf8dc(void (*a)(void *)) {
    CARDiCommon *p = &gAccessState;
    func_020c61a4(&p->mThread, p->mPriority);
    p->mCurTh = &p->mThread;
    p->mTaskFunc = a;
    p->mFlag |= 8;
    OS_WakeupThreadDirect(&p->mThread);
}

// non-matching: size: 4 bytes larger; mov r1, r5 before the first load of the +8 member (ldr r0, [r1, #8]) vs no mov
// (ldr r1, [r5, #8])
void func_020cf840(u32 a, u32 b) {
    CARDiCommon *p = &gAccessState;
    u32 c;

    c = OS_DisableInterrupts();
    if (p->mLockOwner == a) {
        if (p->mLockTarget != b) {
            func_020c80ec();
        }
    } else {
        if (p->mLockOwner != -3) {
            do {
                func_020c6418(&p->mLockQueue);
            } while (p->mLockOwner != -3);
        }
        p->mLockOwner = a;
        p->mLockTarget = b;
    }
    p->mLockRef++;
    p->mCmd->mUnk_00 = 0;
    OS_RestoreInterrupts(c);
}

void func_020cf79c(u32 a, u32 b) {
    CARDiCommon *p = &gAccessState;
    u32 c;

    c = OS_DisableInterrupts();
    if (p->mLockOwner != a || p->mLockRef == 0) {
        func_020c80ec();
    } else {
        if (p->mLockTarget != b) {
            func_020c80ec();
        }
        p->mLockRef--;
        if (p->mLockRef == 0) {
            p->mLockOwner = -3;
            p->mLockTarget = 0;
            func_020c63a4(&p->mLockQueue);
        }
    }
    p->mCmd->mUnk_00 = 0;
    OS_RestoreInterrupts(c);
}

void func_020cf6a4(void) {
    CARDiCommon *p = &gAccessState;
    volatile u32 a;

    p->mLockOwner = -3;
    p->mLockRef = 0;
    a = 0;
    p->mLockTarget = 0;
    p->mCmd = &data_020f8a40;
    MIi_CpuClearFast(a, &data_020f8a40, 0x40);
    DC_FlushRange(&data_020f8a40, 0x40);
    if (((OSSystemWork *) 0x027ffc00)->mWmBootBuf.mBootType != 2) {
        MI_CpuCopy8((void *) 0x027ffe00, (void *) 0x027ffa80, 0x160);
    }
    p->mLockQueue = 0;
    p->mBusyQ = 0;
    p->mPriority = 4;
    func_020c64f4(&p->mThread, func_020d0778, 0, &data_020f9080, 0x400, p->mPriority);
    OS_WakeupThreadDirect(&p->mThread);
    PXI_SetFifoRecvCallback(11, func_020d07d4);
    if (((OSSystemWork *) 0x027ffc00)->mWmBootBuf.mBootType != 2) {
        func_020cf658(1);
    }
}

u32 func_020cf694(void) {
    return data_020f8a24;
}
