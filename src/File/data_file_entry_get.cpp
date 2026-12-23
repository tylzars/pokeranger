#include "File/data_file_entry_get.h"

#pragma thumb on

#pragma optimization_level 0
u8 *GetDataFileEntry(DataFile *dataFile, u32 index) {
    if (dataFile->mHeader == NULL) {
        return NULL;
    }
    if (index < dataFile->mEntryCount) {
        return dataFile->mData + dataFile->mEntries[index].mOffset;
    }
    return NULL;
}

#pragma thumb off
