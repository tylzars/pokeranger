#include "ov014/code_020fbf08.h"
#include "main/code_020b20e8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b5148.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "file_archive_access_7.h"
#include "code_020cbe2c.h"
#include "main/code_0202c330.h"
#include "ov014/code_020fc080.h"
#include "ov014/code_020fa3a0_ov014.h"

static inline s32 func_ov014_020fbf08_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

#pragma thumb on
void UnkStruct_020fc498::func_ov014_020fbf08(u32 a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (mUnk_9ae4 == 0) {
        mUnk_9ae4 = func_020b20e8(0x4000);
    }
    func_020b45b8(&f, data_ov014_020fce8c[a]);
    func_020b44a0(&f, mUnk_9ae4, 0);
    DC_FlushRange(mUnk_9ae4, func_020b4554(&f));
    func_020b5148(&u, mUnk_9ae4, func_020b4554(&f));
    p = (Unk0202ba08B *) func_020b4f84(&u, 0);
    func_0202b6f4((Unk0202b6cc *) &mUnk_9b60, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_9b60, &mUnk_92d4);
    func_0202b5c8((Unk0202ba08 *) &mUnk_9b60, 6, 0x4000, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_9b60, p, 6, 0, 0);
    if (func_ov014_020fbf08_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}
#pragma thumb off
