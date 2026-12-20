#include "code_020cc52c.h"
#include "code_020cb968.h"
#include "code_020cbb2c.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"

// non-matching: frame: the stack frame is 4 bytes larger (add sp, sp, #4 more) because the local file object is 4 bytes
// larger
u32 func_020cc52c(FSOverlayInfo *a) {
    FSFileID b;
    FSFile f;
    s32 c;

    func_020cbe2c(&f);
    FS_GetOverlayFileID(&b, a);
    if (func_020cbb2c(&f, b) == 0) {
        return 0;
    }
    c = FSi_GetOverlayBinarySize(a);
    FS_ClearOverlayImage(a);
    if (c != func_020cb968(&f, a->mRamAddress, c)) {
        FS_CloseFile(&f);
        return 0;
    }
    FS_CloseFile(&f);
    return 1;
}
