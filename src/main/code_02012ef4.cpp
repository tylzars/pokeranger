#include "main/code_02012ef4.h"
#include "main/code_02059db8.h"
#include "main/code_0200f410.h"
#include "main/code_02007bc4.h"
#include "main/code_02007048.h"
#include "main/code_020058f0.h"
#include "main/code_02002770.h"
#include "main/code_020079b0.h"
#include "main/code_020071f8.h"
#include "main/code_02007010.h"
#include "main/code_02045a44.h"
#include "main/code_02046d9c.h"
#include "main/code_02090a4c.h"
#include "main/code_02090c04.h"
#include "main/code_020dab14.h"
#include "main/code_020b126c.h"
#include "main/code_02005000.h"
#include "main/code_02010000.h"
#include "main/code_02013948.h"
#include "main/code_02013eb4.h"
#include "main/code_0200f000.h"
#include "main/code_02012000.h"
#include "main/code_02058000.h"
#include "main/code_02015cb4.h"
#include "main/code_02005400.h"
#include "main/code_020050cc.h"
#include "main/code_02004f14.h"
#include "main/code_02013910.h"
#include "main/code_02002970.h"
#include "main/code_02006e80.h"
#include "main/code_0200db4c.h"
#include "main/code_0203f27c.h"
#include "main/code_02044bd4.h"
#include "main/code_0204efa8.h"
#include "main/code_0201a654.h"
#include "main/code_02047acc.h"
#include "main/code_0201c424.h"
#include "main/code_02003e88.h"

extern u8 data_020e4e20[];
extern u8 data_020e4fc4[];
extern u8 data_020e4fdc[];
extern u8 data_020e5004[];
extern u8 data_020e48a8[];
extern u8 data_020e5070[];
extern u8 data_020e5024[];
extern u8 data_020e5038[];
extern u8 data_020dc784[];
extern s32 data_020dc730[];
extern s32 data_020dc734[];

struct Unk02012ef4D {
    UnkStruct_02013910 mUnk_00[2];
};

#pragma thumb on

static inline Unk02007048 *func_02012ef4_inline(Unk02003260A *p) {
    Unk02007048 *q = (Unk02007048 *) p;
    if (p != 0) {
        q = (Unk02007048 *) ((u8 *) p + 8);
    }
    return q;
}

