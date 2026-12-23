#include "thread_creation_and_scheduling.h"
#include "reentrant_thread_mutex.h"
#include "terminate_by_endless_halt.h"
#include "interrupt_callbacks_and_enable_mask.h"
#include "interrupt_and_copy_declarations.h"

s32 FindFreeThreadId(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (gThreadSystem.mThreadTable[i] == 0) {
            return i;
        }
    }
    return -1;
}

void InsertThreadToList(OSThread *thread) {
    OSThread *entry;
    OSThread *prev = 0;
    OSThread *head = gThreadSystem.mList;
    entry = head;
    while (entry != 0 && entry->mPriority < thread->mPriority) {
        prev = entry;
        entry = entry->mNext;
    }

    if (prev == 0) {
        thread->mNext = head;
        gThreadSystem.mList = thread;
    } else {
        thread->mNext = prev->mNext;
        prev->mNext = thread;
    }
}

void RemoveThreadFromList(OSThread *thread) {
    OSThread *entry = gThreadSystem.mList;
    OSThread *prev = 0;

    while (entry != 0 && entry != thread) {
        prev = entry;
        entry = entry->mNext;
    }
    if (prev == 0) {
        gThreadSystem.mList = thread->mNext;
    } else {
        prev->mNext = thread->mNext;
    }
}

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
        stackBottom = DTCM_STACKS_END - (u32) SDK_IRQ_STACKSIZE - stackSize;
    }
    stackTop = DTCM_STACKS_END - (u32) SDK_IRQ_STACKSIZE;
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

void CreateThread(OSThread *thread, void (*proc)(void *), void *arg, void *stackTop, u32 stackSize, u32 priority) {
    u32 enabled = OS_DisableInterrupts();
    s32 i = FindFreeThreadId();
    u8 *top = (u8 *) stackTop;
    u8 *stackBottom;
    volatile u32 z;

    if (i < 0) {
        OS_RestoreInterrupts(enabled);
        return;
    }
    thread->mPriority = priority;
    thread->mId = i;
    thread->mState = 0;
    thread->mProfiler = 0;
    gThreadSystem.mThreadTable[i] = thread;
    InsertThreadToList(thread);
    thread->mStackTop = top;
    stackBottom = top - stackSize;
    thread->mStackBottom = stackBottom;
    thread->mStackWarningOffset = 0;
    *(u32 *) (thread->mStackTop - 4) = 0xfddb597d;
    *(u32 *) thread->mStackBottom = 0x7bf9dd5b;
    thread->mExitQueue = 0;
    ThreadInitContext(thread, proc, top - 4);
    thread->mR0 = (u32) arg;
    thread->mLr = ExitThread;
    z = 0;
    FillWords(z, stackBottom + 4, stackSize - 8);
    thread->mQueue = 0;
    thread->mMutexQueue.mHead = 0;
    thread->mMutexQueue.mTail = 0;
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

void SleepThread(u16 *queue) {
    u32 enabled = OS_DisableInterrupts();
    OSThread *thread = gCurrentThreadRef->mThread;

    if (queue != 0) {
        *queue |= (u16) (1 << thread->mId);
    }
    thread->mState = 0;
    RescheduleThread();
    OS_RestoreInterrupts(enabled);
}

void WakeupThread(u16 *queue) {
    u32 enabled = OS_DisableInterrupts();
    u32 waiting = *queue;

    if (waiting != 0) {
        OSThread *thread = gThreadSystem.mList;

        while (thread != 0) {
            if (waiting & (1 << thread->mId)) {
                thread->mState = 1;
            }
            thread = thread->mNext;
        }
        *queue = 0;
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

s32 SetThreadPriority(OSThread *thread, u32 priority) {
    OSThread *entry = gThreadSystem.mList;
    OSThread *prev = 0;
    u32 enabled = OS_DisableInterrupts();

    while (entry != 0 && entry != thread) {
        prev = entry;
        entry = entry->mNext;
    }
    if (entry == 0 || entry == &gIdleThread) {
        OS_RestoreInterrupts(enabled);
        return 0;
    }
    if (entry->mPriority != priority) {
        if (prev == 0) {
            gThreadSystem.mList = thread->mNext;
        } else {
            prev->mNext = thread->mNext;
        }
        thread->mPriority = priority;
        InsertThreadToList(thread);
        RescheduleThread();
    }
    OS_RestoreInterrupts(enabled);
    return 1;
}

void OS_Halt(void);

SwitchThreadCallback SetSwitchThreadCallback(SwitchThreadCallback callback) {
    u32 enabled;
    SwitchThreadCallback prevCallback;

    enabled = OS_DisableInterrupts();
    prevCallback = gThreadSystem.mSwitchCallback;
    gThreadSystem.mSwitchCallback = callback;
    OS_RestoreInterrupts(enabled);
    return prevCallback;
}

void OSi_IdleThreadProc(void *arg) {
    OS_EnableInterrupts();
    for (;;) {
        OS_Halt();
    }
}
