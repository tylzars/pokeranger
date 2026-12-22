#include "code_020c6258.h"
#include "code_020c615c.h"
#include "code_020c64f4.h"
#include "code_020c677c.h"
#include "code_020c6d00.h"
#include "code_020c6d70.h"
#include "code_020c80ec.h"
#include "interrupt_control_4.h"

static u32 gRescheduleDisabled;
static CurrentThreadRef *gCurrentThreadRef;
static SwitchThreadCallback gThreadSwitchCallback;
static u32 gThreadSystemInitialized;
Unk020f699c gThreadSystem;
static OSThread gMainThread;
OSThread gIdleThread;
static u32 gIdleThreadStack[50];

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void ThreadInitContext(OSThread *a, void (*b)(void *), u8 *c);
void func_020c87c4(u32 data, void *destp, u32 size);
extern char SDK_SYS_STACKSIZE[];
extern char SDK_IRQ_STACKSIZE[];

void InitThread(void) {
    s32 i;
    u8 *a;
    s32 c;
    u8 *b;

    if (gThreadSystemInitialized != 0) {
        return;
    }
    gThreadSystemInitialized = 1;
    for (i = 0; i < 16; i++) {
        gThreadSystem.mThreadTable[i] = 0;
    }
    gCurrentThreadRef = (CurrentThreadRef *) &gThreadSystem.mCurrent;
    gMainThread.mPriority = 16;
    gMainThread.mId = 0;
    gMainThread.mState = 1;
    gMainThread.mNext = 0;
    gMainThread.mProfiler = 0;
    gThreadSystem.mThreadTable[0] = &gMainThread;
    gThreadSystem.mList = &gMainThread;
    gThreadSystem.mCurrent = &gMainThread;
    c = (s32) SDK_SYS_STACKSIZE;
    if (c <= 0) {
        a = (u8 *) (0x027c0060 - c);
    } else {
        a = (u8 *) ((u32) data_027c0000 + 0x3f80 - (u32) SDK_IRQ_STACKSIZE - c);
    }
    b = (u8 *) ((u32) data_027c0000 + 0x3f80 - (u32) SDK_IRQ_STACKSIZE);
    gMainThread.mStackTop = b;
    gMainThread.mStackBottom = a;
    gMainThread.mStackWarningOffset = 0;
    *(u32 *) (b - 4) = 0xfddb597d;
    *(u32 *) gMainThread.mStackBottom = 0x7bf9dd5b;
    gMainThread.mExitQueue = 0;
    gThreadSystem.mUnk_02 = 16;
    gThreadSystem.mIsNeedRescheduling = 0;
    gThreadSystem.mUnk_04 = 0;
    *(u32 *) 0x027fffa0 = (u32) &gThreadSystem;
    SetSwitchThreadCallback(0);
    CreateThread(&gIdleThread, (void (*)(void *)) OSi_IdleThreadProc, 0, gIdleThreadStack + 50, 200, 31);
    gIdleThread.mPriority = 32;
    gIdleThread.mState = 1;
}

void CreateThread(OSThread *a, void (*b)(void *), void *c, void *dv, u32 e, u32 f) {
    u32 s = OS_DisableInterrupts();
    s32 i = FindFreeThreadId();
    u8 *d = (u8 *) dv;
    u8 *p;
    volatile u32 z;

    if (i < 0) {
        OS_RestoreInterrupts(s);
        return;
    }
    a->mPriority = f;
    a->mId = i;
    a->mState = 0;
    a->mProfiler = 0;
    gThreadSystem.mThreadTable[i] = a;
    InsertThreadToList(a);
    a->mStackTop = d;
    p = d - e;
    a->mStackBottom = p;
    a->mStackWarningOffset = 0;
    *(u32 *) (a->mStackTop - 4) = 0xfddb597d;
    *(u32 *) a->mStackBottom = 0x7bf9dd5b;
    a->mExitQueue = 0;
    ThreadInitContext(a, b, d - 4);
    a->mR0 = (u32) c;
    a->mLr = ExitThread;
    z = 0;
    func_020c87c4(z, p + 4, e - 8);
    a->mQueue = 0;
    a->mMutexQueue.mHead = 0;
    a->mMutexQueue.mTail = 0;
    OS_RestoreInterrupts(s);
}

void ExitThread(void) {
    OS_DisableInterrupts();
    ExitCurrentThread();
}

void ExitCurrentThread(void) {
    OSThread *t = gCurrentThreadRef->mThread;

    UnlockAllMutex(t);
    RemoveThreadFromList(t);
    gThreadSystem.mThreadTable[t->mId] = 0;
    t->mState = 2;
    WakeupThread(&t->mExitQueue);
    RescheduleThread();
    OS_Terminate();
}

void SleepThread(u16 *a) {
    u32 s = OS_DisableInterrupts();
    OSThread *t = gCurrentThreadRef->mThread;

    if (a != 0) {
        *a |= (u16) (1 << t->mId);
    }
    t->mState = 0;
    RescheduleThread();
    OS_RestoreInterrupts(s);
}

void WakeupThread(u16 *a) {
    u32 s = OS_DisableInterrupts();
    u32 m = *a;

    if (m != 0) {
        OSThread *p = gThreadSystem.mList;

        while (p != 0) {
            if (m & (1 << p->mId)) {
                p->mState = 1;
            }
            p = p->mNext;
        }
        *a = 0;
        RescheduleThread();
    }
    OS_RestoreInterrupts(s);
}

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

void OS_WakeupThreadDirect(OSThread *thread) {
    u32 b = OS_DisableInterrupts();

    thread->mState = 1;
    RescheduleThread();
    OS_RestoreInterrupts(b);
}

OSThread *SelectThread(void) {
    OSThread *t;

    for (t = gThreadSystem.mList; t != 0 && t->mState != 1; t = t->mNext) {
    }
    return t;
}

u32 OS_GetProcMode(void);
u32 OS_SaveContext(OSThread *thread);
void OS_LoadContext(OSThread *thread);

void RescheduleThread(void) {
    OSThread *a;
    OSThread *b;
    Unk020f699c *p = &gThreadSystem;

    if (gRescheduleDisabled != 0) {
        return;
    }
    if (p->mUnk_04 != 0 || OS_GetProcMode() == 0x12) {
        p->mIsNeedRescheduling = 1;
        return;
    }
    a = gCurrentThreadRef->mThread;
    b = SelectThread();
    if (a == b) {
        return;
    }
    if (b == 0) {
        return;
    }
    if (a->mState != 2) {
        if (OS_SaveContext(a) != 0) {
            return;
        }
    }
    if (gThreadSwitchCallback != 0) {
        gThreadSwitchCallback(a, b);
    }
    if (p->mSwitchCallback != 0) {
        p->mSwitchCallback(a, b);
    }
    gThreadSystem.mCurrent = b;
    OS_LoadContext(b);
}
