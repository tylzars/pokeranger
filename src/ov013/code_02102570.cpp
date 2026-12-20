#include "ov013/code_02102570.h"
#include "ov013/code_02100398.h"
#include "ov013/code_02101000.h"
#include "ov013/code_02106000.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b6714.h"
#include "main/code_0202b678.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a088.h"
#include "main/code_02074ad4.h"
#include "main/code_0208de18.h"
#include "main/code_0208e140.h"
#include "main/code_0208fcd0.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "registers.h"
#include "ov013/code_020fa440.h"
#include "ov013/code_02103cf8.h"
#include "ov013/code_02106be8.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "main/code_02006e80.h"

static inline u32 func_ov013_02102570_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void func_ov013_02102570(UnkStruct_021033d4 *a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0208fc40 *p;
    Unk020295fc *q;
    UnkStruct_ov013_020fa3a0 *r;
    s32 t;
    s32 i;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_ov013_02107fb4);
    a->mUnk_b5b8 = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    func_020b44a0(&f, a->mUnk_b5b8, 0);
    DC_FlushRange(a->mUnk_b5b8, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_b5b8, func_020b4554(&f));
    a->mUnk_b630 = (s32) func_020b4f84(&u, 0);
    func_020b45b8(&f, data_ov013_02107fd4);
    a->mUnk_b5bc = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    func_020b44a0(&f, a->mUnk_b5bc, 0);
    DC_FlushRange(a->mUnk_b5bc, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_b5bc, func_020b4554(&f));
    a->mUnk_b634 = (s32) func_020b4f84(&u, 0);
    func_020b45b8(&f, data_ov013_02107ff4);
    a->mUnk_b5b4 = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    func_020b44a0(&f, a->mUnk_b5b4, 0);
    DC_FlushRange(a->mUnk_b5b4, 4);
    func_020b5148(&u, a->mUnk_b5b4, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    p = (Unk0208fc40 *) func_020b2118(0xa4);
    if (p != 0) {
        func_0208e698(p, 0x800);
        p->mUnk_80 = 0;
    }
    a->mUnk_b600 = p;
    func_0208e074(a->mUnk_b600, t, 0, 2, 2, 1, 1);
    func_0208e140(a->mUnk_b600, 210, 13);
    func_0208fdb4(a->mUnk_b600, 1, -40, -10, 40, 10);
    a->mUnk_b600->mUnk_69 = 1;
    func_0208e114(a->mUnk_b600, 0, 0);
    a->func_ov013_02101878(0x00d50015);
    a->mUnk_b648.func_v0();
    for (i = 0; i < 5; i++) {
        q = new Unk020295fc(*a->mUnk_b648.mUnk_20[0]);
        a->mUnk_b604[i] = q;
        func_0202a148(a->mUnk_b604[i], 2);
        func_02029ee4(a->mUnk_b604[i], 2);
        func_02029f5c(a->mUnk_b604[i], 1);
    }
    func_020b45b8(&f, data_ov013_02108014);
    a->mUnk_b5cc = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    func_020b44a0(&f, a->mUnk_b5cc, 0);
    DC_FlushRange(a->mUnk_b5cc, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_b5cc, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    a->mUnk_b620 = new Unk020295fc(0);
    func_0202a088(a->mUnk_b620, t, 1, 1);
    func_0202a148(a->mUnk_b620, 0);
    func_02029ee4(a->mUnk_b620, 2);
    func_02029f5c(a->mUnk_b620, 1);
    func_020b45b8(&f, data_ov013_02108030);
    a->mUnk_b5c8 = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    func_020b44a0(&f, a->mUnk_b5c8, 0);
    DC_FlushRange(a->mUnk_b5c8, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_b5c8, func_020b4554(&f));
    t = (s32) func_020b4f84(&u, 0);
    r = new UnkStruct_ov013_020fa3a0(32);
    a->mUnk_b618 = r;
    func_0202a088(a->mUnk_b618, t, 1, 1);
    func_0202a148(a->mUnk_b618, 0);
    func_02029ee4(a->mUnk_b618, 0);
    func_02029f10(a->mUnk_b618, 0, 0xe0);
    r = new UnkStruct_ov013_020fa3a0(0);
    a->mUnk_b61c = r;
    func_0202a088(a->mUnk_b61c, t, 1, 1);
    func_0202a148(a->mUnk_b61c, 0);
    func_02029ee4(a->mUnk_b61c, 0);
    func_02029f10(a->mUnk_b61c, 0, 0xe0);
    a->mUnk_b678.func_ov013_02106840(1);
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_ov013_02102964(UnkStruct_021033d4 *a, s32 b) {
    func_020b6674(data_020f5008, 0x67, (s32) a->mUnk_b538 + (b << 5),
                  (*func_0202b678((Unk0202ba08 *) &a->mUnk_b494))->mUnk_00, 0x20);
    func_020b6674(data_020f5008, 0x67, (s32) a->mUnk_b53c + ((b + 2) << 5),
                  (*func_0202b678((Unk0202ba08 *) &a->mUnk_b4bc))->mUnk_00 + 0x40, 0x20);
}

void func_ov013_021029d0(UnkStruct_021033d4 *a) {
    Unk020b4f84 u;
    FSFile f;
    void *p;
    Unk0202ba08B *b;
    Unk0202ba08C *c;
    func_020b5124(&u);
    func_020cbe2c(&f);
    if (a->mUnk_b538 == 0) {
        a->mUnk_b538 = func_020b20e8(0xc0);
    }
    if (a->mUnk_b53c == 0) {
        a->mUnk_b53c = func_020b20e8(0xc0);
    }
    func_020b45b8(&f, data_ov013_0210734c);
    p = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    func_020b44a0(&f, p, 0);
    DC_FlushRange(p, func_020b4554(&f));
    func_020b5148(&u, p, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4f84(&u, 0);
    c = b->mUnk_08;
    MIi_CpuCopy16(c->mUnk_00, a->mUnk_b538, c->mUnk_04);
    func_020b20b0(p);
    func_020b45b8(&f, data_ov013_02107368);
    p = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    func_020b44a0(&f, p, 0);
    DC_FlushRange(p, func_020b4554(&f));
    func_020b5148(&u, p, func_020b4554(&f));
    b = (Unk0202ba08B *) func_020b4f84(&u, 0);
    c = b->mUnk_08;
    MIi_CpuCopy16(c->mUnk_00, a->mUnk_b53c, c->mUnk_04);
    func_020b20b0(p);
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_ov013_02102af8(UnkStruct_021033d4 *a) {
    Unk020b4f84 u;
    FSFile f;
    Unk0202ba08B *p;
    func_020b5124(&u);
    func_020cbe2c(&f);
    func_020b45b8(&f, data_ov013_02108050);
    if (a->mUnk_b414 == 0) {
        a->mUnk_b414 = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    }
    func_020b44a0(&f, a->mUnk_b414, 0);
    DC_FlushRange(a->mUnk_b414, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_b414, func_020b4554(&f));
    p = (Unk0202ba08B *) func_020b4f84(&u, 0);
    func_0202b6f4((Unk0202ba08 *) &a->mUnk_b4e4, 0x400);
    func_0202b688((Unk0202ba08 *) &a->mUnk_b4e4, a->mUnk_a400);
    func_0202b5c8((Unk0202ba08 *) &a->mUnk_b4e4, 6, 0x4000, 0x20, 0x400);
    func_0202b708((Unk0202ba08 *) &a->mUnk_b4e4, p, 6, 0, 0);
    func_020b45b8(&f, data_ov013_02108068);
    if (a->mUnk_b418 == 0) {
        a->mUnk_b418 = func_020b20e8(func_ov013_02102570_inline(&f, 1));
    }
    func_020b44a0(&f, a->mUnk_b418, 0);
    DC_FlushRange(a->mUnk_b418, func_020b4554(&f));
    func_020b5148(&u, a->mUnk_b418, func_020b4554(&f));
    p = (Unk0202ba08B *) func_020b4f84(&u, 0);
    func_0202b6f4((Unk0202ba08 *) &a->mUnk_b50c, 0x400);
    func_0202b688((Unk0202ba08 *) &a->mUnk_b50c, a->mUnk_ac00);
    func_0202b5c8((Unk0202ba08 *) &a->mUnk_b50c, 7, 0x4400, 0x80, 0x400);
    func_0202b708((Unk0202ba08 *) &a->mUnk_b50c, p, 7, 0, 0);
    if (func_ov013_02100398_inline2(&f) != 0) {
        FS_CloseFile(&f);
    }
}
