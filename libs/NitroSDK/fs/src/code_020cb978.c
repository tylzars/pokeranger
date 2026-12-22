#include "code_020cb978.h"
#include "callees_020ca000.h"

void CancelFile(FSFile *file) {
    u32 a;
    u32 b;

    a = OS_DisableInterrupts();
    b = (file->mStat & 1) != 0;
    if (b != 0) {
        file->mStat |= 2;
        *(u32 *) ((u8 *) file->mArc + 0x10) |= 0x20;
    }
    OS_RestoreInterrupts(a);
}
