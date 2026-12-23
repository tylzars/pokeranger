#include "main/code_02064694.h"
#include "main/code_0206450c.h"

#pragma thumb on

u8 *FindDataEntryByName(CachedDataFile *file, const char *name) {
    return FindDataFileEntry(&file->mFile, name);
}
