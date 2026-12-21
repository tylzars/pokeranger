#include "main/code_0205611c.h"
#include "main/code_0201a5c8.h"
#include "main/code_02019218.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020878ac.h"
#include "code_020c833c.h"
#include "file_archive_access_7.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02059db8.h"
#include "main/code_02002970.h"
#include "main/code_02007bc4.h"
#include "main/code_02049e1c.h"
#include "main/code_0204fc68.h"
#include "main/code_0204fef8.h"
#include "main/code_020b44a0.h"

#pragma thumb on

s32 func_020567b8(Unk02040018E **a, s32 b) {
    return func_0205008c(*a, b);
}

s32 func_020567ac(Unk02040018E **a, s32 b) {
    return func_02050008(*a, b);
}

s32 func_020567a0(Unk02040018E **a, s32 b) {
    return func_0204ff84(*a, b);
}

u32 func_02056784(Unk02040018E **a) {
    if (*a != 0) {
        return func_0204ff1c((UnkStruct_02049e1c *) *a);
    }
    return 0x7fff;
}

u32 func_02056768(Unk02040018E **a) {
    if (*a != 0) {
        return func_0204ff50((UnkStruct_02049e1c *) *a);
    }
    return 0x7fff;
}

Vec3 func_0205675c(Unk02040018E **a, s32 b) {
    return func_0204fd64(*a);
}

s32 func_02056750(Unk02040018E **a, u32 b) {
    return func_0204fca8(*a, b);
}

static inline s32 func_020566ac_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

