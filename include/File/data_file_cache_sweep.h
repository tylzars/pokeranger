#pragma once

#include "types.h"
#include "File/data_file_cache_class.h"

void SetDeleteOnRelease(DataFileCache *cache, BOOL enable);
void RemoveUnusedDataFiles(DataFileCache *cache);
