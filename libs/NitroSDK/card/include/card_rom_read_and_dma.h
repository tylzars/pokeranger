#pragma once

#include "types.h"
#include "card_backup_requests_and_access_init.h"
#include "registers.h"

#ifdef __cplusplus
extern "C" {
#endif

void ReadRom(u32 dma, u32 src, u8 *dst, u32 len, void (*callback)(void *dma), void *callbackArg, s32 isAsync);
void ReadRomSyncCore(void *taskCommon);
void ReadCard(RomStat *romStat);
u32 TryReadCardDma(RomStat *romStat);
void OnReadCard(void);
void SetCardDma(void);
void CARDi_SetRomOp(u32 cmd1, u32 cmd2);

#ifdef __cplusplus
}
#endif
