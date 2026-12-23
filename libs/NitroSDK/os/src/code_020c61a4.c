#include "code_020c61a4.h"
#include "code_020c6258.h"
#include "code_020c677c.h"
#include "callees_020ca000.h"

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
