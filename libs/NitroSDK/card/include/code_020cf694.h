#pragma once

#include "types.h"
#include "card_backup_identify_and_requests.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 IsEnabled(void);
void InitCommon(void);
void UnlockResource(u32 a, u32 b);
void LockResource(u32 a, u32 b);
void StartCardTask(void (*a)(void *a));
void IdentifyBackupCore(s32 a);
void WaitBackupAsync(void);
u32 IdentifyBackup(u32 a);
u32 GetBackupPageSize(void *a);

#ifdef __cplusplus
}
#endif

extern s32 gCardEnabled;
extern s32 gCardThreadStack;
extern CARDiCommon gAccessState;
extern u64 data_020f8c80[0x80];
