#include "code_020c5e1c.h"
#include "code_020c5f64.h"
#include "code_020c6004.h"

s32 func_020c5e38(u16 a) {
    return func_020c6004(a, &SYSTEM_WORK->mLockCard, OSi_AllocateCardBus);
}

s32 func_020c5e1c(u16 a) {
    return func_020c5f64(a, &SYSTEM_WORK->mLockCard, OSi_FreeCardBus);
}
