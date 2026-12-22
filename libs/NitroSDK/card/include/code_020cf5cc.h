#pragma once

#include "types.h"
#include "card_backup_identify_and_requests.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 CARD_GetResultCode(void);
u32 IsCardInitialized(void);
u32 WaitCardAsync(void);
void EnableCard(u32 a);

#ifdef __cplusplus
}
#endif
