#include "main/code_020b2c1c.h"
#include "main/code_02000f90.h"
#include "main/code_020b0be8.h"
#include "main/code_02001afc.h"
#include "main/code_0209b2f0.h"
#include "main/code_020568dc.h"
#include "card_backup_identify_and_requests.h"
#include "code_020cf5cc.h"
#include "code_020cf694.h"
#include "code_020cfc70.h"
#include "main/code_020b3b5c.h"
#include "main/code_02000b88.h"

#pragma thumb on

#pragma optimization_level 0

CardBackup *gCardBackup;
SaveStore *gSaveStore;

s32 WriteSaveDirectory(SaveStore *store) {
    s32 result;
    s32 offset;
    s32 secondOffset;
    result = PrepareSaveDirectory(store);
    if (result != 0) {
        return result;
    }
    offset = GetSaveDirectoryCopyOffset(store, 0);
    if (WriteCardBackup(gCardBackup, offset, store->mDirectory, store->mDirectorySize) != FALSE) {
        secondOffset = GetSaveDirectoryCopyOffset(store, 1);
        if (WriteCardBackup(gCardBackup, secondOffset, store->mDirectory, store->mDirectorySize) != FALSE) {
            return 0;
        }
        return 5;
    }
    return 5;
}

struct SaveCopyHeaderWords {
    s32 mFirstWords[4];
    s32 mLastWords[2];
};

// Writes the header of one copy of a file and gives back the key its data is scrambled with
s32 WriteSaveCopyHeader(SaveStore *store, u32 offset, u32 crc, u32 saveCount, u32 sequence, u32 *outKey, u16 hasData,
                        SaveCopyHeader *outHeader, ...) {
    u8 timeOk;
    SaveCopyHeader header;
    header.mKey = store->MakeSaveScrambleKey();
    header.mDataCrc = crc;
    timeOk = store->GetPackedDateTime(&header.mDate, &header.mTime);
    if (timeOk == 0) {
        return 7;
    }
    if (sequence < ~1U) {
        sequence++;
    }
    header.mSequence = sequence;
    if (saveCount < 0xffff) {
        saveCount++;
    }
    header.mSaveCount = saveCount;
    header.mHasData = hasData;
    if (outHeader != NULL) {
        *(SaveCopyHeaderWords *) outHeader = *(SaveCopyHeaderWords *) &header;
        *(SaveCopyHeaderWords *) outHeader;
    }
    *outKey = store->ScrambleCopyHeader(&header);
    if (WriteCardBackup(gCardBackup, offset, &header, SAVE_COPY_HEADER_SIZE) == FALSE) {
        return 5;
    }
    return 0;
}

s32 WriteSaveCopyData(SaveStore *store, SaveFileEntry *entry, void *data, u32 copy, u32 key, ...) {
    s32 offset;
    store->ScrambleData(key, entry->mDataSize, data);
    offset = entry->mOffset + GetSaveCopyOffset(store, entry, copy, TRUE) + SAVE_COPY_HEADER_SIZE;
    if (WriteCardBackup(gCardBackup, offset, data, entry->mDataSize) == FALSE) {
        return 5;
    }
    if ((entry->mFlags & SAVE_ENTRY_MIRRORED) != 0) {
        offset = entry->mOffset + GetSaveCopyOffset(store, entry, copy, FALSE);
        if (WriteCardBackup(gCardBackup, offset, data, entry->mDataSize) == FALSE) {
            return 5;
        }
    }
    return 0;
}

