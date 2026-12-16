#include "code_020cb978.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

void func_020cb978(FSFile *file) {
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
