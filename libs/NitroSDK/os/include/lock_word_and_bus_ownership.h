#pragma once

#include "types.h"
#include "registers.h"

typedef struct OSLockWord {
    /* 00 */ u32 mLockFlag;
    /* 04 */ u16 mOwnerID;
    /* 06 */ u16 mExtension;
} OSLockWord;

#define HW_EXCP_VECTOR_MAIN ((u32 *) 0x027ffd9c)
#define STACK_CHECK_BOTTOM 0xfddb597d
#define STACK_CHECK_TOP 0x7bf9dd5b

#ifdef __cplusplus
extern "C" {
#endif

void OSi_WaitByLoop(void);
u16 OS_ReadOwnerOfLockWord(OSLockWord *lockp);
void OSi_FreeCardBus(void);
void OSi_AllocateCardBus(void);
void OSi_FreeCartridgeBus(void);
void OSi_AllocateCartridgeBus(void);
s32 OSi_DoTryLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), BOOL disableFiq);
s32 OSi_DoUnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), BOOL disableFiq);
s32 OSi_DoLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void), BOOL disableFiq);
void OS_InitLock(void);
s32 UnlockCard(u16 lockId);
s32 LockCard(u16 lockId);
s32 TryLockCartridge(u16 lockId);
s32 UnlockCartridge(u16 lockId);
s32 LockCartridge(u16 lockId);
s32 UnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void));
s32 LockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void));

#ifdef __cplusplus
}
#endif
