#include "code_020cb978.h"
#include "callees_020ca000.h"

void CancelFile(FSFile *file) {
    u32 enabled;
    u32 isBusy;

    enabled = OS_DisableInterrupts();
    isBusy = (file->mStat & 1) != 0;
    if (isBusy != 0) {
        file->mStat |= 2;
        *(u32 *) ((u8 *) file->mArc + 0x10) |= 0x20;
    }
    OS_RestoreInterrupts(enabled);
}
