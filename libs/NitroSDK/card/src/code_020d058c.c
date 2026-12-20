#include "code_020d058c.h"
#include "thread_scheduler_2.h"

void func_020c6418(u16 *queue);
extern CARDiCommon gAccessState;

void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
s32 PXI_IsCallbackReady(s32 fifotag, s32 proc);
void OS_SpinWait(u32 a);
void DC_FlushRange(const void *a, u32 b);
void DC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_WaitWriteBufferEmpty(void);
s32 PXI_SendWordByFifo(s32 fifotag, u32 data, s32 err);
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

u32 func_020d058c(Unk020f90a0 *a) {
    CARDiCommon *e = &gAccessState;
    u32 b = (u32) e->mSrc & -512;
    u32 c;
    u32 d;

    if (b == a->mUnk_08) {
        d = (u32) e->mSrc - b;
        c = 512 - d;
        if (c > e->mLen) {
            c = e->mLen;
        }
        MI_CpuCopy8((u8 *) a->mUnk_20 + d, e->mDst, c);
        e->mSrc += c;
        e->mDst += c;
        e->mLen -= c;
    }
    return e->mLen != 0;
}

u32 func_020d0624(CARDiCommon *a, u32 b, s32 c) {
    u32 d;
    s32 e;
    u32 f;

    if ((a->mFlag & 2) == 0) {
        a->mFlag |= 2;
        if (PXI_IsCallbackReady(11, 1) == 0) {
            do {
                OS_SpinWait(100);
            } while (PXI_IsCallbackReady(11, 1) == 0);
        }
        func_020d0624(a, 0, 1);
    }
    DC_FlushRange(a->mCmd, 0x40);
    DC_WaitWriteBufferEmpty();
    do {
        a->mCommand = b;
        a->mFlag |= 0x20;
        while (PXI_SendWordByFifo(11, b, 1) < 0) {
        }
        if (b == 0) {
            f = (u32) a->mCmd;
            while (PXI_SendWordByFifo(11, f, 1) < 0) {
            }
        }
        d = OS_DisableInterrupts();
        while (a->mFlag & 0x20) {
            func_020c6418(0);
        }
        OS_RestoreInterrupts(d);
        DC_InvalidateRange(a->mCmd, 0x40);
        e = a->mCmd->mUnk_00;
        if (e != 4) {
            break;
        }
        c--;
    } while (c > 0);
    return e == 0;
}

void func_020d0778(void) {
    CARDiCommon *a = &gAccessState;
    u32 c;

    while (1) {
        c = OS_DisableInterrupts();
        while ((a->mFlag & 8) == 0) {
            a->mCurTh = &a->mThread;
            func_020c6418(0);
        }
        OS_RestoreInterrupts(c);
        a->mTaskFunc(a);
    }
}

// non-matching: regs, sched: the load at +0xe0: r2 vs r0; the load at +0xd4: before the store to +0xe0 vs after it
void func_020d07d4(u32 a, u32 b, u32 c) {
    CARDiCommon *d;

    if (a != 11) {
        return;
    }
    if (c == 0) {
        return;
    }
    d = &gAccessState;
    d->mFlag = d->mFlag & ~0x20;
    OS_WakeupThreadDirect(d->mCurTh);
}
