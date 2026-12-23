#pragma once

#include "types.h"
#include "main/code_0206450c.h"

void ReloadDataFile(CachedDataFile *node, const char *path);
CachedDataFile *InitEmptyDataFile(CachedDataFile *node, u32 size, s32 flags);
CachedDataFile *InitLoadedDataFile(CachedDataFile *node, const char *path);
