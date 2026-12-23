#pragma once

#include "types.h"
#include "code_020c6014.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 TryLockCartridge(u16 lockId);
s32 UnlockCartridge(u16 lockId);
s32 LockCartridge(u16 lockId);

#ifdef __cplusplus
}
#endif
