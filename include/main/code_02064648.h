#pragma once

#include "types.h"
#include "main/code_02064694.h"

struct CachedDataFile;

class DataFileCache {
public:
    DataFileCache();
    ~DataFileCache();

    /* 00 */ CachedDataFile *mHead;
    /* 04 */ u32 mFlags;
};

u8 *GetDataEntryByIndex(CachedDataFile *file, u32 index);
