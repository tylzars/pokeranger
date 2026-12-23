#pragma once

#include "types.h"
#include "thread_creation_and_scheduling.h"
#include "file_command_dispatch.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

#ifdef __cplusplus
}
#endif
