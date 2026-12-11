#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void CARD_UnlockRom(u16 lockId);
void CARD_LockRom(u16 lockId);

#ifdef __cplusplus
}
#endif
