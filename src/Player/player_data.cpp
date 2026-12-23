#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Mode/mode_mgr_classes.h"
#include "Menu/menu_screens.h"
#include "File/compressible_file_open.h"
#include "File/file_init_and_open.h"
#include "Memory/new_and_block_alloc.h"
#include "Memory/new_and_delete.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "Runtime/string_compare_n_and_find_char.h"
#include "Runtime/string_copy.h"
#include "Runtime/memory_clear.h"
#include "Runtime/array_cleanup.h"
#include "Runtime/array_construct.h"
#include "Map/map_bg.h"
#include "Memory/heap_exp_and_heap_mgr.h"
#include "Player/player_states_and_movement.h"
#include "Player/player_movement.h"
#include "types.h"
#include "Mission/mission_load_and_play_stats.h"
#include "Save/play_stats_add.h"
#include "Save/play_stats_get.h"
#include "real_time_clock_requests.h"
#include "Math/vector_resize.h"
#include "Character/control_set_wait_all_and_moves.h"
#include "Math/vector_length_xz.h"
#include "Math/vector_arithmetic.h"
#include "processor_copy_and_fill_loops.h"
#include "file_open_read_and_seek.h"
#include "Character/control_remove.h"
#include "Mission/mission_data_and_triggers.h"
#include "Map/map.h"
#include "Yakumono/yakumono_state_update.h"
#include "Message/message_text_mgr.h"
#include "Script/script_threads.h"
#include "Script/script_commands.h"
#include "Player/player.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "File/compressible_file.h"

PlayerData *gPlayerData;

#pragma thumb on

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

#pragma thumb off
