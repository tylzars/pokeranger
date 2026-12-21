#include "main/code_0202cb30.h"
#include "main/code_0202dbec.h"
#include "main/code_0202d20c.h"
#include "main/code_02041584.h"
#include "main/code_020058f0.h"
#include "main/code_020053c8.h"
#include "main/code_02006e80.h"
#include "main/code_020dab14.h"
#include "main/code_02090c04.h"
#include "main/code_0202c654.h"
#include "main/code_02007010.h"
#include "main/code_02044efc.h"
#include "main/code_02040efc.h"
#include "main/code_02040fe0.h"
#include "main/code_02041324.h"
#include "main/code_02042b98.h"
#include "main/code_02046d9c.h"
#include "main/code_020b132c.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_0203bfa4.h"
#include "main/code_02005c60.h"
#include "main/code_020daa10.h"
#include "main/code_02005420.h"
#include "main/code_02005450.h"
#include "main/code_02007048.h"
#include "main/code_02090a4c.h"
#include "main/code_020413cc.h"
#include "main/code_02042d84.h"
#include "main/code_02044af8.h"
#include "main/code_02045998.h"
#include "main/code_01ff8000.h"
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

// non-matching: size: D1 copy 0x18 bytes vs 0x28
UnkStruct_0202dbec::~UnkStruct_0202dbec() {
    func_0202dd28();
}
#pragma thumb off

extern u8 data_020e66ec[];
extern u8 data_020e6890[];
extern u8 data_020e68a8[];
extern u8 data_020e68d0[];
extern u8 data_020e6900[];
extern u8 data_020e6930[];

#pragma thumb on

