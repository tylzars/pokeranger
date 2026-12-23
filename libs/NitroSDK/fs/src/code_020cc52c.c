#include "code_020cc52c.h"
#include "code_020cb968.h"
#include "code_020cbb2c.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"

u32 LoadOverlayImage(FSOverlayInfo *a) {
    FSFileID fileId;
    u32 file[17];
    s32 binarySize;

    InitFile((FSFile *) file);
    FS_GetOverlayFileID(&fileId, a);
    if (OpenFileFast((FSFile *) file, fileId) == 0) {
        return 0;
    }
    binarySize = FSi_GetOverlayBinarySize(a);
    FS_ClearOverlayImage(a);
    if (binarySize != ReadFile((FSFile *) file, a->mRamAddress, binarySize)) {
        FS_CloseFile((FSFile *) file);
        return 0;
    }
    FS_CloseFile((FSFile *) file);
    return 1;
}
