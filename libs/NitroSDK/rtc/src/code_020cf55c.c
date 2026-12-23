#include "code_020cf55c.h"
#include "clock_chip_access_2.h"
#include "card_enable_and_lock.h"

void CARD_LockBackup(u16 lockId) {
    LockResource(lockId, 2);
}

void UnlockBackup(u32 lockId) {
    UnlockResource(lockId, 2);
}

BOOL SendReadDateTimeCommand(void) {
    return RtcSendPxiCommand(0x10);
}
