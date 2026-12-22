#include "code_020bf95c.h"
#include "code_020bdd44.h"
#include "code_020cb978.h"

void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

void StopFileStrm(NNSSndStrmPlayer *player) {
    CancelFile(&player->mFile);
}

BOOL OpenMemoryStrm(NNSSndStrmPlayer *player, u32 fileId) {
    player->mFile.mUnk_44 = (FileCommandData *) ArcGetFileAddress(fileId);
    MI_CpuCopy8(player->mFile.mUnk_44, player->mHeader, 0x40);
    return TRUE;
}
