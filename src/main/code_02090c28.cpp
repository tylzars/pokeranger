#include "main/code_02090c28.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020878ac.h"
#include "main/code_020701e4.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 func_02090c44_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

// non-matching: size: the allocation size is not multiplied by a register holding 1 (movs r1, #1 / muls); 4 bytes
Unk020f4734 *func_02090c44(Unk020f4734 *a) {
    FSFile f;
    Unk020b4f84 g;
    u32 n;
    void *p;
    Unk020b4f84B *q;
    a->mUnk_00 = 0xa1;
    data_020f4734 = a;
    func_020b46d8(&f, data_020eb8bc);
    a->mUnk_10 = func_020b20e8(func_020b4554(&f) * 1);
    func_020b44a0(&f, a->mUnk_10, 0);
    DC_FlushRange(a->mUnk_10, func_020b4554(&f));
    n = func_020b4554(&f);
    p = a->mUnk_10;
    func_020b5124(&g);
    func_020b5148(&g, p, n);
    q = (Unk020b4f84B *) func_020b4fb0(&g, data_020eb8d4);
    if (q != 0) {
        a->mUnk_00 = q->mUnk_00;
    }
    a->mUnk_04 = (Unk020f4734B *) func_020b4fb0(&g, data_020eb8e0);
    a->mUnk_08 = func_020b4fb0(&g, data_020eb8ec);
    a->mUnk_0c = (Unk020f4734E *) func_020b4fb0(&g, data_020eb8fc);
    if (func_02090c44_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
    return a;
}

Unk020f4734 *func_02090c28(Unk020f4734 *a) {
    data_020f4734 = 0;
    func_020b20b0(a->mUnk_10);
    a->mUnk_08 = 0;
    return a;
}
