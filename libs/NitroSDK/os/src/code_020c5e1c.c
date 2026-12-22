#include "code_020c5e1c.h"
#include "code_020c5f64.h"
#include "code_020c6004.h"

s32 LockCard(u16 a) {
    return LockByWord(a, &SYSTEM_WORK->mLockCard, OSi_AllocateCardBus);
}

s32 UnlockCard(u16 a) {
    return UnlockByWord(a, &SYSTEM_WORK->mLockCard, OSi_FreeCardBus);
}
