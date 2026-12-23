#include "stream_write_and_wide_string_conversion.h"
#include "wide_char_to_byte.h"
#include "program_exit_and_flush_all.h"
#include "stream_orientation_set_and_query.h"
#include "memory_copy_fill_and_search.h"
#include "reentrant_thread_mutex.h"
#include "thread_creation_and_scheduling.h"

static char sTimeFormat[] = "%T";
static char sAmPmNames[] = "AM|PM";
static EncodingTable sEncodingTable = {MbtowcSingleByte, wctomb};
static char sDateFormat[] = "%m/%d/%y";
static char sTwelveHourFormat[] = "%I:%M:%S %p";
static char sDateTimeFormat[] = "%a %b %e %T %Y";
static char sDayNames[] = "Sun|Sunday|Mon|Monday|Tue|Tuesday|Wed|Wednesday|Thu|Thursday|Fri|Friday|Sat|Saturday";
static u16 sLetterSortWeights[58] = {
    2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32, 34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 0,  0,  0,
    0, 0, 0, 1, 3,  5,  7,  9,  11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31, 33, 35, 37, 39, 41, 43, 45, 47, 49, 51,
};
static char sMonthNames[] =
    "Jan|January|Feb|February|Mar|March|Apr|April|May|May|Jun|June|Jul|July|Aug|August|Sep|September|Oct|October|"
    "Nov|November|Dec|December";
static LocaleTime sLocaleTime = {
    sAmPmNames, sDateTimeFormat, sTwelveHourFormat, sDateFormat, sTimeFormat, sDayNames, sMonthNames, "",
};
static LocaleCollate sLocaleCollate = {'A', 58, 0, sLetterSortWeights};
static LocaleTables sLocale = {&sLocaleTime, &sLocaleCollate, &sEncodingTable};
u8 *strncpy(u8 *a, const u8 *b, u32 c);

u32 WideCharToBytes(u8 *dest, u16 wide) {
    return sLocale.mEncoding->mFromWide((char *) dest, wide);
}

s32 wcstombs(u8 *dest, const u16 *source, u32 limit) {
    u32 length;
    u32 bytes;
    u8 temp[4];
    u8 *out;

    length = 0;
    if (dest == 0 || source == 0) {
        return 0;
    }
    out = temp;
    while (1) {
        if (*source == 0) {
            dest[length] = 0;
            break;
        }
        bytes = WideCharToBytes(out, *source++);
        if (length + bytes > limit) {
            break;
        }
        strncpy(dest + length, out, bytes);
        length += bytes;
        if (length > limit) {
            break;
        }
    }
    return length;
}

s32 fflush(FILE *file) {
    if (file == 0) {
        return FflushAll();
    }
    if (file->mFailed != 0 || file->mKind == 0) {
        return -1;
    }
    if (file->mWriteMode == 1) {
        return 0;
    }
    if (file->mWriteState >= 3) {
        file->mWriteState = 2;
    }
    if (file->mWriteState == 2) {
        file->mBufferRemaining = 0;
    }
    if (file->mWriteState != 1) {
        file->mWriteState = 0;
        return 0;
    }
    if (FileFlushBuffer(file, 0) != 0) {
        file->mFailed = 1;
        file->mBufferRemaining = 0;
        return -1;
    }
    file->mWriteState = 0;
    file->mPosition = 0;
    file->mBufferRemaining = 0;
    return 0;
}

u32 fwrite(const u8 *source, u32 size, u32 count, FILE *file) {
    s32 slot;
    FileLock *lock;
    u32 result;
    s32 owner;
    if (file == &gStdioFiles[1]) {
        slot = 3;
    } else if (file == &gStdioFiles[2]) {
        slot = 4;
    } else {
        slot = 5;
    }
    lock = &gLockMutexes[slot];
    if (TryLockMutex(&lock->mMutex) == 0) {
        gLockOwnerThreadIds[slot] = gThreadSystem.mUnk_04B->mId;
        gLockHoldCounts[slot] = 1;
    } else {
        owner = gLockOwnerThreadIds[slot];
        if (owner == gThreadSystem.mUnk_04B->mId) {
            gLockHoldCounts[slot]++;
        } else {
            LockMutex(&lock->mMutex);
            gLockOwnerThreadIds[slot] = gThreadSystem.mUnk_04B->mId;
            gLockHoldCounts[slot] = 1;
        }
    }
    result = FwriteBody(source, size, count, file);
    gLockHoldCounts[slot]--;
    if (gLockHoldCounts[slot] == 0) {
        UnlockMutex(&lock->mMutex);
    }
    return result;
}

