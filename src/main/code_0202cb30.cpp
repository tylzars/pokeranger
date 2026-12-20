#include "main/code_0202cb30.h"
#include "main/code_02005c60.h"
#include "main/code_020daa10.h"
#include "main/code_0202d20c.h"
#include "main/code_0202dbec.h"
#include "main/code_02005420.h"
#include "main/code_02005450.h"
#include "main/code_020053c8.h"
#include "main/code_02007048.h"
#include "main/code_02090a4c.h"
#include "main/code_020413cc.h"
#include "main/code_02041584.h"
#include "main/code_02042d84.h"
#include "main/code_02044af8.h"
#include "main/code_02045998.h"
#include "main/code_01ff8000.h"
#include "main/code_02007010.h"
#include "main/code_02006fc8.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "main/code_020b11c4.h"
#include "fixed_vector_math.h"
#include "code_020c39b8.h"
#include "main/code_02044bd4.h"
#include "main/code_02045748.h"
#include "main/code_02090a0c.h"
#include "main/code_02016f20.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_0200568c.h"
#include "main/code_0202c634.h"
#include "main/code_02044ac8.h"
#include "main/code_020456cc.h"

#pragma thumb on

// non-matching: size: r3 is set with movs r3, #0 before the call to func_020daa10, not loaded from a pool word with ldr
// r3; 4 bytes smaller
UnkStruct_020346f0 *func_0202d120(UnkStruct_020346f0 *a) {
    Unk02044bd4 *p;
    *(const void **) a = data_020e66ec;
    a->mUnk_08 = (s32) data_020e6890;
    a->mUnk_2b8 = (s32) data_020e68a8;
    a->mUnk_344 = (s32) data_020e68d0;
    *(const void **) &a->mUnk_480 = data_020e6900;
    if (a->mUnk_48c != 0) {
        func_0202c634(a->mUnk_48c, a->mUnk_4b4);
        if (a->mUnk_48c != 0) {
            if (a->mUnk_494 != 0) {
                a->mUnk_494->mUnk_490 = a->mUnk_490;
            }
            if (a->mUnk_490 != 0) {
                a->mUnk_490->mUnk_494 = a->mUnk_494;
            }
            if (a->mUnk_48c->mUnk_00 == a) {
                a->mUnk_48c->mUnk_00 = a->mUnk_490;
            }
            a->mUnk_48c = 0;
        }
    }
    p = a->mUnk_498;
    if (p != 0) {
        if (p != 0) {
            func_020456cc(p);
            func_02044ac8(p);
        }
    }
    func_020daa10(&a->mUnk_4fc, 1, 32, 0);
    *(const void **) &a->mUnk_480 = data_020e6930;
    ((UnkStruct_0202dbec *) &a->mUnk_480)->func_0202dd28();
    func_0200568c((Unk02003260A *) a);
    return a;
}

// non-matching: size: the zero stores at mUnk_354, mUnk_626, mUnk_65d use one shared r5 vs r2/r3; the func_02045998
// loop reads a->mUnk_498 through a register (r5) vs reloading; 4 bytes smaller
void func_0202cd68(UnkStruct_020346f0 *a, s32 b) {
    s32 i;
    Unk02045748 *q;
    const void *c;
    Unk02005450B **f;
    Unk02007048 *g;
    a->mUnk_49c = b;
    if (a->mUnk_49c <= 0 && a->mUnk_49c >= 236) {
        a->mUnk_49c = 19;
    }
    c = (const void *) data_020f398c->mUnk_00[a->vfunc_4()].mUnk_04;
    f = (Unk02005450B **) a->vfunc_50();
    g = (Unk02007048 *) a;
    if (a != 0) {
        g = (Unk02007048 *) ((u8 *) g + 8);
    }
    func_02005420((Unk0206450cB *) ((u8 *) a + 0x45c), g, c, (Unk020054e0B *) data_020dd80c, 16, f, 1);
    a->mUnk_4b8 = (Unk0203f27cB *) data_020f398c->mUnk_00[a->vfunc_4()].mUnk_00;
    func_02090a4c((Unk02090a0c *) &a->mUnk_520, (a->mUnk_4b8->mUnk_24->mUnk_02 << 9) / 2);
    a->mUnk_3e8 = a->mUnk_4b8->mUnk_04 << 9;
    a->mUnk_604 = func_020413e4(a, a->mUnk_4b8->mUnk_0e);
    a->mUnk_63e = a->mUnk_4b8->mUnk_1f;
    if (a->mUnk_4a0 == 2) {
        a->mUnk_62c = a->mUnk_4b8->mUnk_24->mUnk_09;
    }
    a->mUnk_354 = 0;
    a->mUnk_368 = a->mUnk_4b8->mUnk_08;
    a->mUnk_4a4 = a->mUnk_4b8->mUnk_01;
    a->mUnk_623 = a->mUnk_625 = a->mUnk_626 = 0;
    a->mUnk_65d = 0;
    switch (a->mUnk_4a4) {
        case 2:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 37:
            a->mUnk_623 = 1;
            break;
        case 9:
            if (a->mUnk_4a0 != 1) {
                a->mUnk_623 = 1;
            }
            break;
        case 27:
        case 28:
        case 29:
        case 30:
            if (a->mUnk_4a0 == 0 || a->mUnk_4a0 == 2) {
                a->mUnk_65d = 1;
            }
            a->mUnk_626 = 1;
            if (a->mUnk_4a0 == 2) {
                func_02042e3c(a, 0);
            }
            break;
    }
    if (func_02045998(a->vfunc_4()) != 0) {
        if (a->mUnk_498 == 0) {
            q = (Unk02045748 *) func_02044af8(0x3a4);
            if (q != 0) {
                q = func_02045748(q, a, 0);
            }
            a->mUnk_498 = (Unk02044bd4 *) q;
        }
        if (a->mUnk_498->mUnk_00 != 0) {
            a->mUnk_498->mUnk_65 |= 1;
        } else {
            a->mUnk_498->mUnk_65 &= ~1;
        }
        for (i = 0; i < a->mUnk_498->mUnk_00->mUnk_00; i++) {
            if (a->mUnk_4a4 == 30) {
                if (a->mUnk_498->mUnk_00 != 0 && i <= a->mUnk_498->mUnk_00->mUnk_00) {
                    ((Unk02005450 *) a->mUnk_498->mUnk_214[i].mUnk_00)->mUnk_84 |= 1;
                }
            } else {
                if (a->mUnk_498->mUnk_00 != 0 && i <= a->mUnk_498->mUnk_00->mUnk_00) {
                    ((Unk02005450 *) a->mUnk_498->mUnk_214[i].mUnk_00)->mUnk_84 &= ~1;
                }
            }
        }
    }
    func_020053c8((UnkStruct_020053c8 *) a, a->mUnk_3f8);
    func_02007048((Unk02007048 *) ((u8 *) a + 8));
    a->mUnk_3f4 = 0;
    func_020415bc(a);
}

