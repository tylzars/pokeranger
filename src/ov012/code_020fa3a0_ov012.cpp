#include "ov012/code_020fa3a0_ov012.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b4f84.h"
#include "main/code_020b5148.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b688.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b708.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_0202c330.h"
#include "ov012/code_020fa484.h"

extern u8 data_ov012_020fb16c[];

#pragma thumb on

static inline s32 func_ov012_020fa3a4_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_ov012_020fa3a4_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void UnkStruct_020faa78::func_ov012_020fa3a4() {
    Unk020b4f84 u;
    FSFile f;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_ov012_020fb16c);
    if (mUnk_600c == 0) {
        mUnk_600c = func_020b20e8(func_ov012_020fa3a4_inline2(&f, 1));
    }
    func_020b44a0(&f, mUnk_600c, 0);
    DC_FlushRange(mUnk_600c, func_020b4554(&f));
    func_020b5148(&u, mUnk_600c, func_020b4554(&f));
    Unk0202ba08B *p = (Unk0202ba08B *) func_020b4f84(&u, 0);
    func_0202b6f4((Unk0202ba08 *) &mUnk_6010, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_6010, pad_580c);
    func_0202b5c8((Unk0202ba08 *) &mUnk_6010, 3, 0x4000, 64, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_6010, p, 3, 0, 0);
    if (func_ov012_020fa3a4_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_ov012_020fa3a0() {}