Unk02048accD::Unk02048accD() {
    FSFile f;
    Unk020b4f84 g;
    u32 n;
    u8 *q;
    mUnk_00.mUnk_00 = 7;
    mUnk_00.mUnk_04 = 7;
    mUnk_08 = 0;
    data_020f44d0 = (Unk020f44d0 *) this;
    func_020b46d8(&f, data_020e6ff4);
    mUnk_08 = (u8 *) func_020b20e8(func_020b4554(&f) * (this != 0 ? 1 : 1));
    func_020b44a0(&f, mUnk_08, 0);
    DC_FlushRange(mUnk_08, func_020b4554(&f));
    n = func_020b4554(&f);
    q = mUnk_08;
    func_020b5124(&g);
    func_020b5148(&g, q, n);
    mUnk_0c = (Unk02048accK *) func_020b4fb0(&g, data_020e7004);
    mUnk_10 = (Unk02048accL *) func_020b4fb0(&g, data_020e7010);
    if (func_020566ac_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

Unk02048accD::~Unk02048accD() {
    data_020f44d0 = 0;
    if (mUnk_08 != 0) {
        func_020b20b0(mUnk_08);
    }
}

u32 func_02056650(Unk02048accD *a, s32 b) {
    s32 s = 0;
    s32 n;
    Unk02048accK *r = &a->mUnk_0c[b];
    Unk02048accM *p = r->mUnk_04;
    Unk02048accM *c;
    while (p->mUnk_00 != 0) {
        s += p->mUnk_02;
        p++;
    }

    n = func_020b2bd4(&a->mUnk_00, s);
    for (c = r->mUnk_04; c->mUnk_00 != 0; c++) {
        if (n > c->mUnk_02) {
            n -= c->mUnk_02;
        } else {
            return c->mUnk_00;
        }
    }

    return 0;
}

u32 func_02056634(Unk02048accD *a, u32 b) {
    Unk02048accL *p = a->mUnk_10;
    if (p != 0) {
        while (p->mUnk_00 != 0) {
            if (p->mUnk_00 == b) {
                return p->mUnk_02;
            }
            p++;
        }
    }
    return 0;
}

Unk02059db8I *func_0205658c(Unk02059db8I *a) {
    s32 i;
    a->mUnk_00 = 0;
    for (i = 0; i < 36; i++) {
        a->mUnk_08[i].mUnk_00 = 0;
        a->mUnk_08[i].mUnk_01 = 0;
        a->mUnk_08[i].mUnk_02 = 0;
        a->mUnk_08[i].mUnk_03 = 0;
        a->mUnk_08[i].mUnk_04 = 0;
        a->mUnk_08[i].mUnk_05 = 0;
        a->mUnk_08[i].mUnk_08 = 0;
        a->mUnk_08[i].mUnk_0c = 0;
        a->mUnk_08[i].mUnk_0e = 0;
    }
    a->mUnk_05 = func_0201a62c(data_020f18b0, 0x11200018) > 0x1388 ? 1 : 0;
    a->mUnk_04 = func_0201a62c(data_020f18b0, 0x11200016) > 0xdac ? 1 : 0;
    a->mUnk_06 = func_0201a62c(data_020f18b0, 0x11200014) > 0xc350 ? 1 : 0;
    a->mUnk_07 = func_0201a62c(data_020f18b0, 0x1100001c) != 0 ? 1 : 0;
    return a;
}

void func_02056588(Unk02059db8I *a) {}

s32 func_02056584() {
    return 0;
}

s32 func_02056580() {
    return 0;
}

s32 func_0205657c() {
    return 0;
}

// non-matching: regs: the register of the table element pointer in the four inner loops (+0x1e0, +0x1e2, +0x228,
// +0x2b2) is r1 vs r0 and the counter r0 vs r1 (r3/r2 in the last two loops): 41 words differ (first +0x1e0)
void func_020561ec(Unk02059db8I *a, UnkStruct_020519cc *b) {
    s32 f0 = 0;
    s32 f1 = 0;
    s32 i;
    s32 j;
    s32 h;
    a->mUnk_00++;
    for (i = 0; i < 36; i++) {
        Unk02059db8K *e = &a->mUnk_08[i];
        if (e->mUnk_04 != 0 && e->mUnk_00 == 0 && e->mUnk_03 == 0) {
            s32 k = 1;
            Unk02048accK *r = &((Unk02048accK *) data_020f44d0->mUnk_0c)[i];
            if (r->mUnk_0a != 0 && e->mUnk_05 == 0) {
                k = 0;
            }
            if (r->mUnk_0d == 1) {
                if (a->mUnk_04 == 0) {
                    k = 0;
                }
            } else if (r->mUnk_0d == 2) {
                if (a->mUnk_05 == 0) {
                    k = 0;
                }
            } else if (r->mUnk_0d == 3) {
                if (a->mUnk_06 == 0) {
                    k = 0;
                }
            } else if (r->mUnk_0d == 4) {
                if (a->mUnk_07 == 0) {
                    k = 0;
                }
            }
            if (r->mUnk_0b == 1) {
                Unk0205611cA *o = (Unk0205611cA *) b->mUnk_1ae0;
                if ((o != 0 ? o->vfunc_25() : 0) == 0) {
                    k = 0;
                }
            } else if (r->mUnk_0b == 2) {
                Unk0205611cA *o = (Unk0205611cA *) b->mUnk_1ae0;
                if ((o != 0 ? o->vfunc_24() : 0) == 0) {
                    k = 0;
                }
            } else if (r->mUnk_0b == 3) {
                Unk0205611cA *o = (Unk0205611cA *) b->mUnk_1ae0;
                if ((o != 0 ? o->vfunc_23() : 0) == 0) {
                    k = 0;
                }
            }
            if (r->mUnk_0c != 0 && b->mUnk_1a2b == 0) {
                k = 0;
            }
            if (r->mUnk_12 != 0 && a->mUnk_08[r->mUnk_12].mUnk_00 == 0) {
                k = 0;
            }
            if (r->mUnk_1c != 0 && r->mUnk_1e != 0 && r->mUnk_1c > e->mUnk_0c) {
                k = 0;
            }
            if (r->mUnk_0e != 0 && r->mUnk_0e * 60 > a->mUnk_00) {
                k = 0;
            }
            if (k != 0) {
                e->mUnk_08++;
            } else {
                e->mUnk_08 = 0;
            }
            if (r->mUnk_10 != 0 && r->mUnk_10 * 60 > e->mUnk_08) {
                k = 0;
            }
            if (k != 0) {
                e->mUnk_01 = 1;
                e->mUnk_0c = 0;
                e->mUnk_08 = 0;
                f0 = 1;
            }
        }
    }
    if (f0 != 0) {
        for (h = 0; h < 36; h++) {
            Unk02059db8K *e = &a->mUnk_08[h];
            if (e->mUnk_01 != 0) {
                Unk02048accK *r = &((Unk02048accK *) data_020f44d0->mUnk_0c)[h];
                if (r->mUnk_22 != 0) {
                    for (s32 m = 0; m < 36; m++) {
                        s32 t = ((Unk02048accK *) data_020f44d0->mUnk_0c)[m].mUnk_00;
                        if (t == r->mUnk_22) {
                            a->mUnk_08[m].mUnk_02 = 1;
                            f1 = 1;
                        }
                    }
                }
                if (r->mUnk_24 != 0) {
                    a->mUnk_08[r->mUnk_24].mUnk_02 = 1;
                    f1 = 1;
                }
                if (r->mUnk_26 != 0) {
                    for (s32 m = 0; m < 36; m++) {
                        s32 t = ((Unk02048accK *) data_020f44d0->mUnk_0c)[m].mUnk_00;
                        if (t == r->mUnk_26) {
                            a->mUnk_08[m].mUnk_03 = 1;
                            f1 = 1;
                        }
                    }
                }
                if (r->mUnk_28 != 0) {
                    a->mUnk_08[r->mUnk_28].mUnk_03 = 1;
                    f1 = 1;
                }
                e->mUnk_02 = 0;
                e->mUnk_00 = 1;
                e->mUnk_01 = 0;
                e->mUnk_0e++;
            }
        }
    }
    if (f1 != 0) {
        for (j = 0; j < 36; j++) {
            Unk02059db8K *e = &a->mUnk_08[j];
            if (e->mUnk_00 != 0) {
                if (e->mUnk_02 != 0 || e->mUnk_03 != 0) {
                    Unk02048accK *r = &((Unk02048accK *) data_020f44d0->mUnk_0c)[j];
                    if (r->mUnk_2a != 0) {
                        if (r->mUnk_22 != 0) {
                            for (s32 m = 0; m < 36; m++) {
                                s32 t = ((Unk02048accK *) data_020f44d0->mUnk_0c)[m].mUnk_00;
                                if (t == r->mUnk_22) {
                                    a->mUnk_08[m].mUnk_02 = 0;
                                }
                            }
                        }
                        if (r->mUnk_24 != 0) {
                            a->mUnk_08[r->mUnk_24].mUnk_02 = 0;
                        }
                    }
                    if (r->mUnk_2b != 0) {
                        if (r->mUnk_26 != 0) {
                            for (s32 m = 0; m < 36; m++) {
                                s32 t = ((Unk02048accK *) data_020f44d0->mUnk_0c)[m].mUnk_00;
                                if (t == r->mUnk_26) {
                                    a->mUnk_08[m].mUnk_03 = 0;
                                }
                            }
                        }
                        if (r->mUnk_28 != 0) {
                            a->mUnk_08[r->mUnk_28].mUnk_03 = 0;
                        }
                    }
                }
                if (e->mUnk_03 != 0) {
                    e->mUnk_00 = 0;
                }
                e->mUnk_0e++;
            }
        }
    }
    if (a->mUnk_00 % 60 == 0) {
        for (i = 0; i < 36; i++) {
            if (a->mUnk_08[i].mUnk_0e > 5) {
                break;
            }
        }
        for (j = 0; j < 36; j++) {
            a->mUnk_08[j].mUnk_0e = 0;
        }
    }
}

s32 func_020561bc(Unk02059db8I *a, s32 b) {
    if (a->mUnk_08[b].mUnk_00 != 0 && a->mUnk_08[b].mUnk_02 == 0) {
        if (((Unk02048accK *) data_020f44d0->mUnk_0c)[b].mUnk_08 != 0) {
            return 1;
        }
    }
    return 0;
}

void func_0205611c(Unk02059db8I *a, Unk02003260A *b, s32 c) {
    s32 v = b->vfunc_10();
    u32 w = ((Unk02048accK *) data_020f44d0->mUnk_0c)[c].mUnk_00;
    s32 i;
    for (i = 0; i < 36; i++) {
        Unk02059db8K *e = &a->mUnk_08[i];
        if (e->mUnk_04 != 0) {
            Unk02048accK *r = &((Unk02048accK *) data_020f44d0->mUnk_0c)[i];
            if (r->mUnk_1e == 1) {
                u16 x = r->mUnk_14;
                if ((x != 0 && x == w) || r->mUnk_16 == v || r->mUnk_18 == v || r->mUnk_1a == v) {
                    e->mUnk_0c++;
                }
            } else if (r->mUnk_1e == 2) {
                u16 x = r->mUnk_14;
                if ((x != 0 && x == w) || r->mUnk_16 == v || r->mUnk_18 == v || r->mUnk_1a == v) {
                    e->mUnk_0c++;
                } else {
                    e->mUnk_0c = 0;
                }
            }
        }
    }
}
