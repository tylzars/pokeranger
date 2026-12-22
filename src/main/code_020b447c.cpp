#include "main/code_020b447c.h"

#pragma thumb on
#pragma optimization_level 0

BOOL func_020b447c(FSFile *file, ...) {
    u32 isDone;
    if ((isDone = func_020cb8fc(*(FSFile **) &file, *(s32 *) (&file + 1), 0)) != 0) {
        return TRUE;
    }
    return FALSE;
}
