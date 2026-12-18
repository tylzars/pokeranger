#include "code_020c5f64.h"
#include "code_020c5f74.h"

s32 func_020c5f64(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void)) {
    return OSi_DoUnlockByWord(lockID, lockp, ctrlFuncp, 0);
}
