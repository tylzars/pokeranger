#pragma once

#include "types.h"
#include "main/code_020b4fb0.h"

struct CachedDataFile;

u8 *FindDataEntryByName(CachedDataFile *file, const char *name);
