#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_0201dba4.h"
#include "main/code_0206fd84.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020d579c.h"
#include "main/code_020d59ac.h"
#include "main/code_020d93b4.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_02053f70.h"
#include "main/code_02000dd8.h"
#include "main/code_02007bc4.h"
#include "main/code_02008c90.h"
#include "types.h"
#include "main/code_0201a654.h"
#include "main/code_0201a3d8.h"
#include "main/code_0201a5c8.h"
#include "code_020cf3b4.h"
#include "main/code_020b12fc.h"
#include "main/code_020029a8.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "cpu_copy_fill_2.h"
#include "file_archive_access_7.h"
#include "main/code_02002e6c.h"
#include "main/code_0201b854.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_02097f4c.h"
#include "main/code_0209b0fc.h"
#include "main/code_0209b2f0.h"
#include "main/code_0200f410.h"
#include "main/code_02001afc.h"
#include "main/code_020b44a0.h"

PlayerData *gPlayerData;

#pragma thumb on

static inline u32 GetGameDataFileBytes(CompressibleFile *file, s32 count) {
    return GetFileDataSize(file) * count;
}

static inline BOOL IsGameDataFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? 1 : 0;
}

PlayerData *LoadPlayerData(PlayerData *data) {
    CompressibleFile playerFile;
    DataFile playerArchive;
    CompressibleFile myCharFile;
    DataFile myCharArchive;
    gPlayerData = data;
    InitAndOpenFile(&playerFile, "player/player_csv");
    data->mPlayerFile = AllocBlock(GetGameDataFileBytes(&playerFile, 1));
    ReadFileData(&playerFile, data->mPlayerFile, 0);
    DC_FlushRange(data->mPlayerFile, GetFileDataSize(&playerFile));
    {
        u32 size = GetFileDataSize(&playerFile);
        void *bytes = data->mPlayerFile;
        ClearDataFile(&playerArchive);
        LoadDataFileData(&playerArchive, bytes, size);
    }
    data->mCharacterTable = (CharacterTableRow *) FindDataFileEntry(&playerArchive, "character");
    if (IsGameDataFileOpen(&playerFile)) {
        FS_CloseFile(&playerFile);
    }
    InitAndOpenFile(&myCharFile, "player/mychar_csv");
    data->mMyCharFile = AllocBlock(GetGameDataFileBytes(&myCharFile, 1));
    ReadFileData(&myCharFile, data->mMyCharFile, 0);
    DC_FlushRange(data->mMyCharFile, GetFileDataSize(&myCharFile));
    {
        u32 size = GetFileDataSize(&myCharFile);
        void *bytes = data->mMyCharFile;
        ClearDataFile(&myCharArchive);
        LoadDataFileData(&myCharArchive, bytes, size);
    }
    data->mPlayerParams = (PlayerParams *) FindDataFileEntry(&myCharArchive, "playerparam");
    if (IsGameDataFileOpen(&myCharFile)) {
        FS_CloseFile(&myCharFile);
    }
    return data;
}

#pragma thumb off
