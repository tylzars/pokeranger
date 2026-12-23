#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Mode/mode_mgr.h"
#include "Menu/menu_screens.h"
#include "File/compressible_file.h"
#include "Memory/new_and_delete.h"
#include "File/data_file_entries.h"
#include "File/data_file_load.h"
#include "Runtime/string_functions.h"
#include "Runtime/memory_clear.h"
#include "Runtime/array_runtime.h"
#include "Map/map_bg.h"
#include "Player/player_motions.h"
#include "Player/player.h"
#include "types.h"
#include "Mission/mission_data.h"
#include "Save/play_stats.h"
#include "real_time_clock_requests.h"
#include "Math/vector_math.h"
#include "Character/character_mgr.h"
#include "processor_copy_and_fill_loops.h"
#include "file_open_read_and_seek.h"
#include "Mission/mission_triggers.h"
#include "Map/map.h"
#include "Yakumono/yakumono.h"
#include "Message/message_text_mgr.h"
#include "Script/script_threads.h"
#include "Script/script_commands.h"
#include "Save/save_file_mgr.h"
#include "Weather/map_weather_set.h"
#include "Player/player_pad.h"
#include "Input/input_mgr.h"
#include "Graphics/screen_point.h"
#include "Character/character.h"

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
