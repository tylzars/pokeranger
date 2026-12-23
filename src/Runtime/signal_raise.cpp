#include "Runtime/signal_raise.h"
#include "sound_archive_load.h"
#include "code_020c615c.h"
#include "code_020c6258.h"
#include "code_020d2b04.h"

#pragma thumb off
#pragma optimize_for_size off

static SignalHandler gSignalHandlers[SIGNAL_MAX];

s32 raise(s32 signalNo) {
    SignalHandler handler;

    if (signalNo < 1 || signalNo > SIGNAL_MAX) {
        return -1;
    }
    if (TryLockMutex(gSignalMutex) == 0) {
        gLockOwnerThreadIds[7] = gThreadSystem.mUnk_04B->mId;
        gLockHoldCounts[7] = 1;
    } else if (gLockOwnerThreadIds[7] == gThreadSystem.mUnk_04B->mId) {
        gLockHoldCounts[7]++;
    } else {
        LockMutex(gSignalMutex);
        gLockOwnerThreadIds[7] = gThreadSystem.mUnk_04B->mId;
        gLockHoldCounts[7] = 1;
    }
    handler = gSignalHandlers[signalNo - 1];
    if (handler != SIGNAL_HANDLER_IGNORE) {
        gSignalHandlers[signalNo - 1] = NULL;
    }
    if (--gLockHoldCounts[7] == 0) {
        UnlockMutex(gSignalMutex);
    }
    if (handler == SIGNAL_HANDLER_IGNORE || (handler == NULL && signalNo == SIGNAL_ABORT)) {
        return 0;
    }
    if (handler == NULL) {
        exit(0);
    }
    handler(signalNo);
    return 0;
}
