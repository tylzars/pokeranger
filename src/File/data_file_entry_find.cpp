#include "File/data_file_entry_find.h"
#include "Runtime/string_append_and_compare.h"

#pragma thumb on
#pragma optimization_level 0

u8 *FindDataFileEntry(DataFile *dataFile, const char *name, ...) {
    u32 index;
    if (dataFile->mHeader == NULL) {
        return NULL;
    }
    for (index = 0; index < dataFile->mEntryCount; index++) {
        if (strcmp(dataFile->mNames + dataFile->mEntries[index].mNameOffset, name) == 0) {
            return dataFile->mData + dataFile->mEntries[index].mOffset;
        }
    }
    return NULL;
}
