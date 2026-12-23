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

static inline s32 IsItemTableFileOpen(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 GetItemTableFileSize(CompressibleFile *f, s32 n) {
    return GetFileDataSize(f) * n;
}

ItemTable *InitItemTable(ItemTable *itemTable) {
    DataFile dataFile;
    CompressibleFile file;
    s32 i;
    s32 size;
    const void *bytes;
    itemTable->mParams = 0;
    gItemTable = itemTable;
    InitAndOpenFile(&file, "item/item_csv.dat");
    itemTable->mFile = AllocBlock(GetItemTableFileSize(&file, 1));
    ReadFileData(&file, itemTable->mFile, 0);
    DC_FlushRange(itemTable->mFile, GetFileDataSize(&file));
    size = GetFileDataSize(&file);
    bytes = itemTable->mFile;
    ClearDataFile(&dataFile);
    LoadDataFileData(&dataFile, bytes, size);
    itemTable->mFlagData = (Unk020f4fc8C *) FindDataFileEntry(&dataFile, "itemflag");
    itemTable->mParams = (ItemParam *) FindDataFileEntry(&dataFile, "param");
    itemTable->mIdLimit = *(s32 *) FindDataFileEntry(&dataFile, "max");
    itemTable->mUnk_04 = 0;
    for (i = 1; i < itemTable->mIdLimit; i++) {
        if (itemTable->mParams[i].mUnk_13 != 0) {
            itemTable->mUnk_04++;
        }
    }
    if (IsItemTableFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
    return itemTable;
}

ItemTable *gItemTable;

ItemTable *ReleaseItemTable(ItemTable *itemTable) {
    gItemTable = 0;
    FreeBlock(itemTable->mFile);
    return itemTable;
}
