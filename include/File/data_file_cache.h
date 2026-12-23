#pragma once

#include "types.h"
#include "File/cached_data_file_entry_find.h"
#include "File/data_file_cache_release.h"

u8 *FindDataFileRefEntry(CachedDataFileRef *ref, const char *name);
