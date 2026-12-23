#pragma once

#include "types.h"

// Bit of CardBackup::mFlags
#define BACKUP_WRITING 1
#define SAVE_COPY_HEADER_SIZE 24
#define SAVE_NAME_SIZE 28
#define SAVE_ENTRY_SIZE 48
#define SAVE_DIRECTORY_HEADER_SIZE 32
#define SAVE_MAGIC_SIZE 8
#define SAVE_TAG_SIZE 4
// Flag of a file that keeps a mirror of each copy
#define SAVE_ENTRY_MIRRORED 1
#define SAVE_NO_TAIL_COPY 0xff
// States of the write job
#define SAVE_JOB_IDLE 0
#define SAVE_JOB_WRITING 2
#define SAVE_JOB_WRITING_MIRROR 3
#define SAVE_JOB_FAILED 4
struct PackedDate;
struct PackedTime;
struct SaveDirectory;
struct SaveFileEntry;
struct SaveCopyHeader;
struct SaveStore;
struct SaveWriteJob;

struct SaveStoreParams {
    /* 00 */ char mMagic[8];
    /* 08 */ char mTag[4];
    /* 0c */ u32 mBackupType;
    /* 10 */ u32 mEntryMax;
};

typedef struct CardBackup {
    /* 00 */ u32 mType;
    /* 04 */ u16 mLockId;
    /* 06 */ u16 mFlags;
    /* 08 */ void (*mCallback)(SaveWriteJob *, ...);
    /* 0c */ SaveWriteJob *mCallbackArg;
} CardBackup;

void WriteCardBackupAsync(CardBackup *backup, s32 offset, void *source, s32 size, void (*callback)(SaveWriteJob *, ...),
                          SaveWriteJob *callbackArg, ...);
BOOL WriteCardBackup(CardBackup *backup, s32 offset, void *source, s32 size, ...);
u8 ReadCardBackup(CardBackup *backup, s32 offset, void *dest, s32 size, ...);
void IdentifyCardBackup(CardBackup *backup, u32 type);
void SetupCardBackup(CardBackup *backup);
CardBackup *InitCardBackup(CardBackup *backup);
void FinishCardBackupWrite(void *arg);
s32 GetSaveStoreStatus(SaveStore *store);
s32 GetSaveCopyOffset(SaveStore *store, SaveFileEntry *entry, s32 copy, u8 isMain, ...);
s32 GetSaveDirectoryCopyOffset(SaveStore *store, s32 copy, ...);
u32 FindSaveSpace(SaveStore *store, u32 size, ...);
SaveFileEntry *GetSaveFileEntries(SaveStore *store, ...);
SaveDirectory *GetSaveDirectory(SaveStore *store);
u32 ComputeSaveDirectoryCrc(SaveStore *store, SaveDirectory *directory, ...);
BOOL IsWrongSaveMagic(SaveStore *store, SaveDirectory *directory, ...);
SaveFileEntry *FindSaveFileEntry(SaveStore *store, const char *name, ...);
s32 EraseSaveFileEntry(SaveStore *store, SaveFileEntry *entry, ...);
s32 CreateSaveFileEntry(SaveStore *store, const char *name, u32 size, void *data, u32 copies, u16 flags, u8 async,
                        SaveCopyHeader *outHeader, ...);
SaveFileEntry *FindFreeSaveFileEntry(SaveStore *store, ...);
s32 FormatSaveStore(SaveStore *store);
s32 MountSaveStore(SaveStore *store, SaveStoreParams *params);
void ScrambleSaveDirectory(SaveStore *store, SaveDirectory *directory);
s32 WriteSaveTail(SaveStore *store, SaveFileEntry *entry, void *data, ...);
s32 WriteSaveFileEntry(SaveStore *store, SaveFileEntry *entry, void *data, u8 async, u8 holdTail,
                       SaveCopyHeader *outHeader, ...);
s32 FindOldestSaveCopy(SaveStore *store, SaveFileEntry *entry, u32 *outSaveCount, u32 *outCopy, u32 *outSequence, ...);
void WriteSaveCopyDataAsync(SaveStore *store, SaveFileEntry *entry, void *data, u32 copy, u32 key, u8 writeDirectory,
                            ...);

// Mirror write and directory update that follow an asynchronous save
typedef struct SaveWriteJob {
    /* 00 */ void *mMirrorData;
    /* 04 */ s32 mMirrorOffset;
    /* 08 */ s32 mMirrorSize;
    /* 0c */ s32 mWriteDirectory;
    /* 10 */ u8 mState;
    /* 11 */ u8 mOperation;
} SaveWriteJob;

// Files on the card backup: two copies of a directory, then the file data
struct SaveStore {
    SaveStore();
    ~SaveStore();
    void ScrambleWords(u32 key, u32 size, u32 *data, ...);
    u32 ScrambleCopyHeader(SaveCopyHeader *header, ...);
    u32 ScrambleData(u32 key, u32 size, void *data, ...);
    void ClearSaveFileEntry(SaveFileEntry *entry);
    u32 RoundUpToSector(u32 size, ...);
    char *CopyPaddedString(char *dest, const char *source, u32 size, ...);
    u32 MakeSaveScrambleKey();
    u8 GetPackedDateTime(PackedDate *date, PackedTime *time);
    /* 00 */ u32 mEntryMax;
    /* 04 */ SaveDirectory *mDirectory;
    /* 08 */ s32 mDirectorySize;
    /* 0c */ char mMagic[8];
    /* 14 */ u8 pad_14[0x18];
    /* 2c */ char mTag[4];
    /* 30 */ u8 pad_30[0xc];
    /* 3c */ u8 mDirectoryScrambled;
    /* 3d */ u8 mTailCopy;
    /* 3e */ u8 pad_3e[0x2];
    /* 40 */ SaveWriteJob mWriteJob;
};

void OnSavePrimaryWritten(SaveWriteJob *jobArg);
void OnSaveMirrorWritten(SaveWriteJob *jobArg, ...);
BOOL WriteSaveDirectoryIfAsked(SaveWriteJob *jobArg, ...);
s32 WriteSaveCopyData(SaveStore *store, SaveFileEntry *entry, void *data, u32 copy, u32 key, ...);
s32 WriteSaveCopyHeader(SaveStore *store, u32 offset, u32 crc, u32 saveCount, u32 sequence, u32 *outKey, u16 hasData,
                        SaveCopyHeader *outHeader, ...);
s32 WriteSaveDirectory(SaveStore *store);

extern CardBackup *gCardBackup;
extern SaveStore *gSaveStore;
