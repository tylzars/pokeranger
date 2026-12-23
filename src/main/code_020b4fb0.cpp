#include "main/code_020b4fb0.h"
#include "main/code_020d580c.h"

#pragma thumb on
#pragma optimization_level 0

u8 *FindDataFileEntry(DataFile *dataFile, const char *name, ...) {
    u32 index;
    if (dataFile->mHeader == NULL) {
        return NULL;
    }
    for (index = 0; index < dataFile->mEntryCount; index++) {
        if (func_020d580c((const char *) dataFile->mNames + dataFile->mEntries[index].mNameOffset, name) == 0) {
            return dataFile->mData + dataFile->mEntries[index].mOffset;
        }
    }
    return NULL;
}