// non-matching: size, frame: the 15-pair loop steps a pointer by 8 and ends on bne vs a bcc compare; the placement-
// new array construction has cmp r0, #0 / beq.n vs none; 8 bytes larger
Unk02003260A *func_0202d20c(Unk02003260A *p, Unk02040018S *b, Unk02040018E *c) {
    UnkStruct_020346f0 *a = (UnkStruct_020346f0 *) p;
    Vec3 v;
    Vec3 t;
    Vec3 w;
    s32 i;
    Unk020346f0C *e;
    s32 k;
    func_020058f0(p, (s32) c);
    *(const void **) &a->mUnk_480 = data_020e6930;
    a->mUnk_484 = 0;
    a->mUnk_488 = 0;
    ((UnkStruct_0202dbec *) &a->mUnk_480)->func_0202c618();
    *(const void **) a = data_020e66ec;
    a->mUnk_08 = (s32) data_020e6890;
    a->mUnk_2b8 = (s32) data_020e68a8;
    a->mUnk_344 = (s32) data_020e68d0;
    *(const void **) &a->mUnk_480 = data_020e6900;
    a->mUnk_48c = 0;
    a->mUnk_490 = 0;
    a->mUnk_494 = 0;
    a->mUnk_498 = 0;
    a->mUnk_4a8 = 0;
    a->mUnk_4b0 = 0;
    a->mUnk_4b4 = 0;
    new (&a->mUnk_4fc) Unk0202d20cE;
    func_02090c04((Unk02090a0c *) &a->mUnk_520, 0);
    a->mUnk_554 = 0;
    a->mUnk_558 = 0;
    a->mUnk_55c.mUnk_00 = 0;
    a->mUnk_55c.mUnk_04 = 0;
    a->mUnk_564.mUnk_00 = 0;
    a->mUnk_564.mUnk_04 = 0;
    a->mUnk_56c.mUnk_00 = 0;
    a->mUnk_56c.mUnk_04 = 0;
    for (i = 0; i < 15; i++) {
        a->mUnk_574[i].mUnk_00 = 0;
        a->mUnk_574[i].mUnk_04 = 0;
    }
    a->mUnk_5ec = 0;
    a->mUnk_5f0 = 0;
    a->mUnk_5f4 = 0;
    a->mUnk_604 = -409;
    a->mUnk_608 = 0;
    a->mUnk_610.mUnk_00 = 0;
    a->mUnk_610.mUnk_04 = 0;
    a->mUnk_618 = 0;
    a->mUnk_61a = 0;
    a->mUnk_61c = 0;
    a->mUnk_61e = 0;
    a->mUnk_620 = 0;
    a->mUnk_621 = 0;
    a->mUnk_622 = 0;
    a->mUnk_623 = 0;
    a->mUnk_624 = 0;
    a->mUnk_625 = 0;
    a->mUnk_626 = 0;
    a->mUnk_627 = 0;
    a->mUnk_628 = 0;
    a->mUnk_629 = 0;
    a->mUnk_62a = 0;
    a->mUnk_62b = 0;
    a->mUnk_62c = 0;
    a->mUnk_62e = 0x1000;
    a->mUnk_630 = 0;
    a->mUnk_632 = 0;
    a->mUnk_633 = 0;
    a->mUnk_634 = 0;
    a->mUnk_635 = 0;
    a->mUnk_636 = 0;
    a->mUnk_637 = 0;
    a->mUnk_638 = 0;
    a->mUnk_639 = 0;
    a->mUnk_63a = 0;
    a->mUnk_63c = 0;
    a->mUnk_63d = 0;
    a->mUnk_63e = 0;
    a->mUnk_63f = 0;
    a->mUnk_640 = 0;
    a->mUnk_641 = 0;
    a->mUnk_642 = 0;
    a->mUnk_643 = 0;
    a->mUnk_644 = 0;
    a->mUnk_645 = 0;
    a->mUnk_648.mUnk_00 = 0;
    a->mUnk_650 = 0;
    a->mUnk_651 = 0;
    a->mUnk_652 = 0;
    a->mUnk_653 = 0;
    a->mUnk_654 = 0;
    a->mUnk_655 = 0;
    a->mUnk_656 = 0;
    a->mUnk_657 = 0;
    a->mUnk_658 = 0;
    a->mUnk_659 = 0;
    a->mUnk_65a = 0;
    a->mUnk_65b = 0;
    a->mUnk_65c = 0;
    a->mUnk_65d = 0;
    a->mUnk_65e = 0;
    a->mUnk_65f = 0;
    a->mUnk_660 = 0;
    a->mUnk_661 = 0;
    a->mUnk_662 = 0;
    a->mUnk_663 = 0;
    a->mUnk_664 = 0;
    a->mUnk_665 = 0;
    a->mUnk_666 = 0;
    a->mUnk_667 = 0;
    a->mUnk_668 = 0;
    a->mUnk_669 = 0;
    a->mUnk_66a = 0;
    a->mUnk_66b = 0;
    a->mUnk_66c = 0;
    a->mUnk_66d = 0;
    a->mUnk_66e = 0;
    a->mUnk_66f = 0;
    a->mUnk_670 = 0;
    a->mUnk_671 = 0;
    a->mUnk_672 = 3;
    a->mUnk_673 = 0;
    a->mUnk_674 = 0;
    a->mUnk_675 = 0;
    a->mUnk_676 = 0;
    a->mUnk_677 = 0;
    a->mUnk_678 = 0;
    a->mUnk_679 = 0;
    a->mUnk_67a = 0;
    a->mUnk_67c = 0;
    a->mUnk_67e = 0;
    a->mUnk_680 = 0;
    a->mUnk_682 = 0;
    a->mUnk_684 = 0;
    a->mUnk_686 = 0;
    a->mUnk_6a0 = 0;
    a->mUnk_6b0.x = a->mUnk_6b0.y = a->mUnk_6b0.z = 0;
    a->mUnk_6bc = 0;
    a->mUnk_6c0 = 0;
    a->mUnk_6c4 = 0;
    a->mUnk_6c8 = 0;
    a->mUnk_6cc = 0;
    a->mUnk_6d0 = 0;
    a->mUnk_6d1 = 0;
    a->mUnk_6d2 = 0;
    a->mUnk_6d3 = 0;
    a->mUnk_6d4 = 0;
    a->mUnk_6d6 = 0;
    a->mUnk_6d8 = 0;
    a->mUnk_6da = 0;
    a->mUnk_6dc = 0;
    a->mUnk_6e0 = 0;
    a->mUnk_6ec = 0;
    a->mUnk_6f0 = 0;
    a->mUnk_6f2 = 0;
    a->mUnk_6f3 = 0;
    a->mUnk_6f4 = 0;
    a->mUnk_6f5 = 0;
    a->mUnk_6f6 = 0;
    a->mUnk_6f8 = 0;
    a->mUnk_6fc = 0;
    a->mUnk_700 = 0;
    a->mUnk_704 = 0;
    a->mUnk_706 = 0;
    a->mUnk_708 = 0;
    a->mUnk_70a = 0;
    a->mUnk_70c = 0;
    a->mUnk_718 = 0;
    a->mUnk_71c = 0;
    a->mUnk_720 = 0;
    a->mUnk_724 = 0;
    a->mUnk_728 = 0;
    a->mUnk_72c = 0;
    if (c != 0) {
        e = c->vfunc_10();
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
        a->mUnk_490 = e->mUnk_00;
        a->mUnk_494 = 0;
        if (e->mUnk_00 != 0) {
            e->mUnk_00->mUnk_494 = a;
        }
        e->mUnk_00 = a;
        a->mUnk_48c = e;
    }
    a->mUnk_4a0 = b->mUnk_04;
    k = b->mUnk_00;
    if (a->mUnk_4a0 == 2) {
        if (k == 0x57) {
            k = 0x59;
        } else if (k == 0x58) {
            k = 0x59;
        }
    }
    func_0202cd68(a, k);
    if (a->mUnk_48c != 0) {
        a->mUnk_4b4 = func_0202c654((Unk0202c654 *) a->mUnk_48c);
    }
    v = b->mUnk_0c;
    if (a->mUnk_623 == 0) {
        if (a->mUnk_4a0 == 2) {
            if (data_020f18c8->vfunc_65(0) == 0) {
                v.z = 0;
            }
        }
    }
    a->vfunc_74(&v);
    func_0200702c((Unk02007010 *) &a->mUnk_08, &v);
    a->mUnk_5f4 = b->mUnk_18;
    a->mUnk_5f8.x = v.x;
    a->mUnk_5f8.y = v.y;
    a->mUnk_5f8.z = v.z;
    a->mUnk_4ac = b->mUnk_26;
    a->mUnk_4ae = b->mUnk_24;
    func_020b1468(&t, 0x10000, 0x10000, 0x1000);
    a->mUnk_78.x = t.x;
    a->mUnk_78.y = t.y;
    a->mUnk_78.z = t.z;
    a->mUnk_418 |= 0x10;
    func_02040efc(a, 1);
    a->mUnk_6bc = a->mUnk_5f4;
    func_020415bc(a);
    if (a->mUnk_498 != 0) {
        func_02044efc(a->mUnk_498, &v);
    }
    switch (a->mUnk_4a0) {
        case 0:
            a->mUnk_2bc = 32;
            a->mUnk_2bd = 0;
            a->mUnk_2be = 1;
            break;
        case 2:
            a->mUnk_2bc = 16;
            a->mUnk_2bd = 0;
            a->mUnk_686 = func_02042b98(a) * 60;
            if (a->mUnk_686 != 0) {
                a->mUnk_686 = a->mUnk_686 + 600;
            }
            a->mUnk_628 = 1;
            break;
        case 1:
            a->mUnk_2bc = 64;
            a->mUnk_2bd = 0;
            break;
        case 3:
            a->mUnk_2bc = 64;
            a->mUnk_2bd = 0;
            break;
    }
    a->mUnk_404 = 4;
    a->mUnk_3d0 = func_02041378(a);
    a->mUnk_3d4 = 0x7fffffff;
    a->mUnk_3d8 = 204;
    a->mUnk_3dc = 0x860;
    a->vfunc_77(b->mUnk_18);
    func_020053c8((UnkStruct_020053c8 *) a, 0);
    func_02046d9c((Unk02045a44B *) &a->mUnk_344, 1);
    a->mUnk_358 = 4;
    ((Unk0202d20cB *) &a->mUnk_344)->vfunc_2(a);
    func_02040fe0(a, 1);
    if (a->mUnk_4a0 == 1 || a->mUnk_4a0 == 2 || a->mUnk_4a0 == 3) {
        a->mUnk_418 |= 0x10000;
        a->mUnk_418 |= 0x20000;
    } else {
        a->mUnk_418 &= 0xfffeffff;
        a->mUnk_418 &= 0xfffdffff;
    }
    if (a->mUnk_4a0 != 1) {
        a->mUnk_4a8 = b->mUnk_08;
    }
    for (i = 0; i < 2; i++) {
        a->mUnk_6e4[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        (&a->mUnk_710)[i] = 0;
    }
    a->mUnk_730 = 0;
    for (i = 0; i < 41; i++) {
        a->mUnk_734[i].x = v.x;
        a->mUnk_734[i].y = v.y;
        a->mUnk_734[i].z = v.z;
    }
    a->mUnk_688 = 0;
    a->mUnk_68c = 0;
    a->mUnk_690 = 0;
    func_020b1468(&w, 0, 0, 0);
    {
        Vec3 *q = func_020b144c(&a->mUnk_6b0, &w);
        a->mUnk_6a4.x = q->x;
        a->mUnk_6a4.y = q->y;
        a->mUnk_6a4.z = q->z;
        a->mUnk_370.x = a->mUnk_6a4.x;
        a->mUnk_370.y = a->mUnk_6a4.y;
        a->mUnk_370.z = a->mUnk_6a4.z;
        a->mUnk_694.x = a->mUnk_370.x;
        a->mUnk_694.y = a->mUnk_370.y;
        a->mUnk_694.z = a->mUnk_370.z;
    }
    if (a->vfunc_99() != 255) {
        a->mUnk_4b0 = b->mUnk_28;
    }
    switch (a->vfunc_4()) {
        case 0x88:
        case 0x8b:
        case 0x8e:
            if (a->mUnk_48c != 0) {
                a->mUnk_48c->mUnk_04 = 1;
            }
            break;
        case 0x8c:
            if (a->mUnk_4a0 == 2) {
                a->mUnk_5f0 = 10;
            }
            break;
    }
    func_0203c3c8(a);
    return p;
}
#pragma thumb off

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

// non-matching: size: the zero stores at +0xc2 to +0xf6 use r2 and r3 vs r5; the loop counter in r3, the pool word in
// r7 and the constant 1 in r6 vs the counter in r0, the constant 40 in r7, the pool word in r1, the constant 1 in r2
// and a pointer in r3; the loop body reloads the mUnk_498 member vs r5; 8 bytes smaller; 84 words differ (first +0x6)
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

void func_0202cbec(UnkStruct_020346f0 *a) {
    enum Unk0202cbecA { Unk0202cbecA_0 };
    Unk0202cbecA k;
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
    k = (Unk0202cbecA) 31;
    c = a->mUnk_40e;
    func_020b11e8(k * (c & k), k);
    m = 31;
    m *= (c & 0x3e0) >> 5;
    r = func_020b11c4();
    func_020b11e8(m, 31);
    n = 31;
    n *= (c & 0x7c00) >> 10;
    d = func_020b11c4();
    s32 q = FX_DivS32(n, 31);
    func_02006fc8((Unk02006fc8 *) ((u8 *) a + 8), (u16) ((q << 10) | (r | (d << 5))));
    a->mUnk_a2 = a->mUnk_40c;
    a->mUnk_8c |= 0x100;
    u8 t = a->mUnk_412;
    a->mUnk_a4 = a->mUnk_410;
    a->mUnk_a0 = t;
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
#pragma thumb off
