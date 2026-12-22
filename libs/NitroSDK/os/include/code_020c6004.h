#pragma once

#include "types.h"
#include "code_020c6014.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 LockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void));

#ifdef __cplusplus
}
#endif
