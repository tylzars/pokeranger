#include "formatted_print_to_buffer_and_stream.h"
#include "Runtime/printf_formatting.h"
#include "stream_orientation_set_and_query.h"
#include "thread_creation_and_scheduling.h"
#include "program_exit_and_flush_all.h"
#include "reentrant_thread_mutex.h"
#include "stream_write_and_wide_string_conversion.h"
#include "memory_copy_fill_and_search.h"

s32 FormatPutFwrite(void *file, const char *source, s32 count) {
    s32 result = (s32) file;
    if (count != fwrite(source, 1, count, file)) {
        result = 0;
    }
    return result;
}

s32 FormatPutBuffer(void *target, const char *source, s32 count) {
    FormatPutTarget *putTarget = target;
    u32 writtenCount = putTarget->mWrittenCount;
    u32 copyCount = count;
    if (writtenCount + copyCount > putTarget->mSize) {
        copyCount = putTarget->mSize - writtenCount;
    }
    memcpy(putTarget->mBuffer + writtenCount, source, copyCount);
    putTarget->mWrittenCount = putTarget->mWrittenCount + copyCount;
    return 1;
}

int printf(const char *format, ...) {
    int result;
    if (fwide(&gStdioFiles[1], -1) >= 0) {
        return -1;
    }
    if (TryLockMutex(&gLockMutexes[3].mMutex) == 0) {
        gLockOwnerThreadIds[3] = gThreadSystem.mUnk_04B->mId;
        gLockHoldCounts[3] = 1;
    } else if (gLockOwnerThreadIds[3] == gThreadSystem.mUnk_04B->mId) {
        gLockHoldCounts[3] = gLockHoldCounts[3] + 1;
    } else {
        LockMutex(&gLockMutexes[3].mMutex);
        gLockOwnerThreadIds[3] = gThreadSystem.mUnk_04B->mId;
        gLockHoldCounts[3] = 1;
    }
    result = FormatToWriter(FormatPutFwrite, &gStdioFiles[1], format, (u8 *) (((int) &format & ~3) + 4));
    gLockHoldCounts[3] = gLockHoldCounts[3] - 1;
    if (gLockHoldCounts[3] == 0) {
        UnlockMutex(&gLockMutexes[3].mMutex);
    }
    return result;
}

int vsnprintf(char *buffer, size_t size, const char *format, u8 *args) {
    FormatPutTarget target;
    int length;
    target.mBuffer = buffer;
    target.mSize = size;
    target.mWrittenCount = 0;
    length = FormatToWriter(FormatPutBuffer, &target, format, args);
    if (buffer != 0) {
        if ((u32) length < size) {
            buffer[length] = 0;
        } else if (size != 0) {
            (buffer + size)[-1] = 0;
        }
    }
    return length;
}

int sprintf(char *buf, const char *fmt, ...) {
    return vsnprintf(buf, -1, fmt, (u8 *) (((int) &fmt & ~3) + 4));
}
