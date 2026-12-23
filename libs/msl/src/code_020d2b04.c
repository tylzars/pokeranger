#include "code_020d2b04.h"
#include "code_020d2df0.h"
#include "code_020c6d70.h"
#include "code_020c6e34.h"
#include "code_020c6ea4.h"
#include "code_020c615c.h"
#include "code_020c6258.h"

static void (*gExitTailCallback)(void);
static s32 gAborted;
static void (*gExitCallback)(void);
static s32 gExitFunctionCount;
static void (*gExitFunctions[64])(void);

extern u8 gStderrBuffer[];
extern u8 gStdoutBuffer[];
extern u8 gStdinBuffer[];

int _Z11ReadSwiLineiPhPj(s32 fileHandle, u8 *buffer, u32 *countPtr);
int _Z13WriteSwiBytesiPhPj(s32 fileHandle, u8 *buffer, u32 *countPtr);
int _Z14CloseSwiStreamv(void);

FILE gStdioFiles[3] = {{
                           0,
                           0,
                           FILE_MODE_READ,
                           FILE_BUFFER_MODE_LINE,
                           FILE_KIND_WITH_WRITE_HOOK,
                           0,
                           0,
                           0,
                           FILE_STATE_IDLE,
                           0,
                           0,
                           0,
                           {0},
                           0,
                           gStdinBuffer,
                           0x100,
                           gStdinBuffer,
                           0,
                           0,
                           0,
                           0,
                           0,
                           (FileReadFunc) _Z11ReadSwiLineiPhPj,
                           (FileWriteFunc) _Z13WriteSwiBytesiPhPj,
                           (FileCloseFunc) _Z14CloseSwiStreamv,
                           0,
                       },
                       {
                           1,
                           0,
                           FILE_MODE_WRITE,
                           FILE_BUFFER_MODE_LINE,
                           FILE_KIND_WITH_WRITE_HOOK,
                           0,
                           0,
                           0,
                           FILE_STATE_IDLE,
                           0,
                           0,
                           0,
                           {0},
                           0,
                           gStdoutBuffer,
                           0x100,
                           gStdoutBuffer,
                           0,
                           0,
                           0,
                           0,
                           0,
                           (FileReadFunc) _Z11ReadSwiLineiPhPj,
                           (FileWriteFunc) _Z13WriteSwiBytesiPhPj,
                           (FileCloseFunc) _Z14CloseSwiStreamv,
                           0,
                       },
                       {
                           2,
                           0,
                           FILE_MODE_WRITE,
                           FILE_BUFFER_MODE_NONE,
                           FILE_KIND_WITH_WRITE_HOOK,
                           0,
                           0,
                           0,
                           FILE_STATE_IDLE,
                           0,
                           0,
                           0,
                           {0},
                           0,
                           gStderrBuffer,
                           0x100,
                           gStderrBuffer,
                           0,
                           0,
                           0,
                           0,
                           0,
                           (FileReadFunc) _Z11ReadSwiLineiPhPj,
                           (FileWriteFunc) _Z13WriteSwiBytesiPhPj,
                           (FileCloseFunc) _Z14CloseSwiStreamv,
                           0,
                       }};

void ExitBySwi(void);
void RunGlobalDestructors(void);
s32 raise(s32 a);

s32 FflushAll(void) {
    s32 result;
    s32 i;
    FILE *file;

    result = 0;
    i = 1;
    file = gStdioFiles;
    do {
        if (file->mKind != 0) {
            if (fflush(file) != 0) {
                result = -1;
            }
        }
        file = (i < 3) ? &gStdioFiles[i++] : 0;
    } while (file != 0);
    return result;
}

void abort(void) {
    raise(1);
    gAborted = 1;
    exit(1);
}

void exit(s32 status) {
    if (gAborted == 0) {
        RunGlobalDestructors();
        if (gExitCallback != 0) {
            gExitCallback();
            gExitCallback = 0;
        }
    }
    ExitTail(status);
}

void ExitTail(s32 status) {
    if (TryLockMutex(&gLockMutexes[0].mMutex) == 0) {
        gLockOwnerThreadIds[0] = gThreadSystem.mUnk_04B->mId;
        gLockHoldCounts[0] = 1;
    } else if (gLockOwnerThreadIds[0] == gThreadSystem.mUnk_04B->mId) {
        gLockHoldCounts[0]++;
    } else {
        LockMutex(&gLockMutexes[0].mMutex);
        gLockOwnerThreadIds[0] = gThreadSystem.mUnk_04B->mId;
        gLockHoldCounts[0] = 1;
    }
    while (gExitFunctionCount > 0) {
        gExitFunctions[--gExitFunctionCount]();
    }
    if (--gLockHoldCounts[0] == 0) {
        UnlockMutex(&gLockMutexes[0].mMutex);
    }
    if (gExitTailCallback != 0) {
        gExitTailCallback();
        gExitTailCallback = 0;
    }
    fflush(0);
    ExitBySwi();
}
