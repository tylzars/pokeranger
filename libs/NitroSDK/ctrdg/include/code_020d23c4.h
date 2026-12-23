#pragma once

#include "registers.h"
#include "types.h"
#include "lock_word_and_bus_ownership_4.h"
#include "code_020c6950.h"

typedef struct CTRDGLockByProc {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
} CTRDGLockByProc;

#define CARTRIDGE_NO_ID_HALFWORD 0xffff
#define CARTRIDGE_ID_SELECTOR_HEADER_HALFWORD 0x96

#ifdef __cplusplus
extern "C" {
#endif

void CTRDGi_SendtoPxi(u32 data);
void CTRDGi_UnlockByProcessor(u16 lockID, CTRDGLockByProc *info);
void CTRDGi_LockByProcessor(u16 lockID, CTRDGLockByProc *info);
void CTRDGi_RestoreAccessCycle(CTRDGLockByProc *savedCycle);
void CTRDGi_ChangeLatestAccessCycle(CTRDGLockByProc *savedCycle);
s32 CTRDG_IsExisting(void);

#ifdef __cplusplus
}
#endif
