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

static inline BOOL IsYakumonoFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetYakumonoFileSize(CompressibleFile *file, s32 count) {
    return GetFileDataSize(file) * count;
}

// yakumono: the objects placed on a map; their tables come from one csv file
YakumonoCsv::YakumonoCsv() {
    CompressibleFile file;
    DataFile dataFile;
    u32 size;
    void *data;
    DataFileEntry *kindMax;
    mKindMax = 0xa1;
    gYakumonoCsv = this;
    InitAndOpenFile(&file, "yakumono/yakumono_csv");
    mFile = AllocBlock(GetYakumonoFileSize(&file, 1));
    ReadFileData(&file, mFile, 0);
    DC_FlushRange(mFile, GetFileDataSize(&file));
    size = GetFileDataSize(&file);
    data = mFile;
    ClearDataFile(&dataFile);
    LoadDataFileData(&dataFile, data, size);
    kindMax = (DataFileEntry *) FindDataFileEntry(&dataFile, "kind_max");
    if (kindMax != NULL) {
        mKindMax = kindMax->mOffset;
    }
    mYakumono = (YakumonoRow *) FindDataFileEntry(&dataFile, "yakumono");
    mYakumonoList = (YakumonoListSlot *) FindDataFileEntry(&dataFile, "yakumonolist");
    mAnimList = (YakumonoAnim *) FindDataFileEntry(&dataFile, "animlist");
    if (IsYakumonoFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

YakumonoCsv::~YakumonoCsv() {
    gYakumonoCsv = NULL;
    FreeBlock(mFile);
    mYakumonoList = NULL;
}
