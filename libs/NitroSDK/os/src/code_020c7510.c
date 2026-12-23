#include "code_020c7510.h"
#include "callees_020ca000.h"

s32 GetAllocSize(s32 arenaId, u32 *ptr) {
    OS_RestoreInterrupts(OS_DisableInterrupts());
    return ptr[-6] - 32;
}
