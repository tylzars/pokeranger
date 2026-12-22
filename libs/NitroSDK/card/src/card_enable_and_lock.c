#include "card_enable_and_lock.h"
#include "code_020cf694.h"

s32 func_020c5e38(u16 lockID);
s32 func_020c5e1c(u16 lockID);

void CARD_LockRom(u16 lockId) {
    func_020cf840(lockId, 1);
    func_020c5e38(lockId);
}

void CARD_UnlockRom(u16 lockId) {
    func_020c5e1c(lockId);
    func_020cf79c(lockId, 1);
}
