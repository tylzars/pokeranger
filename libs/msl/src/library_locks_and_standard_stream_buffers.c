#include "types.h"
#include "program_exit_and_flush_all.h"
#include "stream_write_and_wide_string_conversion.h"

s32 gLockHoldCounts[9];
s32 gLockOwnerThreadIds[9];
FileLock gLockMutexes[9];
u8 gStdinBuffer[0x100];
u8 gStdoutBuffer[0x100];
u8 gStderrBuffer[0x100];
