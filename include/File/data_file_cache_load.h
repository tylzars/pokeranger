#pragma once

#include "types.h"
#include "File/data_file_cache_class.h"
#include "File/data_file_cache_release.h"

CachedDataFile *CreateEmptyDataFile(DataFileCache *cache, u32 size, s32 flags);
CachedDataFile *FindOrLoadDataFile(DataFileCache *cache, const char *path);
