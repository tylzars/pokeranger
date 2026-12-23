#include "main/code_02005400.h"

#pragma thumb on

ObjDescEntry *Pokemon::func_02005400(const char *name) {
    CachedDataFileRef *file = (CachedDataFileRef *) ((u8 *) this + 0x45c);
    if (file->mFile != NULL) {
        return (ObjDescEntry *) FindDataFileRefEntry(file, name);
    }
    return NULL;
}
