#pragma once

#include "types.h"
#include "code_020c6950.h"

#ifdef __cplusplus
extern "C" {
#endif

void *OS_AllocFromArenaLo(OSArenaId id, u32 size, u32 align);
void OS_SetArenaLo(OSArenaId id, void *newLo);
void OS_SetArenaHi(OSArenaId id, void *newHi);

#ifdef __cplusplus
}
#endif
