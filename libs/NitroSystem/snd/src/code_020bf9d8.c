#include "code_020bf9d8.h"

u32 CloseFileStrm(NNSSndStrmPlayer *player) {
    return FS_CloseFile(&player->mFile);
}
