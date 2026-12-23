#pragma once

#include "types.h"
#include "code_020c6258.h"

#ifdef __cplusplus
extern "C" {
#endif

void RemoveThreadFromList(OSThread *thread);
void InsertThreadToList(OSThread *thread);
s32 FindFreeThreadId(void);

#ifdef __cplusplus
}
#endif
