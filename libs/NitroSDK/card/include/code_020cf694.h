#pragma once

#include "types.h"
#include "card_backup_identify_and_requests.h"

#ifdef __cplusplus
extern "C" {
#endif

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
