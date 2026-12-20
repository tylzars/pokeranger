#pragma once

#include "types.h"
#include "sound_archive_load.h"
#include "code_020c63a4.h"
#include "code_020c6418.h"

#ifdef __cplusplus
extern "C" {
#endif

// Declared here until the code that defines them is added.
s32 func_020ca33c(FSFile *file, u32 command);
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

#ifdef __cplusplus
}
#endif
