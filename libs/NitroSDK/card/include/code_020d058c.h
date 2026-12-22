#pragma once

#include "code_020cff94.h"
#include "card_backup_identify_and_requests.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 ReadFromCache(RomStat *romStat);
u32 RequestCardCommand(CARDiCommon *common, u32 reqType, s32 retryCount);
void TaskThread(void);
void OnFifoRecv(u32 tag, u32 data, u32 err);

#ifdef __cplusplus
}
#endif