u32 FwriteBody(const u8 *source, u32 size, u32 count, FILE *file) {
    u32 remaining;
    u32 written;
    s32 buffered;
    u32 chunk;
    u8 *newline;
    s32 nl;
    u32 *countOut;
    u8 *oldBuffer;
    u32 oldSize;
    if (fwide(file, 0) == 0) {
        fwide(file, -1);
    }
    remaining = size * count;
    if (remaining == 0 || file->mFailed != 0 || file->mKind == 0) {
        return 0;
    }
    if (file->mKind == 2) {
        WriteHookNop();
    }
    buffered = 1;
    if (file->mNoNewlineConversion != 0) {
        if (file->mBufferMode != 2 && file->mBufferMode != 1) {
            buffered = 0;
        }
    }
    if (file->mWriteState == 0 && (file->mWriteMode & 2) != 0) {
        file->mWriteState = 1;
        FileResetBuffer(file);
    }
    if (file->mWriteState != 1) {
        file->mFailed = 1;
        file->mBufferRemaining = 0;
        return 0;
    }
    written = 0;
    if (remaining != 0 && (file->mBufferNext != file->mBuffer || buffered != 0)) {
        file->mBufferRemaining = file->mBufferSize - (file->mBufferNext - file->mBuffer);
        nl = 10;
        countOut = 0;
        do {
            newline = 0;
            chunk = file->mBufferRemaining;
            if (chunk > remaining) {
                chunk = remaining;
            }
            if (file->mBufferMode == 1 && chunk != 0) {
                newline = MemChrBackward(source, nl, chunk);
                if (newline != 0) {
                    chunk = newline + 1 - source;
                }
            }
            if (chunk != 0) {
                memcpy(file->mBufferNext, source, chunk);
                source += chunk;
                remaining -= chunk;
                file->mBufferNext += chunk;
                file->mBufferRemaining -= chunk;
            }
            if (file->mBufferRemaining == 0 || newline != 0 || file->mBufferMode == 0) {
                if (FileFlushBuffer(file, countOut) != 0) {
                    file->mFailed = 1;
                    remaining = 0;
                    file->mBufferRemaining = 0;
                    break;
                }
            }
            written += chunk;
        } while (remaining != 0 && buffered != 0);
    }
    if (remaining != 0 && buffered == 0) {
        oldBuffer = file->mBuffer;
        oldSize = file->mBufferSize;
        file->mBuffer = (u8 *) source;
        file->mBufferSize = remaining;
        file->mBufferNext = (u8 *) source + remaining;
        if (FileFlushBuffer(file, &chunk) != 0) {
            file->mFailed = 1;
            file->mBufferRemaining = 0;
        } else {
            written += chunk;
        }
        file->mBuffer = oldBuffer;
        file->mBufferSize = oldSize;
        FileResetBuffer(file);
        file->mBufferRemaining = 0;
    }
    if (file->mBufferMode != 2) {
        file->mBufferRemaining = 0;
    }
    return written / size;
}

void ConvertNewlinesNop(u8 *buffer, u32 *remaining) {}

void FileResetBuffer(FILE *stream) {
    stream->mBufferNext = stream->mBuffer;
    stream->mBufferRemaining = stream->mBufferSize;
    stream->mBufferRemaining = stream->mBufferRemaining - (stream->mPosition & stream->mPositionMask);
    stream->mBufferStartPosition = stream->mPosition;
}

// Writes the buffered bytes of a file and resets the buffer.
s32 FileFlushBuffer(FILE *file, u32 *written) {
    s32 result;
    s32 pending;

    pending = (s32) file->mBufferNext - (s32) file->mBuffer;
    if (pending != 0) {
        file->mBufferRemaining = pending;
        if (file->mNoNewlineConversion == 0) {
            ConvertNewlinesNop(file->mBuffer, &file->mBufferRemaining);
        }
        result =
            file->mWriteFunc(file->mWriteFuncFirstArg, file->mBuffer, &file->mBufferRemaining, file->mWriteFuncLastArg);
        if (written != 0) {
            *written = file->mBufferRemaining;
        }
        if (result != 0) {
            return result;
        }
        file->mPosition += file->mBufferRemaining;
    }
    FileResetBuffer(file);
    return 0;
}
