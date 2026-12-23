#include "code_020c5e1c.h"
#include "code_020c5f64.h"
#include "code_020c6004.h"

s32 LockCard(u16 lockId) {
    return LockByWord(lockId, &SYSTEM_WORK->mLockCard, OSi_AllocateCardBus);
}

s32 UnlockCard(u16 lockId) {
    return UnlockByWord(lockId, &SYSTEM_WORK->mLockCard, OSi_FreeCardBus);
}
