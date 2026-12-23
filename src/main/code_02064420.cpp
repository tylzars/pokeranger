#include "main/code_02064420.h"
#include "main/code_02064494.h"
#include "main/code_02064648.h"

#pragma thumb on

u8 *FindDataFileRefEntry(Unk02064420 *ref, const char *name) {
    Unk02064694 *file = ref->mFile;
    GetDataFileCache();
    if (file != NULL) {
        return FindDataEntryByName(file, name);
    }
    return NULL;
}
