#include "Item/item_table.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "File/file_init_and_open.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "File/compressible_file.h"
#include "Save/game_data.h"
#include "file_open_read_and_seek.h"

#pragma thumb on

ItemTable::ItemTable() {
    DataFile dataFile;
    CompressibleFile file;
    s32 i;
    s32 size;
    const void *bytes;
    mParams = 0;
    gItemTable = this;
    InitAndOpenFile(&file, "item/item_csv.dat");
    mFile = AllocBlock(GetFileTotalSize(&file, 1));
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
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

ItemTable *gItemTable;

ItemTable::~ItemTable() {
    gItemTable = 0;
    FreeBlock(mFile);
}
