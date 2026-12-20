#include "code_020cfc70.h"
#include "code_020cf5cc.h"
#include "code_020cf694.h"
#include "card_removal_handling.h"
#include "main/code_02000b44.h"
#include "thread_scheduler_2.h"
#include "code_020c615c.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void func_020c6418(u16 *queue);
void func_020c63a4(u16 *queue);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
void DC_FlushRange(const void *startAddr, u32 nBytes);
void DC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_WaitWriteBufferEmpty(void);
u32 func_020d0624(CARDiCommon *a, u32 b, u32 c);
void func_020d0160(void);
extern CARDiCommon gAccessState;
extern u8 BuildInfo[];

void func_020cff10(void) {
    CARDiCommon *p = &gAccessState;
    if (p->mFlag != 0) {
        return;
    }
    p->mFlag = 1;
    p->mSrc = p->mDst = (u8 *) (p->mLen = 0);
    p->mDma = -1;
    p->mCallback = 0;
    p->mCallbackArg = 0;
    data_020f9080 = 0;
    func_020cf6a4();
    data_020f90a0.mUnk_00 = (s32) func_020cfef8();
    CARD_InitPulledOutCallback();
}

u32 func_020cff04(void) {
    return func_020cf5fc();
}

void *func_020cfef8(void) {
    return (void *) func_020d0160;
}

// non-matching: regs, order: the two calls taking the +0x100 address: mov r0, r5 vs mov r1, r6 then add r0, sl, #256;
// 4 words differ
void func_020cfd64(void *v) {
    CARDiCommon *a = v;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 i;
    u8 *f;
    u32 g;
    u32 h;
    void (*j)(void *);
    void *k;
    u32 l;

    b = a->mReqType;
    c = a->mReqMode;
    d = a->mReqRetry;
    func_02000b44(BuildInfo + 0x24);
    f = (u8 *) a + 0x100;
    e = 0x100;
    g = 9;
    h = 1;
    do {
        i = a->mLen;
        if (i > 0x100) {
            i = e;
        }
        a->mCmd->mUnk_14 = i;
        if (c == 0) {
            DC_InvalidateRange(a->mBackupCachePageBuf, i);
            a->mCmd->mUnk_0c = (u8 *) a->mSrc;
            a->mCmd->mUnk_10 = f;
        } else {
            MI_CpuCopy8((void *) a->mSrc, f, i);
            DC_FlushRange(a->mBackupCachePageBuf, i);
            DC_WaitWriteBufferEmpty();
            a->mCmd->mUnk_0c = f;
            a->mCmd->mUnk_10 = (u8 *) a->mDst;
        }
        if (func_020d0624(a, b, d) == 0) {
            break;
        }
        if (c == 2) {
            if (func_020d0624(a, g, h) == 0) {
                break;
            }
        } else if (c == 0) {
            MI_CpuCopy8(a->mBackupCachePageBuf, (void *) a->mDst, i);
        }
        a->mSrc += i;
        a->mDst += i;
        a->mLen -= i;
    } while (a->mLen != 0);
    j = a->mCallback;
    k = a->mCallbackArg;
    l = OS_DisableInterrupts();
    a->mFlag &= ~0xc;
    func_020c63a4(&a->mBusyQ);
    if ((a->mFlag & 0x10) != 0) {
        OS_WakeupThreadDirect(&a->mThread);
    }
    OS_RestoreInterrupts(l);
    if (j != 0) {
        j(k);
    }
}

// non-matching: size, frame: 4 bytes larger; mov r1, r6 before the first +0xe0 load into r0 vs ldr into r1 with no mov;
// the pool loads of gAccessState and BuildInfo+0x24: gAccessState first vs BuildInfo+0x24 first
u32 func_020cfc70(u32 a, u32 b, u32 c, void (*d)(void *), void *e, u32 f, u32 g, u32 h, u32 i) {
    CARDiCommon *p = &gAccessState;
    u32 j;

    func_02000b44(BuildInfo + 0x24);
    j = OS_DisableInterrupts();
    while ((p->mFlag & 4) != 0) {
        func_020c6418(&p->mBusyQ);
    }
    p->mFlag |= 4;
    p->mCallback = d;
    p->mCallbackArg = e;
    OS_RestoreInterrupts(j);
    p->mSrc = (u8 *) a;
    p->mDst = (u8 *) b;
    p->mLen = c;
    p->mReqType = g;
    p->mReqRetry = h;
    p->mReqMode = i;
    if (f != 0) {
        func_020cf8dc(func_020cfd64);
        return 1;
    }
    gAccessState.mCurTh = data_020f699c.mUnk_08;
    func_020cfd64(p);
    return p->mCmd->mUnk_00 == 0 ? 1 : 0;
}
