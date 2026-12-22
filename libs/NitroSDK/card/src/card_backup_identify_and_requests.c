#include "card_backup_identify_and_requests.h"
#include "code_020cf694.h"

u32 CARD_GetBackupTotalSize(void) {
    return gAccessState.mCmd->mTotalSize;
}
