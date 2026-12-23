#include "Player/player_data.h"
#include "File/compressible_file.h"
#include "File/data_file_load.h"

PlayerData *gPlayerData;

PlayerData::PlayerData() {
    CompressibleFile playerFile;
    DataFile playerArchive;
    CompressibleFile myCharFile;
    DataFile myCharArchive;
    gPlayerData = this;
    InitAndOpenFile(&playerFile, "player/player_csv");
    mPlayerFile = AllocBlock(GetFileTotalSize(&playerFile, 1));
    ReadFileData(&playerFile, mPlayerFile, 0);
    DC_FlushRange(mPlayerFile, GetFileDataSize(&playerFile));
    {
        u32 size = GetFileDataSize(&playerFile);
        void *bytes = mPlayerFile;
        ClearDataFile(&playerArchive);
        LoadDataFileData(&playerArchive, bytes, size);
    }
    mCharacterTable = (CharacterTableRow *) FindDataFileEntry(&playerArchive, "character");
    if (IsFileOpen(&playerFile)) {
        FS_CloseFile(&playerFile);
    }
    InitAndOpenFile(&myCharFile, "player/mychar_csv");
    mMyCharFile = AllocBlock(GetFileTotalSize(&myCharFile, 1));
    ReadFileData(&myCharFile, mMyCharFile, 0);
    DC_FlushRange(mMyCharFile, GetFileDataSize(&myCharFile));
    {
        u32 size = GetFileDataSize(&myCharFile);
        void *bytes = mMyCharFile;
        ClearDataFile(&myCharArchive);
        LoadDataFileData(&myCharArchive, bytes, size);
    }
    mPlayerParams = (PlayerParams *) FindDataFileEntry(&myCharArchive, "playerparam");
    if (IsFileOpen(&myCharFile)) {
        FS_CloseFile(&myCharFile);
    }
}

PlayerData::~PlayerData() {
    FreeBlock(mPlayerFile);
    FreeBlock(mMyCharFile);
    gPlayerData = NULL;
}