// non-matching: size: a is kept in r5 and the first func_020b11c4 result in r4, not r4 and r7; the loads of mUnk_412
// and mUnk_410 come in a different order; 4 bytes smaller
void func_0202cbec(UnkStruct_020346f0 *a) {
    s32 k;
    u16 c;
    s32 m;
    s32 n;
    s32 r;
    s32 d;
    if ((s32) a->mUnk_62c > 0) {
        func_0202cb30(a, a->mUnk_62c, 16);
        func_0202cb30(a, a->mUnk_62c << 1, 8);
        func_0202cb30(a, a->mUnk_62c * 3, 4);
        func_0202cb30(a, a->mUnk_62c << 2, 2);
    }
    k = 31;
    c = a->mUnk_40e;
    func_020b11e8(k * (c & k), k);
    m = 31;
    m *= (c & 0x3e0) >> 5;
    r = func_020b11c4();
    func_020b11e8(m, 31);
    n = 31;
    n *= (c & 0x7c00) >> 10;
    d = func_020b11c4();
    func_02006fc8((Unk02006fc8 *) ((u8 *) a + 8), (u16) ((FX_DivS32(n, 31) << 10) | (r | (d << 5))));
    a->mUnk_a2 = a->mUnk_40c;
    a->mUnk_8c |= 0x100;
    a->mUnk_a0 = a->mUnk_412;
    a->mUnk_a4 = a->mUnk_410;
    a->mUnk_8c |= 0x100;
    if (a->mUnk_62b != 0) {
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
        G3X_SetToonTable((const u16 *) func_02005c60());
        func_020071f8((Unk020071f8 *) ((u8 *) a + 8), 0, 2, 3, 16, a->mUnk_41f, 0);
    } else {
        func_020071f8((Unk020071f8 *) ((u8 *) a + 8), 0, 0, 3, 16, a->mUnk_41f, 0);
    }
    func_02007484((Unk02007354 *) ((u8 *) a + 8), a->vfunc_76()->z, 3);
}

void func_0202cb30(UnkStruct_020346f0 *a, s32 b, s32 c) {
    s32 i;
    if (a->mUnk_62b != 0) {
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
        G3X_SetToonTable((const u16 *) func_02005c60());
        reg_G3_POLYGON_ATTR = (c << 16) | 0x100000e0;
    } else {
        reg_G3_POLYGON_ATTR = (c << 16) | 0x100000c0;
    }
    i = a->mUnk_730 - b;
    while (i < 0) {
        i += 41;
    }
    Vec3 v = a->mUnk_734[i];
    Vec3 w = *a->vfunc_76();
    func_0200702c((Unk02007010 *) ((u8 *) a + 8), &v);
    func_01ff838c((Unk02007048 *) ((u8 *) a + 8));
    func_0200702c((Unk02007010 *) ((u8 *) a + 8), &w);
}

// non-matching: size: r3 is set with movs r3, #0 before the call to func_020daa10, not loaded from a pool word with ldr
// r3; 4 bytes smaller
UnkStruct_020346f0 *func_0202d034(UnkStruct_020346f0 *a) {
    Unk02044bd4 *p;
    *(const void **) a = data_020e66ec;
    a->mUnk_08 = (s32) data_020e6890;
    a->mUnk_2b8 = (s32) data_020e68a8;
    a->mUnk_344 = (s32) data_020e68d0;
    *(const void **) &a->mUnk_480 = data_020e6900;
    if (a->mUnk_48c != 0) {
        func_0202c634(a->mUnk_48c, a->mUnk_4b4);
        if (a->mUnk_48c != 0) {
            if (a->mUnk_494 != 0) {
                a->mUnk_494->mUnk_490 = a->mUnk_490;
            }
            if (a->mUnk_490 != 0) {
                a->mUnk_490->mUnk_494 = a->mUnk_494;
            }
            if (a->mUnk_48c->mUnk_00 == a) {
                a->mUnk_48c->mUnk_00 = a->mUnk_490;
            }
            a->mUnk_48c = 0;
        }
    }
    p = a->mUnk_498;
    if (p != 0) {
        if (p != 0) {
            func_020456cc(p);
            func_02044ac8(p);
        }
    }
    func_020daa10(&a->mUnk_4fc, 1, 32, 0);
    *(const void **) &a->mUnk_480 = data_020e6930;
    ((UnkStruct_0202dbec *) &a->mUnk_480)->func_0202dd28();
    func_0200568c((Unk02003260A *) a);
    return a;
}
