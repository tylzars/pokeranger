#include "main/code_0208e818.h"
#include "main/code_0208e8bc.h"
#include "main/code_02029640.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a088.h"
#include "main/code_0202a140.h"
#include "main/code_02074ad4.h"
#include "main/code_020701e4.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"

#pragma thumb on

static inline s32 func_0208e818_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_0208e818(UnkStruct_0208e818 *a, s32 b) {
    Unk020b4f84 c;
    FSFile d;
    func_020b5124(&c);
    func_020cbe2c(&d);
    func_020b45b8(&d, (const char *) b);
    func_020b44a0(&d, a, 0);
    DC_FlushRange(a, func_020b4554(&d));
    func_020b5148(&c, a, func_020b4554(&d));
    func_0202a088(&a->mUnk_0e00, (s32) func_020b4fb0(&c, data_020ead1c), 1, 1);
    func_0202a148(&a->mUnk_0e00, 0);
    func_02029640(&a->mUnk_0e00);
    func_02029eb4(&a->mUnk_0e00);
    func_02029f3c(&a->mUnk_0e00, 0);
    if (func_0208e818_inline(&d)) {
        FS_CloseFile(&d);
    }
}
