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

static inline s32 func_020a92d8_inline2(CompressibleFile *compressibleFile) {
    return (compressibleFile->mStat & 0x10) != 0 ? 1 : 0;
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

Unk020f4fbc *gTrialData;

Unk020f4fbc *LoadTrialData(Unk020f4fbc *data) {
    Unk020a92d8 dataFile;
    CompressibleFile file;
    TrialGroupEntry *groupData;
    s32 i;
    s32 j;
    s32 fileSize;
    u8 *fileData;
    gTrialData = data;
    InitAndOpenFile(&file, "trial/trial_csv.dat");
    data->mUnk_08 = AllocBlock(GetTrialFileBytes(&file, 1));
    ReadFileData(&file, data->mUnk_08, 0);
    DC_FlushRange(data->mUnk_08, GetFileDataSize(&file));
    fileSize = GetFileDataSize(&file);
    fileData = (u8 *) data->mUnk_08;
    ClearDataFile(&dataFile);
    LoadDataFileData(&dataFile, fileData, fileSize);
    data->mUnk_0c = dataFile.func_020a92d8_inline4();
    groupData = dataFile.func_020a92d8_inline5();
    data->mUnk_00 = dataFile.func_020a92d8_inline3();
    data->mUnk_04 = dataFile.func_020a92d8_inline6();
    data->mUnk_10 = (TrialSummary *) AllocBlock(data->mUnk_00 << 3);
    for (i = 0; i < data->mUnk_00; i++) {
        TrialCommand *q;
        data->mUnk_10[i].mUnk_00 = 0;
        data->mUnk_10[i].mUnk_02 = 0;
        data->mUnk_10[i].mUnk_04 = 0;
        data->mUnk_10[i].mUnk_06 = 0;
        q = data->mUnk_0c[i].mCommands;
        if (q != NULL) {
            TrialCommand *p = q;
            while (p->mKind != 6) {
                if (p->mKind == 2) {
                    if (p->mVariant == 21) {
                        data->mUnk_10[i].mUnk_02 = p->mArg1;
                    } else if (p->mVariant == 9) {
                        data->mUnk_10[i].mUnk_04 = p->mArg1;
                    } else if (p->mVariant == 10) {
                        data->mUnk_10[i].mUnk_06 = p->mArg1;
                    }
                }
                p++;
            }
            data->mUnk_10[i].mUnk_00 = (p - q + 1) << 4;
        }
    }
    data->mUnk_14 = (TrialGroup *) AllocBlock((data->mUnk_04 - FIRST_SPAWN_GROUP_ID) << 3);
    for (j = 0; groupData->mGroupId != data->mUnk_04; j++) {
        u16 x = 0;
        u16 y = 0;
        data->mUnk_14[j].mEntries = groupData;
        do {
            x += groupData->mWeight;
            groupData++;
            y++;
        } while (groupData->mGroupId == 0);
        data->mUnk_14[j].mTotalWeight = x;
        data->mUnk_14[j].mEntryCount = y;
    }
    if (func_020a92d8_inline2(&file)) {
        FS_CloseFile(&file);
    }
    return data;
}

Unk020f4fbc *ReleaseTrialData(Unk020f4fbc *data) {
    gTrialData = NULL;
    FreeBlock(data->mUnk_14);
    FreeBlock(data->mUnk_10);
    FreeBlock(data->mUnk_08);
    return data;
}
