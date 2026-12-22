#include "code_020cc52c.h"
#include "code_020cb968.h"
#include "code_020cbb2c.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"

u32 LoadOverlayImage(FSOverlayInfo *a) {
    FSFileID b;
    u32 f[17];
    s32 c;

    InitFile((FSFile *) f);
    FS_GetOverlayFileID(&b, a);
    if (OpenFileFast((FSFile *) f, b) == 0) {
        return 0;
    }
    c = FSi_GetOverlayBinarySize(a);
    FS_ClearOverlayImage(a);
    if (c != ReadFile((FSFile *) f, a->mRamAddress, c)) {
        FS_CloseFile((FSFile *) f);
        return 0;
    }
    FS_CloseFile((FSFile *) f);
    return 1;
}
