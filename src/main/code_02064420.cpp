#include "main/code_02064420.h"
#include "main/code_02064494.h"
#include "main/code_02064648.h"

#pragma thumb on

u8 *FindDataFileRefEntry(CachedDataFileRef *ref, const char *name) {
    CachedDataFile *file = ref->mFile;
    GetDataFileCache();
    if (file != NULL) {
        return FindDataEntryByName(file, name);
    }
    return NULL;
}
