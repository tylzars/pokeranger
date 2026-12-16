#include "main/code_020375f0.h"
#include "main/code_02041584.h"
#include "main/code_020415d8.h"
#include "main/code_02041028.h"
#include "main/code_020446f0.h"
#include "main/code_02044844.h"
#include "main/code_0204487c.h"
#include "main/code_02044ab4.h"
#include "main/code_0203ffe0.h"
#include "main/code_0205f51c.h"
#include "main/code_0203ea1c.h"
#include "main/code_020043d8.h"

// non-matching: size: 4 bytes smaller; in the data_020dd88c loop the first member is loaded into r2 and reused (adds
// r5, r2, #0), not loaded into r0 with a later reload (ldr r0, pool; ldrsh r5, [r0, r2]); all later branch offsets
// differ by 4
void func_020375f0(UnkStruct_020346f0 *a, Unk020655e0C *b, int c, Vec3 *d, Vec3 *e) {
    Unk0206a318C k;
    Unk0206a318C l;
    Unk0206a318C m;
    int n;
    int o;

    if (a->mUnk_4a0 == 1) {
        switch (a->vfunc_17()) {
            case 17:
            case 18:
            case 23:
            case 30:
            case 48:
                if (c == 1) {
                    c = 0;
                }
                if (c == 2) {
                    c = 3;
                }
                a->mUnk_6bc = func_02044844(c);
                func_020415bc(a);
                c = func_020415d8(a);
                break;
        }
    }
    if (a->mUnk_4a4 == 36) {
        if (c == 1) {
            c = 0;
        }
        if (c == 2) {
            c = 3;
        }
    }
    o = func_0204487c(func_02044844(c));
    if (c == 0 || c == 2) {
        a->mUnk_6ec = o - 0x429;
    } else {
        a->mUnk_6ec = o + 0x429;
    }
    Vec3 f = func_020447c0(a->mUnk_6ec);
    Vec3 g;
    Vec3 h;
    Vec3 j;
    n = a->mUnk_4b8->mUnk_28->mUnk_0a;
    f.x = (f.x * n) >> 12;
    f.z = (f.z * n) >> 12;
    j = func_02041028(a, c);
    g.x = j.x;
    g.y = j.y;
    g.z = j.z;
    if (e != 0) {
        e->x = g.x;
        e->y = g.y;
        e->z = g.z;
    }
    c = a->mUnk_4b8->mUnk_28->mUnk_00;
    if (c == 0x18e) {
        if (func_02044ab4(2) != 0) {
            c = 0x18f;
        }
    }
    if (a->mUnk_618 == 13) {
        int p = 0;
        int q = 0;
        int r = func_02044ab4(100);
        for (; data_020dd88c[p].mUnk_00 != 0; p++) {
            q += data_020dd88c[p].mUnk_02;
            if (q >= r) {
                c = data_020dd88c[p].mUnk_00;
                break;
            }
        }
    }
    a->mUnk_673 = a->mUnk_4b8->mUnk_28->mUnk_07;
    if (d != 0) {
        func_0203ffe0(&k, a, c, &g, &f, d, 0xffff);
        b->mUnk_00 = (Unk020655e0B *) k.mUnk_00;
        b->mUnk_04 = k.mUnk_04;
    } else {
        func_0203fffc(&l, a, c, &g, &f, 0xffff);
        b->mUnk_00 = (Unk020655e0B *) l.mUnk_00;
        b->mUnk_04 = l.mUnk_04;
    }
    a->mUnk_673 = 0;
    if (a->vfunc_7() == 209) {
        h.x = g.x;
        h.y = g.y;
        h.z = g.z;
        h.y = g.y + 0x8000;
        func_0203fffc(&m, a, 0x164, &h, &f, 0xffff);
    }
    switch (a->mUnk_618) {
        case 12:
        case 13: {
            Unk0205f51c *s = (Unk0205f51c *) ((u8 *) a->mUnk_2f8 + 0x374);
            if (s != 0) {
                switch (c) {
                    case 47:
                        func_0205f51c(s, &g);
                        break;
                    case 51:
                        func_0205f588(s, &g);
                        break;
                    case 52:
                        func_0205f68c(s, &g);
                        break;
                    case 53:
                        func_0205f5f4(s, &g);
                        break;
                }
            }
        }
    }
    if (a->mUnk_4a0 == 1) {
        u32 t = 0;
        switch (a->vfunc_17()) {
            case 17:
                t = 0x80;
                break;
            case 18:
                t = 0x400000;
                break;
            case 48:
                t = 0x200000;
                break;
        }
        if (t != 0) {
            UnkStruct_020346f0 *u = (UnkStruct_020346f0 *) a->mUnk_48c->mUnk_00;
            while (u != 0) {
                if (u != a && (u->mUnk_418 & 16) && u->mUnk_4a0 == 0) {
                    if (func_020043d8(u) != 0) {
                        func_0203ea1c(u, t, 0);
                    }
                }
                u = (UnkStruct_020346f0 *) u->mUnk_490;
            }
        }
    }
}
