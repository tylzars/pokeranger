#pragma once

#include "registers.h"
#include "types.h"

typedef struct OSLockWord {
    /* 00 */ u32 mLockFlag;
    /* 04 */ u16 mOwnerID;
    /* 06 */ u16 mExtension;
} OSLockWord;

#ifdef __cplusplus
extern "C" {
#endif

u16 OS_ReadOwnerOfLockWord(OSLockWord *lockp);
void OSi_FreeCardBus(void);
void OSi_AllocateCardBus(void);

#ifdef __cplusplus
}
#endif
