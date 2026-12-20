#include "ov013/code_02102c84.h"
#include "ov013/code_02100398.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_02001afc.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "registers.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_020fa3a0_ov013.h"

void UnkStruct_021033d4::func_ov013_02102c84(s32 a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    vu16 z;
    vu16 y;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (data_ov013_021074ac[a].mUnk_00 != 0) {
        z = 0;
        MIi_CpuClear16(z, mUnk_8400, 0x1000);
        func_020b45b8(&f, data_ov013_021074ac[a].mUnk_00);
        func_020b44a0(&f, mUnk_b40c, 0);
        DC_FlushRange(mUnk_b40c, func_020b4554(&f));
        func_020b5148(&u, mUnk_b40c, func_020b4554(&f));
        p = (Unk0202ba08B *) func_020b4f84(&u, 0);
        func_0202b6f4((Unk0202ba08 *) &mUnk_b494, 0x800);
        func_0202b688((Unk0202ba08 *) &mUnk_b494, mUnk_8400);
        func_0202b5c8((Unk0202ba08 *) &mUnk_b494, 4, 0x4000, 0x60, 0x800);
        func_0202b708((Unk0202ba08 *) &mUnk_b494, p, 4, 0, 0);
    }
    if (data_ov013_021074ac[a].mUnk_04 != 0) {
        y = 0;
        MIi_CpuClear16(y, mUnk_9400, 0x1000);
        func_020b45b8(&f, data_ov013_021074ac[a].mUnk_04);
        func_020b44a0(&f, mUnk_b410, 0);
        DC_FlushRange(mUnk_b410, func_020b4554(&f));
        func_020b5148(&u, mUnk_b410, func_020b4554(&f));
        p = (Unk0202ba08B *) func_020b4f84(&u, 0);
        func_0202b6f4((Unk0202ba08 *) &mUnk_b4bc, 0x800);
        func_0202b688((Unk0202ba08 *) &mUnk_b4bc, mUnk_9400);
        func_0202b5c8((Unk0202ba08 *) &mUnk_b4bc, 5, 0x4000, 0xa0, 0x800);
        func_0202b708((Unk0202ba08 *) &mUnk_b4bc, p, 5, 0, 0);
    }
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x1f00;
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}
