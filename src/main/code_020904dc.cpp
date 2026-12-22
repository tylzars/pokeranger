#include "main/code_020904dc.h"
#include "main/code_02090c04.h"
#include "main/code_02091280.h"
#include "main/code_020878ac.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b5148.h"
#include "main/code_020b5f7c.h"
#include "main/code_020b5fcc.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_020dac8c.h"
#include "main/code_020b6480.h"
#include "main/code_020b6494.h"
#include "cpu_copy_fill_2.h"
#include "registers.h"
#include "main/code_02048acc.h"
#include "main/code_020b44a0.h"

#pragma thumb off

Unk02090a0c *func_020909fc(Unk02090a0c *a) {
    return func_02090c04(a, 0);
}

Unk02048accB::Unk02048accB() {
    __cxa_vec_ctor((u8 *) mUnk_04, 4, 12, (void (*)(void *)) func_020b6494, (void (*)(void *)) func_020b6480);
    data_020f4730 = this;
    mUnk_00 = 0;
    func_0209053c(this);
    MI_CpuFill8(mUnk_98, 0, 12);
    mUnk_94 = (s32) __cxa_vec_new(12, 0x34, 0, (void (*)(void *)) func_020909fc, 0);
}

Unk02048accB::~Unk02048accB() {
    func_020b20b0((void *) mUnk_94);
    func_020b20b0(mUnk_84[3]);
    func_020b20b0(mUnk_84[2]);
    func_020b20b0(mUnk_84[1]);
    func_020b20b0(mUnk_84[0]);
    data_020f4730 = 0;
    __cxa_vec_cleanup((u8 *) mUnk_04, 4, 12, (void (*)(void *)) func_020b6480);
}

void func_020908d0(Unk020f4730 *a) {
    u32 i;
    for (i = 0; i < 12; i++) {
        if (a->mUnk_98[i] == 1) {
            func_01ffef2c((Unk02090a0c *) (a->mUnk_94 + i * 0x34));
            a->mUnk_98[i] = 0;
        }
    }
}

void func_02090798(Unk020f4730 *a, Unk02090798 *b, s32 c) {
    Unk02090798E *e;
    Unk020b63a0 *d;
    e = b->mUnk_04->mUnk_00->mUnk_00;
    d = &a->mUnk_04[c];
    func_020b5fcc((Unk020b60f8 *) d, 3, b->mUnk_08->mUnk_00->mUnk_00, b->mUnk_08->mUnk_04, b->mUnk_08->mUnk_00, 0);
    func_020b5f7c((Unk020b60f8 *) d, b->mUnk_0c->mUnk_00, b->mUnk_0c->mUnk_04);
    a->mUnk_34[c].mUnk_00 = e->mUnk_08;
    a->mUnk_34[c].mUnk_01 = e->mUnk_0a;
    a->mUnk_34[c].mUnk_02 = e->mUnk_02;
    a->mUnk_34[c].mUnk_03 = e->mUnk_03;
    a->mUnk_34[c].mUnk_0c = (8 << e->mUnk_02 << 12) - 0x800;
    a->mUnk_34[c].mUnk_10 = (8 << e->mUnk_03 << 12) - 0x800;
    if ((e->mUnk_06 & 1) != 0) {
        a->mUnk_34[c].mUnk_04 = -0x800;
    } else {
        a->mUnk_34[c].mUnk_04 = a->mUnk_34[c].mUnk_0c;
        a->mUnk_34[c].mUnk_0c = a->mUnk_34[c].mUnk_0c << 1;
    }
    if ((e->mUnk_06 & 2) != 0) {
        a->mUnk_34[c].mUnk_08 = -0x800;
    } else {
        a->mUnk_34[c].mUnk_08 = a->mUnk_34[c].mUnk_10;
        a->mUnk_34[c].mUnk_10 = a->mUnk_34[c].mUnk_10 << 1;
    }
}

static inline s32 func_0209053c_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_0209053c(Unk020f4730 *a) {
    Unk020b4f84 g;
    FSFile f;
    void *p;
    func_020b5124(&g);
    func_020b46d8(&f, data_020eb87c);
    a->mUnk_84[0] = func_020b20e8(((func_020b4554(&f) >> 2) + 1) << 2);
    p = a->mUnk_84[0];
    func_020b44a0(&f, p, 0);
    DC_FlushRange(p, func_020b4554(&f));
    func_020b5148(&g, p, func_020b4554(&f));
    func_02090798(a, (Unk02090798 *) func_020b4f84(&g, 0), 0);
    func_020b45b8(&f, data_020eb88c);
    a->mUnk_84[1] = func_020b20e8(((func_020b4554(&f) >> 2) + 1) << 2);
    p = a->mUnk_84[1];
    func_020b44a0(&f, p, 0);
    DC_FlushRange(p, func_020b4554(&f));
    func_020b5148(&g, p, func_020b4554(&f));
    func_02090798(a, (Unk02090798 *) func_020b4f84(&g, 0), 1);
    func_020b45b8(&f, data_020eb89c);
    a->mUnk_84[2] = func_020b20e8(((func_020b4554(&f) >> 2) + 1) << 2);
    p = a->mUnk_84[2];
    func_020b44a0(&f, p, 0);
    DC_FlushRange(p, func_020b4554(&f));
    func_020b5148(&g, p, func_020b4554(&f));
    func_02090798(a, (Unk02090798 *) func_020b4f84(&g, 0), 2);
    func_020b45b8(&f, data_020eb8ac);
    a->mUnk_84[3] = func_020b20e8(((func_020b4554(&f) >> 2) + 1) << 2);
    p = a->mUnk_84[3];
    func_020b44a0(&f, p, 0);
    DC_FlushRange(p, func_020b4554(&f));
    func_020b5148(&g, p, func_020b4554(&f));
    func_02090798(a, (Unk02090798 *) func_020b4f84(&g, 0), 3);
    if (func_0209053c_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_020904dc(Unk020f4730 *a) {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    data_020f472c = 0xffff;
    data_020f4728 = 0xffff;
}
