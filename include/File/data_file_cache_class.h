#pragma once

#include "types.h"
#include "File/cached_data_file_entry_find.h"

struct CachedDataFile;

class DataFileCache {
public:
    DataFileCache();
    ~DataFileCache();

    /* 00 */ CachedDataFile *mHead;
    /* 04 */ u32 mFlags;
};

u8 *GetDataEntryByIndex(CachedDataFile *file, u32 index);
