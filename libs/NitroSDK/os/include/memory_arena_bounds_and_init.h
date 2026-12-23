#pragma once

#include "types.h"
#include "console_type_detection.h"

#ifdef __cplusplus
extern "C" {
#endif

void *OS_AllocFromArenaLo(OSArenaId id, u32 size, u32 align);
void OS_SetArenaLo(OSArenaId id, void *newLo);
void OS_SetArenaHi(OSArenaId id, void *newHi);
void *GetInitArenaHi(s32 arenaId);
void *GetInitArenaLo(u32 arenaId);
void *OS_GetArenaLo(OSArenaId id);
void *OS_GetArenaHi(OSArenaId id);
void OS_InitArenaEx(void);
void OS_InitArena(void);

#ifdef __cplusplus
}
#endif

extern u32 OSi_Initialized;
extern u32 OSi_MainExArenaEnabled;
