#include "thread_scheduler_2.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void func_020c6258(void);

void OS_WakeupThreadDirect(OSThread *thread) {
    u32 b = OS_DisableInterrupts();

    thread->mState = 1;
    func_020c6258();
    OS_RestoreInterrupts(b);
}
