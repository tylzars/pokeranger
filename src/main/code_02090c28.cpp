#include "main/code_02090c28.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0206fd84.h"
#include "main/code_020b44a0.h"

YakumonoCsv *gYakumonoCsv;

#pragma thumb on

static inline s32 IsYakumonoFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? 1 : 0;
}

// yakumono: the objects placed on a map; their tables come from one csv file
YakumonoCsv *LoadYakumonoCsv(YakumonoCsv *tables) {
    CompressibleFile file;
    DataFile dataFile;
    u32 size;
    void *data;
    DataFileEntry *kindMax;
    tables->mKindMax = 0xa1;
    gYakumonoCsv = tables;
    InitAndOpenFile(&file, "yakumono/yakumono_csv");
    tables->mFile = func_020b20e8(GetFileDataSize(&file) * (tables != 0 ? 1 : 1));
    ReadFileData(&file, tables->mFile, 0);
    DC_FlushRange(tables->mFile, GetFileDataSize(&file));
    size = GetFileDataSize(&file);
    data = tables->mFile;
    ClearDataFile(&dataFile);
    LoadDataFileData(&dataFile, data, size);
    kindMax = (DataFileEntry *) FindDataFileEntry(&dataFile, "kind_max");
    if (kindMax != NULL) {
        tables->mKindMax = kindMax->mOffset;
    }
    tables->mYakumono = (Unk020f4734B *) FindDataFileEntry(&dataFile, "yakumono");
    tables->mYakumonoList = (Unk02092d04N *) FindDataFileEntry(&dataFile, "yakumonolist");
    tables->mAnimList = (YakumonoAnim *) FindDataFileEntry(&dataFile, "animlist");
    if (IsYakumonoFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
    return tables;
}

YakumonoCsv *ReleaseYakumonoCsv(YakumonoCsv *tables) {
    gYakumonoCsv = NULL;
    func_020b20b0(tables->mFile);
    tables->mYakumonoList = NULL;
    return tables;
}
