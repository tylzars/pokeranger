#include "ov013/code_02102e28.h"
#include "ov013/code_02100398.h"
#include "main/code_020b4f84.h"
#include "main/code_020b5148.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_020b20e8.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "registers.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_020fa3a0_ov013.h"

void func_ov013_02102e28(UnkStruct_021033d4 *a, u8 *b) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, b);
    func_020b44a0(&f, a->mUnk_b408, 0);
    DC_FlushRange(a->mUnk_b408, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_b408, func_020b4554(&f));
    p = (Unk0202ba08B *) func_020b4f84(&u, 0);
    func_0202b6f4((Unk0202ba08 *) &a->mUnk_b46c, 0x400);
    func_0202b688((Unk0202ba08 *) &a->mUnk_b46c, a->mUnk_7c00);
    func_0202b5c8((Unk0202ba08 *) &a->mUnk_b46c, 3, 0x4000, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &a->mUnk_b46c, p, 3, 0, 0);
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}
