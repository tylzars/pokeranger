#include "card_backup_identify_and_requests.h"

extern CARDiCommon gAccessState;

u32 CARD_GetBackupTotalSize(void) {
    return gAccessState.mCmd->mUnk_18;
}
