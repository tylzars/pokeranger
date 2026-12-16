#include "main/code_0206a390.h"
#include "main/code_020697bc.h"
#include "main/code_020698d4.h"
#include "main/code_02069c40.h"
#include "main/code_0206a7d4.h"
#include "main/code_0206e688.h"
#include "main/code_0206e734.h"
#include "main/code_0206e838.h"
#include "main/code_020d93b4.h"

#pragma thumb off

// non-matching: size, frame: the call at +0xe4..+0xfc has lsl r1, r9, #16 and lsr r1, r1, #16 before the bl and ldrh r0
// in place of ldrh r1 at +0xe0; 4 bytes larger
Unk0206a318B *func_0206a390(void *a, u32 b, UnkStruct_020346f0 *c, Vec3 *d, Vec3 *e, Vec3 *f, u16 g, u16 h, u16 i,
                            int j) {
    Unk0206a390 *k = (Unk0206a390 *) a;
    Unk020f46b4A *l;
    Unk0206a318B *m;
    u8 n;
    Vec3 o;
    Vec3 p;
    Vec3 *w;
    Unk0206a318C q;
    Unk0206a318C r;
    u16 s;
    u16 t;
    if (b == 0) {
        return 0;
    }
    if (func_0206e838((u16) b) != 0) {
        l = 0;
        n = 1;
    } else {
        l = func_020697e4(data_020f46b4, b);
        k->mUnk_1c++;
        if (k->mUnk_1e < k->mUnk_1c + 2) {
            k->mUnk_1c--;
            if (l->mUnk_03 != 0) {
                return 0;
            }
        }
        if (k->mUnk_1e < k->mUnk_1c + 1) {
            k->mUnk_1c--;
            if (func_020698d4((Unk020698d4 *) a, l->mUnk_03) == 0) {
                return 0;
            }
        }
        n = 0;
    }
    m = func_0206a318((Unk0206a318 *) a);
    if (m != 0) {
        func_0206a7d4((s32) a, b, (Unk02003260A *) c, h, i, (Unk0206a7d4 *) m, (Unk0206a7d4B *) l);
        if (n != 0) {
            if (func_02069c40(a, b, (Unk02003260A *) c, h, (Unk02069c40 *) m) != 0) {
                return m;
            }
            m->mUnk_00 = 0;
            return 0;
        }
        if (g == 0xffff) {
            j = 6;
            s = l->mUnk_32;
            t = 0xffff;
        } else if (l->mUnk_32 == 1) {
            s = 1;
            t = g;
        } else {
            s = g;
            t = 0xffff;
        }
        m->mUnk_28 = s;
        m->mUnk_2a = t;
        m->mUnk_3d_4 = (u8) j;
        w = e;
        func_020d93b4(&o, 12);
        if (d == 0) {
            d = &o;
        }
        if (f == 0) {
            f = &o;
        }
        if (e == 0) {
            u8 u = l->mUnk_2f;
            if (u != 3 && u != 5 && u != 6 && u != 11) {
                e = &o;
            } else {
                p.x = (s32) (((s64) 0x1000 * l->mUnk_30 + 0x800) >> 12);
                p.y = 0;
                p.z = 0;
                e = &p;
            }
        } else {
            p.x = (s32) (((s64) e->x * l->mUnk_30 + 0x800) >> 12);
            p.y = (s32) (((s64) e->y * l->mUnk_30 + 0x800) >> 12);
            p.z = (s32) (((s64) e->z * l->mUnk_30 + 0x800) >> 12);
            e = &p;
        }
        if (func_0206e848((u32) (b << 16) >> 16) != 0) {
            if (func_020699d0((s32) a, b, (Unk02003260A *) c, d, (s32) e, s, h, (Unk020698d4_Q *) m,
                              (Unk020698d4_P *) l) != 0) {
                if (l->mUnk_38_11 != 0) {
                    func_0206f048(&q, func_0206a390(a, l->mUnk_38_11, c, d, w, 0, 0xffff, 0, 0, 6));
                }
                return m;
            }
            m->mUnk_00 = 0;
            return 0;
        }
        m->mUnk_04 = *d;
        m->mUnk_10 = *f;
        m->mUnk_1c = *e;
        m->mUnk_2c = l->mUnk_2d;
        m->mUnk_3c = l->mUnk_2e;
        m->mUnk_3b = 0;
        if (l->mUnk_38_11 != 0) {
            func_0206f048(&r, func_0206a390(a, l->mUnk_38_11, c, d, w, 0, 0xffff, 0, 0, 6));
        }
        m->mUnk_48 = 0;
        if (l->mUnk_3c != 0xffff) {
            if (func_0206e688(d) != 0) {
                func_0206e734((Unk020698d4_Q *) m, (Unk020698d4_P *) l);
            }
        }
        m->mUnk_3f = l->mUnk_03;
        return m;
    }
    return 0;
}
