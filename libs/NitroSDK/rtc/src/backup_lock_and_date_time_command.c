#include "backup_lock_and_date_time_command.h"
#include "real_time_clock_requests.h"
#include "card_locks_init_and_backup_identify.h"

void CARD_LockBackup(u16 lockId) {
    LockResource(lockId, 2);
}

void UnlockBackup(u32 lockId) {
    UnlockResource(lockId, 2);
}

BOOL SendReadDateTimeCommand(void) {
    return RtcSendPxiCommand(0x10);
}
