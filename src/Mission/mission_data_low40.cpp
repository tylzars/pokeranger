#include "Mission/mission_data_and_triggers.h"
#include "Math/vector_arithmetic.h"
#include "fixed_vector_operations.h"
#include "Mission/mission_file_load.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "types.h"
#include "Menu/menu_screens.h"
#include "Script/script_commands.h"
#include "Math/vector_length_xz.h"
#include "Memory/new_and_delete.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_relocate.h"
#include "File/data_file_load.h"
#include "File/compressible_file.h"
#include "Runtime/string_compare_n_and_find_char.h"
#include "Runtime/string_copy.h"
#include "file_open_read_and_seek.h"
#include "Character/spawns_from_character.h"
#include "Map/map.h"
#include "Mission/mission_load_and_play_stats.h"
#include "Player/player.h"
#include "Mission/mission_state.h"
#include "Player/player_states_and_movement.h"
#include "Mode/game.h"
#include "Character/character_talk.h"
#include "Map/map_data.h"
#include "Collision/map_collision.h"
#include "Mode/mode_mgr_classes.h"

MissionData *gMissionData;

void ClearMissionVariables(MissionData *missionData) {
    s32 i;
    for (i = 0; i < 32; i++) {
        missionData->mVariables[i] = 0;
    }
    for (i = 0; i < 32; i++) {
        missionData->mPlayerVariables[0][i] = 0;
    }
}

void CopyMissionVariablesFromSaveData(MissionData *missionData, SaveData *save) {
    s32 i;
    for (i = 0; i < 32; i++) {
        missionData->mVariables[i] = save->mMissionState.mVariables[i];
    }
    for (i = 0; i < 32; i++) {
        missionData->mPlayerVariables[0][i] = save->mMissionState.mPlayerVariables[i];
    }
}

// Starts with no mission loaded and reads the table of scenarios from its file.
MissionData::MissionData() {
    CompressibleFile file;
    DataFile dataFile;
    u32 size;
    u8 *bytes;
    u32 *maximum;

    mMissionId = -1;
    mMissionFile = NULL;
    mConvertedNpcList = NULL;
    mScenarioFile = NULL;
    mScenarioList = NULL;
    mMissionMax = 0x41;
    mScriptData = NULL;
    mParamData = NULL;
    mMessages = NULL;
    mScriptDataSize = 0;
    mParamDataSize = 0;
    mUnk_160 = 0;
    gMissionData = this;
    InitFile(&file);
    if (OpenCompressibleFile(&file, "scenario/scenario_csv.dat") != FALSE) {
        mScenarioFile = (u8 *) AllocBlock(GetFileTotalSize(&file, 1));
        ReadFileData(&file, mScenarioFile, 0);
        DC_FlushRange(mScenarioFile, GetFileDataSize(&file));
        size = GetFileDataSize(&file);
        bytes = mScenarioFile;
        ClearDataFile(&dataFile);
        LoadDataFileData(&dataFile, bytes, size);
        mScenarioList = (ScenarioListEntry *) FindDataFileEntry(&dataFile, "scenariolist");
        maximum = (u32 *) FindDataFileEntry(&dataFile, "max");
        if (maximum != NULL) {
            mMissionMax = *maximum - 0x1000;
        }
    }
    UnloadMissionFile(this);
    ClearMissionVariables(this);
    if (IsFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

MissionData::~MissionData() {
    if (mMissionFile != NULL) {
        FreeBlock(mMissionFile);
    }
    if (mConvertedNpcList != NULL) {
        FreeBlock(mConvertedNpcList);
    }
    if (mScenarioFile != NULL) {
        FreeBlock(mScenarioFile);
    }
    gMissionData = NULL;
}

void UnloadMissionFile(MissionData *missionData) {
    if (missionData->mMissionFile != NULL) {
        FreeBlock(missionData->mMissionFile);
        missionData->mMissionFile = NULL;
        if (missionData->mConvertedNpcList != NULL) {
            FreeBlock(missionData->mConvertedNpcList);
            missionData->mConvertedNpcList = NULL;
        }
    }
    missionData->mMissionId = -1;
    missionData->mLoadedData = NULL;
}

void DeleteDeliveryMission(MissionData *missionData) {
    char name[48];
    char *slash;

    if (missionData->mMissionId >= DELIVERY_MISSION_FIRST_ID && missionData->mMissionId <= DELIVERY_MISSION_LAST_ID) {
        slash = strchr(missionData->mFilePath, 0x2f);
        strcpy(name, slash != NULL ? slash + 1 : missionData->mFilePath);
        EraseSaveFile(gSaveFileMgr, name);
        gGameData->ClearDeliveryMission(missionData->mMissionId);
        SetDeliveryMissionNew(gGameData, missionData->mMissionId, FALSE);
    }
}
