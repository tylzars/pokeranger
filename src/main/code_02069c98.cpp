#include "main/code_02069c98.h"
#include "main/code_020b1000.h"
#include "main/code_02066ea4.h"
#include "main/code_02067a20.h"
#include "main/code_02007010.h"
#include "main/code_0206c440.h"
#include "main/code_0206e838.h"
#include "main/code_0206e29c.h"
#include "main/code_0206f9cc.h"
#include "main/code_020b2bb8.h"
#include "code_020c1b28.h"
#include "fixed_vector_math.h"
#include "fixed_vector_math_4.h"
#include "main/code_020519cc.h"

#pragma thumb off

void func_02069c98(Unk0206a944 *a, Unk0206a318B *b) {
    switch (b->mUnk_3d_0) {
        case 0:
            break;
        case 1:
            func_0206a944(a, b);
            break;
        case 2:
            func_02069ffc(a, b);
            break;
        case 3:
            func_02069f64(a, b);
            break;
        case 4:
            func_0206a944(a, b);
            break;
        case 5:
            func_02069ec8(a, b);
            break;
        case 6:
            func_02069e30(a, b);
            break;
        case 7:
            func_0206a0d0(a, b, 0x648);
            break;
        case 8:
            func_0206a0d0(a, b, 0xa0d);
            break;
        case 9:
            func_0206a0d0(a, b, 0xc91);
            break;
        case 10:
            func_0206a944(a, b);
            break;
        case 11:
            func_02069d5c(a, b);
            break;
    }
}

// non-matching: size: 12 bytes larger; the 12-byte copy from the member at +0x4 is three ldr/str pairs, not an ldm/stm
// pair, and the member's address is held in r7 not r6
void func_02069d5c(Unk0206a944 *a, Unk0206a318B *b) {
    u32 i;
    s32 m = b->mUnk_1c.x;
    s32 z = 0;
    Vec3 v;
    Vec3 *s = &b->mUnk_04;
    Unk020655e0B *o;

    if (m < 0) {
        m = -m;
    }
    m = -m;
    for (i = 0; i < 4; i++) {
        v = *s;
        o = func_0206a944(a, b);
        v.x += func_020b2bb8(a->mUnk_20, 0x1000) << 4;
        v.y += func_020b2bb8(a->mUnk_20, 0x1000) << 2;
        v.z += func_020b2bb8(a->mUnk_20, 0x1000) << 4;
        v.y += 0x18000;
        if (o != 0) {
            func_0200702c((Unk02007010 *) o, &v);
            o->mUnk_2c0 = z;
            o->mUnk_2c4 = m;
            o->mUnk_2c8 = z;
        }
    }
}

void func_02069e30(Unk0206a944 *a, Unk0206a318B *b) {
    s32 i;
    Vec3 v;
    Unk020655e0B *o;

    for (i = 0; i < b->mUnk_2c; i++) {
        v.x = b->mUnk_1c.x;
        v.y = b->mUnk_1c.y;
        v.z = b->mUnk_1c.z;
        func_020b15c0(&v, func_020b2bb8(a->mUnk_20, 0x2ca));
        o = func_0206a944(a, b);
        if (o != 0) {
            o->mUnk_2c0 = v.x;
            o->mUnk_2c4 = v.y;
            o->mUnk_2c8 = v.z;
        }
    }
}

void func_02069ec8(Unk0206a944 *a, Unk0206a318B *b) {
    s32 m = VEC_Mag(&b->mUnk_1c);
    s32 i = 0;
    s32 z = i;
    Vec3 v;
    Unk020655e0B *o;

    for (; i < b->mUnk_2c; i++) {
        v.x = z;
        v.y = m;
        v.z = z;
        func_020b1478(&v, func_020b2bb8(a->mUnk_20, 0x2ca));
        o = func_0206a944(a, b);
        if (o != 0) {
            o->mUnk_2c0 = v.x;
            o->mUnk_2c4 = v.y;
            o->mUnk_2c8 = v.z;
        }
    }
}

