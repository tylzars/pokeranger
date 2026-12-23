#pragma once

#include "types.h"
#include "card_backup_requests_and_access_init.h"

typedef enum CARDResult {
    BACKUP_RESULT_SUCCESS = 0
} CARDResult;

#ifdef __cplusplus
extern "C" {
#endif

void CARD_UnlockRom(u16 lockId);
void CARD_LockRom(u16 lockId);
CARDResult CARD_GetResultCode(void);
u32 IsCardInitialized(void);
u32 WaitCardAsync(void);
void EnableCard(u32 enabled);
void CARD_CheckEnabled(void);
u32 IsEnabled(void);
void InitCommon(void);
void UnlockResource(u32 lockId, u32 target);
void LockResource(u32 lockId, u32 target);
void StartCardTask(void (*taskFunc)(void *arg));
void IdentifyBackupCore(s32 type);
void WaitBackupAsync(void);
u32 IdentifyBackup(u32 type);
u32 GetBackupPageSize(void *backup);

#ifdef __cplusplus
}
#endif

extern s32 gCardEnabled;
extern s32 gCardRomBase;
extern CARDiCommon gAccessState;
extern u64 gCardThreadStack[0x80];
