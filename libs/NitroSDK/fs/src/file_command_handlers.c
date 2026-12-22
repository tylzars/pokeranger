#include "file_command_handlers.h"
#include "code_020c6258.h"
#include "callees_020ca000.h"

void FSi_ReleaseCommand(FSFile *file, s32 result) {
    u32 enabled;
    FSFile *prev;
    FSFile *next;

    enabled = OS_DisableInterrupts();
    prev = file->mLink.mPrev;
    next = file->mLink.mNext;
    if (prev != 0) {
        prev->mLink.mNext = next;
    }
    if (next != 0) {
        next->mLink.mPrev = prev;
    }
    file->mLink.mPrev = 0;
    file->mLink.mNext = file->mLink.mPrev;
    file->mStat &= ~FILE_STATUS_BIT_COMMAND_MASK;
    file->mError = result;
    WakeupThread((u16 *) &file->mQueue);
    OS_RestoreInterrupts(enabled);
}
