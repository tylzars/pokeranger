#include "code_020c7510.h"
#include "callees_020ca000.h"

s32 GetAllocSize(s32 a, u32 *b) {
    OS_RestoreInterrupts(OS_DisableInterrupts());
    return b[-6] - 32;
}
