#include "code_020c7510.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

s32 func_020c7510(s32 a, u32 *b) {
    OS_RestoreInterrupts(OS_DisableInterrupts());
    return b[-6] - 32;
}
