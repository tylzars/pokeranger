#pragma once

#include "types.h"
#include "sound_archive_load.h"
#include "code_020c6258.h"
#include "code_020c6418.h"
#include "code_020ca33c.h"

#ifdef __cplusplus
extern "C" {
#endif

// Declared here until the code that defines them is added.
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

#ifdef __cplusplus
}
#endif
