#include "thread_scheduler_2.h"
#include "code_020c6258.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

void OS_WakeupThreadDirect(OSThread *thread) {
    u32 b = OS_DisableInterrupts();

    thread->mState = 1;
    func_020c6258();
    OS_RestoreInterrupts(b);
}
