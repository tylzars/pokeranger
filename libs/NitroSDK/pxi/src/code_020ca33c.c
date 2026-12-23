#include "code_020ca33c.h"
#include "code_020c6258.h"
#include "file_command_handlers.h"
#include "code_020ca51c.h"
#include "code_020ca5c8.h"
#include "callees_020ca000.h"

static s32 (*const gFileCommandHandlers[9])(FSFile *) = {ReadAtFilePosition,       WriteAtFilePosition,         SetFileDirectory,
                                                         ReadNextDirectoryItem,       FindEntryByPath,         BuildFullPath,
                                                         OpenFileFastCommand, OpenFileDirectCommand, CloseFileCommand};

s32 TranslateCommand(FSFile *file, u32 command) {
    s32 result;
    FSArchive *arc = file->mArc;
    u32 commandBit = 1 << command;
    u32 enabled;

    if (((file->mStat & FILE_STATUS_BIT_SYNC) ? 1 : 0) != 0) {
        arc->mFlag |= 0x200;
    } else {
        arc->mFlag |= 0x100;
    }
    if ((arc->mProcFlag & commandBit) != 0) {
        result = arc->mProc(file, command);
        switch (result) {
            case 0:
            case 1:
            case 4:
                file->mError = result;
                break;
            case 8:
                arc->mProcFlag &= ~commandBit;
                result = 7;
                break;
        }
    } else {
        result = 7;
    }
    if (result == 7) {
        result = gFileCommandHandlers[command](file);
    }
    if (result == 6) {
        if (((file->mStat & FILE_STATUS_BIT_SYNC) ? 1 : 0) != 0) {
            enabled = OS_DisableInterrupts();
            while ((arc->mFlag & 0x200) != 0) {
                SleepThread(&arc->mSyncQ);
            }
            result = file->mError;
            OS_RestoreInterrupts(enabled);
        }
    } else if (((file->mStat & FILE_STATUS_BIT_SYNC) ? 1 : 0) != 0) {
        arc->mFlag &= ~0x200;
        file->mError = result;
    } else {
        arc->mFlag &= ~0x100;
        FSi_ReleaseCommand(file, result);
    }
    return result;
}
