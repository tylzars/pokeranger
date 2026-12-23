#include "code_020c5e84.h"
#include "code_020c5e54.h"
#include "code_020c5ee4.h"
#include "code_020c5f74.h"
#include "code_020c6014.h"

s32 LockCartridge(u16 lockId) {
    return OSi_DoLockByWord(lockId, &SYSTEM_WORK->mLockCartridge, OSi_AllocateCartridgeBus, 1);
}

s32 UnlockCartridge(u16 lockId) {
    return OSi_DoUnlockByWord(lockId, &SYSTEM_WORK->mLockCartridge, OSi_FreeCartridgeBus, 1);
}

s32 TryLockCartridge(u16 lockId) {
    return OSi_DoTryLockByWord(lockId, &SYSTEM_WORK->mLockCartridge, OSi_AllocateCartridgeBus, 1);
}
