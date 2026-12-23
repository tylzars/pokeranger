#include "main/code_020b447c.h"

#pragma thumb on
#pragma optimization_level 0

BOOL SeekFileFromStart(CompressibleFile *file, ...) {
    u32 isDone;
    if ((isDone = SeekFile(*(CompressibleFile **) &file, *(s32 *) (&file + 1), 0)) != 0) {
        return TRUE;
    }
    return FALSE;
}
