#include "code_020ca33c.h"
#include "code_020c6258.h"
#include "file_command_handlers.h"
#include "code_020ca51c.h"
#include "code_020ca5c8.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

static s32 (*const gFileCommandHandlers[9])(FSFile *) = {func_020cad84,       func_020cad4c,         func_020cacb4,
                                                         func_020caba4,       func_020ca988,         func_020ca5c8,
                                                         OpenFileFastCommand, OpenFileDirectCommand, CloseFileCommand};

s32 TranslateCommand(FSFile *a, u32 b) {
    s32 r;
    FSArchive *c = a->mArc;
    u32 m = 1 << b;
    u32 s;

    if (((a->mStat & FILE_STATUS_BIT_SYNC) ? 1 : 0) != 0) {
        c->mFlag |= 0x200;
    } else {
        c->mFlag |= 0x100;
    }
    if ((c->mProcFlag & m) != 0) {
        r = c->mProc(a, b);
        switch (r) {
            case 0:
            case 1:
            case 4:
                a->mError = r;
                break;
            case 8:
                c->mProcFlag &= ~m;
                r = 7;
                break;
        }
    } else {
        r = 7;
    }
    if (r == 7) {
        r = gFileCommandHandlers[b](a);
    }
    if (r == 6) {
        if (((a->mStat & FILE_STATUS_BIT_SYNC) ? 1 : 0) != 0) {
            s = OS_DisableInterrupts();
            while ((c->mFlag & 0x200) != 0) {
                SleepThread(&c->mSyncQ);
            }
            r = a->mError;
            OS_RestoreInterrupts(s);
        }
    } else if (((a->mStat & FILE_STATUS_BIT_SYNC) ? 1 : 0) != 0) {
        c->mFlag &= ~0x200;
        a->mError = r;
    } else {
        c->mFlag &= ~0x100;
        FSi_ReleaseCommand(a, r);
    }
    return r;
}
