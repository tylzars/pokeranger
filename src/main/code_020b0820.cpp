#include "main/code_020b0820.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b44a0.h"
#include "main/code_020148d4.h"
#include "file_archive_access_7.h"

#pragma thumb on

static inline BOOL IsItemTableFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetItemTableFileSize(CompressibleFile *file, s32 count) {
    return GetFileDataSize(file) * count;
}

ItemTable::ItemTable() {
    DataFile dataFile;
    CompressibleFile file;
    s32 i;
    s32 size;
    const void *bytes;
    mParams = 0;
    gItemTable = this;
    InitAndOpenFile(&file, "item/item_csv.dat");
    mFile = AllocBlock(GetItemTableFileSize(&file, 1));
    ReadFileData(&file, mFile, 0);
    DC_FlushRange(mFile, GetFileDataSize(&file));
    size = GetFileDataSize(&file);
    bytes = mFile;
    ClearDataFile(&dataFile);
    LoadDataFileData(&dataFile, bytes, size);
    mFlagData = (ItemFlagEntry *) FindDataFileEntry(&dataFile, "itemflag");
    mParams = (ItemParam *) FindDataFileEntry(&dataFile, "param");
    mIdLimit = *(s32 *) FindDataFileEntry(&dataFile, "max");
    mUnk_04 = 0;
    for (i = 1; i < mIdLimit; i++) {
        if (mParams[i].mUnk_13 != 0) {
            mUnk_04++;
        }
    }
    if (IsItemTableFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

ItemTable *gItemTable;

ItemTable::~ItemTable() {
    gItemTable = 0;
    FreeBlock(mFile);
}
