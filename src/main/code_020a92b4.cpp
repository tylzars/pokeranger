#include "main/code_020a92b4.h"
#include "main/code_020a604c.h"
#include "main/code_020a6d18.h"
#include "main/code_020a7828.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b44a0.h"
#include "main/code_020148d4.h"
#include "main/code_0201dba4.h"
#include "code_020c7d94.h"
#include "file_archive_access_7.h"

#pragma thumb on

static inline u32 GetTrialFileBytes(CompressibleFile *file, s32 n) {
    return GetFileDataSize(file) * n;
}

static inline BOOL IsTrialFileOpen(CompressibleFile *compressibleFile) {
    return (compressibleFile->mStat & 0x10) != 0 ? TRUE : FALSE;
}

struct Unk020a92d8 : DataFile {
    s32 func_020a92d8_inline3() {
        return *(s32 *) FindDataFileEntry(this, "trial_max");
    }

    TrialTableEntry *func_020a92d8_inline4() {
        return (TrialTableEntry *) FindDataFileEntry(this, "table");
    }

    TrialGroupEntry *func_020a92d8_inline5() {
        return (TrialGroupEntry *) FindDataFileEntry(this, "group");
    }

    s32 func_020a92d8_inline6() {
        return *(s32 *) FindDataFileEntry(this, "trial_group_max");
    }
};

TrialData *gTrialData;

TrialData::TrialData() {
    Unk020a92d8 dataFile;
    CompressibleFile file;
    TrialGroupEntry *groupData;
    s32 i;
    s32 j;
    s32 fileSize;
    const void *fileData;
    gTrialData = this;
    InitAndOpenFile(&file, "trial/trial_csv.dat");
    mFile = AllocBlock(GetTrialFileBytes(&file, 1));
    ReadFileData(&file, mFile, 0);
    DC_FlushRange(mFile, GetFileDataSize(&file));
    fileSize = GetFileDataSize(&file);
    fileData = mFile;
    ClearDataFile(&dataFile);
    LoadDataFileData(&dataFile, fileData, fileSize);
    mTable = dataFile.func_020a92d8_inline4();
    groupData = dataFile.func_020a92d8_inline5();
    mTrialCount = dataFile.func_020a92d8_inline3();
    mGroupIdLimit = dataFile.func_020a92d8_inline6();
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
    for (j = 0; groupData->mGroupId != mGroupIdLimit; j++) {
        u16 x = 0;
        u16 y = 0;
        mGroups[j].mEntries = groupData;
        do {
            x += groupData->mWeight;
            groupData++;
            y++;
        } while (groupData->mGroupId == 0);
        mGroups[j].mTotalWeight = x;
        mGroups[j].mEntryCount = y;
    }
    if (IsTrialFileOpen(&file)) {
        FS_CloseFile(&file);
    }
}

TrialData::~TrialData() {
    gTrialData = NULL;
    FreeBlock(mGroups);
    FreeBlock(mSummaries);
    FreeBlock(mFile);
}
