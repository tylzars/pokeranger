#pragma once

#include "registers.h"
#include "types.h"
#include "code_020c6950.h"
#include "lock_word_and_bus_ownership_4.h"

#define SYSTEM_WORK ((OSSystemWork *) HW_MAIN_MEM_SYSTEM)

#ifdef __cplusplus
extern "C" {
#endif

s32 OSi_DoLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), s32 disableFiq);
void OS_InitLock(void);

#ifdef __cplusplus
}
#endif
