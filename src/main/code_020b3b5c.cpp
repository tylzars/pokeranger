#include "main/code_020b3b5c.h"
#include "main/code_020b2c1c.h"
#include "code_020c7d94.h"
#include "cpu_copy_fill_2.h"
#include "code_020cf220.h"

#pragma thumb on
static u32 gSaveProbeBuffer[2];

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
        result = ProbeSaveFileEntry(gSaveStore, ref->mEntry);
        if (result == 0) {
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
        if (result == 0) {
            ref->mHasSavedStamp = 1;
            ref->mSavedTime = header.mTime;
            ref->mSavedDate = header.mDate;
        }
        return result;
    }
    return 9;
}

enum Unk020b4334A { Unk020b4334A_0 };

static inline s32 CallWriteSaveFileEntry(enum Unk020b4334A store, SaveFileRef *ref, void *data, u8 isAsync, u8 isSplit,
                                         SaveCopyHeader *header) {
    return WriteSaveFileEntry((SaveStore *) store, ref->mEntry, data, isAsync, isSplit, header);
}

BOOL WriteSaveFileRef(SaveFileRef *ref, void *data, u8 isAsync, ...) {
    s32 result;
    SaveCopyHeader header;
    if (ref->mEntry != NULL) {
        result = CallWriteSaveFileEntry((enum Unk020b4334A) gSaveStore, ref, data, isAsync, FALSE, &header);
        if (result == 0) {
            ref->mHasSavedStamp = 1;
            ref->mSavedTime = header.mTime;
            ref->mSavedDate = header.mDate;
            return TRUE;
        }
    }
    return FALSE;
}

enum Unk020b42e8A { Unk020b42e8A_0 };

static inline s32 CallSplitWriteSaveFileEntry(enum Unk020b42e8A store, SaveFileRef *ref, void *data, u8 isAsync,
                                              u8 isSplit, SaveCopyHeader *header) {
    return WriteSaveFileEntry((SaveStore *) store, ref->mEntry, data, isAsync, isSplit, header);
}

