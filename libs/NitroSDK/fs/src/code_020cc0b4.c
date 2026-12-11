#include "code_020cc0b4.h"

// Archive callback that rejects every command.
s32 FSi_EmptyArchiveProc(FSFile *file, u32 command) {
    return ARCHIVE_RESULT_UNSUPPORTED;
}
