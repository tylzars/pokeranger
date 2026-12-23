#include "Save/save_store.h"
#include "processor_copy_and_fill_loops.h"
#include "Script/script_commands.h"
#include "card_locks_init_and_backup_identify.h"

static u32 gSaveCheckBuffer[2];

#pragma optimization_level 0

SaveFileRef *InitSaveFileRef(SaveFileRef *ref) {
    ref->mEntry = NULL;
    ref->mHasSavedStamp = 0;
    return ref;
}

SaveFileRef *InitSaveFileRefByName(SaveFileRef *ref, const char *name) {
    ref->mEntry = NULL;
    ref->mHasSavedStamp = 0;
    if (name != NULL) {
        FindSaveFileRef(ref, name);
    }
    return ref;
}

BOOL IsSaveFileFound(SaveFileRef *ref) {
    if (ref->mEntry != NULL) {
        return TRUE;
    }
    return FALSE;
}

BOOL FindSaveFileRef(SaveFileRef *ref, const char *name, ...) {
    ref->mEntry = FindSaveFileEntry(gSaveStore, name);
    if (ref->mEntry != NULL) {
        return TRUE;
    }
    return FALSE;
}

u32 GetSaveFileRefSize(SaveFileRef *ref) {
    if (ref->mEntry != NULL) {
        return ref->mEntry->mDataSize;
    }
    return 0;
}

