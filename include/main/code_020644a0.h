#pragma once

#include "types.h"
#include "main/code_02064648.h"

void SetDeleteOnRelease(DataFileCache *cache, BOOL enable);
void RemoveUnusedDataFiles(DataFileCache *cache);
