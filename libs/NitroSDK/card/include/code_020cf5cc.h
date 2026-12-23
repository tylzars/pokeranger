#pragma once

#include "types.h"
#include "card_backup_identify_and_requests.h"

typedef enum CARDResult {
    BACKUP_RESULT_SUCCESS = 0
} CARDResult;

#ifdef __cplusplus
extern "C" {
#endif

CARDResult CARD_GetResultCode(void);
u32 IsCardInitialized(void);
u32 WaitCardAsync(void);
void EnableCard(u32 enabled);

#ifdef __cplusplus
}
#endif
