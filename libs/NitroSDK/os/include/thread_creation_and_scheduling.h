#pragma once

#include "types.h"
#include "thread_and_mutex_types.h"

typedef void (*SwitchThreadCallback)(OSThread *a, OSThread *b);

typedef struct ThreadSystem {
    /* 00 */ u16 mIsNeedRescheduling;
    /* 02 */ u16 mUnk_02;
    union {
        /* 04 */ u16 mUnk_04;
        /* 04 */ OSThread *mUnk_04B;
    };
    /* 08 */ OSThread *mCurrent;
    /* 0c */ OSThread *mList;
    /* 10 */ SwitchThreadCallback mSwitchCallback;
    /* 14 */ OSThread *mThreadTable[16];
} ThreadSystem;

typedef struct CurrentThreadRef {
    /* 00 */ OSThread *mThread;
} CurrentThreadRef;

#ifdef __cplusplus
extern "C" {
#endif

void OSi_IdleThreadProc(void *arg);
SwitchThreadCallback SetSwitchThreadCallback(SwitchThreadCallback callback);
void RescheduleThread(void);
OSThread *SelectThread(void);
void OS_WakeupThreadDirect(OSThread *thread);
void WakeupThread(u16 *queue);
void SleepThread(u16 *queue);
void ExitCurrentThread(void);
void ExitThread(void);
void InitThread(void);
s32 SetThreadPriority(OSThread *thread, u32 priority);
void RemoveThreadFromList(OSThread *thread);
void InsertThreadToList(OSThread *thread);
s32 FindFreeThreadId(void);
void CreateThread(OSThread *thread, void (*proc)(void *), void *arg, void *stackTop, u32 stackSize, u32 priority);

#ifdef __cplusplus
}
#endif

extern ThreadSystem gThreadSystem;
extern OSThread gIdleThread;
