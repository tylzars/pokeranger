#pragma once

#include "types.h"
#include "code_020c6950.h"

#ifdef __cplusplus
extern "C" {
#endif

void *OS_GetArenaLo(OSArenaId id);
void *OS_GetArenaHi(OSArenaId id);
void OS_InitArenaEx(void);
void OS_InitArena(void);

#ifdef __cplusplus
}
#endif

extern u32 OSi_Initialized;
extern u32 OSi_MainExArenaEnabled;