void func_02069f64(Unk0206a944 *a, Unk0206a318B *b) {
    s32 i;
    Vec3 v;
    Unk020655e0B *o;

    for (i = 0; i < b->mUnk_2c; i++) {
        v.x = b->mUnk_1c.x;
        v.y = b->mUnk_1c.y;
        v.z = b->mUnk_1c.z;
        func_020b15c0(&v, func_020b2bb8(a->mUnk_20, 0x6488));
        o = func_0206a944(a, b);
        if (o != 0) {
            o->mUnk_2c0 = v.x;
            o->mUnk_2c4 = v.y;
            o->mUnk_2c8 = v.z;
        }
    }
}

void func_02069ffc(Unk0206a944 *a, Unk0206a318B *b) {
    s32 d = FX_DivS32(0x6488, b->mUnk_2c);
    s32 k = 0;
    s32 i = k;
    Vec3 v;
    Unk020655e0B *o;

    for (; i < b->mUnk_2c; i++) {
        v.x = b->mUnk_1c.x;
        v.y = b->mUnk_1c.y;
        v.z = b->mUnk_1c.z;
        func_020b15c0(&v, k);
        k += d;
        o = func_0206a944(a, b);
        if (o != 0) {
            if (v.x != 0 || v.z != 0) {
                func_0206c440(o, func_020c1b28(-v.x, -v.z));
            }
            o->mUnk_2c0 = v.x;
            o->mUnk_2c4 = v.y;
            o->mUnk_2c8 = v.z;
        }
    }
}

void func_0206a0d0(Unk0206a944 *a, Unk0206a318B *b, s32 c) {
    Vec3 v;
    Unk020655e0B *o;

    func_0206a944(a, b);
    v.x = b->mUnk_1c.x;
    v.y = b->mUnk_1c.y;
    v.z = b->mUnk_1c.z;
    func_020b15c0(&v, c);
    o = func_0206a944(a, b);
    if (o != 0) {
        o->mUnk_2c0 = v.x;
        o->mUnk_2c4 = v.y;
        o->mUnk_2c8 = v.z;
    }
    v.x = b->mUnk_1c.x;
    v.y = b->mUnk_1c.y;
    v.z = b->mUnk_1c.z;
    func_020b15c0(&v, -c);
    o = func_0206a944(a, b);
    if (o != 0) {
        o->mUnk_2c0 = v.x;
        o->mUnk_2c4 = v.y;
        o->mUnk_2c8 = v.z;
    }
}

void func_0206a190(void *b) {
    Unk0206a944 *a = (Unk0206a944 *) b;
    s32 i;
    s32 z0 = 0;
    s32 z1 = 0;
    s32 z2 = 0;
    s32 z3 = 0;
    s32 z4 = 0;
    s32 z5 = 0;
    s32 f;
    Unk0206a318B *p;
    Unk02066ea4 *o;

    for (i = 0; i < a->mUnk_1a; i++) {
        p = &a->mUnk_04[i];
        if (p->mUnk_00 == 0) {
            continue;
        }
        p->mUnk_02++;
        if (func_0206e838(p->mUnk_00)) {
            if (p->mUnk_04.x != 0) {
                f = *(s32 *) p->mUnk_04.x != 0 ? 1 : z0;
                if (f == 0) {
                    p->mUnk_04.x = z5;
                    p->mUnk_00 = z5;
                }
            } else {
                p->mUnk_00 = z2;
            }
        } else if (func_0206e848(p->mUnk_00)) {
            o = func_02066ea4(data_020f46b0->mUnk_0000, p->mUnk_10.x);
            if (o == 0) {
                p->mUnk_00 = z1;
                if (p->mUnk_48 != 0) {
                    func_0206f9cc(data_020f4720, p->mUnk_48, z1);
                }
            } else if (o->mUnk_35 == 5) {
                o->mUnk_3c = p->mUnk_04.x;
                o->mUnk_40 = p->mUnk_04.y;
                o->mUnk_44 = p->mUnk_04.z;
            }
        } else {
            if (p->mUnk_3b != 0) {
                p->mUnk_3b--;
            } else {
                func_02069c98(a, p);
                p->mUnk_3b = p->mUnk_3c;
                if (p->mUnk_3b == 0) {
                    p->mUnk_00 = z3;
                }
            }
            if (p->mUnk_28 != 0) {
                p->mUnk_28--;
                if (p->mUnk_28 == 0) {
                    p->mUnk_00 = z4;
                }
            }
        }
    }
}
