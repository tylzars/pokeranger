#include "main/code_0206445c.h"
#include "main/code_02064494.h"
#include "main/code_02064580.h"

#pragma thumb on

CachedDataFileRef *LoadDataFileRef(CachedDataFileRef *ref, const void *path) {
    ref->mFile = FindOrLoadDataFile(GetDataFileCache(), (const char *) path);
    return ref;
}

CachedDataFileRef *CreateEmptyDataFileRef(CachedDataFileRef *ref, const void *size, s32 flags) {
    ref->mFile = CreateEmptyDataFile(GetDataFileCache(), (u32) size, flags);
    return ref;
}

#pragma thumb off
