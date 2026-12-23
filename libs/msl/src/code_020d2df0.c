#include "code_020d2df0.h"
#include "mbstring.h"
#include "code_020d2d28.h"
#include "code_020d2b04.h"
#include "wide_char_search.h"
#include "code_020d339c.h"
#include "code_020c6d70.h"
#include "code_020c615c.h"
#include "code_020c6258.h"

static char sTimeFormat[] = "%T";
static char sAmPmNames[] = "AM|PM";
static EncodingTable sEncodingTable = {func_020d339c, wctomb};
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
u8 *func_020d5948(u8 *a, const u8 *b, u32 c);

u32 WideCharToBytes(u8 *dest, u16 wide) {
    return sLocale.mEncoding->mFromWide((char *) dest, wide);
}

s32 func_020d32d8(u8 *dest, const u16 *source, u32 limit) {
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
        func_020d5948(dest + length, out, bytes);
        length += bytes;
        if (length > limit) {
            break;
        }
    }
    return length;
}

s32 func_020d31f0(FILE *file) {
    if (file == 0) {
        return func_020d2cb0();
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

u32 func_020d30c0(const u8 *source, u32 size, u32 count, FILE *file) {
    s32 slot;
    FileLock *lock;
    u32 result;
    s32 owner;
    if (file == &data_020f123c) {
        slot = 3;
    } else if (file == &data_020f1288) {
        slot = 4;
    } else {
        slot = 5;
    }
    lock = &data_020f9f98[slot];
    if (TryLockMutex(&lock->mMutex) == 0) {
        (&data_020f9f50.mUnk_00)[slot] = gThreadSystem.mUnk_04B->mId;
        (&data_020f9f74.mUnk_00)[slot] = 1;
    } else {
        owner = (&data_020f9f50.mUnk_00)[slot];
        if (owner == gThreadSystem.mUnk_04B->mId) {
            (&data_020f9f74.mUnk_00)[slot]++;
        } else {
            LockMutex(&lock->mMutex);
            (&data_020f9f50.mUnk_00)[slot] = gThreadSystem.mUnk_04B->mId;
            (&data_020f9f74.mUnk_00)[slot] = 1;
        }
    }
    result = FwriteBody(source, size, count, file);
    (&data_020f9f74.mUnk_00)[slot]--;
    if ((&data_020f9f74.mUnk_00)[slot] == 0) {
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
                func_020d3440(file->mBufferNext, source, chunk);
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

void ConvertNewlinesNop(u8 *a, u32 *b) {}
