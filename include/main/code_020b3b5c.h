#pragma once

#include "types.h"
#define SAVE_FILE_MIRRORED 1

struct SaveStore;

struct PackedDate {
    /* 00 */ u16 mYear : 7;
    /* 00 */ u16 mMonth : 4;
    /* 00 */ u16 mDay : 5;
};

struct PackedTime {
    /* 00 */ u32 mMinute : 6;
    /* 00 */ u32 mSecond : 6;
    /* 00 */ u32 mUnk_00_12 : 4;
    /* 00 */ u32 mHour : 5;
};

// Directory record of one save file; each file keeps mCopyCount rotating copies.
struct SaveFileEntry {
    /* 00 */ char mName[0x1c];
    /* 1c */ u16 mFlags;
    /* 1e */ u16 mCopyCount;
    /* 20 */ s32 mOffset;
    /* 24 */ s32 mDataSize;
    /* 28 */ s32 mAreaSize;
    /* 2c */ s32 mUnk_2c;
};

// Scrambled, checksummed block at the start of backup memory, followed by the file entries.
struct SaveDirectory {
    /* 00 */ char mMagic[8];
    /* 08 */ char mTag[4];
    /* 0c */ u32 mKey;
    /* 10 */ u32 mCrc;
    /* 14 */ PackedTime mTime;
    /* 18 */ PackedDate mDate;
    /* 1a */ u16 mSaveCount;
    /* 1c */ u16 mEntryMax;
    /* 1e */ u16 mUnk_1e;
    /* 20 */ SaveFileEntry mEntries[1];
};

// In front of each stored copy; the largest mSequence is the newest.
struct SaveCopyHeader {
    /* 00 */ u32 mKey;
    /* 04 */ u32 mDataCrc;
    /* 08 */ PackedTime mTime;
    /* 0c */ PackedDate mDate;
    /* 0e */ u16 mSaveCount;
    /* 10 */ u32 mSequence;
    /* 14 */ u16 mHasData;
    /* 16 */ u16 mUnk_16;
};

struct SaveFileRef {
    /* 00 */ SaveFileEntry *mEntry;
    /* 04 */ PackedTime mSavedTime;
    /* 08 */ PackedDate mSavedDate;
    /* 0a */ u8 mHasSavedStamp;
};

extern "C" {
u32 GetCRC16(u32 a, void *b, u32 c);
}

u32 MakeSaveScrambleKey(void *store);
u8 GetPackedDateTime(void *store, PackedDate *date, PackedTime *time);
s32 PrepareSaveDirectory(SaveStore *store);
void WriteSaveCopyBodyAsync(SaveStore *store, SaveFileEntry *entry, void *data, s32 copy, s32 dataKey,
                            u8 writeDirectory, ...);
s32 WriteSaveCopyTail(SaveStore *store, SaveFileEntry *entry, u8 *data, s32 copy, ...);
void OnSaveBodyWritten(void *jobArg, ...);
s32 ReadSaveFileEntry(SaveStore *store, SaveFileEntry *entry, void *buffer, SaveCopyHeader *outHeader, ...);
void EraseSaveCopy(SaveStore *store, SaveFileEntry *entry, s32 copy, ...);
s32 LoadSaveCopyData(SaveStore *store, SaveFileEntry *entry, SaveCopyHeader *header, void *buffer, s32 dataKey,
                     s32 copy, ...);
s32 LoadSaveCopyHeader(SaveStore *store, SaveFileEntry *entry, SaveCopyHeader *header, u32 *dataKey, s32 copy, ...);
s32 ReadSaveBytes(SaveStore *store, s32 offset, s32 size, void *buffer, ...);
s32 ReadSaveCopyHeader(SaveStore *store, SaveFileEntry *entry, void *header, s32 copy, ...);
s32 ProbeSaveFileEntry(SaveStore *store, SaveFileEntry *entry);
s32 LoadSaveDirectory(SaveStore *store, s32 copy, ...);
u8 IsDataCrcValid(SaveStore *store, u16 expectedCrc, u32 size, void *data, ...);
BOOL CreateSaveFileRef(SaveFileRef *ref, const char *name, void *data, u32 size, s32 copies, u16 flags, u8 isAsync,
                       ...);
BOOL EraseSaveFileRef(SaveFileRef *ref);
BOOL WriteSaveFileRefTail(SaveFileRef *ref, void *data, ...);
BOOL WriteSaveFileRefExceptTail(SaveFileRef *ref, void *data, ...);
BOOL WriteSaveFileRef(SaveFileRef *ref, void *data, u8 isAsync, ...);
s32 ReadSaveFileRef(SaveFileRef *ref, void *buffer, ...);
BOOL IsSaveFileReadable(SaveFileRef *ref);
u32 GetSaveFileRefSize(SaveFileRef *ref);
BOOL FindSaveFileRef(SaveFileRef *ref, const char *name, ...);
BOOL IsSaveFileFound(SaveFileRef *ref);
SaveFileRef *InitSaveFileRefByName(SaveFileRef *ref, const char *name);
SaveFileRef *InitSaveFileRef(SaveFileRef *ref);
