#pragma once

#include "registers.h"
#include "types.h"
#include "code_020c6950.h"
#include "lock_word_and_bus_ownership_4.h"

#define SYSTEM_WORK ((OSSystemWork *) HW_MAIN_MEM_SYSTEM)

#define HW_EXCP_VECTOR_MAIN ((u32 *) 0x027ffd9c)
#define STACK_CHECK_BOTTOM 0xfddb597d
#define STACK_CHECK_TOP 0x7bf9dd5b

#ifdef __cplusplus
extern "C" {
#endif

s32 OSi_DoLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), s32 disableFiq);
void OS_InitLock(void);

#ifdef __cplusplus
}
#endif
