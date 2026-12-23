#pragma once

#include "types.h"
#include "registers.h"
#include "lock_word_and_bus_ownership.h"
#include "console_type_detection.h"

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
s32 AccessCartridge(u32 address, u32 value, void *dst, u32 mode);
s32 ReadCartridge32(u32 address, void *dst);
s32 CopyCartridge(u32 dmaNo, void *src, void *dst, u32 size, u32 mode);
s32 CopyCartridge16(u32 src, void *dst, u32 size);
u16 ReadAgbMakerCode(void);
u16 GetAgbMakerCode(void);
u32 ReadAgbIdWord(void);
u32 GetAgbIdWord(void);
BOOL CTRDGi_IsAgbCartridgeAtInit(void);
s32 IsAgbCartridgeExisting(void);

#ifdef __cplusplus
}
#endif
