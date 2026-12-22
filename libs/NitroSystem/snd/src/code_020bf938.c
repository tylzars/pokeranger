#include "code_020bf938.h"
void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

u32 ReadMemoryStrm(NNSSndStrmPlayer *player, void *dest, u32 size, u32 position) {
    MI_CpuCopy8((u8 *) player->mFile.mUnk_44 + position, dest, size);
    return size;
}
