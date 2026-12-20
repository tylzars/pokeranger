#include "code_020bf938.h"
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

u32 func_020bf938(NNSSndStrmPlayer *player, void *dest, u32 size, u32 offset) {
    MI_CpuCopy8((u8 *) player->mFile.mUnk_44 + offset, dest, size);
    return size;
}
