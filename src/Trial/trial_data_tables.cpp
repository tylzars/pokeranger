#include "Trial/trial_data_tables.h"
#include "Trial/trial.h"
#include "Trial/trial_start_spawns_conditions.h"
#include "Trial/trial_map_setup.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "File/file_init_and_open.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "File/compressible_file.h"
#include "Save/game_data.h"
#include "Mode/mode_mgr_classes.h"
#include "tick_counter_and_alarm_init.h"
#include "file_open_read_and_seek.h"

#pragma thumb on

struct TrialDataFile : DataFile {
    s32 GetTrialCount() {
        return *(s32 *) FindDataFileEntry(this, "trial_max");
    }

    TrialTableEntry *GetTrialTable() {
        return (TrialTableEntry *) FindDataFileEntry(this, "table");
    }

    TrialGroupEntry *GetTrialGroupEntries() {
        return (TrialGroupEntry *) FindDataFileEntry(this, "group");
    }

    s32 GetTrialGroupIdLimit() {
        return *(s32 *) FindDataFileEntry(this, "trial_group_max");
    }
};

TrialData *gTrialData;

// Loads the trial tables and sums up each trial and each spawn group.
TrialData::TrialData() {
    TrialDataFile dataFile;
    CompressibleFile file;
    TrialGroupEntry *groupData;
    s32 i;
    s32 j;
    s32 fileSize;
    const void *fileData;
    gTrialData = this;
    InitAndOpenFile(&file, "trial/trial_csv.dat");
    mFile = AllocBlock(GetFileTotalSize(&file, 1));
    ReadFileData(&file, mFile, 0);
    DC_FlushRange(mFile, GetFileDataSize(&file));
    fileSize = GetFileDataSize(&file);
    fileData = mFile;
    ClearDataFile(&dataFile);
    LoadDataFileData(&dataFile, fileData, fileSize);
    mTable = dataFile.GetTrialTable();
    groupData = dataFile.GetTrialGroupEntries();
    mTrialCount = dataFile.GetTrialCount();
    mGroupIdLimit = dataFile.GetTrialGroupIdLimit();
    mSummaries = (TrialSummary *) AllocBlock(mTrialCount << 3);
    for (i = 0; i < mTrialCount; i++) {
        TrialCommand *commands;
        mSummaries[i].mCommandsSize = 0;
        mSummaries[i].mUnk_02 = 0;
        mSummaries[i].mUnk_04 = 0;
        mSummaries[i].mUnk_06 = 0;
        commands = mTable[i].mCommands;
        if (commands != NULL) {
            TrialCommand *command = commands;
            while (command->mKind != 6) {
                if (command->mKind == 2) {
                    if (command->mVariant == 21) {
                        mSummaries[i].mUnk_02 = command->mArg1;
                    } else if (command->mVariant == 9) {
                        mSummaries[i].mUnk_04 = command->mArg1;
                    } else if (command->mVariant == 10) {
                        mSummaries[i].mUnk_06 = command->mArg1;
                    }
                }
                command++;
            }
            mSummaries[i].mCommandsSize = (command - commands + 1) << 4;
        }
    }
    mGroups = (TrialGroup *) AllocBlock((mGroupIdLimit - FIRST_SPAWN_GROUP_ID) << 3);
    // A group's entries run on until the next one that carries a group id.
    for (j = 0; groupData->mGroupId != mGroupIdLimit; j++) {
        u16 totalWeight = 0;
        u16 entryCount = 0;
        mGroups[j].mEntries = groupData;
        do {
            totalWeight += groupData->mWeight;
            groupData++;
            entryCount++;
        } while (groupData->mGroupId == 0);
        mGroups[j].mTotalWeight = totalWeight;
        mGroups[j].mEntryCount = entryCount;
    }
    if (IsFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

TrialData::~TrialData() {
    gTrialData = NULL;
    FreeBlock(mGroups);
    FreeBlock(mSummaries);
    FreeBlock(mFile);
}
