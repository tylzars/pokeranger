#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
u32 OS_DisableInterrupts_IrqAndFiq(void);
u32 OS_RestoreInterrupts_IrqAndFiq(u32 a);
u32 OS_GetProcMode(void);
void OS_Halt(void);
void OS_SpinWait(u32 a);

#ifdef __cplusplus
}
#endif
