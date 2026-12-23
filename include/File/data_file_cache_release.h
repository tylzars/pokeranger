#pragma once

#include "types.h"
#include "File/cached_data_file_dtor.h"
#include "File/data_file_entry_get.h"
#include "Memory/new_and_delete.h"
#include "File/data_file_cache_class.h"
// CachedDataFile::mFlags
#define DATA_FILE_RELOAD_IN_PLACE 1
#define DATA_FILE_KEEP_BITS 3
#define DATA_FILE_DELETE_ON_RELEASE 4

struct CachedDataFile {
    CachedDataFile(const char *path);
    CachedDataFile(u32 size, s32 flags);
    ~CachedDataFile();

    /* 0x00 */ CachedDataFile *mPrev;
    /* 0x04 */ CachedDataFile *mNext;
    /* 0x08 */ DataFile mFile;
    /* 0x44 */ void *mData;
    /* 0x48 */ const char *mPath;
    /* 0x4c */ u32 mSize;
    /* 0x50 */ u16 mRefCount;
    /* 0x52 */ u16 mFlags;
};

struct CachedDataFileRef {
    CachedDataFileRef() {
        mFile = NULL;
    }
    CachedDataFileRef(const char *path);
    CachedDataFileRef(u32 size, s32 flags);
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    static void *operator new(unsigned long size, void *place) {
        return place;
    }
    /* 0x00 */ CachedDataFile *mFile;
};

void ReleaseCachedDataFile(DataFileCache *cache, CachedDataFile *node);
