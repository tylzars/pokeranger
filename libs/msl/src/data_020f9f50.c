#include "types.h"
#include "code_020d2b04.h"
#include "code_020d2df0.h"

s32 gLockHoldCounts[9];
s32 gLockOwnerThreadIds[9];
FileLock gLockMutexes[9];
u8 gStdinBuffer[0x100];
u8 gStdoutBuffer[0x100];
u8 gStderrBuffer[0x100];
