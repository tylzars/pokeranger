#include "power_request_lock_and_callback.h"
#include "interrupt_and_copy_declarations.h"

extern PMiWork PMi_Work;

BOOL PMi_Lock(void) {
    u32 enabled = OS_DisableInterrupts();

    if (PMi_Work.mLock != 0) {
        OS_RestoreInterrupts(enabled);
        return FALSE;
    }
    PMi_Work.mLock = 1;
    OS_RestoreInterrupts(enabled);
    return TRUE;
}

void PMi_WaitBusy(void) {
    volatile s32 *lock = &PMi_Work.mLock;

    while (*lock != 0) {
    }
}

void PMi_DummyCallback(u32 result, void *arg) {
    *(u32 *) arg = result;
}

void PMi_CallCallbackAndUnlock(u32 result) {
    PMCallback cb;
    void *arg;
    s32 lock;
    lock = (&PMi_Work)->mLock;
    cb = (&PMi_Work)->mCallback;
    arg = (&PMi_Work)->mCallbackArg;
    if (lock != 0) {
        (&PMi_Work)->mLock = 0;
    }
    if (cb == 0) {
        return;
    }
    (&PMi_Work)->mCallback = 0;
    cb(result, arg);
}
