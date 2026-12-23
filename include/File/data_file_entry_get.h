#pragma once

#include "types.h"

struct BgDesc;
struct ObjDescEntry;

struct DataFileEntry {
    /* 0x00 */ u32 mOffset;
    /* 0x04 */ u32 mNameOffset;
};

struct DataFileHeader {
    /* 0x00 */ u32 mFileSize;
    /* 0x04 */ u32 mDataSize;
    /* 0x08 */ u32 mRelocCount;
    /* 0x0c */ u32 mEntryCount;
    /* 0x10 */ u32 mClearedChainCount;
    /* 0x14 */ u8 mUnk_14[4];
    /* 0x18 */ u32 mUnk_18[2];
};

// A loaded .dat file: header, data, offsets to relocate and named entries.
struct DataFile : DataFileHeader {
    /* 0x20 */ DataFileHeader *mHeader;
    /* 0x24 */ u8 *mData;
    /* 0x28 */ const char *mNames;
    /* 0x2c */ u32 mUnk_2c;
    /* 0x30 */ u32 *mRelocOffsets;
    /* 0x34 */ DataFileEntry *mEntries;
    /* 0x38 */ DataFileEntry *mClearedChains;
};

u8 *GetDataFileEntry(DataFile *dataFile, u32 index);

// A data file entry read as a BG or object description, found by index.
inline BgDesc *GetBgDesc(DataFile *dataFile, u32 index) {
    return (BgDesc *) GetDataFileEntry(dataFile, index);
}

inline ObjDescEntry *GetObjDesc(DataFile *dataFile, u32 index) {
    return (ObjDescEntry *) GetDataFileEntry(dataFile, index);
}

void RelocateDataFile(DataFile *dataFile);
void ClearDataFile(DataFile *dataFile);
