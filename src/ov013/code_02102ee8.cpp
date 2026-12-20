#include "ov013/code_02102ee8.h"
#include "ov013/code_02100398.h"
#include "main/code_020b20e8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_02001afc.h"
#include "file_archive_access_7.h"
#include "code_020cbe2c.h"
#include "registers.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_020fa3a0_ov013.h"

void UnkStruct_021033d4::func_ov013_02102ee8(const u8 *a, s16 b, s32 c) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, a);
    func_020b44a0(&f, mUnk_b400, 0);
    DC_FlushRange(mUnk_b400, func_020b4554(&f));
    func_020b5148(&u, mUnk_b400, func_020b4554(&f));
    p = (Unk0202ba08B *) func_020b4f84(&u, 0);
    if (c != 0) {
        p->mUnk_04->mUnk_04 = c << 5;
    }
    func_0202b6f4((Unk0202ba08 *) &mUnk_b41c, 0x800);
    func_0202b688((Unk0202ba08 *) &mUnk_b41c, mUnk_6400);
    func_0202b5c8((Unk0202ba08 *) &mUnk_b41c, 1, 0x4000, 0x40, 0x800);
    func_0202b708((Unk0202ba08 *) &mUnk_b41c, p, 1, 0, 0);
    mUnk_bd64 = b;
    reg_G2_BG1OFS = (mUnk_bd64 << 16) & 0x1ff0000;
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}