BOOL IsSaveFileReadable(SaveFileRef *ref) {
    s32 result;
    if (ref->mEntry != NULL) {
        result = GetErrorUnlessSaveFileReadable(gSaveStore, ref->mEntry);
        if (result == SAVE_RESULT_OK) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 ReadSaveFileRef(SaveFileRef *ref, void *buffer, ...) {
    s32 result;
    SaveCopyHeader header;
    if (ref->mEntry != NULL) {
        result = ReadSaveFileEntry(gSaveStore, ref->mEntry, buffer, &header);
        if (result == SAVE_RESULT_OK) {
            ref->mHasSavedStamp = 1;
            ref->mSavedTime = header.mTime;
            ref->mSavedDate = header.mDate;
        }
        return result;
    }
    return SAVE_RESULT_NOT_FOUND;
}

static inline s32 WriteSaveFileEntryWrapper(SaveStore *store, SaveFileRef *ref, void *data, u8 isAsync, u8 isSplit,
                                            SaveCopyHeader *header) {
    return WriteSaveFileEntry(store, ref->mEntry, data, isAsync, isSplit, header);
}

BOOL WriteSaveFileRef(SaveFileRef *ref, void *data, u8 isAsync, ...) {
    s32 result;
    SaveCopyHeader header;
    if (ref->mEntry != NULL) {
        result = WriteSaveFileEntryWrapper(gSaveStore, ref, data, isAsync, FALSE, &header);
        if (result == SAVE_RESULT_OK) {
            ref->mHasSavedStamp = 1;
            ref->mSavedTime = header.mTime;
            ref->mSavedDate = header.mDate;
            return TRUE;
        }
    }
    return FALSE;
}

// Leaves the last 64 bytes out; WriteSaveFileRefTail writes them.
BOOL WriteSaveFileRefExceptTail(SaveFileRef *ref, void *data, ...) {
    s32 result;
    SaveCopyHeader header;
    if (ref->mEntry != NULL) {
        result = WriteSaveFileEntryWrapper(gSaveStore, ref, data, TRUE, TRUE, &header);
        if (result == SAVE_RESULT_OK) {
            ref->mHasSavedStamp = 1;
            ref->mSavedTime = header.mTime;
            ref->mSavedDate = header.mDate;
            return TRUE;
        }
    }
    return FALSE;
}

BOOL WriteSaveFileRefTail(SaveFileRef *ref, void *data, ...) {
    s32 result;
    if (ref->mEntry != NULL) {
        result = WriteSaveTail(gSaveStore, ref->mEntry, data);
        if (result == SAVE_RESULT_OK) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL EraseSaveFileRef(SaveFileRef *ref) {
    s32 result;
    if (ref->mEntry != NULL) {
        result = EraseSaveFileEntry(gSaveStore, ref->mEntry);
        if (result == SAVE_RESULT_OK) {
            ref->mHasSavedStamp = 0;
            return TRUE;
        }
    }
    return FALSE;
}

static inline s32 CreateSaveFileEntryWrapper(SaveStore *store, const char *name, u32 size, void *data, s32 copies,
                                             u16 flags, u8 isAsync, SaveCopyHeader *header) {
    return CreateSaveFileEntry(store, name, size, data, copies, flags, isAsync, header);
}

BOOL CreateSaveFileRef(SaveFileRef *ref, const char *name, void *data, u32 size, s32 copies, u16 flags, u8 isAsync,
                       ...) {
    s32 result;
    SaveCopyHeader header;
    result = CreateSaveFileEntryWrapper(gSaveStore, name, size, data, copies, flags, isAsync, &header);
    if (result == SAVE_RESULT_OK) {
        ref->mEntry = FindSaveFileEntry(gSaveStore, name);
        ref->mHasSavedStamp = 1;
        ref->mSavedTime = header.mTime;
        ref->mSavedDate = header.mDate;
        return TRUE;
    }
    return FALSE;
}

u8 IsDataCrcValid(SaveStore *store, u16 expectedCrc, u32 size, void *data, ...) {
    u32 crc;
    crc = GetCRC16(0, data, size);
    if (crc == expectedCrc) {
        return TRUE;
    }
    return FALSE;
}

// Reads one directory copy: 0 when good, 4 when the read fails, 2 on a wrong magic, 6 on a bad CRC.
s32 LoadSaveDirectory(SaveStore *store, s32 copy, ...) {
    u8 isMatch;
    SaveDirectory *directory;
    s32 offset;
    s32 checksum;
    offset = GetSaveDirectoryCopyOffset(store, copy);
    if (ReadCardBackup(gCardBackup, offset, store->mDirectory, store->mDirectorySize) != 0) {
        directory = store->mDirectory;
        store->mDirectoryScrambled = 1;
        if (IsWrongSaveMagic(store, directory) == FALSE) {
            ScrambleSaveDirectory(store, directory);
            checksum = ComputeSaveDirectoryCrc(store, directory);
            isMatch = directory->mCrc == checksum;
            if (isMatch != 0) {
                return SAVE_RESULT_OK;
            }
            return SAVE_RESULT_BAD_DATA;
        }
        return SAVE_RESULT_WRONG_MAGIC;
    }
    return SAVE_RESULT_READ_FAILED;
}

s32 GetErrorUnlessSaveFileReadable(SaveStore *store, SaveFileEntry *entry) {
    s32 offset;
    s32 isRead;
    offset = GetSaveCopyOffset(store, entry, 0, TRUE);
    isRead = ReadCardBackup(gCardBackup, entry->mOffset + offset, gSaveCheckBuffer, 4);
    if (isRead == 0) {
        return SAVE_RESULT_READ_FAILED;
    }
    return SAVE_RESULT_OK;
}

s32 ReadSaveCopyHeader(SaveStore *store, SaveFileEntry *entry, SaveCopyHeader *header, s32 copy, ...) {
    u8 isRead;
    s32 offset;
    offset = GetSaveCopyOffset(store, entry, copy, TRUE);
    isRead = ReadCardBackup(gCardBackup, entry->mOffset + offset, header, SAVE_COPY_HEADER_SIZE);
    if (isRead == 0) {
        return SAVE_RESULT_READ_FAILED;
    }
    return SAVE_RESULT_OK;
}

s32 ReadSaveBytes(SaveStore *store, s32 offset, s32 size, void *buffer, ...) {
    s32 isRead;
    isRead = ReadCardBackup(gCardBackup, offset, buffer, size);
    if (isRead == 0) {
        return SAVE_RESULT_READ_FAILED;
    }
    return SAVE_RESULT_OK;
}

// Reads and checks the header of one copy of a save file, and gives back the key for its data.
s32 LoadSaveCopyHeader(SaveStore *store, SaveFileEntry *entry, SaveCopyHeader *header, u32 *dataKey, s32 copy, ...) {
    s32 result;
    result = ReadSaveCopyHeader(store, entry, header, copy);
    if (result != SAVE_RESULT_OK) {
        return result;
    }
    // A copy with no key or no data counts as empty; other unexpected values mean it is damaged.
    if (header->mKey == 0) {
        return SAVE_RESULT_EMPTY_COPY;
    }
    if ((header->mKey & 1) == 0) {
        return SAVE_RESULT_BAD_DATA;
    }
    *dataKey = store->ScrambleCopyHeader(header);
    if (header->mHasData == 0) {
        return SAVE_RESULT_EMPTY_COPY;
    }
    if (header->mHasData != 1) {
        return SAVE_RESULT_BAD_DATA;
    }
    return result;
}

s32 LoadSaveCopyData(SaveStore *store, SaveFileEntry *entry, SaveCopyHeader *header, void *buffer, s32 dataKey,
                     s32 copy, ...) {
    u8 isValid;
    s32 offset;
    s32 result;
    offset = entry->mOffset + GetSaveCopyOffset(store, entry, copy, TRUE);
    result = ReadSaveBytes(store, offset + SAVE_COPY_HEADER_SIZE, entry->mDataSize, buffer);
    if (result == SAVE_RESULT_OK) {
        store->ScrambleData(dataKey, entry->mDataSize, buffer);
        isValid = IsDataCrcValid(store, header->mDataCrc, entry->mDataSize, buffer);
    }
    if (result != SAVE_RESULT_OK || isValid == 0) {
        if ((entry->mFlags & SAVE_FILE_MIRRORED) != 0) {
            offset = entry->mOffset + GetSaveCopyOffset(store, entry, copy, FALSE);
            result = ReadSaveBytes(store, offset, entry->mDataSize, buffer);
            if (result != SAVE_RESULT_OK) {
                return result;
            }
            store->ScrambleData(dataKey, entry->mDataSize, buffer);
            isValid = IsDataCrcValid(store, header->mDataCrc, entry->mDataSize, buffer);
            if (isValid == 0) {
                return SAVE_RESULT_BAD_DATA;
            }
        } else {
            if (result != SAVE_RESULT_OK) {
                return result;
            }
            return SAVE_RESULT_BAD_DATA;
        }
    }
    return SAVE_RESULT_OK;
}

void EraseSaveCopy(SaveStore *store, SaveFileEntry *entry, s32 copy, ...) {
    u8 blank[SAVE_COPY_HEADER_SIZE];
    s32 offset;
    offset = entry->mOffset + GetSaveCopyOffset(store, entry, copy, TRUE);
    MI_CpuFill8(blank, 0, SAVE_COPY_HEADER_SIZE);
    WriteCardBackup(gCardBackup, offset, blank, SAVE_COPY_HEADER_SIZE);
}

struct SaveFileCopyHeaderWords {
    u32 mFirstWords[4];
    u32 mLastWords[2];
};

// Reads the newest good copy and blanks a copy whose data fails to read.
s32 ReadSaveFileEntry(SaveStore *store, SaveFileEntry *entry, void *buffer, SaveCopyHeader *outHeader, ...) {
    s32 result;
    SaveCopyHeader *chosen;
    u32 firstKey;
    s32 firstResult;
    u32 secondKey;
    s32 secondResult;
    u32 singleKey;
    s32 singleResult;
    SaveCopyHeader first;
    SaveCopyHeader second;
    if (entry->mCopyCount > 1) {
        firstResult = LoadSaveCopyHeader(store, entry, &first, &firstKey, 0);
        secondResult = LoadSaveCopyHeader(store, entry, &second, &secondKey, 1);
        if (firstResult != SAVE_RESULT_OK) {
            if (secondResult != SAVE_RESULT_OK) {
                return secondResult;
            }
            result = LoadSaveCopyData(store, entry, &second, buffer, secondKey, 1);
            chosen = &second;
            if (result != SAVE_RESULT_OK) {
                EraseSaveCopy(store, entry, 1);
            }
        } else if (secondResult != SAVE_RESULT_OK) {
            result = LoadSaveCopyData(store, entry, &first, buffer, firstKey, 0);
            chosen = &first;
            if (result != SAVE_RESULT_OK) {
                EraseSaveCopy(store, entry, 0);
            }
        } else if (first.mSequence > second.mSequence) {
            result = LoadSaveCopyData(store, entry, &first, buffer, firstKey, 0);
            if (result != SAVE_RESULT_OK) {
                EraseSaveCopy(store, entry, 0);
                result = LoadSaveCopyData(store, entry, &second, buffer, secondKey, 1);
                chosen = &second;
                if (result != SAVE_RESULT_OK) {
                    EraseSaveCopy(store, entry, 1);
                }
            } else {
                chosen = &first;
            }
        } else {
            result = LoadSaveCopyData(store, entry, &second, buffer, secondKey, 1);
            if (result != SAVE_RESULT_OK) {
                EraseSaveCopy(store, entry, 1);
                result = LoadSaveCopyData(store, entry, &first, buffer, firstKey, 0);
                chosen = &first;
                if (result != SAVE_RESULT_OK) {
                    EraseSaveCopy(store, entry, 0);
                }
            } else {
                chosen = &second;
            }
        }
    } else {
        singleResult = LoadSaveCopyHeader(store, entry, &first, &singleKey, 0);
        if (singleResult != SAVE_RESULT_OK) {
            return singleResult;
        }
        chosen = &first;
        result = LoadSaveCopyData(store, entry, chosen, buffer, singleKey, 0);
    }
    if (result == SAVE_RESULT_OK) {
        if (outHeader != NULL) {
            *(SaveFileCopyHeaderWords *) outHeader = *(SaveFileCopyHeaderWords *) chosen;
        }
        return SAVE_RESULT_OK;
    }
    return result;
}

void OnSaveBodyWritten(SaveWriteJob *jobArg, ...) {
    SaveWriteJob *job = jobArg;
    if (WriteSaveDirectoryIfAsked(job) != FALSE) {
        job->mState = SAVE_JOB_IDLE;
    } else {
        job->mState = SAVE_JOB_FAILED;
    }
}

s32 WriteSaveCopyTail(SaveStore *store, SaveFileEntry *entry, u8 *data, s32 copy, ...) {
    s32 offset;
    s32 size;
    offset = entry->mOffset + GetSaveCopyOffset(store, entry, copy, TRUE);
    offset += SAVE_COPY_HEADER_SIZE;
    offset += entry->mDataSize - 64;
    size = 64;
    data = data + entry->mDataSize - 64;
    if (WriteCardBackup(gCardBackup, offset, data, size) == FALSE) {
        return SAVE_RESULT_WRITE_FAILED;
    }
    return SAVE_RESULT_OK;
}

static inline void StartSaveBodyWrite(CardBackup *device, s32 offset, void *data, s32 size, SaveStore *store) {
    WriteCardBackupAsync(device, offset, data, size - 64, OnSaveBodyWritten, &store->mWriteJob);
}

void WriteSaveCopyBodyAsync(SaveStore *store, SaveFileEntry *entry, void *data, s32 copy, s32 dataKey,
                            u8 writeDirectory, ...) {
    s32 offset;
    s32 size;
    store->mWriteJob.mOperation = SAVE_OPERATION_WRITE;
    offset = entry->mOffset + GetSaveCopyOffset(store, entry, copy, TRUE) + SAVE_COPY_HEADER_SIZE;
    size = entry->mDataSize;
    if (writeDirectory != 0) {
        store->mWriteJob.mWriteDirectory = 1;
    } else {
        store->mWriteJob.mWriteDirectory = 0;
    }
    store->ScrambleData(dataKey, size, data);
    store->mWriteJob.mState = SAVE_JOB_WRITING;
    StartSaveBodyWrite(gCardBackup, offset, data, size, store);
}

u32 SaveStore::MakeSaveScrambleKey() {
    return ((u32) OS_GetTick() & ~1) + 1;
}

u8 SaveStore::GetPackedDateTime(PackedDate *date, PackedTime *time) {
    s32 result;
    s32 dateWords[4];
    s32 timeWords[4];
    result = GetDateAndTime(dateWords, timeWords);
    if (result == 0) {
        date->mYear = dateWords[0];
        date->mMonth = dateWords[1];
        date->mDay = dateWords[2];
        time->mHour = timeWords[0];
        time->mMinute = timeWords[1];
        time->mSecond = timeWords[2];
        return TRUE;
    }
    return FALSE;
}

s32 PrepareSaveDirectory(SaveStore *store) {
    SaveDirectory *directory;
    u8 isRead;
    directory = GetSaveDirectory(store);
    if (directory == NULL) {
        return SAVE_RESULT_NO_DIRECTORY;
    }
    directory->mKey = store->MakeSaveScrambleKey();
    isRead = store->GetPackedDateTime(&directory->mDate, &directory->mTime);
    if (isRead == 0) {
        return SAVE_RESULT_CLOCK_FAILED;
    }
    if (directory->mSaveCount < 0xffff) {
        directory->mSaveCount++;
    }
    directory->mCrc = ComputeSaveDirectoryCrc(store, directory);
    ScrambleSaveDirectory(store, directory);
    return SAVE_RESULT_OK;
}

CardBackup *gCardBackup;
SaveStore *gSaveStore;

s32 WriteSaveDirectory(SaveStore *store) {
    s32 result;
    s32 offset;
    s32 secondOffset;
    result = PrepareSaveDirectory(store);
    if (result != SAVE_RESULT_OK) {
        return result;
    }
    offset = GetSaveDirectoryCopyOffset(store, 0);
    if (WriteCardBackup(gCardBackup, offset, store->mDirectory, store->mDirectorySize) != FALSE) {
        secondOffset = GetSaveDirectoryCopyOffset(store, 1);
        if (WriteCardBackup(gCardBackup, secondOffset, store->mDirectory, store->mDirectorySize) != FALSE) {
            return SAVE_RESULT_OK;
        }
        return SAVE_RESULT_WRITE_FAILED;
    }
    return SAVE_RESULT_WRITE_FAILED;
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
        return SAVE_RESULT_CLOCK_FAILED;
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
        return SAVE_RESULT_WRITE_FAILED;
    }
    return SAVE_RESULT_OK;
}

s32 WriteSaveCopyData(SaveStore *store, SaveFileEntry *entry, void *data, u32 copy, u32 key, ...) {
    s32 offset;
    store->ScrambleData(key, entry->mDataSize, data);
    offset = entry->mOffset + GetSaveCopyOffset(store, entry, copy, TRUE) + SAVE_COPY_HEADER_SIZE;
    if (WriteCardBackup(gCardBackup, offset, data, entry->mDataSize) == FALSE) {
        return SAVE_RESULT_WRITE_FAILED;
    }
    if ((entry->mFlags & SAVE_ENTRY_MIRRORED) != 0) {
        offset = entry->mOffset + GetSaveCopyOffset(store, entry, copy, FALSE);
        if (WriteCardBackup(gCardBackup, offset, data, entry->mDataSize) == FALSE) {
            return SAVE_RESULT_WRITE_FAILED;
        }
    }
    return SAVE_RESULT_OK;
}

BOOL WriteSaveDirectoryIfAsked(SaveWriteJob *jobArg, ...) {
    SaveWriteJob *job = jobArg;
    s32 result;
    if (job->mWriteDirectory == 0) {
        return TRUE;
    }
    if (CARD_GetResultCode() == BACKUP_RESULT_SUCCESS) {
        result = WriteSaveDirectory(gSaveStore);
        if (result == SAVE_RESULT_OK) {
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
    store->mWriteJob.mOperation = SAVE_OPERATION_WRITE;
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
        if (result == SAVE_RESULT_OK) {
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
        result = SAVE_RESULT_NOT_FOUND;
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
    if (status != SAVE_RESULT_OK) {
        status = LoadSaveDirectory(store, 1);
        if (status != SAVE_RESULT_OK) {
            status = FormatSaveStore(store);
            if (status != SAVE_RESULT_OK) {
                return status;
            }
            return SAVE_RESULT_NOT_FOUND;
        }
        offsetA = GetSaveDirectoryCopyOffset(store, 0);
        if (WriteCardBackup(gCardBackup, offsetA, store->mDirectory, store->mDirectorySize) == FALSE) {
            return SAVE_RESULT_WRITE_FAILED;
        }
    } else {
        status = LoadSaveDirectory(store, 1);
        if (status != SAVE_RESULT_OK) {
            status = LoadSaveDirectory(store, 0);
            if (status != SAVE_RESULT_OK) {
                return status;
            }
            offsetB = GetSaveDirectoryCopyOffset(store, 1);
            if (WriteCardBackup(gCardBackup, offsetB, store->mDirectory, store->mDirectorySize) == FALSE) {
                return SAVE_RESULT_WRITE_FAILED;
            }
        }
    }
    result = FindOldestSaveCopy(store, entry, &saveCount, &copy, &sequence);
    if (result != SAVE_RESULT_OK) {
        return result;
    }
    crc = GetCRC16(0, data, entry->mDataSize);
    offset = entry->mOffset + GetSaveCopyOffset(store, entry, copy, TRUE);
    writeResult = WriteSaveCopyHeader(store, offset, crc, saveCount, sequence, &key, 1, outHeader);
    if (writeResult != SAVE_RESULT_OK) {
        return SAVE_RESULT_WRITE_FAILED;
    }
    if (async == 0) {
        dataResult = WriteSaveCopyData(store, entry, data, copy, key);
        if (dataResult != SAVE_RESULT_OK) {
            return dataResult;
        }
    } else if (holdTail != 0) {
        WriteSaveCopyBodyAsync(store, entry, data, copy, key, FALSE);
        store->mTailCopy = copy;
    } else {
        WriteSaveCopyDataAsync(store, entry, data, copy, key, FALSE);
    }
    return SAVE_RESULT_OK;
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
    mWriteJob.mOperation = SAVE_OPERATION_NONE;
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
        return SAVE_RESULT_OK;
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
    store->mDirectorySize = store->RoundUpToPage(size);
    store->mDirectory = (SaveDirectory *) AllocArenaHeapBlock(gArenaHeaps, 0, store->mDirectorySize);
    result = LoadSaveDirectory(store, 0);
    if (result != SAVE_RESULT_OK) {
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
        return SAVE_RESULT_NO_DIRECTORY;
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
        span = store->RoundUpToPage(size + SAVE_COPY_HEADER_SIZE);
        if ((flags & SAVE_ENTRY_MIRRORED) != 0) {
            span += store->RoundUpToPage(size);
        }
        if (copies > 1) {
            span *= copies;
        }
        offset = FindSaveSpace(store, span);
        if (offset == 0) {
            return SAVE_RESULT_NO_SPACE;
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
            if (result != SAVE_RESULT_OK) {
                return result;
            }
        }
        crc = GetCRC16(0, data, entry->mDataSize);
        firstOffset = entry->mOffset + GetSaveCopyOffset(store, entry, 0, TRUE);
        writeResult = WriteSaveCopyHeader(store, firstOffset, crc, 0, copies, &key, 1, outHeader);
        if (writeResult != SAVE_RESULT_OK) {
            return writeResult;
        }
        if (async == 0) {
            dataResult = WriteSaveCopyData(store, entry, data, 0, key);
            if (dataResult != SAVE_RESULT_OK) {
                return dataResult;
            }
            headerResult = WriteSaveDirectory(store);
            return headerResult;
        } else {
            WriteSaveCopyDataAsync(store, entry, data, 0, key, TRUE);
            return SAVE_RESULT_OK;
        }
    } else {
        return SAVE_RESULT_NO_FREE_ENTRY;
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
        if (result != SAVE_RESULT_OK) {
            return result;
        }
    }
    return SAVE_RESULT_OK;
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

u32 SaveStore::RoundUpToPage(u32 size, ...) {
    u32 pageSize;
    u32 count;
    pageSize = GetBackupPageSize(gCardBackup);
    count = size / pageSize;
    if (size % pageSize != 0) {
        count++;
    }
    count = count * pageSize;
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
    blockSize = store->RoundUpToPage(entry->mDataSize + SAVE_COPY_HEADER_SIZE);
    copySpan = blockSize;
    if ((entry->mFlags & SAVE_ENTRY_MIRRORED) != 0) {
        copySpan += store->RoundUpToPage(entry->mDataSize);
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
                return SAVE_RESULT_OK;
            }
            switch (store->mWriteJob.mOperation) {
                case SAVE_OPERATION_WRITE:
                    return SAVE_RESULT_WRITE_FAILED;
                case SAVE_OPERATION_READ:
                    return SAVE_RESULT_READ_FAILED;
                default:
// Not a missing directory: a card error with no read or write recorded
                    return 8;
            }
            break;
        case SAVE_JOB_FAILED:
            switch (store->mWriteJob.mOperation) {
                case SAVE_OPERATION_WRITE:
                    return SAVE_RESULT_WRITE_FAILED;
                case SAVE_OPERATION_READ:
                    return SAVE_RESULT_READ_FAILED;
                default:
                    return 8;
            }
            break;
        default:
            return SAVE_RESULT_BUSY;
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
