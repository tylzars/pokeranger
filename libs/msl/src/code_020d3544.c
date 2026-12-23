#include "code_020d3544.h"
#include "main/code_020d3740.h"
#include "wide_char_search.h"
#include "sound_archive_load.h"
#include "code_020c615c.h"
#include "code_020c6258.h"
#include "code_020d2b04.h"
#include "code_020c6d70.h"
#include "code_020d2df0.h"
#include "code_020d2b04.h"
#include "code_020d339c.h"

#pragma thumb off

s32 FormatPutFwrite(void *a, u8 *b, s32 c) {
    s32 r = (s32) a;
    if (c != (u32) fwrite(b, 1, c, a)) {
        r = 0;
    }
    return r;
}

s32 FormatPutBuffer(void *a, u8 *b, s32 c) {
    FormatPutTarget *s = a;
    u32 p = s->mWrittenCount;
    u32 n = c;
    if (p + n > s->mSize) {
        n = s->mSize - p;
    }
    memcpy(s->mBuffer + p, b, n);
    s->mWrittenCount = s->mWrittenCount + n;
    return 1;
}

int printf(u8 *a, ...) {
    int r;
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
    r = FormatToWriter(FormatPutFwrite, &gStdioFiles[1], a, (u8 *) (((int) &a & ~3) + 4));
    gLockHoldCounts[3] = gLockHoldCounts[3] - 1;
    if (gLockHoldCounts[3] == 0) {
        UnlockMutex(&gLockMutexes[3].mMutex);
    }
    return r;
}

int vsnprintf(char *a, u32 b, const char *c, u8 *d) {
    FormatPutTarget s;
    int r;
    s.mBuffer = a;
    s.mSize = b;
    s.mWrittenCount = 0;
    r = FormatToWriter(FormatPutBuffer, &s, (u8 *) c, d);
    if (a != 0) {
        if ((u32) r < b) {
            a[r] = 0;
        } else if (b != 0) {
            (a + b)[-1] = 0;
        }
    }
    return r;
}
