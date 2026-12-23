#include "code_020cf55c.h"
#include "code_020cf4f8.h"
#include "code_020cf694.h"

void CARD_LockBackup(u16 lockId) {
    LockResource(lockId, 2);
}

void UnlockBackup(u32 lockId) {
    UnlockResource(lockId, 2);
}

BOOL SendReadDateTimeCommand(void) {
    return RtcSendPxiCommand(0x10);
}
