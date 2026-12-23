#include "main/code_02064440.h"
#include "main/code_02064494.h"

#pragma thumb on

CachedDataFileRef *ReleaseDataFileRef(CachedDataFileRef *ref) {
    CachedDataFile *node = ref->mFile;
    if (node != NULL) {
        ReleaseCachedDataFile(GetDataFileCache(), node);
    }
    return ref;
}
