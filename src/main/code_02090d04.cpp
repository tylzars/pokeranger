#include "main/code_02090d04.h"
#include "main/code_02005400.h"
#include "main/code_020021e8.h"
#include "main/code_02006dbc.h"
#include "main/code_02006e10.h"
#include "main/code_02006fc8.h"
#include "main/code_02007010.h"
#include "main/code_0200405c.h"
#include "main/code_02091280.h"
#include "main/code_020921a4.h"
#include "main/code_020346f0.h"
#include "main/code_02058084.h"
#include "main/code_0204f568.h"
#include "main/code_02048acc.h"
#include "main/code_02003260.h"
#include "main/code_020935ec.h"
#include "main/code_0204efa8.h"
#include "main/code_020701e4.h"
#include "main/code_02002398.h"
#include "main/code_02007bc4.h"
#include "main/code_0200a0d8.h"
#include "main/code_0206549c.h"

#pragma thumb off

s32 func_02091160(Unk02092d04 *a) {
    Unk02003260C *r;
    Unk02058450D t;
    Unk02003260F *g;
    Unk0204fc00B *p;
    Vec3 *v;
    s32 i;
    if (a->mUnk_480 == 0) {
        return 0;
    }
    if (a->mUnk_494 != 0 && a->mUnk_494->mUnk_23 == 1 && a->mUnk_644 != 0) {
        r = (Unk02003260C *) a->mUnk_2f8;
        if (r == 0) {
            g = data_020f44bc;
            v = a->vfunc_76();
            for (i = 0; i < 4; i++) {
                if (g->mUnk_6f1c[i] != 0 && g->mUnk_6f1c[i]->vfunc_34(v) != 0) {
                    r = g->mUnk_6f1c[i];
                    goto found;
                }
            }
            r = 0;
        }
    found:
        for (p = a->mUnk_644; p != 0; p = p->mUnk_04) {
            t.mUnk_00 = p->mUnk_08;
            t.mUnk_04 = p->mUnk_0a;
            func_02058244(&a->mUnk_2fc, r, &t, p);
        }
        func_0204fbb4((UnkStruct_020519cc *) a->mUnk_2f8, (Unk020519ccI *) a->mUnk_644);
        a->mUnk_644 = 0;
        return 1;
    }
    return 0;
}

void func_0209115c(Unk02092d04 *a, UnkStruct_02064f60 *b) {}

void func_0209110c(Unk02092d04 *a, Unk0206549c *b) {
    if (b != 0) {
        s32 f = 0;
        if (a->mUnk_494 != 0) {
            if (a->mUnk_494->mUnk_1b != 0) {
                f = 1;
            }
        }
        if (f != 0) {
            if ((a->mUnk_508 & b->mUnk_48) != 0) {
                func_02093e28(a);
            }
        }
    }
}

Vec3 func_02090f98(Unk02092d04 *a, UnkStruct_020346f0 *b) {
    Vec3 t;
    Unk02007048 *w;
    s32 i;
    a->mUnk_69c = b->vfunc_4();
    for (i = 0; i < 8; i++) {
        a->mUnk_6a0[i] = (Unk02007048B *) func_02005400(b, data_020eba74[i]);
    }
    a->mUnk_5c0 = func_02006e10((Unk02006e80 *) data_020f1888, a->mUnk_6a0[0]);
    func_02006fc8(a->mUnk_5c0, 0x7fff);
    func_020b1468(&t, 0x10000, 0x10000, 0x1000);
    w = a->mUnk_5c0;
    w->mUnk_70 = t.x;
    w->mUnk_74 = t.y;
    w->mUnk_78 = t.z;
    func_0200702c(a->mUnk_5c0, a->vfunc_76());
    a->mUnk_5c0->mUnk_87 = b->mUnk_8e[1];
    Vec3 u = *a->vfunc_76();
    if (a->mUnk_69c == 47 || a->mUnk_69c == 48) {
        func_02091574(a, 23);
        u.z -= 0x1000;
    } else if (a->mUnk_69c == 96) {
        func_02091574(a, 28);
        u.z -= 0x3000;
    } else if (a->mUnk_69c == 203) {
        func_02091574(a, 23);
        u.z -= 0x1000;
    }
    return u;
}

void func_02090f38(Unk02092d04 *a, UnkStruct_0200568c *b) {
    if (a->mUnk_69c == 47 || a->mUnk_69c == 48) {
        func_02091574(a, 24);
        b->func_02002474(a->vfunc_76());
        func_0200411c(b, 1);
    }
}

s32 func_02090f2c(Unk02092d04 *a) {
    return func_02091910(a);
}

void func_02090eb8(Unk02092d04 *a, UnkStruct_0200568c *b) {
    if (a->mUnk_69c == 47 || a->mUnk_69c == 48) {
        func_020021e8(&a->mUnk_5c0->mUnk_2a0, (u32) a->mUnk_5c0->mUnk_30, 1);
        func_02091574(a, 27);
        func_0200411c(b, 0);
    } else if (a->mUnk_69c == 96 || a->mUnk_69c == 203) {
        func_02091574(a, 25);
    }
}

void func_02090e88(Unk02092d04 *a) {
    if (a->mUnk_5c0 != 0) {
        func_02006dbc(data_020f1888, (Unk02006dbc *) a->mUnk_5c0);
        a->mUnk_5c0 = 0;
    }
}

Unk020519ccF::Unk020519ccF() {
    mUnk_0000 = 0;
}

Unk020519ccF::~Unk020519ccF() {
    Unk02092d04 *p;
    while ((p = mUnk_0000) != 0) {
        if (p != 0) {
            p->vfunc_1();
        }
    }
}

void func_02090df4(Unk020519ccF *a) {
    Unk02092d04 *p;
    for (p = a->mUnk_0000; p != 0; p = p->mUnk_488) {
        p->vfunc_43();
    }
    for (p = a->mUnk_0000; p != 0; p = p->mUnk_488) {
        func_02092c24(p);
    }
}

void func_02090dc8(Unk020519ccF *a) {
    Unk02092d04 *p;
    for (p = a->mUnk_0000; p != 0; p = p->mUnk_488) {
        p->vfunc_69();
    }
}

void func_02090d9c(Unk020519ccF *a) {
    Unk02092d04 *p;
    for (p = a->mUnk_0000; p != 0; p = p->mUnk_488) {
        p->vfunc_70();
    }
}

void func_02090d78(Unk020519ccF *a) {
    Unk02092d04 *p;
    for (p = a->mUnk_0000; p != 0; p = p->mUnk_488) {
        func_020922dc(p);
    }
}

u8 func_02090d70(Unk02092d04 *a) {
    return a->mUnk_4f2;
}

void func_02090d68(Unk02092d04 *a, s32 b) {
    a->mUnk_504 = b;
}

Vec3 func_02090d34() {
    Vec3 v;
    func_020b1468(&v, 0, 0x5000, 0);
    return v;
}

Unk02005450B **func_02090d2c(Unk02092d04 *a) {
    return (Unk02005450B **) a->mUnk_650;
}

s32 func_02090d18(Unk02092d04 *a) {
    if (a->mUnk_490 != 0) {
        return a->mUnk_490->mUnk_04;
    }
    return 0;
}

s32 func_02090d04(Unk02092d04 *a) {
    if (a->mUnk_494 != 0) {
        return a->mUnk_494->mUnk_00;
    }
    return 0;
}
