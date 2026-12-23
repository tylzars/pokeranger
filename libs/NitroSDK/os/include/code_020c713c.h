#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void *GetInitArenaHi(s32 arenaId);
void *GetInitArenaLo(u32 arenaId);

#ifdef __cplusplus
}
#endif