// non-matching: size, frame: cmp r0, #0 / beq.n before the movs r1, #2 / movs r2, #32 of the array construction vs
// none (the member array is constructed unconditionally, this is a real constructor); 4 bytes larger
Unk02003260A *func_02012ef4(Unk02003260A *a, Unk02003260D *b, Unk02003260C *c) {
    Vec3 v;
    s32 e;
    s32 f;
    s32 i;
    s32 h;
    u32 d;
    u32 k;
    func_020058f0(a, (s32) c);
    *(const void **) a = data_020e4e20;
    a->mUnk_08 = (u32) data_020e4fc4;
    a->mUnk_2b8 = (u32) data_020e4fdc;
    a->mUnk_344 = (u32) data_020e5004;
    a->mUnk_480 = 0;
    a->mUnk_484 = 0;
    a->mUnk_488 = 0;
    Unk02012ef4C *p = (Unk02012ef4C *) &a->mUnk_490;
    p->mUnk_00 = (u32) data_020e48a8;
    p->mUnk_04 = 1;
    p->mUnk_00 = (u32) data_020e5070;
    p->mUnk_08 = 0;
    p->mUnk_0c = 0;
    p->mUnk_10 = 0;
    p->mUnk_14 = 0;
    p->mUnk_18 = 0;
    p->mUnk_19 = 0;
    p->mUnk_1b = 0;
    p->mUnk_1c = 0;
    p->mUnk_20 = 0;
    p->mUnk_24 = 0;
    p->mUnk_26 = 0;
    p->mUnk_28 = 1;
    p->mUnk_29 = 0;
    p->mUnk_2a = 0;
    p->mUnk_2b = 0;
    p->mUnk_40 = 0;
    func_02090c04((Unk02090a0c *) &a->mUnk_4d4, 0);
    new (&a->mUnk_508) Unk02012ef4D;
    a->mUnk_54c = 0;
    a->mUnk_600 = 1;
    a->mUnk_601 = 0;
    a->mUnk_604 = 0;
    a->mUnk_608 = 0;
    a->mUnk_60c = 0;
    a->mUnk_60d = 0;
    a->mUnk_60e = 0;
    a->mUnk_610 = 0;
    a->mUnk_612 = 0;
    a->mUnk_613 = 0;
    a->mUnk_614 = 0;
    a->mUnk_615 = 0;
    a->mUnk_616 = 0;
    a->mUnk_617 = 0;
    a->mUnk_618 = 0;
    a->mUnk_61a = 0;
    a->mUnk_650.x = a->mUnk_650.y = a->mUnk_650.z = 0;
    a->mUnk_67c = 0;
    a->mUnk_680 = 0;
    a->mUnk_684 = 0;
    a->mUnk_688 = 0;
    func_020079b0((Unk020079b0 *) &a->mUnk_68c);
    func_020079b0(&a->mUnk_6b8);
    a->mUnk_6e0 = 0;
    a->mUnk_702 = 0;
    a->mUnk_703 = 0;
    a->mUnk_738 = a->mUnk_73c = a->mUnk_740 = 0;
    a->mUnk_744 = a->mUnk_748 = a->mUnk_74c = 0;
    a->mUnk_750 = 0;
    a->mUnk_754.mUnk_00 = 0;
    a->mUnk_760 = 0;
    a->mUnk_7e8 = 0;
    a->mUnk_7ec = 0;
    a->mUnk_7fc = 0;
    if (c != 0) {
        Unk02003260G *g = &c->mUnk_1920;
        if (a->mUnk_480 != 0) {
            if (a->mUnk_488 != 0) {
                a->mUnk_488->mUnk_484 = a->mUnk_484;
            }
            if (a->mUnk_484 != 0) {
                a->mUnk_484->mUnk_488 = a->mUnk_488;
            }
            if (a->mUnk_480->mUnk_00 == a) {
                a->mUnk_480->mUnk_00 = a->mUnk_484;
            }
            a->mUnk_480 = 0;
        }
        a->mUnk_484 = g->mUnk_00;
        a->mUnk_488 = 0;
        if (g->mUnk_00 != 0) {
            g->mUnk_00->mUnk_488 = a;
        }
        g->mUnk_00 = a;
        a->mUnk_480 = g;
    }
    if (b != 0) {
        a->mUnk_62c = (Unk02003260L *) data_020f1898->mUnk_0c;
        a->mUnk_48c = b->mUnk_04;
        a->mUnk_5f4 = b->mUnk_0c.mUnk_00;
        a->mUnk_5f6 = b->mUnk_0c.mUnk_02;
        a->mUnk_5f8 = b->mUnk_0c.mUnk_04;
        a->mUnk_5fa = b->mUnk_0c.mUnk_06;
        a->mUnk_5fc = b->mUnk_0c.mUnk_08;
        a->mUnk_5fe = b->mUnk_0c.mUnk_0a;
        e = 0;
        f = b->mUnk_08;
        if (f == 4) {
            f = e;
        }
        if (a->mUnk_48c == 1) {
            a->mUnk_554 = *(Unk02003260M **) &b->mUnk_28;
            h = 0;
            a->mUnk_558 = (signed char) b->mUnk_00;
            *(u8 *) &a->mUnk_55a = 0;
            if (c != 0) {
                Unk02003260N *n = c->mUnk_1a68;
                if (n != 0 && n->mUnk_16 != 0) {
                    h = 1;
                }
            }
            if (h != 0) {
                func_020102f4((UnkStruct_02007bc4 *) a, 4, 0);
                if (a->vfunc_24() == 0) {
                    e = 45;
                } else if (a->vfunc_24() == 1) {
                    e = 46;
                } else {
                    e = 45;
                }
            } else {
                if (b->mUnk_08 == 4) {
                    func_02016ea4(&data_020f18ac->mUnk_60dc[a->mUnk_558]);
                }
                for (i = 0; i < 3; i++) {
                    if ((s32) a->mUnk_554 == data_020dc730[i * 2]) {
                        e = data_020dc734[i * 2];
                        break;
                    }
                }
            }
            a->mUnk_4a0 = b->mUnk_00;
            a->mUnk_418 |= 0x10000;
            a->mUnk_418 |= 0x20000;
        } else if (a->mUnk_48c == 2) {
            if (data_020f18b4 != 0) {
                a->mUnk_55a = b->mUnk_28;
                a->mUnk_55c = b->mUnk_2a;
                a->mUnk_558 = b->mUnk_00;
                Unk02003260M *m = 0;
                if (b->mUnk_28 != -1) {
                    Unk020f18b4B *t = data_020f18b4->mUnk_134;
                    if (t != 0) {
                        m = (Unk02003260M *) (t->mUnk_20 + b->mUnk_28 * 24);
                    }
                }
                a->mUnk_554 = m;
                a->mUnk_55e = 0x78;
                a->mUnk_564 = 0;
                a->mUnk_565 = 0;
                a->mUnk_566 = 0;
                if (a->mUnk_554 != 0) {
                    a->mUnk_8f = a->mUnk_554->mUnk_06;
                }
                a->mUnk_560 = b->mUnk_2c;
                if (b->mUnk_2c >= 0x1000) {
                    s32 k = b->mUnk_2c - 0x1000;
                    s32 n = 0;
                    Unk020f18b4B *t = data_020f18b4->mUnk_134;
                    Unk02059db8B *q = (t != 0) ? t->mUnk_1c : 0;
                    if (q != 0) {
                        if (q->mUnk_0c != 0 && q->mUnk_0e != 0) {
                            n = *(s32 *) ((u8 *) q + k * 0x5c + 0x28);
                        } else {
                            n = *(s32 *) ((u8 *) q + k * 0x50 + 0x1c);
                        }
                    }
                    if (n != 0) {
                        func_02002770(data_020f1884, (Unk02002708 *) a, n);
                    }
                }
                a->mUnk_63c = 0x58e;
                a->mUnk_648 = 0x58e;
                if (a->mUnk_554 != 0) {
                    e = a->mUnk_554->mUnk_04;
                } else {
                    e = a->mUnk_55c;
                }
            } else {
                e = 0;
                a->mUnk_55a = -1;
                a->mUnk_554 = 0;
            }
        }
        a->mUnk_550 = (Unk02003260O *) ((u8 *) data_020f1898->mUnk_08 + e * 20);
        if (a->mUnk_550->mUnk_05 != 0) {
            a->mUnk_8c |= 4;
        } else {
            a->mUnk_8c &= ~4;
        }
        if (a->mUnk_550->mUnk_04 == 0) {
            a->mUnk_404 = 1;
        } else if (a->mUnk_550->mUnk_04 == 1) {
            a->mUnk_404 = 3;
        } else if (a->mUnk_550->mUnk_04 == 2) {
            a->mUnk_404 = 4;
        } else if (a->mUnk_550->mUnk_04 == 3) {
            a->mUnk_404 = 2;
        } else if (a->mUnk_550->mUnk_04 == 4) {
            a->mUnk_404 = 2;
        }
        const void *y = a->mUnk_550->mUnk_00;
        if (c != 0 && c->mUnk_08 != 45 && c->mUnk_08 != 100 && c->mUnk_08 != 127 && c->mUnk_08 != 0x102 &&
            c->mUnk_08 != 0x103 && c->mUnk_08 != 0x109 && c->mUnk_08 != 37 && c->mUnk_08 != 203) {
            if (e == 0) {
                y = data_020e5024;
            } else if (e == 2) {
                y = data_020e5038;
            }
        }
        func_02005420((Unk0206450cB *) &a->mUnk_45c, func_02012ef4_inline(a), y, (Unk020054e0B *) data_020dc784, 31,
                      (Unk02005450B **) &a->mUnk_574, 1);
        Unk02007048 *z = func_02012ef4_inline(a);
        func_020079b0((Unk020079b0 *) &a->mUnk_68c);
        a->mUnk_68c = z;
        a->mUnk_690 = &a->mUnk_574;
        func_020b1468(&v, 0x10000, 0x10000, 0x1000);
        a->mUnk_78 = v.x;
        a->mUnk_7c = v.y;
        a->mUnk_80 = v.z;
        func_020071f8((Unk020071f8 *) ((u8 *) a + 8), 0, 0, 3, 21, 30, 0);
        if (f != 0) {
            func_020102f4((UnkStruct_02007bc4 *) a, f, 0);
        }
        a->mUnk_418 |= 0x10;
        ((Unk02012ef4B *) &a->mUnk_344)->vfunc_08(a);
        a->mUnk_358 = 4;
        if (a->mUnk_48c == 1) {
            func_02046d9c((Unk02045a44B *) &a->mUnk_344, 0);
            a->mUnk_350 &= ~2;
        } else if (a->mUnk_550->mUnk_08 == 0) {
            func_02046d9c((Unk02045a44B *) &a->mUnk_344, 0);
            a->mUnk_350 &= ~2;
        } else if (a->mUnk_550->mUnk_08 == 1) {
            func_02046d9c((Unk02045a44B *) &a->mUnk_344, 1);
            a->mUnk_350 |= 2;
            d = (u32) a->mUnk_550->mUnk_0a >> 1;
            a->mUnk_354 = 0;
            a->mUnk_368 = d;
        } else if (a->mUnk_550->mUnk_08 == 2) {
            func_02046d9c((Unk02045a44B *) &a->mUnk_344, 1);
            a->mUnk_350 |= 2;
            k = (u32) a->mUnk_550->mUnk_0b >> 1;
            d = (u32) a->mUnk_550->mUnk_0a >> 1;
            a->mUnk_354 = 1;
            *(u16 *) &a->mUnk_368 = d;
            *(u16 *) ((u8 *) a + 0x36a) = k;
        }
        a->mUnk_61c = 0;
        a->mUnk_65c = 0;
        func_0200dc84((UnkStruct_02007bc4 *) a);
        a->mUnk_620 = a->mUnk_624 = a->mUnk_628 = 0;
        a->mUnk_670 = a->mUnk_674 = a->mUnk_678 = 0;
        func_020140ac(a, b->mUnk_24);
        Vec3 w = b->mUnk_18;
        a->vfunc_128(&w);
        a->mUnk_390 = w.x;
        a->mUnk_394 = w.y;
        a->mUnk_398 = w.z;
        func_0200702c((Unk02007048 *) &a->mUnk_08, &w);
        a->mUnk_3d0 = 0;
        a->mUnk_3dc = a->mUnk_630;
        Vec3 x;
        func_020b1468(&x, 0, 0, -(a->mUnk_550->mUnk_0e << 9));
        a->mUnk_3a8 = x.x;
        a->mUnk_3ac = x.y;
        a->mUnk_3b0 = x.z;
        func_02013edc((UnkStruct_02007bc4 *) a);
        if (a->mUnk_48c == 1) {
            a->mUnk_2bc[0] = 1;
            a->mUnk_2bf |= 1;
        } else {
            a->mUnk_2bc[0] = 2;
            a->mUnk_2bf &= ~1;
        }
        a->mUnk_370 = a->mUnk_374 = a->mUnk_378 = 0;
        func_02013eb4((UnkStruct_02007bc4 *) a);
        a->mUnk_66c = 0;
        a->mUnk_668 = 0;
        if (a->mUnk_48c == 2) {
            a->mUnk_308 |= 0x40;
        }
        func_02090a4c((Unk02090a0c *) &a->mUnk_4d4, a->mUnk_550->mUnk_07 << 9);
        func_02013948((UnkStruct_02007bc4 *) a);
        func_02010114((UnkStruct_02007bc4 *) a);
        if (a->mUnk_5fc != 0) {
            func_020050cc(a, 1);
        }
        if (a->mUnk_5f6 != 0) {
            func_02004fdc((UnkStruct_02007bc4 *) a, 1);
        }
        if (a->mUnk_5f8 != 0) {
            func_02004fb0((UnkStruct_02007bc4 *) a, 1);
        }
        if (a->mUnk_5fa != 0) {
            func_02004f14(a, 1);
            func_02010b58((UnkStruct_02007bc4 *) a);
        }
        if ((a->mUnk_5fe & 1) > 0) {
            ((UnkStruct_02007bc4 *) a)->func_0200820c(0);
        }
        if (a->mUnk_48c == 2) {
            a->mUnk_418 |= 0x80000;
        }
        a->mUnk_60d = (func_02058524(&a->mUnk_2fc, a->vfunc_130()) & 0x90) ? 1 : 0;
        a->vfunc_114();
    }
    return a;
}
