#include "main/code_020b0820.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b44a0.h"
#include "main/code_02019288.h"
#include "file_archive_access_7.h"

#pragma thumb on

static inline s32 func_020b0838_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_020b0838_inline2(FSFile *f, s32 n) {
    return func_020b4554(f) * n;
}

Unk020f4fc8 *func_020b0838(Unk020f4fc8 *a) {
    Unk020b4f84 u;
    FSFile f;
    s32 i;
    s32 n;
    u8 *p;
    a->mUnk_10 = 0;
    data_020f4fc8 = a;
    func_020b46d8(&f, "item/item_csv.dat");
    a->mUnk_08 = func_020b20e8(func_020b0838_inline2(&f, 1));
    func_020b44a0(&f, a->mUnk_08, 0);
    DC_FlushRange(a->mUnk_08, func_020b4554(&f));
    n = func_020b4554(&f);
    p = (u8 *) a->mUnk_08;
    func_020b5124(&u);
    func_020b5148(&u, p, n);
    a->mUnk_0c = (Unk020f4fc8C *) func_020b4fb0(&u, "itemflag");
    a->mUnk_10 = (Unk020f4fc8B *) func_020b4fb0(&u, "param");
    a->mUnk_00 = *(s32 *) func_020b4fb0(&u, "max");
    a->mUnk_04 = 0;
    for (i = 1; i < a->mUnk_00; i++) {
        if (a->mUnk_10[i].mUnk_13 != 0) {
            a->mUnk_04++;
        }
    }
    if (func_020b0838_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
    return a;
}

Unk020f4fc8 *data_020f4fc8;

Unk020f4fc8 *func_020b0820(Unk020f4fc8 *a) {
    data_020f4fc8 = 0;
    func_020b20b0(a->mUnk_08);
    return a;
}
