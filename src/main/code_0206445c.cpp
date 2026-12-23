#include "main/code_0206445c.h"
#include "main/code_02064494.h"
#include "main/code_02064580.h"

#pragma thumb on

CachedDataFileRef::CachedDataFileRef(const char *path) {
    mFile = FindOrLoadDataFile(GetDataFileCache(), path);
}

CachedDataFileRef::CachedDataFileRef(u32 size, s32 flags) {
    mFile = CreateEmptyDataFile(GetDataFileCache(), size, flags);
}

#pragma thumb off
