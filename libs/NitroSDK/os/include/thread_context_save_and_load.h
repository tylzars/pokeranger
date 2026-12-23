#pragma once

#include "types.h"
#include "thread_and_mutex_types.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 OS_SaveContext(OSThread *thread);
void OS_LoadContext(OSThread *thread);

#ifdef __cplusplus
}
#endif
