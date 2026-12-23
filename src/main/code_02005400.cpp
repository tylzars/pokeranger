#include "main/code_02005400.h"

#pragma thumb on

ObjDescEntry *Pokemon::FindPokemonDataFileRefEntry(const char *name) {
    CachedDataFileRef *file = (CachedDataFileRef *) &mDataFileRef;
    if (file->mFile != NULL) {
        return (ObjDescEntry *) FindDataFileRefEntry(file, name);
    }
    return NULL;
}
