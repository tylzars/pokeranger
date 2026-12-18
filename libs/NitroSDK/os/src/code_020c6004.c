#include "code_020c6004.h"
#include "code_020c6014.h"

s32 func_020c6004(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp)(void)) {
    return OSi_DoLockByWord(lockID, lockp, ctrlFuncp, 0);
}
