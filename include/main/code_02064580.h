#pragma once

#include "types.h"
#include "main/code_02064648.h"
#include "main/code_0206450c.h"

CachedDataFile *CreateEmptyDataFile(DataFileCache *cache, u32 size, s32 flags);
CachedDataFile *FindOrLoadDataFile(DataFileCache *cache, const char *path);
