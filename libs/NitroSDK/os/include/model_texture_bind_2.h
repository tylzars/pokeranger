#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void OSi_UnlockVram(u16 bank, u16 lockId);
void OSi_InitVramExclusive(void);

#ifdef __cplusplus
}
#endif
