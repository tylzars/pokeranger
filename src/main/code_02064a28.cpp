#include "main/code_02064a28.h"
#include "main/code_020346f0.h"
#include "main/code_020b132c.h"
#include "main/code_020b126c.h"
#include "main/code_020b1000.h"
#include "main/code_020650e4.h"
#include "main/code_020651f8.h"
#include "main/code_020539cc.h"
#include "main/code_0200568c.h"
#include "itcm/code_01ffe930.h"

#pragma thumb off

s32 func_02064a28(UnkStruct_02064f60 *a, Vec3 *b, Vec3 *c) {
    s32 x[2];
    s32 z[2];
    s32 i;
    UnkStruct_02064f60 *p;
    if ((a->mUnk_07 & 1) == 0) {
        return 0;
    }
    if ((a->mUnk_07 & 0x20) == 0) {
        return 0;
    }
    Vec3 s = *(Vec3 *) &a->mUnk_08;
    i = 0;
    *(Vec3 *) &a->mUnk_08 = *b;
    for (p = data_020f4584->mUnk_00; p != 0; p = p->mUnk_3c) {
        UnkStruct_020346f0 *o;
        s32 n;
        if (p == a) {
            continue;
        }
        if ((p->mUnk_07 & 1) == 0) {
            continue;
        }
        if ((p->mUnk_07 & 0x20) == 0) {
            continue;
        }
        o = (UnkStruct_020346f0 *) p->mUnk_34;
        if (o == 0) {
            continue;
        }
        if ((o->mUnk_418 & 0xe000) != 0) {
            continue;
        }
        if (o->vfunc_53() != 0) {
            continue;
        }
        if (p->mUnk_04 != 2) {
            if (p->mUnk_04 != 0x20) {
                continue;
            }
            if ((o->mUnk_418 & 0x80000) == 0) {
                continue;
            }
            if (o->mUnk_474 == 0 && o->mUnk_468 == 0) {
                continue;
            }
        }
        Vec3 u = *o->vfunc_76();
        Vec3 v = *(Vec3 *) &o->mUnk_390;
        Vec3 d;
        Vec3 e;
        if (u.x - v.x != 0) {
            continue;
        }
        if (u.z - v.z != 0) {
            continue;
        }
        if (func_0206518c(&a->mUnk_08, &p->mUnk_08) == 0) {
            continue;
        }
        d = *b;
        Vec3 *q = (Vec3 *) &p->mUnk_08;
        e = *q;
        func_020b141c(&d, &e);
        d.y = 0;
        n = func_020b126c(&d);
        if (n <= 0) {
            continue;
        }
        func_020b12cc(&d);
        n = a->mUnk_08.mUnk_24 + p->mUnk_08.mUnk_24 - n;
        x[i] = d.x * n >> 12;
        z[i] = d.z * n >> 12;
        i++;
        if (i == 2) {
            break;
        }
    }
    *(Vec3 *) &a->mUnk_08 = s;
    if (i == 1) {
        c->x = b->x + x[0];
        c->y = b->y;
        c->z = b->z + z[0];
    } else if (i == 2) {
        c->x = x[1] + (b->x + x[0]);
        c->y = b->y;
        c->z = z[1] + (b->z + z[0]);
    }
    return i > 0;
}

void func_02064cd0(UnkStruct_02064f60 *a) {
    UnkStruct_02064f60 *p;
    Unk020651f8 *r;
    if ((a->mUnk_07 & 1) == 0) {
        return;
    }
    r = &a->mUnk_08;
    for (p = a->mUnk_3c; p != 0; p = p->mUnk_3c) {
        if ((p->mUnk_07 & 1) == 0) {
            continue;
        }
        s32 k = a->mUnk_04 | p->mUnk_04;
        if (k == 0x21) {
            if (func_020650e4(r, &p->mUnk_08, 0x1400) == 0) {
                continue;
            }
            if ((p->mUnk_04 & a->mUnk_05) != 0) {
                a->func_v2(p);
            }
            if ((a->mUnk_04 & p->mUnk_05) != 0) {
                p->func_v2(a);
            }
        } else if (k == 0x24) {
            if (func_020650e4(r, &p->mUnk_08, 0x1400) == 0) {
                continue;
            }
            if ((p->mUnk_04 & a->mUnk_05) != 0) {
                a->func_v2(p);
            }
            if ((a->mUnk_04 & p->mUnk_05) != 0) {
                p->func_v2(a);
            }
        } else {
            if (func_01ffea60(r, &p->mUnk_08) == 0) {
                continue;
            }
            if ((p->mUnk_04 & a->mUnk_05) != 0) {
                a->func_v2(p);
            }
            if ((a->mUnk_04 & p->mUnk_05) != 0) {
                p->func_v2(a);
            }
        }
    }
}

void func_02064e58(UnkStruct_02064f60 *a) {
    s32 f;
    s32 t;
    Vec3 *v;
    if ((a->mUnk_07 & 2) != 0) {
        return;
    }
    v = a->func_v4();
    a->mUnk_08.mUnk_00 = v->x;
    a->mUnk_08.mUnk_04 = v->y;
    a->mUnk_08.mUnk_08 = v->z;
    v = a->func_v5();
    a->mUnk_08.mUnk_0c = v->x;
    a->mUnk_08.mUnk_10 = v->y;
    a->mUnk_08.mUnk_14 = v->z;
    f = 0;
    t = a->func_v6();
    if (t != a->mUnk_08.mUnk_18) {
        a->mUnk_08.mUnk_18 = t;
        f = 1;
    }
    t = a->func_v7();
    if (t != a->mUnk_08.mUnk_20) {
        f = 1;
        a->mUnk_08.mUnk_20 = t;
    }
    if (f != 0) {
        a->mUnk_08.mUnk_24 = MUL_FIXED12_ROUNDED(a->mUnk_08.mUnk_20, a->mUnk_08.mUnk_18);
        a->mUnk_08.mUnk_28 = MUL_FIXED12_ROUNDED(a->mUnk_08.mUnk_20, a->mUnk_08.mUnk_1c);
    }
    a->mUnk_07 |= 2;
}
