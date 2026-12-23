#include "code_020bf99c.h"
#include "code_020cb8fc.h"
#include "code_020cb968.h"

u32 ReadFileStrm(NNSSndStrmPlayer *player, void *dest, u32 size, u32 position) {
    SeekFile(&player->mFile, player->mUnk_a0 + position, 0);
    return ReadFile(&player->mFile, dest, size);
}
