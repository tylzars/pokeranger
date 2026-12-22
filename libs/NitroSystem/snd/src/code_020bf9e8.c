#include "code_020bf9e8.h"
#include "code_020bdd44.h"
#include "code_020bdd8c.h"
#include "code_020bde38.h"
#include "code_020bf934.h"
#include "code_020bf938.h"
#include "code_020bf958.h"
#include "code_020bf95c.h"
#include "code_020bf99c.h"
#include "code_020bf9d8.h"
#include "code_020cbb2c.h"

void SetStrmSourceFuncs(NNSSndStrmPlayer *player, u32 fileId) {
    if (ArcGetFileAddress(fileId) == NULL) {
        player->mOpenFunc = OpenFileStrm;
        player->mCloseFunc = CloseFileStrm;
        player->mReadFunc = ReadFileStrm;
        player->mStopFunc = StopFileStrm;
        return;
    }
    player->mOpenFunc = OpenMemoryStrm;
    player->mCloseFunc = NopCloseMemoryStrm;
    player->mReadFunc = ReadMemoryStrm;
    player->mStopFunc = NopStopMemoryStrm;
}

BOOL OpenFileStrm(NNSSndStrmPlayer *player, u32 fileId) {
    Unk020f5a6cF arcFileId;

    if (ArcReadFile(fileId, player->mHeader, 0x40, 0) != 0x40) {
        return FALSE;
    }
    GetArcFileId(&arcFileId);
    if (OpenFileFast(&player->mFile, arcFileId) == 0) {
        return FALSE;
    }
    player->mFile.mUnk_44 = (FileCommandData *) GetArcFileOffset(fileId);
    return TRUE;
}