BOOL WriteSaveDirectoryIfAsked(SaveWriteJob *jobArg, ...) {
    SaveWriteJob *job = jobArg;
    s32 result;
    if (job->mWriteDirectory == 0) {
        return TRUE;
    }
    if (CARD_GetResultCode() == BACKUP_RESULT_SUCCESS) {
        result = WriteSaveDirectory(gSaveStore);
        if (result == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

void OnSaveMirrorWritten(SaveWriteJob *jobArg, ...) {
    SaveWriteJob *job = jobArg;
    if (WriteSaveDirectoryIfAsked(job) != FALSE) {
        job->mState = SAVE_JOB_IDLE;
    } else {
        job->mState = SAVE_JOB_FAILED;
    }
}

static inline CardBackup *GetBackupForMirror(void) {
    return gCardBackup;
}

void OnSavePrimaryWritten(SaveWriteJob *jobArg) {
    SaveWriteJob *job = jobArg;
    if (job->mMirrorSize != 0) {
        job->mState = SAVE_JOB_WRITING_MIRROR;
        WriteCardBackupAsync(GetBackupForMirror(), job->mMirrorOffset, job->mMirrorData, job->mMirrorSize,
                             OnSaveMirrorWritten, jobArg);
    } else if (WriteSaveDirectoryIfAsked(job) != FALSE) {
        job->mState = SAVE_JOB_IDLE;
    } else {
        job->mState = SAVE_JOB_FAILED;
    }
}

static inline CardBackup *GetBackupForPrimary(void) {
    return gCardBackup;
}

void WriteSaveCopyDataAsync(SaveStore *store, SaveFileEntry *entry, void *data, u32 copy, u32 key, u8 writeDirectory,
                            ...) {
    s32 offset;
    s32 size;
    store->mWriteJob.mOperation = 2;
    offset = entry->mOffset + GetSaveCopyOffset(store, entry, copy, TRUE) + SAVE_COPY_HEADER_SIZE;
    if ((entry->mFlags & SAVE_ENTRY_MIRRORED) != 0) {
        store->mWriteJob.mMirrorData = data;
        store->mWriteJob.mMirrorOffset = entry->mOffset + GetSaveCopyOffset(store, entry, copy, FALSE);
        store->mWriteJob.mMirrorSize = entry->mDataSize;
    } else {
        store->mWriteJob.mMirrorSize = 0;
    }
    size = entry->mDataSize;
    if (writeDirectory != 0) {
        store->mWriteJob.mWriteDirectory = 1;
    } else {
        store->mWriteJob.mWriteDirectory = 0;
    }
    store->ScrambleData(key, size, data);
    store->mWriteJob.mState = SAVE_JOB_WRITING;
    WriteCardBackupAsync(GetBackupForPrimary(), offset, data, size,
                         (void (*)(SaveWriteJob *, ...)) OnSavePrimaryWritten, &store->mWriteJob);
}

// Picks the copy to overwrite: an empty one, or the one with the lowest sequence number
s32 FindOldestSaveCopy(SaveStore *store, SaveFileEntry *entry, u32 *outSaveCount, u32 *outCopy, u32 *outSequence, ...) {
    u32 newest = 0;
    u32 oldest = ~1U;
    u32 copy;
    s32 result;
    SaveCopyHeader header;
    u32 found = 0;
    u32 index;
    for (index = 0; index < entry->mCopyCount; index++) {
        result = ReadSaveCopyHeader(store, entry, &header, index);
        if (result == 0) {
            if (header.mKey == 0) {
                oldest = 0;
                copy = index;
                found = 1;
            } else {
                store->ScrambleCopyHeader(&header);
                if (header.mHasData != 1) {
                    oldest = 0;
                    copy = index;
                    found = 1;
                } else {
                    if (newest < header.mSequence) {
                        newest = header.mSequence;
                    }
                    if (oldest > header.mSequence) {
                        oldest = header.mSequence;
                        copy = index;
                        *outSaveCount = header.mSaveCount;
                        found = 1;
                    }
                }
            }
        }
    }
    if (found != 0) {
        *outSequence = newest;
        *outCopy = copy;
    } else {
        result = 9;
    }
    return result;
}

// Rewrites a bad directory copy from the good one before writing; with both bad it formats and stops.
s32 WriteSaveFileEntry(SaveStore *store, SaveFileEntry *entry, void *data, u8 async, u8 holdTail,
                       SaveCopyHeader *outHeader, ...) {
    s32 status;
    s32 offsetA;
    s32 offsetB;
    u32 saveCount;
    u32 sequence;
    u32 copy;
    s32 result;
    u32 key;
    s32 crc;
    s32 offset;
    s32 writeResult;
    s32 dataResult;
    status = LoadSaveDirectory(store, 0);
    if (status != 0) {
        status = LoadSaveDirectory(store, 1);
        if (status != 0) {
            status = FormatSaveStore(store);
            if (status != 0) {
                return status;
            }
            return 9;
        }
        offsetA = GetSaveDirectoryCopyOffset(store, 0);
        if (WriteCardBackup(gCardBackup, offsetA, store->mDirectory, store->mDirectorySize) == FALSE) {
            return 5;
        }
    } else {
        status = LoadSaveDirectory(store, 1);
        if (status != 0) {
            status = LoadSaveDirectory(store, 0);
            if (status != 0) {
                return status;
            }
            offsetB = GetSaveDirectoryCopyOffset(store, 1);
            if (WriteCardBackup(gCardBackup, offsetB, store->mDirectory, store->mDirectorySize) == FALSE) {
                return 5;
            }
        }
    }
    result = FindOldestSaveCopy(store, entry, &saveCount, &copy, &sequence);
    if (result != 0) {
        return result;
    }
    crc = GetCRC16(0, data, entry->mDataSize);
    offset = entry->mOffset + GetSaveCopyOffset(store, entry, copy, TRUE);
    writeResult = WriteSaveCopyHeader(store, offset, crc, saveCount, sequence, &key, 1, outHeader);
    if (writeResult != 0) {
        return 5;
    }
    if (async == 0) {
        dataResult = WriteSaveCopyData(store, entry, data, copy, key);
        if (dataResult != 0) {
            return dataResult;
        }
    } else if (holdTail != 0) {
        WriteSaveCopyBodyAsync(store, entry, data, copy, key, FALSE);
        store->mTailCopy = copy;
    } else {
        WriteSaveCopyDataAsync(store, entry, data, copy, key, FALSE);
    }
    return 0;
}

s32 WriteSaveTail(SaveStore *store, SaveFileEntry *entry, void *data, ...) {
    s32 result;
    result = WriteSaveCopyTail(store, entry, (u8 *) data, store->mTailCopy);
    store->mTailCopy = SAVE_NO_TAIL_COPY;
    return result;
}

struct ScrambleStream {
    /* 00 */ u32 mKey;
    /* 04 */ u32 mValue;
};

static inline void StepStream(ScrambleStream *stream) {
    stream->mValue = stream->mValue * RANDOM_MULTIPLIER;
}

static inline u32 NextStreamWord(ScrambleStream *stream) {
    StepStream(stream);
    u32 high = stream->mValue;
    StepStream(stream);
    return (high & 0xffff0000) | (stream->mValue >> 16);
}

static inline void SeedStream(ScrambleStream *stream, u32 key) {
    stream->mKey = key;
    stream->mValue = key;
}

// Applying this twice with the same key gives the data back
void SaveStore::ScrambleWords(u32 key, u32 size, u32 *data, ...) {
    ScrambleStream stream;
    u32 *word;
    u32 index;
    stream.mKey = key;
    stream.mValue = key;
    word = data;
    for (index = 0; index < size / 4; index++) {
        *word ^= NextStreamWord(&stream);
        word++;
    }
}

void ScrambleSaveDirectory(SaveStore *store, SaveDirectory *directory) {
    u32 size;
    u32 *body;
    size = store->mDirectorySize - 16;
    body = &directory->mCrc;
    store->ScrambleWords(directory->mKey, size, body);
    store->mDirectoryScrambled = store->mDirectoryScrambled == 0;
}

u32 SaveStore::ScrambleCopyHeader(SaveCopyHeader *header, ...) {
    ScrambleStream stream;
    u32 count;
    u32 *word;
    u32 index;
    SeedStream(&stream, header->mKey);
    word = &header->mDataCrc;
    count = 5;
    for (index = 0; index < count; index++) {
        *word ^= NextStreamWord(&stream);
        word++;
    }
    return stream.mValue;
}

u32 SaveStore::ScrambleData(u32 key, u32 size, void *data, ...) {
    ScrambleStream stream;
    u32 *word;
    u32 index;
    stream.mKey = key;
    stream.mValue = key;
    word = (u32 *) data;
    for (index = 0; index < size / 4; index++) {
        *word ^= NextStreamWord(&stream);
        word++;
    }
    return stream.mValue;
}

SaveStore::SaveStore() {
    mEntryMax = 0;
    mDirectory = NULL;
    mDirectorySize = 0;
    mDirectoryScrambled = 0;
    mTailCopy = SAVE_NO_TAIL_COPY;
    gSaveStore = this;
    mWriteJob.mState = SAVE_JOB_IDLE;
    mWriteJob.mOperation = 0;
}

SaveStore::~SaveStore() {
    if (mDirectory != NULL) {
        FreeArenaHeapBlock(gArenaHeaps, 0, mDirectory);
    }
}

s32 MountSaveStore(SaveStore *store, SaveStoreParams *params) {
    u32 size;
    s32 result;
    if (store->mDirectory != NULL) {
        return 0;
    }
    if (params->mMagic[0] != 0) {
        store->CopyPaddedString(store->mMagic, params->mMagic, SAVE_MAGIC_SIZE);
    } else {
        store->CopyPaddedString(store->mMagic, "HSN a00 ", SAVE_MAGIC_SIZE);
    }
    if (params->mTag[0] != 0) {
        store->CopyPaddedString(store->mTag, params->mTag, SAVE_TAG_SIZE);
    } else {
        store->CopyPaddedString(store->mTag, "", SAVE_TAG_SIZE);
    }
    store->mEntryMax = params->mEntryMax;
    size = store->mEntryMax * SAVE_ENTRY_SIZE + SAVE_DIRECTORY_HEADER_SIZE;
    IdentifyCardBackup(gCardBackup, params->mBackupType);
    store->mDirectorySize = store->RoundUpToSector(size);
    store->mDirectory = (SaveDirectory *) AllocArenaHeapBlock(gArenaHeaps, 0, store->mDirectorySize);
    result = LoadSaveDirectory(store, 0);
    if (result != 0) {
        result = LoadSaveDirectory(store, 1);
    }
    return result;
}

void SaveStore::ClearSaveFileEntry(SaveFileEntry *entry) {
    memset(entry, 0, SAVE_ENTRY_SIZE);
    entry->mName[0] = 0;
}

s32 FormatSaveStore(SaveStore *store) {
    SaveDirectory *directory = store->mDirectory;
    SaveFileEntry *entries;
    u32 index;
    s32 result;
    store->mDirectoryScrambled = 0;
    if (directory == NULL) {
        return 8;
    }
    store->CopyPaddedString(directory->mMagic, store->mMagic, SAVE_MAGIC_SIZE);
    store->CopyPaddedString(directory->mTag, store->mTag, SAVE_TAG_SIZE);
    directory->mUnk_1e = 0;
    directory->mEntryMax = store->mEntryMax;
    directory->mSaveCount = 0;
    entries = GetSaveFileEntries(store);
    for (index = 0; index < store->mEntryMax; index++) {
        store->ClearSaveFileEntry(&entries[index]);
    }
    result = WriteSaveDirectory(store);
    return result;
}

SaveFileEntry *FindFreeSaveFileEntry(SaveStore *store, ...) {
    SaveFileEntry *entries = GetSaveFileEntries(store);
    u32 index;
    for (index = 0; index < store->mEntryMax; index++) {
        if (entries[index].mName[0] == 0) {
            return &entries[index];
        }
    }
    return NULL;
}

// Adds a file to the save store and writes its copies; returns an error code when that fails.
s32 CreateSaveFileEntry(SaveStore *store, const char *name, u32 size, void *data, u32 copies, u16 flags, u8 async,
                        SaveCopyHeader *outHeader, ...) {
    SaveFileEntry *entry;
    u32 span;
    u32 offset;
    u32 copy;
    u32 blockOffset;
    u32 blankKey;
    s32 result;
    s32 crc;
    s32 firstOffset;
    u32 key;
    s32 writeResult;
    s32 dataResult;
    s32 headerResult;
    entry = FindFreeSaveFileEntry(store);
    if (entry != NULL) {
        span = store->RoundUpToSector(size + SAVE_COPY_HEADER_SIZE);
        if ((flags & SAVE_ENTRY_MIRRORED) != 0) {
            span += store->RoundUpToSector(size);
        }
        if (copies > 1) {
            span *= copies;
        }
        offset = FindSaveSpace(store, span);
        if (offset == 0) {
            return 11;
        }
        store->CopyPaddedString(entry->mName, name, SAVE_NAME_SIZE);
        entry->mFlags = flags;
        entry->mCopyCount = copies;
        entry->mOffset = offset;
        entry->mDataSize = size;
        entry->mAreaSize = span;
        entry->mUnk_2c = 0;
        // Later copies get a blank header; only the first copy gets the data.
        for (copy = 1; copy < copies; copy++) {
            blockOffset = entry->mOffset + GetSaveCopyOffset(store, entry, copy, TRUE);
            result = WriteSaveCopyHeader(store, blockOffset, 0, 0, copy, &blankKey, 0, outHeader);
            if (result != 0) {
                return result;
            }
        }
        crc = GetCRC16(0, data, entry->mDataSize);
        firstOffset = entry->mOffset + GetSaveCopyOffset(store, entry, 0, TRUE);
        writeResult = WriteSaveCopyHeader(store, firstOffset, crc, 0, copies, &key, 1, outHeader);
        if (writeResult != 0) {
            return writeResult;
        }
        if (async == 0) {
            dataResult = WriteSaveCopyData(store, entry, data, 0, key);
            if (dataResult != 0) {
                return dataResult;
            }
            headerResult = WriteSaveDirectory(store);
            return headerResult;
        } else {
            WriteSaveCopyDataAsync(store, entry, data, 0, key, TRUE);
            return 0;
        }
    } else {
        return 10;
    }
}

s32 EraseSaveFileEntry(SaveStore *store, SaveFileEntry *entry, ...) {
    s32 offset;
    u32 key;
    s32 result;
    u32 copy;
    for (copy = 0; copy < entry->mCopyCount; copy++) {
        offset = GetSaveCopyOffset(store, entry, copy, TRUE) + entry->mOffset;
        result = WriteSaveCopyHeader(store, offset, 0, 0, copy, &key, 0, 0);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}

SaveFileEntry *FindSaveFileEntry(SaveStore *store, const char *name, ...) {
    SaveFileEntry *entries = GetSaveFileEntries(store);
    u32 index;
    for (index = 0; index < store->mEntryMax; index++) {
        if (strncmp(&entries[index], name, SAVE_NAME_SIZE) == 0) {
            return &entries[index];
        }
    }
    return NULL;
}

BOOL IsWrongSaveMagic(SaveStore *store, SaveDirectory *directory, ...) {
    if (strncmp(directory, store->mMagic, SAVE_MAGIC_SIZE) != 0) {
        return TRUE;
    }
    return FALSE;
}

u32 SaveStore::RoundUpToSector(u32 size, ...) {
    u32 sector;
    u32 count;
    sector = GetBackupPageSize(gCardBackup);
    count = size / sector;
    if (size % sector != 0) {
        count++;
    }
    count = count * sector;
    size = count;
    return size;
}

u32 ComputeSaveDirectoryCrc(SaveStore *store, SaveDirectory *directory, ...) {
    u32 size;
    PackedTime *body;
    u32 crc;
    size = store->mDirectorySize - 20;
    body = &directory->mTime;
    crc = GetCRC16(0, body, size);
    return crc;
}

SaveDirectory *GetSaveDirectory(SaveStore *store) {
    SaveDirectory *directory = store->mDirectory;
    if (directory != NULL) {
        if (store->mDirectoryScrambled != 0) {
            ScrambleSaveDirectory(store, directory);
        }
        return directory;
    }
    return NULL;
}

SaveFileEntry *GetSaveFileEntries(SaveStore *store, ...) {
    SaveDirectory *directory = GetSaveDirectory(store);
    return directory->mEntries;
}

// Offset for a new file of size bytes, 0 when it does not fit
u32 FindSaveSpace(SaveStore *store, u32 size, ...) {
    SaveFileEntry *entries;
    u32 end;
    u32 fileEnd;
    u32 index;
    entries = GetSaveFileEntries(store);
    end = store->mDirectorySize * 2;
    for (index = 0; index < store->mEntryMax; index++) {
        if (entries[index].mName[0] != 0) {
            fileEnd = entries[index].mOffset + entries[index].mAreaSize;
            if (fileEnd > end) {
                if ((gCardBackup->mType != 0 ? CARD_GetBackupTotalSize() : 0) < fileEnd + size) {
                    return 0;
                }
                end = fileEnd;
            }
        }
    }
    return end;
}

s32 GetSaveDirectoryCopyOffset(SaveStore *store, s32 copy, ...) {
    u32 offset = 0;
    switch (copy) {
        case 0:
            offset = 0;
            break;
        case 1:
            offset = store->mDirectorySize;
            break;
        default:
            0;
            break;
    }
    return offset;
}

s32 GetSaveCopyOffset(SaveStore *store, SaveFileEntry *entry, s32 copy, u8 isMain, ...) {
    u32 blockSize;
    u32 copySpan;
    s32 offset;
    blockSize = store->RoundUpToSector(entry->mDataSize + SAVE_COPY_HEADER_SIZE);
    copySpan = blockSize;
    if ((entry->mFlags & SAVE_ENTRY_MIRRORED) != 0) {
        copySpan += store->RoundUpToSector(entry->mDataSize);
    }
    switch (copy) {
        case 0:
            offset = 0;
            break;
        case 1:
            offset = copySpan;
            break;
        default:
            offset = copySpan * copy;
            break;
    }
    if (isMain == 0) {
        offset += blockSize;
    }
    return offset;
}

s32 GetSaveStoreStatus(SaveStore *store) {
    CARDResult cardResult;
    switch (store->mWriteJob.mState) {
        case SAVE_JOB_IDLE:
            cardResult = CARD_GetResultCode();
            if (cardResult == BACKUP_RESULT_SUCCESS) {
                return 0;
            }
            switch (store->mWriteJob.mOperation) {
                case 2:
                    return 5;
                case 1:
                    return 4;
                default:
                    return 8;
            }
            break;
        case SAVE_JOB_FAILED:
            switch (store->mWriteJob.mOperation) {
                case 2:
                    return 5;
                case 1:
                    return 4;
                default:
                    return 8;
            }
            break;
        default:
            return 1;
    }
}

char *SaveStore::CopyPaddedString(char *dest, const char *source, u32 size, ...) {
    u32 ended = 0;
    u32 index;
    for (index = 0; index < size; index++) {
        if (ended == 0) {
            if (source[0] == 0) {
                ended = 1;
            }
            dest[index] = *source++;
        } else {
            dest[index] = 0;
        }
    }
    return dest;
}

static inline void CallBackupCallback(CardBackup *backup) {
    if (backup->mCallback != NULL) {
        backup->mCallback(backup->mCallbackArg);
    }
}

void FinishCardBackupWrite(void *arg) {
    UnlockBackup(gCardBackup->mLockId);
    gCardBackup->mFlags &= ~BACKUP_WRITING;
    CallBackupCallback(gCardBackup);
}

CardBackup *InitCardBackup(CardBackup *backup) {
    backup->mType = 0;
    backup->mFlags = 0;
    backup->mCallback = NULL;
    backup->mCallbackArg = NULL;
    gCardBackup = backup;
    return backup;
}

void SetupCardBackup(CardBackup *backup) {
    u32 lockId;
    if (IsCardInitialized() == 0) {
        InitCardAccess();
    }
    lockId = OS_GetLockID();
    backup->mLockId = lockId;
}

void IdentifyCardBackup(CardBackup *backup, u32 type) {
    u32 result;
    backup->mType = type;
    CARD_LockBackup(backup->mLockId);
    result = IdentifyBackup(type);
    UnlockBackup(backup->mLockId);
}

u8 ReadCardBackup(CardBackup *backup, s32 offset, void *dest, s32 size, ...) {
    s32 done;
    CARD_LockBackup(backup->mLockId);
    switch (backup->mType) {
        case 0x901:
        case 0xd01:
            done = StartCardBackupRequest(offset, (u32) dest, size, 0, 0, 0, 6, 1, 0);
            break;
        case 0x1202:
            done = StartCardBackupRequest(offset, (u32) dest, size, 0, 0, 0, 6, 1, 0);
            break;
        default:
            done = 0;
            break;
    }
    UnlockBackup(backup->mLockId);
    if (done != 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL WriteCardBackup(CardBackup *backup, s32 offset, void *source, s32 size, ...) {
    s32 done;
    CARD_LockBackup(backup->mLockId);
    switch (backup->mType) {
        case 0x901:
        case 0xd01:
            done = StartCardBackupRequest((u32) source, offset, size, 0, 0, 0, 8, 10, 2);
            break;
        case 0x1202:
            done = StartCardBackupRequest((u32) source, offset, size, 0, 0, 0, 7, 10, 2);
            break;
        default:
            done = done;
            break;
    }
    UnlockBackup(backup->mLockId);
    if (done != 0) {
        return TRUE;
    }
    return FALSE;
}

void WriteCardBackupAsync(CardBackup *backup, s32 offset, void *source, s32 size, void (*callback)(SaveWriteJob *, ...),
                          SaveWriteJob *callbackArg, ...) {
    if ((backup->mFlags & BACKUP_WRITING) != 0) {
        WaitBackupAsync();
    }
    CARD_LockBackup(backup->mLockId);
    backup->mFlags |= BACKUP_WRITING;
    switch (backup->mType) {
        case 0x901:
        case 0xd01:
            StartCardBackupRequest((u32) source, offset, size, FinishCardBackupWrite, 0, 1, 8, 10, 2);
            break;
        case 0x1202:
            StartCardBackupRequest((u32) source, offset, size, FinishCardBackupWrite, 0, 1, 7, 10, 2);
            break;
        default:
            0;
            break;
    }
    backup->mCallback = callback;
    backup->mCallbackArg = callbackArg;
}
