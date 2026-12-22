#pragma once

#include "types.h"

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
struct Unk020b4f84 {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ u32 mUnk_08;
    /* 0x0c */ u32 mUnk_0c;
    /* 0x10 */ u32 mUnk_10;
    /* 0x14 */ u8 mUnk_14[4];
    /* 0x18 */ u32 mUnk_18[2];
    /* 0x20 */ DataFileHeader *mUnk_20;
    /* 0x24 */ u8 *mUnk_24;
    /* 0x28 */ u8 *mUnk_28;
    /* 0x2c */ u32 mUnk_2c;
    /* 0x30 */ u32 *mUnk_30;
    /* 0x34 */ DataFileEntry *mUnk_34;
    /* 0x38 */ DataFileEntry *mUnk_38;
};

u8 *func_020b4f84(Unk020b4f84 *dataFile, u32 index);
void RelocateDataFile(Unk020b4f84 *dataFile);
void func_020b5124(Unk020b4f84 *dataFile);
