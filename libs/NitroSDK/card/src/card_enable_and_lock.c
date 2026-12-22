#include "card_enable_and_lock.h"
#include "code_020cf694.h"

s32 LockCard(u16 lockID);
s32 UnlockCard(u16 lockID);

void CARD_LockRom(u16 lockId) {
    LockResource(lockId, 1);
    LockCard(lockId);
}

void CARD_UnlockRom(u16 lockId) {
    UnlockCard(lockId);
    UnlockResource(lockId, 1);
}
