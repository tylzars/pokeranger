#include "main/code_0201233c.h"
#include "main/code_020140c8.h"
#include "main/code_020140ac.h"
#include "main/code_02013eb4.h"
#include "main/code_020585a8.h"
#include "main/code_02040018.h"
#include "main/code_0205f51c.h"
#include "main/code_02002e6c.h"
#include "main/code_02013948.h"
#include "main/code_0206549c.h"
#include "main/code_02002970.h"
#include "main/code_020138ec.h"
#include "main/code_02002760.h"
#include "main/code_02014158.h"
#include "main/code_020138e8.h"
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
#include "main/code_0200f000.h"
#include "main/code_02012000.h"
#include "main/code_02058000.h"
#include "main/code_02015cb4.h"
#include "main/code_02005400.h"
#include "main/code_020050cc.h"
#include "main/code_02004f14.h"
#include "main/code_02006e80.h"
#include "main/code_0200db4c.h"
#include "main/code_0203f27c.h"
#include "main/code_02044bd4.h"
#include "main/code_0204efa8.h"
#include "main/code_0201a654.h"
#include "main/code_02047acc.h"
#include "main/code_0201c424.h"
#include "main/code_02003e88.h"
#include "main/code_020020d4.h"
#include "main/code_020b2bd4.h"
#include "main/code_020daa10.h"
#include "main/code_0200cd7c.h"
#include "main/code_0200568c.h"
#include "main/code_02006dbc.h"
#include "main/code_02064440.h"
#include "main/code_020147d4.h"
#include "main/code_0200a0d8.h"
#include "main/code_02001afc.h"

#pragma thumb off

UnkStruct_02012c6c::~UnkStruct_02012c6c() {}

#pragma thumb off

void func_020140ac(Unk02003260A *a, s32 b) {
    a->mUnk_3cc = b;
    if (a->mUnk_418 & 0x800) {
        a->mUnk_6a8 = b;
        a->mUnk_694 = 0;
    }
}

#pragma thumb off

void func_02013eb4(UnkStruct_02007bc4 *a) {
    s32 b = a->mUnk_550->mUnk_0f[1] << 9;
    a->mUnk_300 = b;
    a->mUnk_304 = func_02058668((s32) &a->mUnk_2fc, b);
}

void func_02013edc(UnkStruct_02007bc4 *a) {
    a->mUnk_3e8 = a->mUnk_550->mUnk_0f[0] << 9;
}

s32 func_02013ef0(UnkStruct_02007bc4 *a) {
    s32 b;
    if (a->mUnk_464 != 0) {
        return 0;
    }
    if (a->mUnk_684 != 0) {
        return 0;
    }
    b = func_02013f54(a, a->mUnk_67c);
    if (b == 0) {
        return 0;
    }
    if (b == a->mUnk_67c) {
        return 0;
    }
    return ((s32 *) &a->mUnk_574)[b] != 0;
}

s32 func_02013f54(UnkStruct_02007bc4 *a, s32 b) {
    return data_020dc880[b].mUnk_00;
}

s32 func_02013f6c(UnkStruct_02007bc4 *a) {
    return (a->mUnk_604 & 0x80) != 0;
}

s32 func_02013f80(UnkStruct_02007bc4 *a) {
    Unk0205f51cC *p;
    if (a->mUnk_2f8 != 0) {
        p = a->mUnk_2f8->mUnk_1a68;
        if ((p != 0 ? p->mUnk_10 != 0 : 0) != 0) {
            return 0;
        }
    }
    enum Unk02013f80A { Unk02013f80A_0 };
    Unk02013f80A g = (Unk02013f80A) a->mUnk_5f0;
    return data_020dcd67[g].mUnk_00;
}

s32 func_02013fdc(UnkStruct_02007bc4 *a) {
    Unk0205f51cC *p;
    s32 b;
    if (a->mUnk_2f8 != 0) {
        p = a->mUnk_2f8->mUnk_1a68;
        if (p != 0) {
            b = p->mUnk_10 != 0;
        } else {
            b = 0;
        }
        if (b != 0) {
            return 0;
        }
    }
    enum Unk02013fdcA { Unk02013fdcA_0 };
    Unk02013fdcA g = (Unk02013fdcA) a->mUnk_5f0;
    return data_020dcd59[g].mUnk_00;
}

