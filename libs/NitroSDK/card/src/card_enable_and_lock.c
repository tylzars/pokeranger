#include "card_enable_and_lock.h"
#include "code_020cf694.h"
#include "code_020c5e1c.h"

void CARD_LockRom(u16 lockId) {
    LockResource(lockId, 1);
    LockCard(lockId);
}

void CARD_UnlockRom(u16 lockId) {
    UnlockCard(lockId);
    UnlockResource(lockId, 1);
}
