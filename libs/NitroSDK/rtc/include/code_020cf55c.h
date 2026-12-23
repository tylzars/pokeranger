#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

BOOL SendReadDateTimeCommand(void);
void UnlockBackup(u32 lockId);
void CARD_LockBackup(u16 lockId);

#ifdef __cplusplus
}
#endif