s32 func_02014038(UnkStruct_02007bc4 *a) {
    Unk0205f51cC *p;
    s32 b;
    if (a->mUnk_2f8 != 0) {
        p = a->mUnk_2f8->mUnk_1a68;
        if (p != 0) {
            b = p->mUnk_10 != 0;
        } else {
            b = 0;
        }
        if (b != 0) {
            return 0;
        }
    }
    enum Unk02014038A { Unk02014038A_0 };
    Unk02014038A g = (Unk02014038A) a->mUnk_5f0;
    return data_020dcd58[g].mUnk_00;
}

void func_02014094(UnkStruct_02007bc4 *a, s32 b) {
    if (a->mUnk_418 & 0x800) {
        a->mUnk_6b8.mUnk_1c = b;
        a->mUnk_6b8.mUnk_08 = 0;
    }
}

#pragma thumb off

void func_02013948(UnkStruct_02007bc4 *a) {
    s32 b = a->mUnk_750;
    s32 c;
    a->mUnk_308 = 6;
    if (b == 1) {
        a->mUnk_630 = (a->mUnk_62c->mUnk_14 * 0x6488 / 0x168) / 0x3c;
        a->mUnk_634 = (a->mUnk_62c->mUnk_16 << 9) / 0x3c;
        a->mUnk_638 = (a->mUnk_62c->mUnk_18 << 9) / 0xe10;
        a->mUnk_63c = (a->mUnk_62c->mUnk_1a << 9) / 0xe10;
        a->mUnk_640 = (a->mUnk_62c->mUnk_1c << 9) / 0x3c;
        a->mUnk_644 = (a->mUnk_62c->mUnk_1e << 9) / 0xe10;
        a->mUnk_648 = (a->mUnk_62c->mUnk_20 << 9) / 0xe10;
        a->mUnk_64c = (a->mUnk_62c->mUnk_22 << 9) / 0x3c;
        a->mUnk_30c = 4;
        c = a->mUnk_62c->mUnk_24 << 9;
        a->mUnk_300 = c;
        a->mUnk_304 = func_02058668((s32) &a->mUnk_2fc, c);
        a->mUnk_3e8 = a->mUnk_62c->mUnk_26 << 9;
    } else if (b == 2) {
        a->mUnk_630 = (a->mUnk_62c->mUnk_28 * 0x6488 / 0x168) / 0x3c;
        a->mUnk_634 = (a->mUnk_62c->mUnk_2a << 9) / 0x3c;
        a->mUnk_638 = (a->mUnk_62c->mUnk_2c << 9) / 0xe10;
        a->mUnk_63c = (a->mUnk_62c->mUnk_2e << 9) / 0xe10;
        a->mUnk_640 = (a->mUnk_62c->mUnk_30 << 9) / 0x3c;
        a->mUnk_644 = (a->mUnk_62c->mUnk_32 << 9) / 0xe10;
        a->mUnk_648 = (a->mUnk_62c->mUnk_34 << 9) / 0xe10;
        a->mUnk_64c = (a->mUnk_62c->mUnk_36 << 9) / 0x3c;
        a->mUnk_30c = 4;
        c = a->mUnk_62c->mUnk_38 << 9;
        a->mUnk_300 = c;
        a->mUnk_304 = func_02058668((s32) &a->mUnk_2fc, c);
        a->mUnk_3e8 = a->mUnk_62c->mUnk_3a << 9;
    } else if (b == 3) {
        a->mUnk_630 = (a->mUnk_62c->mUnk_3c * 0x6488 / 0x168) / 0x3c;
        a->mUnk_634 = (a->mUnk_62c->mUnk_3e << 9) / 0x3c;
        a->mUnk_638 = (a->mUnk_62c->mUnk_40 << 9) / 0xe10;
        a->mUnk_63c = (a->mUnk_62c->mUnk_42 << 9) / 0xe10;
        a->mUnk_640 = (a->mUnk_62c->mUnk_44 << 9) / 0x3c;
        a->mUnk_644 = (a->mUnk_62c->mUnk_46 << 9) / 0xe10;
        a->mUnk_648 = (a->mUnk_62c->mUnk_48 << 9) / 0xe10;
        a->mUnk_64c = (a->mUnk_62c->mUnk_4a << 9) / 0x3c;
        a->mUnk_30c = -21;
        c = a->mUnk_62c->mUnk_4c << 9;
        a->mUnk_300 = c;
        a->mUnk_304 = func_02058668((s32) &a->mUnk_2fc, c);
        a->mUnk_3e8 = a->mUnk_62c->mUnk_4e << 9;
    } else if (b == 4) {
        a->mUnk_630 = 0xd6;
        a->mUnk_634 = (a->mUnk_62c->mUnk_52 << 9) / 0x3c;
        a->mUnk_638 = (a->mUnk_62c->mUnk_54 << 9) / 0xe10;
        a->mUnk_63c = (a->mUnk_62c->mUnk_56 << 9) / 0xe10;
        a->mUnk_640 = (a->mUnk_62c->mUnk_58 << 9) / 0x3c;
        a->mUnk_644 = (a->mUnk_62c->mUnk_5a << 9) / 0xe10;
        a->mUnk_648 = (a->mUnk_62c->mUnk_5c << 9) / 0xe10;
        a->mUnk_64c = (a->mUnk_62c->mUnk_5e << 9) / 0x3c;
        a->mUnk_30c = 4;
        c = a->mUnk_62c->mUnk_60 << 9;
        a->mUnk_300 = c;
        a->mUnk_304 = func_02058668((s32) &a->mUnk_2fc, c);
        a->mUnk_3e8 = a->mUnk_62c->mUnk_62 << 9;
    } else {
        a->mUnk_630 = (a->mUnk_62c->mUnk_00 * 0x6488 / 0x168) / 0x3c;
        a->mUnk_634 = (a->mUnk_62c->mUnk_02 << 9) / 0x3c;
        a->mUnk_638 = (a->mUnk_62c->mUnk_04 << 9) / 0xe10;
        a->mUnk_63c = (a->mUnk_62c->mUnk_06 << 9) / 0xe10;
        a->mUnk_640 = (a->mUnk_62c->mUnk_08 << 9) / 0x3c;
        a->mUnk_644 = (a->mUnk_62c->mUnk_0a << 9) / 0xe10;
        a->mUnk_648 = (a->mUnk_62c->mUnk_0c << 9) / 0xe10;
        a->mUnk_64c = (a->mUnk_62c->mUnk_0e << 9) / 0x3c;
        a->mUnk_30c = 4;
        func_02013eb4(a);
        func_02013edc(a);
    }
    a->mUnk_3dc = a->mUnk_630;
    if (a->mUnk_48c == 2 && a->vfunc_18c() != 0xff && a->mUnk_554 != 0) {
        a->mUnk_640 = (a->mUnk_554->mUnk_10 << 9) / 0x3c;
        a->mUnk_64c = a->mUnk_640 << 1;
    }
}