// Leaves the last 64 bytes out; WriteSaveFileRefTail writes them.
BOOL WriteSaveFileRefExceptTail(SaveFileRef *ref, void *data, ...) {
    s32 result;
    SaveCopyHeader header;
    if (ref->mEntry != NULL) {
        result = CallSplitWriteSaveFileEntry((enum Unk020b42e8A) gSaveStore, ref, data, TRUE, TRUE, &header);
        if (result == 0) {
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
        if (result == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL EraseSaveFileRef(SaveFileRef *ref) {
    s32 result;
    if (ref->mEntry != NULL) {
        result = EraseSaveFileEntry(gSaveStore, ref->mEntry);
        if (result == 0) {
            ref->mHasSavedStamp = 0;
            return TRUE;
        }
    }
    return FALSE;
}

enum Unk020b4224A { Unk020b4224A_0 };

static inline s32 CallCreateSaveFileEntry(enum Unk020b4224A store, const char *name, u32 size, void *data, s32 copies,
                                          u16 flags, u8 isAsync, SaveCopyHeader *header) {
    return CreateSaveFileEntry((SaveStore *) store, name, size, data, copies, flags, isAsync, header);
}

BOOL CreateSaveFileRef(SaveFileRef *ref, const char *name, void *data, u32 size, s32 copies, u16 flags, u8 isAsync,
                       ...) {
    s32 result;
    SaveCopyHeader header;
    result = CallCreateSaveFileEntry((enum Unk020b4224A) gSaveStore, name, size, data, copies, flags, isAsync, &header);
    if (result == 0) {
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

s32 LoadSaveDirectory(SaveStore *store, s32 copy, ...) {
    u8 isMatch;
    SaveDirectory *directory;
    s32 offset;
    s32 checksum;
    offset = GetSaveDirectoryCopyOffset(store, copy);
    if (ReadCardBackup(gCardBackup, offset, store->mDirectory, store->mDirectorySize) != 0) {
        directory = store->mDirectory;
        store->mDirectoryScrambled = 1;
        if (IsWrongSaveMagic(store, directory) == 0) {
            ScrambleSaveDirectory(store, directory);
            checksum = ComputeSaveDirectoryCrc(store, directory);
            isMatch = directory->mCrc == checksum;
            if (isMatch != 0) {
                return 0;
            }
            return 6;
        }
        return 2;
    }
    return 4;
}

s32 ProbeSaveFileEntry(SaveStore *store, SaveFileEntry *entry) {
    s32 offset;
    s32 isRead;
    offset = GetSaveCopyOffset(store, entry, 0, TRUE);
    isRead = ReadCardBackup(gCardBackup, entry->mOffset + offset, gSaveProbeBuffer, 4);
    if (isRead == 0) {
        return 4;
    }
    return 0;
}

s32 ReadSaveCopyHeader(SaveStore *store, SaveFileEntry *entry, void *header, s32 copy, ...) {
    u8 isRead;
    s32 offset;
    offset = GetSaveCopyOffset(store, entry, copy, TRUE);
    isRead = ReadCardBackup(gCardBackup, entry->mOffset + offset, header, SAVE_COPY_HEADER_SIZE);
    if (isRead == 0) {
        return 4;
    }
    return 0;
}

s32 ReadSaveBytes(SaveStore *store, s32 offset, s32 size, void *buffer, ...) {
    s32 isRead;
    isRead = ReadCardBackup(gCardBackup, offset, buffer, size);
    if (isRead == 0) {
        return 4;
    }
    return 0;
}

s32 LoadSaveCopyHeader(SaveStore *store, SaveFileEntry *entry, SaveCopyHeader *header, u32 *dataKey, s32 copy, ...) {
    s32 result;
    result = ReadSaveCopyHeader(store, entry, header, copy);
    if (result != 0) {
        return result;
    }
    if (header->mKey == 0) {
        return 3;
    }
    if ((header->mKey & 1) == 0) {
        return 6;
    }
    *dataKey = ScrambleCopyHeader(store, header);
    if (header->mHasData == 0) {
        return 3;
    }
    if (header->mHasData != 1) {
        return 6;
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
    if (result == 0) {
        ScrambleData(store, dataKey, entry->mDataSize, buffer);
        isValid = IsDataCrcValid(store, header->mDataCrc, entry->mDataSize, buffer);
    }
    if (result != 0 || isValid == 0) {
        if ((entry->mFlags & SAVE_FILE_MIRRORED) != 0) {
            offset = entry->mOffset + GetSaveCopyOffset(store, entry, copy, FALSE);
            result = ReadSaveBytes(store, offset, entry->mDataSize, buffer);
            if (result != 0) {
                return result;
            }
            ScrambleData(store, dataKey, entry->mDataSize, buffer);
            isValid = IsDataCrcValid(store, header->mDataCrc, entry->mDataSize, buffer);
            if (isValid == 0) {
                return 6;
            }
        } else {
            if (result != 0) {
                return result;
            }
            return 6;
        }
    }
    return 0;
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
    u32 chosen;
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
        if (firstResult != 0) {
            if (secondResult != 0) {
                return secondResult;
            }
            result = LoadSaveCopyData(store, entry, &second, buffer, secondKey, 1);
            chosen = (u32) &second;
            if (result != 0) {
                EraseSaveCopy(store, entry, 1);
            }
        } else if (secondResult != 0) {
            result = LoadSaveCopyData(store, entry, &first, buffer, firstKey, 0);
            chosen = (u32) &first;
            if (result != 0) {
                EraseSaveCopy(store, entry, 0);
            }
        } else if (first.mSequence > second.mSequence) {
            result = LoadSaveCopyData(store, entry, &first, buffer, firstKey, 0);
            if (result != 0) {
                EraseSaveCopy(store, entry, 0);
                result = LoadSaveCopyData(store, entry, &second, buffer, secondKey, 1);
                chosen = (u32) &second;
                if (result != 0) {
                    EraseSaveCopy(store, entry, 1);
                }
            } else {
                chosen = (u32) &first;
            }
        } else {
            result = LoadSaveCopyData(store, entry, &second, buffer, secondKey, 1);
            if (result != 0) {
                EraseSaveCopy(store, entry, 1);
                result = LoadSaveCopyData(store, entry, &first, buffer, firstKey, 0);
                chosen = (u32) &first;
                if (result != 0) {
                    EraseSaveCopy(store, entry, 0);
                }
            } else {
                chosen = (u32) &second;
            }
        }
    } else {
        singleResult = LoadSaveCopyHeader(store, entry, &first, &singleKey, 0);
        if (singleResult != 0) {
            return singleResult;
        }
        chosen = (u32) &first;
        result = LoadSaveCopyData(store, entry, (SaveCopyHeader *) chosen, buffer, singleKey, 0);
    }
    if (result == 0) {
        if (outHeader != NULL) {
            *(SaveFileCopyHeaderWords *) outHeader = *(SaveFileCopyHeaderWords *) chosen;
        }
        return 0;
    }
    return result;
}

void OnSaveBodyWritten(void *jobArg, ...) {
    SaveWriteJob *job = (SaveWriteJob *) jobArg;
    if (WriteSaveDirectoryIfAsked(job) != 0) {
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
    if (WriteCardBackup(gCardBackup, offset, data, size) == 0) {
        return 5;
    }
    return 0;
}

enum Unk020b3c88A { Unk020b3c88A_0 };

static inline void StartSaveBodyWrite(enum Unk020b3c88A device, s32 offset, void *data, s32 size, SaveStore *store) {
    WriteCardBackupAsync((CardBackup *) device, offset, data, size - 64, OnSaveBodyWritten, &store->mWriteJob);
}

void WriteSaveCopyBodyAsync(SaveStore *store, SaveFileEntry *entry, void *data, s32 copy, s32 dataKey,
                            u8 writeDirectory, ...) {
    s32 offset;
    s32 size;
    store->mWriteJob.mOperation = 2;
    offset = entry->mOffset + GetSaveCopyOffset(store, entry, copy, TRUE) + SAVE_COPY_HEADER_SIZE;
    size = entry->mDataSize;
    if (writeDirectory != 0) {
        store->mWriteJob.mWriteDirectory = 1;
    } else {
        store->mWriteJob.mWriteDirectory = 0;
    }
    ScrambleData(store, dataKey, size, data);
    store->mWriteJob.mState = SAVE_JOB_WRITING;
    StartSaveBodyWrite((enum Unk020b3c88A) gCardBackup, offset, data, size, store);
}

u32 MakeSaveScrambleKey(void *store) {
    return ((u32) OS_GetTick() & ~1) + 1;
}

u8 GetPackedDateTime(void *store, PackedDate *date, PackedTime *time) {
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
        return 8;
    }
    directory->mKey = MakeSaveScrambleKey(store);
    isRead = GetPackedDateTime(store, &directory->mDate, &directory->mTime);
    if (isRead == 0) {
        return 7;
    }
    if (directory->mSaveCount < 0xffff) {
        directory->mSaveCount++;
    }
    directory->mCrc = ComputeSaveDirectoryCrc(store, directory);
    ScrambleSaveDirectory(store, directory);
    return 0;
}
