#pragma once

#include "types.h"

#include "file_and_archive_types.h"

// File table entry: offset and size in the archive file, and the address it is loaded at.
typedef struct NNSSndArcFileInfo {
    /* 00 */ u32 mOffset;
    /* 04 */ u32 mSize;
    /* 08 */ void *mMem;
    /* 0c */ u32 mReserved;
} NNSSndArcFileInfo;

// The file table of a sound archive: mCount entries of file info (mFiles).
typedef struct NNSSndArcFat {
    /* 00 */ u8 mBlockHeader[8];
    /* 08 */ u32 mCount;
    /* 0c */ NNSSndArcFileInfo mFiles[1];
} NNSSndArcFat;

// Info block: offsets of the sequence, sequence archive, bank, wave archive, player and group tables.
typedef struct NNSSndArcInfo {
    /* 00 */ u8 mBlockHeader[8];
    /* 08 */ u32 mSeqOffset;
    /* 0c */ u32 mSeqArcOffset;
    /* 10 */ u32 mBankOffset;
    /* 14 */ u32 mWaveArcOffset;
    /* 18 */ u32 mPlayerInfoOffset;
    /* 1c */ u32 mGroupInfoOffset;
    /* 20 */ u32 mUnk_20;
    /* 24 */ u32 mUnk_24;
} NNSSndArcInfo;

// Symbol block of a sound archive; only a pointer to it is kept.
typedef struct NNSSndArcSymbol NNSSndArcSymbol;

// The header of a sound archive file: where the symbol, info, FAT and file image blocks are.
typedef struct NNSSndArcHeader {
    /* 00 */ u8 mFileHeader[0x10];
    /* 10 */ u32 mSymbolDataOffset;
    /* 14 */ u32 mSymbolDataSize;
    /* 18 */ u32 mInfoOffset;
    /* 1c */ u32 mInfoSize;
    /* 20 */ u32 mFatOffset;
    /* 24 */ u32 mFatSize;
    /* 28 */ u32 mFileImageOffset;
    /* 2c */ u32 mFileImageSize;
} NNSSndArcHeader;

// Sound archive.
typedef struct NNSSndArc {
    /* 00 */ NNSSndArcHeader mHeader;
    /* 30 */ u32 mFileOpen;
    /* 34 */ FSFile mFile;
    /* 78 */ FSFileID mFileId;
    /* 80 */ NNSSndArcFat *mFat;
    /* 84 */ NNSSndArcSymbol *mSymbol;
    /* 88 */ NNSSndArcInfo *mInfo;
} NNSSndArc;

#ifdef __cplusplus
extern "C" {
#endif

void SymbolDisposeCallback(void *mem, u32 size, void *data1, u32 data2);

#ifdef __cplusplus
}
#endif