#pragma thumb off

UnkStruct_02002970::UnkStruct_02002970() {
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0x7f;
}

#pragma thumb off

inline UnkStruct_02002760::~UnkStruct_02002760() {
    mUnk_04 = 0;
}

// non-matching: size: the D0 copy this definition emits is 0x34 bytes (ARM) where the function at its address is 0x20
// bytes (Thumb); the D1 copy matches
UnkStruct_020138ec::~UnkStruct_020138ec() {}

#pragma thumb off

void func_020138e8(void) {}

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

#pragma thumb on

static inline Unk02007048 *func_02012ef4_inline(Unk02003260A *p) {
    Unk02007048 *q = (Unk02007048 *) p;
    if (p != 0) {
        q = (Unk02007048 *) ((u8 *) p + 8);
    }
    return q;
}

inline Unk02012ef4C::Unk02012ef4C() {
    Unk02012ef4C *p = this;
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
}

inline Unk02012ef4E::Unk02012ef4E() {
    func_02090c04((Unk02090a0c *) this, 0);
}

// non-matching: order: the beq.n at +0x218 to +0x22c vs to +0x25e; 1 word differs (first +0x218)
UnkStruct_02012c6c::UnkStruct_02012c6c(Unk02003260D *b, Unk02003260C *c)
    : UnkStruct_0200568c((Unk02040018E *) c), mUnk_480(0), mUnk_484(0), mUnk_488(0) {
    Unk02003260A *a = (Unk02003260A *) this;
    Vec3 v;
    s32 e;
    s32 f;
    s32 i;
    s32 h;
    u32 d;
    u32 k;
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
            Unk02003260N *n;
            if (c != 0 && (n = c->mUnk_1a68) != 0 && n->mUnk_16 != 0) {
                h = 1;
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
}
#pragma thumb off

#pragma thumb off

s32 func_0201233c(UnkStruct_02007bc4 *a) {
    Vec3 v = *a->vfunc_130();
    Vec3 w;
    Vec3 q;
    Vec3 r;
    Unk0201233cA s;
    s32 i;
    s32 j;
    func_020b1468(&w, 0, 0, 0x400);
    Vec3 *p = a->vfunc_130();
    q.x = p->x;
    q.y = p->y;
    q.z = p->z;
    r.z = q.z;
    r.x = q.x;
    r.y = q.y;
    r.z = q.z + 0x1000;
    for (i = 0; i < 72; i++) {
        if (func_02058510(&a->mUnk_2fc, &r, 246) == 0) {
            break;
        }
        func_020b144c(&q, &r);
        r.z = r.z + 0x1000;
    }
    if (i == 72) {
        a->mUnk_724 = v.x;
        a->mUnk_728 = v.y;
        a->mUnk_72c = v.z;
        return 0;
    }
    s = *(Unk0201233cA *) &a->mUnk_2fc;
    s.mUnk_04 = s.mUnk_04 + 0x400;
    s.mUnk_08 = func_02058668((s32) &s, s.mUnk_04);
    s.mUnk_0c.mUnk_00 = 246;
    for (j = 0; j < 20; j++) {
        if (func_020587c8(&s, &q) != 0) {
            break;
        }
        q.z = q.z + 0x200;
    }
    a->mUnk_724 = q.x;
    a->mUnk_728 = q.y;
    a->mUnk_72c = q.z;
    q.y = v.y + (a->mUnk_72c - v.z);
    a->mUnk_384 = q.x;
    a->mUnk_388 = q.y;
    a->mUnk_38c = q.z;
    a->mUnk_70c = (a->mUnk_62c->mUnk_ac << 9) / 3600;
    return 1;
}

void func_02012574(UnkStruct_02007bc4 *a) {
    Vec3 v = *a->vfunc_130();
    s32 i;
    for (i = 0; i < 96; i++) {
        Vec3 *p = a->vfunc_130();
        v.x = p->x;
        v.y = p->y;
        v.z = p->z;
        v.z = v.z - (i << 9);
        if (func_02058510(&a->mUnk_2fc, &v, 6) != 0) {
            break;
        }
    }
    v.z = v.z - 0x800;
    a->mUnk_734 = a->vfunc_130()->z - v.z;
}

void func_02012630(UnkStruct_02007bc4 *a, s32 b) {
    if (b == ((a->mUnk_418 & 0x800) != 0)) {
        return;
    }
    if (b != 0) {
        a->mUnk_418 = a->mUnk_418 | 0x800;
    } else {
        a->mUnk_418 = a->mUnk_418 & ~0x800;
    }
    if (b != 0) {
        func_020140ac(a, a->mUnk_6b4);
        if (a->mUnk_750 != 0 && a->mUnk_6b8.mUnk_00 != 0) {
            func_02014094(a, a->mUnk_6b4);
        }
    } else {
        a->mUnk_6b4 = a->vfunc_138();
    }
}

void func_020126c0(UnkStruct_02007bc4 *a) {
    s32 b;
    if (a->mUnk_684 != 0) {
        if (func_020020d4(&a->mUnk_2a8, a->mUnk_38) != 0) {
            func_02012810(a, a->mUnk_67c);
            func_0201276c(a, a->mUnk_67c);
        }
    } else if (a->mUnk_688 != 0) {
        if (func_02013ef0(a) != 0) {
            a->mUnk_688 = a->mUnk_688 - 1;
            if (a->mUnk_688 == 0) {
                b = func_02013f54(a, a->mUnk_67c);
                if (func_02012810(a, b) != 0) {
                    a->mUnk_684 = b;
                }
            }
        }
    }
}

void func_0201276c(UnkStruct_02007bc4 *a, s32 b) {
    if (func_02013f54(a, b) == 0) {
        a->mUnk_688 = 0;
    } else {
        a->mUnk_688 =
            a->mUnk_62c->mUnk_c8 + func_020b2bd4(&data_020f44bc->mUnk_04, a->mUnk_62c->mUnk_ca - a->mUnk_62c->mUnk_c8);
    }
    a->mUnk_684 = 0;
}

void func_020127d0(UnkStruct_02007bc4 *a, s32 b) {
    if (a->mUnk_67c != b) {
        if (func_02012810(a, b) != 0) {
            func_0201276c(a, b);
        }
        a->mUnk_67c = b;
    }
}

s32 func_02012810(UnkStruct_02007bc4 *a, s32 b) {
    s32 f;
    s32 c;
    s32 d;
    s32 e;
    f = 0;
    c = data_020dc87c[b].mUnk_00;
    if (a->mUnk_750 != 0) {
        c = data_020dc888[b].mUnk_00;
    }
    if (c == 14) {
        switch (a->mUnk_750) {
            case 1:
                c = 24;
                break;
            case 2:
                c = 27;
                break;
            case 3:
                c = 29;
                break;
            default:
                c = 1;
                break;
        }
    } else if (c == 15) {
        switch (a->mUnk_750) {
            case 1:
                c = 25;
                break;
            case 2:
                c = 28;
                break;
            case 3:
                c = 30;
                break;
            default:
                c = 3;
                break;
        }
    } else if (c == 16) {
        switch (a->mUnk_750) {
            case 1:
                c = 26;
                break;
            case 2:
                c = 27;
                break;
            case 3:
                c = 29;
                break;
            default:
                c = 3;
                break;
        }
    }
    d = ((s32 *) &a->mUnk_574)[c];
    if (d == 0 && c != data_020dc88c[b].mUnk_00) {
        f = func_02012810(a, data_020dc88c[b].mUnk_00);
    } else {
        if (d != 0) {
            if (a->mUnk_6ac != data_020dc890[c].mUnk_00[a->mUnk_550->mUnk_04]) {
                a->mUnk_6ac = data_020dc890[c].mUnk_00[a->mUnk_550->mUnk_04];
                a->mUnk_694 = 0;
            }
            a->mUnk_404 = data_020dc890[c].mUnk_00[a->mUnk_550->mUnk_04];
            if (a->mUnk_68c != 0 && ((s32 *) a->mUnk_690)[c] != 0) {
                func_020070c8((Unk02007048 *) a->mUnk_68c, (Unk02007048B *) ((s32 *) a->mUnk_690)[c]);
                a->mUnk_696 = c;
                a->mUnk_69c = -1;
                a->mUnk_69a = 0;
                a->mUnk_6a4 = 0;
                func_02007960((Unk02007960 *) &a->mUnk_68c);
            }
            f = 1;
        }
        if (a->mUnk_750 != 0 && a->mUnk_6b8.mUnk_00 != 0) {
            e = data_020dc89c[b].mUnk_00;
            if (a->mUnk_6b8.mUnk_20 != data_020dc8a0[e].mUnk_00[0]) {
                a->mUnk_6b8.mUnk_20 = data_020dc8a0[e].mUnk_00[0];
                a->mUnk_6b8.mUnk_08 = 0;
            }
            if (a->mUnk_6b8.mUnk_00 != 0 && ((s32 *) a->mUnk_6b8.mUnk_04)[e] != 0) {
                func_020070c8((Unk02007048 *) a->mUnk_6b8.mUnk_00, (Unk02007048B *) ((s32 *) a->mUnk_6b8.mUnk_04)[e]);
                a->mUnk_6b8.mUnk_0a = e;
                a->mUnk_6b8.mUnk_10 = -1;
                a->mUnk_6b8.mUnk_0e = 0;
                a->mUnk_6b8.mUnk_18 = 0;
                func_02007960((Unk02007960 *) &a->mUnk_6b8);
            }
        }
    }
    return f;
}

void func_02012a88(UnkStruct_02007bc4 *a, Vec3 *b) {
    a->mUnk_384 = b->x;
    a->mUnk_388 = b->y;
    a->mUnk_38c = b->z;
    if (a->mUnk_5f0 > 33) {
        func_02010114(a);
    }
}

s32 func_02012ac0(UnkStruct_02007bc4 *a) {
    if (a->mUnk_5f0 == 37) {
        return 0;
    }
    if (a->mUnk_5f0 == 36) {
        return 0;
    }
    if (a->mUnk_418 & 3) {
        return 0;
    }
    if (a->mUnk_464 != 0) {
        if (a->vfunc_b0() == 0) {
            return 0;
        }
    }
    if (a->mUnk_474 != 0 || a->mUnk_468 != 0) {
        return 0;
    }
    return a->vfunc_18c() == 255;
}

void func_02012b58(UnkStruct_02007bc4 *a, s32 b) {
    a->mUnk_41e = b;
    if (b == 255) {
        a->mUnk_418 = a->mUnk_418 & ~0x10000;
        a->mUnk_418 = a->mUnk_418 & ~0x20000;
    } else {
        a->mUnk_418 = a->mUnk_418 | 0x10000;
        a->mUnk_418 = a->mUnk_418 | 0x20000;
    }
}

s32 func_02012b9c(UnkStruct_02007bc4 *a) {
    s32 b;
    u8 *c;
    if (a->mUnk_48c == 1) {
        return *((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_558] * 0x9f0 + 0x56ec);
    } else if (a->mUnk_48c == 2) {
        b = a->vfunc_10();
        if (b < 0) {
            return 2;
        }
        if (data_020f18b4->mUnk_134 != 0) {
            c = data_020f18b4->mUnk_134->mUnk_20 + b * 24;
        } else {
            c = 0;
        }
        if (c != 0) {
            return *(s32 *) (c + 8);
        }
        return 2;
    }
    return 2;
}

void func_02012c44(UnkStruct_02007bc4 *a) {
    a->mUnk_4ab = 1;
}

void func_02012c50(UnkStruct_02007bc4 *a) {
    a->mUnk_4aa = 1;
    a->mUnk_4a9 = a->mUnk_4aa;
    a->mUnk_4a4 = 0;
}

static inline void func_02012c6c_inline(Unk02003260A *a) {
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
}

Unk02003260A *func_02012c6c(Unk02003260A *a) {
    s32 i;
    *(const void **) a = data_020e4e20;
    a->mUnk_08 = (u32) data_020e4fc4;
    a->mUnk_2b8 = (u32) data_020e4fdc;
    a->mUnk_344 = (u32) data_020e5004;
    if (a->mUnk_480 != 0) {
        func_02012c6c_inline(a);
    }
    for (i = 0; i < 2; i++) {
        (&a->mUnk_508)[i].vfunc_4(0);
    }
    if (a->mUnk_760 != 0) {
        func_02064440(a->mUnk_760);
        a->mUnk_760 = 0;
    }
    if (a->mUnk_6e0 != 0) {
        func_02006dbc(data_020f1888, a->mUnk_6e0);
    }
    ((Unk0201233cE *) &a->mUnk_508)->~Unk0201233cE();
    a->mUnk_490 = (u32) data_020e5070;
    a->mUnk_490 = (u32) data_020e48a8;
    a->mUnk_494 = 0;
    func_0200568c(a);
    return a;
}

Unk02003260A *func_02012db0(Unk02003260A *a) {
    s32 i;
    *(const void **) a = data_020e4e20;
    a->mUnk_08 = (u32) data_020e4fc4;
    a->mUnk_2b8 = (u32) data_020e4fdc;
    a->mUnk_344 = (u32) data_020e5004;
    if (a->mUnk_480 != 0) {
        func_02012c6c_inline(a);
    }
    for (i = 0; i < 2; i++) {
        (&a->mUnk_508)[i].vfunc_4(0);
    }
    if (a->mUnk_760 != 0) {
        func_02064440(a->mUnk_760);
        a->mUnk_760 = 0;
    }
    if (a->mUnk_6e0 != 0) {
        func_02006dbc(data_020f1888, a->mUnk_6e0);
    }
    ((Unk0201233cE *) &a->mUnk_508)->~Unk0201233cE();
    a->mUnk_490 = (u32) data_020e5070;
    a->mUnk_490 = (u32) data_020e48a8;
    a->mUnk_494 = 0;
    func_0200568c(a);
    return a;
}
