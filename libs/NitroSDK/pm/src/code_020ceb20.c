#include "code_020ceb20.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
extern PMiWork PMi_Work;

s32 PMi_Lock(void) {
    u32 a = OS_DisableInterrupts();

    if (PMi_Work.mLock != 0) {
        OS_RestoreInterrupts(a);
        return 0;
    }
    PMi_Work.mLock = 1;
    OS_RestoreInterrupts(a);
    return 1;
}

void PMi_WaitBusy(void) {
    volatile s32 *p = &PMi_Work.mLock;

    while (*p != 0) {
    }
}

void PMi_DummyCallback(u32 result, void *arg) {
    *(u32 *) arg = result;
}

void PMi_CallCallbackAndUnlock(u32 result) {
    PMCallback cb;
    void *arg;
    s32 f;
    f = (&PMi_Work)->mLock;
    cb = (&PMi_Work)->mCallback;
    arg = (&PMi_Work)->mCallbackArg;
    if (f != 0) {
        (&PMi_Work)->mLock = 0;
    }
    if (cb == 0) {
        return;
    }
    (&PMi_Work)->mCallback = 0;
    cb(result, arg);
}
