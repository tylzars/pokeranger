#include "main/code_020b447c.h"

#pragma thumb on
#pragma optimization_level 0

BOOL SeekFileFromStart(CompressibleFile *file, s32 offset, ...) {
    u32 isDone;
    if ((isDone = SeekFile(file, offset, 0)) != 0) {
        return TRUE;
    }
    return FALSE;
}
