#include "Yakumono/yakumono_csv.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "File/compressible_file_open.h"
#include "File/file_init_and_open.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "Menu/menu_screens.h"
#include "File/compressible_file.h"

YakumonoCsv *gYakumonoCsv;

#pragma thumb on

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
    mFile = AllocBlock(GetFileTotalSize(&file, 1));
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
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

YakumonoCsv::~YakumonoCsv() {
    gYakumonoCsv = NULL;
    FreeBlock(mFile);
    mYakumonoList = NULL;
}
