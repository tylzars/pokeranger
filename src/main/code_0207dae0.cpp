#include "main/code_0207dae0.h"
#include "main/code_02078df0.h"
#include "main/code_020878ac.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_020b6714.h"
#include "main/code_020295fc.h"
#include "main/code_0202a088.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a140.h"
#include "main/code_0208fcd0.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "main/code_02079d88.h"
#include "main/code_0201d5c4.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static inline s32 func_0207dae0_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_0207dae0_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void UnkStruct_0207e554::func_0207dae0() {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *b;
    s32 t;
    s32 i;
    Unk0207e554D *q;
    Unk0208fc40 *a;
    func_020b5124(&u);
    func_020cbe2c(&f);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
    func_020b66c8(data_020f5008, 96, 0, 4);
    func_020b45b8(&f, data_020eb1d8);
    mUnk_6fb4 = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_6fb4, 0);
    DC_FlushRange(mUnk_6fb4, func_020b4554(&f));
    func_020b5148(&u, mUnk_6fb4, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4fb0(&u, data_020eb1f0);
    func_0202b6f4((Unk0202ba08 *) &mUnk_6fc4, 0x400);
    func_0202b688((Unk0202ba08 *) &mUnk_6fc4, &mUnk_3fb4);
    func_0202b5c8((Unk0202ba08 *) &mUnk_6fc4, 1, 0x2c00, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &mUnk_6fc4, b, 1, 0, 0);
    func_020b6714(data_020f5008, 86, 1);
    func_0201d5c4(&(UnkStruct_0201d69c &) *this);
    func_020b45b8(&f, data_020eb200);
    mUnk_706c = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_706c, 0);
    DC_FlushRange(mUnk_706c, func_020b4554(&f));
    func_020b5148(&u, mUnk_706c, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    mUnk_70c8[0] = new Unk020295fc(0x2800);
    func_0202a088(mUnk_70c8[0], t, 1, 1);
    func_02029f10(mUnk_70c8[0], 0, 200);
    func_02029ee4(mUnk_70c8[0], 1);
    func_020b45b8(&f, data_020eb218);
    mUnk_7070 = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_7070, 0);
    DC_FlushRange(mUnk_7070, func_020b4554(&f));
    func_020b5148(&u, mUnk_7070, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    mUnk_7100[0] = new Unk020295fc(0x2800);
    func_0202a088(mUnk_7100[0], t, 4, 1);
    func_02029f10(mUnk_7100[0], 0, 200);
    func_02029ee4(mUnk_7100[0], 1);
    func_02029f5c(mUnk_7100[0], 0);
    func_020b45b8(&f, data_020eb230);
    mUnk_7068 = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_7068, 0);
    DC_FlushRange(mUnk_7068, func_020b4554(&f));
    func_020b5148(&u, mUnk_7068, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    q = (Unk0207e554D *) func_020b2118(0x88);
    if (q != 0) {
        q->mUnk_00 = data_020e88e4;
        func_0208e640(OFFSET_PTR(Unk0208fc40, q, 4), 1, 0, 0, 0x40, 0x1c, 0x800);
        q->mUnk_84 = 0;
    }
    mUnk_7088[0] = q;
    func_0208e2a8(mUnk_7088[0], t, 7);
    func_0208e2fc(mUnk_7088[0], 0, 200);
    i = 1;
    ((u8 *) mUnk_7088[0])[0x6d] = 1;
    for (; i < 16; i++) {
        if (i < 14) {
            mUnk_70c8[i] = new Unk020295fc(*mUnk_70c8[0]);
            func_02029f10(mUnk_70c8[i], 0, 200);
            func_0202a148(mUnk_70c8[i], i);
        }
        if (i < 11 && i > 1) {
            mUnk_7100[i - 1] = new Unk020295fc(*mUnk_7100[0]);
            func_02029f10(mUnk_7100[i - 1], 0, 200);
            func_0202a148(mUnk_7100[i - 1], i - 1);
        }
        q = (Unk0207e554D *) func_020b2118(0x88);
        if (q != 0) {
            Unk0207e554D *s = mUnk_7088[0];
            q->mUnk_00 = data_020e88e4;
            func_0208e5cc(OFFSET_PTR(Unk0208fc40, q, 4), OFFSET_PTR(Unk0208fc40, s, 4));
            q->mUnk_84 = 0;
            func_0208e238(q);
        }
        mUnk_7088[i] = q;
        func_0208e2fc(mUnk_7088[i], 0, 200);
    }
    func_020b45b8(&f, data_020eb248);
    mUnk_7074 = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_7074, 0);
    DC_FlushRange(mUnk_7074, func_020b4554(&f));
    func_020b5148(&u, mUnk_7074, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    mUnk_7128[0] = new Unk020295fc(0);
    func_0202a088(mUnk_7128[0], t, 1, 1);
    func_02029f5c(mUnk_7128[0], 1);
    for (i = 1; i < 7; i++) {
        mUnk_7128[i] = new Unk020295fc(*mUnk_7128[0]);
    }
    func_020b45b8(&f, data_020eb25c);
    mUnk_7064 = func_020b20e8(func_0207dae0_inline2(&f, 1));
    func_020b44a0(&f, mUnk_7064, 0);
    DC_FlushRange(mUnk_7064, func_020b4554(&f));
    func_020b5148(&u, mUnk_7064, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    a = (Unk0208fc40 *) func_020b2118(0xa4);
    if (a != 0) {
        func_0208e698(a, 0x800);
        a->mUnk_80 = 0;
    }
    mUnk_707c[0] = a;
    func_0208e040(mUnk_707c[0], t, 0, -2, 2, 1, 1);
    func_0208e160(mUnk_707c[0], 0);
    func_0208fdb4(mUnk_707c[0], 1, 0, 0, 0x26, 0x14);
    for (i = 1; i < 3; i++) {
        a = (Unk0208fc40 *) func_020b2118(0xa4);
        if (a != 0) {
            func_0208e5cc(a, mUnk_707c[0]);
            a->mUnk_80 = 0;
        }
        mUnk_707c[i] = a;
        func_0208e160(mUnk_707c[i], i * 2);
        if (i == 2) {
            func_0208fdb4(mUnk_707c[i], 2, 8, 32, 0xa0, 0x8e);
        } else if (i == 1) {
            func_0208fdb4(mUnk_707c[i], 1, 0, 0, 0x26, 0x14);
            func_0208df64(mUnk_707c[i], 0, 2, -1);
        }
    }
    func_0207b554();
    if (func_0207dae0_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

#pragma thumb off
