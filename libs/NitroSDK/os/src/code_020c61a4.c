#include "code_020c61a4.h"
#include "code_020c6258.h"
#include "code_020c677c.h"
#include "callees_020ca000.h"

s32 SetThreadPriority(OSThread *a, u32 b) {
    OSThread *entry = gThreadSystem.mList;
    OSThread *prev = 0;
    u32 enabled = OS_DisableInterrupts();

    while (entry != 0 && entry != a) {
        prev = entry;
        entry = entry->mNext;
    }
    if (entry == 0 || entry == &gIdleThread) {
        OS_RestoreInterrupts(enabled);
        return 0;
    }
    if (entry->mPriority != b) {
        if (prev == 0) {
            gThreadSystem.mList = a->mNext;
        } else {
            prev->mNext = a->mNext;
        }
        a->mPriority = b;
        InsertThreadToList(a);
        RescheduleThread();
    }
    OS_RestoreInterrupts(enabled);
    return 1;
}
