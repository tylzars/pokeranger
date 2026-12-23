#include "code_020c6258.h"
#include "code_020c615c.h"
#include "code_020c64f4.h"
#include "code_020c677c.h"
#include "code_020c6d00.h"
#include "code_020c6d70.h"
#include "code_020c80ec.h"
#include "interrupt_control_4.h"
#include "callees_020ca000.h"

static u32 gRescheduleDisabled;
static CurrentThreadRef *gCurrentThreadRef;
static SwitchThreadCallback gThreadSwitchCallback;
static u32 gThreadSystemInitialized;
ThreadSystem gThreadSystem;
static OSThread gMainThread;
OSThread gIdleThread;
static u32 gIdleThreadStack[50];

void ThreadInitContext(OSThread *a, void (*b)(void *), u8 *c);
void FillWords(u32 data, void *destp, u32 size);
extern char SDK_SYS_STACKSIZE[];
extern char SDK_IRQ_STACKSIZE[];

void InitThread(void) {
    s32 i;
    u8 *stackBottom;
    s32 stackSize;
    u8 *stackTop;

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
    stackSize = (s32) SDK_SYS_STACKSIZE;
    if (stackSize <= 0) {
        stackBottom = (u8 *) (0x027c0060 - stackSize);
    } else {
        stackBottom = (u8 *) ((u32) data_027c0000 + 0x3f80 - (u32) SDK_IRQ_STACKSIZE - stackSize);
    }
    stackTop = (u8 *) ((u32) data_027c0000 + 0x3f80 - (u32) SDK_IRQ_STACKSIZE);
    gMainThread.mStackTop = stackTop;
    gMainThread.mStackBottom = stackBottom;
    gMainThread.mStackWarningOffset = 0;
    *(u32 *) (stackTop - 4) = 0xfddb597d;
    *(u32 *) gMainThread.mStackBottom = 0x7bf9dd5b;
    gMainThread.mExitQueue = 0;
    gThreadSystem.mUnk_02 = 16;
    gThreadSystem.mIsNeedRescheduling = 0;
    gThreadSystem.mUnk_04 = 0;
    *(u32 *) 0x027fffa0 = (u32) &gThreadSystem;
    SetSwitchThreadCallback(0);
    CreateThread(&gIdleThread, OSi_IdleThreadProc, 0, gIdleThreadStack + 50, 200, 31);
    gIdleThread.mPriority = 32;
    gIdleThread.mState = 1;
}

void CreateThread(OSThread *a, void (*b)(void *), void *c, void *dv, u32 e, u32 f) {
    u32 enabled = OS_DisableInterrupts();
    s32 i = FindFreeThreadId();
    u8 *top = (u8 *) dv;
    u8 *stackBottom;
    volatile u32 z;

    if (i < 0) {
        OS_RestoreInterrupts(enabled);
        return;
    }
    a->mPriority = f;
    a->mId = i;
    a->mState = 0;
    a->mProfiler = 0;
    gThreadSystem.mThreadTable[i] = a;
    InsertThreadToList(a);
    a->mStackTop = top;
    stackBottom = top - e;
    a->mStackBottom = stackBottom;
    a->mStackWarningOffset = 0;
    *(u32 *) (a->mStackTop - 4) = 0xfddb597d;
    *(u32 *) a->mStackBottom = 0x7bf9dd5b;
    a->mExitQueue = 0;
    ThreadInitContext(a, b, top - 4);
    a->mR0 = (u32) c;
    a->mLr = ExitThread;
    z = 0;
    FillWords(z, stackBottom + 4, e - 8);
    a->mQueue = 0;
    a->mMutexQueue.mHead = 0;
    a->mMutexQueue.mTail = 0;
    OS_RestoreInterrupts(enabled);
}

void ExitThread(void) {
    OS_DisableInterrupts();
    ExitCurrentThread();
}

void ExitCurrentThread(void) {
    OSThread *thread = gCurrentThreadRef->mThread;

    UnlockAllMutex(thread);
    RemoveThreadFromList(thread);
    gThreadSystem.mThreadTable[thread->mId] = 0;
    thread->mState = 2;
    WakeupThread(&thread->mExitQueue);
    RescheduleThread();
    OS_Terminate();
}

void SleepThread(u16 *a) {
    u32 enabled = OS_DisableInterrupts();
    OSThread *thread = gCurrentThreadRef->mThread;

    if (a != 0) {
        *a |= (u16) (1 << thread->mId);
    }
    thread->mState = 0;
    RescheduleThread();
    OS_RestoreInterrupts(enabled);
}

void WakeupThread(u16 *a) {
    u32 enabled = OS_DisableInterrupts();
    u32 waiting = *a;

    if (waiting != 0) {
        OSThread *thread = gThreadSystem.mList;

        while (thread != 0) {
            if (waiting & (1 << thread->mId)) {
                thread->mState = 1;
            }
            thread = thread->mNext;
        }
        *a = 0;
        RescheduleThread();
    }
    OS_RestoreInterrupts(enabled);
}

void OS_WakeupThreadDirect(OSThread *thread) {
    u32 enabled = OS_DisableInterrupts();

    thread->mState = 1;
    RescheduleThread();
    OS_RestoreInterrupts(enabled);
}

OSThread *SelectThread(void) {
    OSThread *thread;

    for (thread = gThreadSystem.mList; thread != 0 && thread->mState != 1; thread = thread->mNext) {
    }
    return thread;
}

u32 OS_GetProcMode(void);
u32 OS_SaveContext(OSThread *thread);
void OS_LoadContext(OSThread *thread);

void RescheduleThread(void) {
    OSThread *currentThread;
    OSThread *nextThread;
    ThreadSystem *threadSystem = &gThreadSystem;

    if (gRescheduleDisabled != 0) {
        return;
    }
    if (threadSystem->mUnk_04 != 0 || OS_GetProcMode() == 0x12) {
        threadSystem->mIsNeedRescheduling = 1;
        return;
    }
    currentThread = gCurrentThreadRef->mThread;
    nextThread = SelectThread();
    if (currentThread == nextThread) {
        return;
    }
    if (nextThread == 0) {
        return;
    }
    if (currentThread->mState != 2) {
        if (OS_SaveContext(currentThread) != 0) {
            return;
        }
    }
    if (gThreadSwitchCallback != 0) {
        gThreadSwitchCallback(currentThread, nextThread);
    }
    if (threadSystem->mSwitchCallback != 0) {
        threadSystem->mSwitchCallback(currentThread, nextThread);
    }
    gThreadSystem.mCurrent = nextThread;
    OS_LoadContext(nextThread);
}
