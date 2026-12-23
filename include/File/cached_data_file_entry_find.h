#pragma once

#include "types.h"
#include "File/data_file_entry_find.h"

struct CachedDataFile;

u8 *FindDataEntryByName(CachedDataFile *file, const char *name);
