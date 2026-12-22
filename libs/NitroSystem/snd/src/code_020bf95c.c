#include "code_020bf95c.h"
#include "code_020bdd44.h"
#include "code_020cb978.h"

void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

void func_020bf98c(NNSSndStrmPlayer *player) {
    func_020cb978(&player->mFile);
}

BOOL func_020bf95c(NNSSndStrmPlayer *player, u32 a) {
    player->mFile.mUnk_44 = (FileCommandData *) func_020bdd44(a);
    MI_CpuCopy8(player->mFile.mUnk_44, player->mUnk_a4, 0x40);
    return 1;
}
