#include "code_020cc52c.h"
#include "code_020cb968.h"
#include "code_020cbb2c.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"

u32 func_020cc52c(FSOverlayInfo *a) {
    FSFileID b;
    u32 f[17];
    s32 c;

    func_020cbe2c((FSFile *) f);
    FS_GetOverlayFileID(&b, a);
    if (func_020cbb2c((FSFile *) f, b) == 0) {
        return 0;
    }
    c = FSi_GetOverlayBinarySize(a);
    FS_ClearOverlayImage(a);
    if (c != func_020cb968((FSFile *) f, a->mRamAddress, c)) {
        FS_CloseFile((FSFile *) f);
        return 0;
    }
    FS_CloseFile((FSFile *) f);
    return 1;
}
