#include "ov013/code_021019e4.h"
#include "ov013/code_020ffa38.h"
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
#include "ov013/code_02102fd0.h"
#include "ov013/code_020fa3a0_ov013.h"
#include "ov013/code_02101000.h"
#include "main/code_020b6714.h"
#include "main/code_0202b678.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a088.h"
#include "main/code_02073eb8.h"
#include "main/code_0208de18.h"
#include "main/code_0208e140.h"
#include "main/code_0208fcd0.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "ov013/code_02106228.h"
#include "main/code_02006e80.h"
#include "main/code_020295fc.h"
#include "main/code_0208fc40.h"
#include "main/code_02096248.h"
#include "main/code_02097f74.h"
#include "main/code_0208e160.h"

void ModeCommu::func_ov013_02102c84(s32 a) {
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

static inline u32 func_ov013_02102570_inline(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

void func_ov013_02102570(ModeCommu *a) {
    Unk020b4f84 u;
    FSFile f;
    CursorObjBase *p;
    Obj *q;
    CommuAntennaObj *r;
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
    p = (CursorObjBase *) ::operator new(0xa4);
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
        q = new Obj(*a->mUnk_b648.mUnk_20[0]);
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
    a->mUnk_b620 = new Obj(0);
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
    r = new CommuAntennaObj(32);
    a->mUnk_b618 = r;
    func_0202a088(a->mUnk_b618, t, 1, 1);
    func_0202a148(a->mUnk_b618, 0);
    func_02029ee4(a->mUnk_b618, 0);
    func_02029f10(a->mUnk_b618, 0, 0xe0);
    r = new CommuAntennaObj(0);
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

void func_ov013_02102964(ModeCommu *a, s32 b) {
    func_020b6674(data_020f5008, 0x67, (s32) a->mUnk_b538 + (b << 5),
                  (*func_0202b678((Unk0202ba08 *) &a->mUnk_b494))->mUnk_00, 0x20);
    func_020b6674(data_020f5008, 0x67, (s32) a->mUnk_b53c + ((b + 2) << 5),
                  (*func_0202b678((Unk0202ba08 *) &a->mUnk_b4bc))->mUnk_00 + 0x40, 0x20);
}

void func_ov013_021029d0(ModeCommu *a) {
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

void func_ov013_02102af8(ModeCommu *a) {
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

void func_ov013_021023dc(ModeCommu *a) {
    CursorObjBase *p;
    if (a->mUnk_b5d8[0] == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_b5d8[0] = p;
        func_0208e074(a->mUnk_b5d8[0], a->mUnk_b630, 0, 0, 3, 1, 0);
        func_0208e140(a->mUnk_b5d8[0], 0xd2, 13);
        func_0208e160(a->mUnk_b5d8[0], 0);
        func_0208e114(a->mUnk_b5d8[0], 2, 1);
        func_0208fdb4(a->mUnk_b5d8[0], 1, -112, -16, 112, 16);
        a->mUnk_b5d8[0]->mUnk_69 = 1;
        func_0208e020(a->mUnk_b5d8[0], 1);
        a->func_ov013_021016b4(0, func_02097f74(data_020f474c, 17, 0x00d50002), 0);
    }
    if (a->mUnk_bda2 != 0 && func_02015280(data_020f18ac) != 0 && func_02015244(data_020f18ac) == 0) {
        if (a->mUnk_b5d8[1] == 0) {
            p = (CursorObjBase *) ::operator new(0xa4);
            if (p != 0) {
                func_0208e5cc(p, a->mUnk_b5d8[0]);
                p->mUnk_80 = 0;
            }
            a->mUnk_b5d8[1] = p;
            func_0208e140(a->mUnk_b5d8[1], 0, 0xe0);
            func_0208e160(a->mUnk_b5d8[1], 1);
            func_0208e114(a->mUnk_b5d8[1], 2, 1);
            func_0208fdb4(a->mUnk_b5d8[1], 1, -112, -16, 112, 16);
            a->mUnk_b5d8[1]->mUnk_69 = 1;
            func_0208e020(a->mUnk_b5d8[1], 1);
            a->func_ov013_021016b4(1, func_02097f74(data_020f474c, 17, 0x00d5004d), 0);
        }
    } else {
        a->mUnk_b5d8[1] = 0;
    }
    a->mUnk_b5d8[2] = 0;
}

void func_ov013_02102278(ModeCommu *a) {
    CursorObjBase *p;
    if (a->mUnk_b5d8[0] == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_b5d8[0] = p;
        func_0208e074(a->mUnk_b5d8[0], a->mUnk_b630, 0, 0, 3, 1, 0);
        func_0208e140(a->mUnk_b5d8[0], 0xd2, 13);
        func_0208e160(a->mUnk_b5d8[0], 0);
        func_0208e114(a->mUnk_b5d8[0], 2, 1);
        func_0208fdb4(a->mUnk_b5d8[0], 1, -112, -16, 112, 16);
        a->mUnk_b5d8[0]->mUnk_69 = 1;
        func_0208e020(a->mUnk_b5d8[0], 1);
        a->func_ov013_021016b4(0, func_02097f74(data_020f474c, 17, 0x00d50002), 0);
    }
    if (a->mUnk_b5d8[1] == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e5cc(p, a->mUnk_b5d8[0]);
            p->mUnk_80 = 0;
        }
        a->mUnk_b5d8[1] = p;
        func_0208e140(a->mUnk_b5d8[1], 0, 0xe0);
        func_0208e160(a->mUnk_b5d8[1], 1);
        func_0208e114(a->mUnk_b5d8[1], 2, 1);
        func_0208fdb4(a->mUnk_b5d8[1], 1, -112, -16, 112, 16);
        a->mUnk_b5d8[1]->mUnk_69 = 1;
        func_0208e020(a->mUnk_b5d8[1], 1);
        a->func_ov013_021016b4(1, func_02097f74(data_020f474c, 17, 0x00d5001b), 0);
    }
    a->mUnk_b5d8[2] = 0;
}

void ModeCommu::func_ov013_0210214c() {
    s32 i;
    CursorObjBase *p;
    if (mUnk_b5e4[0] == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        mUnk_b5e4[0] = p;
        func_0208e074(mUnk_b5e4[0], mUnk_b634, 0, 0, 3, 1, 0);
        func_0208e140(mUnk_b5e4[0], 0xd2, 13);
        func_0208e160(mUnk_b5e4[0], 0);
        func_0208e114(mUnk_b5e4[0], 2, 1);
        func_0208fdb4(mUnk_b5e4[0], 1, -104, -10, 104, 10);
        mUnk_b5e4[0]->mUnk_69 = 1;
        func_0208e020(mUnk_b5e4[0], 1);
    }
    for (i = 1; i < 5; i++) {
        if (mUnk_b5e4[i] == 0) {
            p = (CursorObjBase *) ::operator new(0xa4);
            if (p != 0) {
                func_0208e5cc(p, mUnk_b5e4[0]);
                p->mUnk_80 = 0;
            }
            mUnk_b5e4[i] = p;
            func_0208e140(mUnk_b5e4[i], 0, 0xe0);
            func_0208e160(mUnk_b5e4[i], i);
            func_0208e114(mUnk_b5e4[i], 2, 1);
            func_0208fdb4(mUnk_b5e4[i], 1, -104, -10, 104, 10);
            mUnk_b5e4[i]->mUnk_69 = 1;
            func_0208e020(mUnk_b5e4[i], 1);
        }
    }
}

void func_ov013_02101ff8(ModeCommu *a, u32 b, s32 c, s32 d, u32 e) {
    Unk020b4f84 u;
    FSFile f;
    CursorObjBase *p;
    if (a->mUnk_b5c0 == 0) {
        func_020b5124(&u);
        func_020cbe2c(&f);
        func_020b45b8(&f, data_ov013_02107f94);
        a->mUnk_b5c0 = func_020b20e8(func_ov013_02101c6c_inline(&f, 1));
        func_020b44a0(&f, a->mUnk_b5c0, 0);
        DC_FlushRange(a->mUnk_b5c0, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_b5c0, func_020b4554(&f));
        a->mUnk_b638 = (s32) func_020b4f84(&u, 0);
        if (func_ov013_02100398_inline2(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (a->mUnk_b5f8 == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_b5f8 = p;
        func_0208e074(a->mUnk_b5f8, a->mUnk_b638, 0, 2, 2, 1, 1);
        func_0208df64(a->mUnk_b5f8, 2, 2, -1);
        func_0208e140(a->mUnk_b5f8, c, d);
        func_0208e160(a->mUnk_b5f8, 0);
        func_0208e114(a->mUnk_b5f8, e, 0);
        func_0208fdb4(a->mUnk_b5f8, 1, -40, -10, 40, 10);
        a->mUnk_b5f8->mUnk_69 = 1;
        func_0208e020(a->mUnk_b5f8, 0);
    }
    a->func_ov013_021013d0(b);
}

void func_ov013_02101e78(ModeCommu *a) {
    Unk020b4f84 u;
    FSFile f;
    CursorObjBase *p;
    if (a->mUnk_b5c4 == 0) {
        func_020b5124(&u);
        func_020cbe2c(&f);
        func_020b45b8(&f, data_ov013_02107f7c);
        a->mUnk_b5c4 = func_020b20e8(func_ov013_02101c6c_inline(&f, 1));
        func_020b44a0(&f, a->mUnk_b5c4, 0);
        DC_FlushRange(a->mUnk_b5c4, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_b5c4, func_020b4554(&f));
        a->mUnk_b63c = (s32) func_020b4f84(&u, 0);
        if (func_ov013_02100398_inline2(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (a->mUnk_b5fc == 0) {
        p = (CursorObjBase *) ::operator new(0xa4);
        if (p != 0) {
            func_0208e698(p, 0x800);
            p->mUnk_80 = 0;
        }
        a->mUnk_b5fc = p;
        func_0208e074(a->mUnk_b5fc, a->mUnk_b63c, 0, 2, 2, 1, 1);
        func_0208df64(a->mUnk_b5fc, 2, 2, -1);
        func_0208e140(a->mUnk_b5fc, 0x80, 0x58 - a->mUnk_bd64);
        func_0208e160(a->mUnk_b5fc, 0);
        func_0208e114(a->mUnk_b5fc, 1, 0);
        func_0208fdb4(a->mUnk_b5fc, 1, -48, -24, 48, 24);
        a->mUnk_b5fc->mUnk_69 = 1;
        func_0208e020(a->mUnk_b5fc, 0);
    }
    a->func_ov013_02101260();
    if (a->mUnk_b620 != 0) {
        func_02029f5c(a->mUnk_b620, 0);
        func_02029ee4(a->mUnk_b620, 1);
        func_0208e448(a->mUnk_b5fc, a->mUnk_b620, 31, 7);
    }
}

void func_ov013_02101d70(ModeCommu *a) {
    Unk020b4f84 u;
    FSFile f;
    Obj *p;
    if (a->mUnk_b5d0 == 0) {
        func_020b5124(&u);
        func_020cbe2c(&f);
        func_020b45b8(&f, data_ov013_02107f64);
        a->mUnk_b5d0 = func_020b20e8(func_ov013_02101c6c_inline(&f, 1));
        func_020b44a0(&f, a->mUnk_b5d0, 0);
        DC_FlushRange(a->mUnk_b5d0, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_b5d0, func_020b4554(&f));
        a->mUnk_b640 = (s32) func_020b4f84(&u, 0);
        if (func_ov013_02100398_inline2(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (a->mUnk_b624 == 0) {
        p = new Obj(0);
        a->mUnk_b624 = p;
        func_0202a088(a->mUnk_b624, a->mUnk_b640, 0, 1);
        func_02029f10(a->mUnk_b624, 0xa1, 0x84 - a->mUnk_bd64);
        func_0202a148(a->mUnk_b624, 0);
        func_02029ee4(a->mUnk_b624, 1);
        func_02029f5c(a->mUnk_b624, 0);
    }
    a->func_ov013_02100f94();
}

void func_ov013_02101c6c(ModeCommu *a) {
    Unk020b4f84 u;
    FSFile f;
    Obj *p;
    if (a->mUnk_b5d4 == 0) {
        func_020b5124(&u);
        func_020cbe2c(&f);
        func_020b45b8(&f, data_ov013_02107f48);
        a->mUnk_b5d4 = func_020b20e8(func_ov013_02101c6c_inline(&f, 1));
        func_020b44a0(&f, a->mUnk_b5d4, 0);
        DC_FlushRange(a->mUnk_b5d4, func_020b4554(&f));
        func_020b5148(&u, a->mUnk_b5d4, func_020b4554(&f));
        a->mUnk_b644 = (s32) func_020b4f84(&u, 0);
        if (func_ov013_02100398_inline2(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (a->mUnk_b628 == 0) {
        p = new Obj(32);
        a->mUnk_b628 = p;
        func_0202a088(a->mUnk_b628, a->mUnk_b644, 0, 1);
        func_02029f10(a->mUnk_b628, 0x80 - a->mUnk_bd66, 0x7c);
        func_0202a148(a->mUnk_b628, 0);
        func_02029ee4(a->mUnk_b628, 0);
        func_02029f5c(a->mUnk_b628, 0);
    }
}

void func_ov013_02101c38(ModeCommu *a, s32 b, s32 c) {
    CursorObjBase *p = a->mUnk_b5f8;
    if (p != 0) {
        c = c - a->mUnk_bd64;
        if (c < 0) {
            c += 0x200;
        }
        if (c > 0xc0) {
            c = 0xc0;
        }
        func_0208e140(p, b, c);
    }
}

void func_ov013_02101c04(ModeCommu *a) {
    CursorObjBase *p = a->mUnk_b5fc;
    s32 c;
    if (p != 0) {
        c = 0x58 - a->mUnk_bd64;
        if (c < 0) {
            c += 0x200;
        }
        func_0208e140(p, 0x80, c);
    }
}

void func_ov013_02101bc8(ModeCommu *a) {
    Obj *p = a->mUnk_b624;
    s32 c;
    if (p != 0) {
        c = 0x84 - a->mUnk_bd64;
        if (c < 0) {
            c += 0x200;
        }
        if (c > 0xc0) {
            c = 0xc0;
        }
        func_02029f10(p, 0xa1, c);
    }
}

void func_ov013_02101b94(ModeCommu *a) {
    Obj *p = a->mUnk_b628;
    s32 c;
    if (p != 0) {
        c = 0x80 - a->mUnk_bd66;
        if (c < 0) {
            c += 0x200;
        }
        func_02029f10(p, c, 0x7c);
    }
}

void func_ov013_02101b54(ModeCommu *a) {
    CommuAntennaObj *p = a->mUnk_b618;
    s32 c;
    if (p != 0 && p->mUnk_4d != 0) {
        c = 0xe4 - a->mUnk_bd66;
        if (c < 0) {
            c += 0x200;
        }
        func_02029f10(p, c, 0x14);
    }
}

void ModeCommu::func_ov013_02101b18() {
    s32 i;
    CursorObjBase *p;
    for (i = 0; i < 3; i++) {
        p = mUnk_b5d8[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                ::operator delete(p);
            }
            mUnk_b5d8[i] = 0;
        }
    }
}

void ModeCommu::func_ov013_02101adc() {
    s32 i;
    CursorObjBase *p;
    for (i = 0; i < 5; i++) {
        p = mUnk_b5e4[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                ::operator delete(p);
            }
            mUnk_b5e4[i] = 0;
        }
    }
}

void ModeCommu::func_ov013_02101a98() {
    CursorObjBase *p = mUnk_b5f8;
    if (p != 0) {
        if (p != 0) {
            func_0208e19c(p);
            ::operator delete(p);
        }
        mUnk_b5f8 = 0;
    }
    if (mUnk_b5c0 != 0) {
        func_020b20b0(mUnk_b5c0);
        mUnk_b5c0 = 0;
    }
}

void ModeCommu::func_ov013_02101a54() {
    CursorObjBase *p = mUnk_b5fc;
    if (p != 0) {
        if (p != 0) {
            func_0208e19c(p);
            ::operator delete(p);
        }
        mUnk_b5fc = 0;
    }
    if (mUnk_b5c4 != 0) {
        func_020b20b0(mUnk_b5c4);
        mUnk_b5c4 = 0;
    }
}

void ModeCommu::func_ov013_02101a1c() {
    if (mUnk_b624 != 0) {
        if (mUnk_b624 != 0) {
            mUnk_b624->vfunc_04();
        }
        mUnk_b624 = 0;
    }
    if (mUnk_b5d0 != 0) {
        func_020b20b0(mUnk_b5d0);
        mUnk_b5d0 = 0;
    }
}

void ModeCommu::func_ov013_021019e4() {
    if (mUnk_b628 != 0) {
        if (mUnk_b628 != 0) {
            mUnk_b628->vfunc_04();
        }
        mUnk_b628 = 0;
    }
    if (mUnk_b5d4 != 0) {
        func_020b20b0(mUnk_b5d4);
        mUnk_b5d4 = 0;
    }
}
