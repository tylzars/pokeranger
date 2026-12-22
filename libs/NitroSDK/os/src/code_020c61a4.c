#include "code_020c61a4.h"
#include "code_020c6258.h"
#include "code_020c677c.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

s32 SetThreadPriority(OSThread *a, u32 b) {
    OSThread *p = gThreadSystem.mList;
    OSThread *q = 0;
    u32 s = OS_DisableInterrupts();

    while (p != 0 && p != a) {
        q = p;
        p = p->mNext;
    }
    if (p == 0 || p == &gIdleThread) {
        OS_RestoreInterrupts(s);
        return 0;
    }
    if (p->mPriority != b) {
        if (q == 0) {
            gThreadSystem.mList = a->mNext;
        } else {
            q->mNext = a->mNext;
        }
        a->mPriority = b;
        InsertThreadToList(a);
        RescheduleThread();
    }
    OS_RestoreInterrupts(s);
    return 1;
}
