#include "code_020c929c.h"
#include "sound_command_requests.h"
#include "code_020c931c.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

s32 CountFreeCommand(void) {
    u32 s = OS_DisableInterrupts();
    s32 n = 0;
    SNDCommand *p;

    for (p = sFreeList; p != 0; p = p->mNext) {
        n++;
    }
    OS_RestoreInterrupts(s);
    return n;
}

s32 CountReservedCommand(void) {
    u32 s = OS_DisableInterrupts();
    s32 n = 0;
    SNDCommand *p;

    for (p = sReserveList; p != 0; p = p->mNext) {
        n++;
    }
    OS_RestoreInterrupts(s);
    return n;
}
