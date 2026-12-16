#include "main/code_0204307c.h"
#include "main/code_0203f27c.h"
#include "main/code_02004f14.h"
#include "main/code_02005008.h"
#include "main/code_020077c8.h"
#include "main/code_02007818.h"
#include "main/code_02041724.h"
#include "main/code_02041ce8.h"
#include "main/code_02042acc.h"
#include "main/code_02042d84.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_020a5d28.h"
#include "fixed_vector_math.h"
#include "main/unk_types.h"
#include "main/code_0204487c.h"
#include "main/code_020411d0.h"
#include "main/code_02040fe0.h"
#include "main/code_020b132c.h"

#pragma thumb on

// non-matching: pool, order: the stores to mUnk_688 and mUnk_68c are at +0x60..+0x66 before the second division, not
// after the +1 index load; the pool words shift by 4 bytes
void func_02043764(UnkStruct_020346f0 *a, s32 b) {
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    Vec3 *h;
    a->mUnk_6c8 = 0;
    h = a->vfunc_76();
    c = h->x;
    d = h->y;
    e = h->z;
    b = func_0204487c(b);
    if (b >= 0) {
        f = data_020df688[(((b << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        f = -data_020df688[(((-b << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    c -= f;
    if (b < 0) {
        b = -b;
    }
    g = e - data_020df688[(((b << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
    a->mUnk_688 = c;
    a->mUnk_68c = d;
    a->mUnk_690 = g;
    func_0203fd6c(a, 0x12);
}

void func_0204371c(UnkStruct_020346f0 *a, s32 b) {
    a->mUnk_6f4 = 1;
    a->mUnk_5f4 = func_0204487c(b);
    a->mUnk_6c8 = 0;
    func_02042e3c(a, 0);
    a->mUnk_624 = 1;
    func_02043764(a, b);
}

void func_02043708(UnkStruct_020346f0 *a) {
    a->mUnk_6c8 = 0;
    func_0203fd6c(a, 0xf);
}

void func_020436d4(UnkStruct_020346f0 *a, s32 b) {
    a->mUnk_6c8 = 0;
    func_02042e3c(a, 0);
    a->mUnk_624 = 1;
    func_02043764(a, b);
    func_0203fd6c(a, 0xf);
}

void func_020436b8(UnkStruct_020346f0 *a, Vec3 *b) {
    func_020b144c(&a->mUnk_6b0, b);
    func_0203fd6c(a, 0x46);
}

void func_02043650(UnkStruct_020346f0 *a) {
    a->mUnk_4a8 |= 0x200;
    func_02042e3c(a, 0);
    a->mUnk_65d = 1;
    a->mUnk_8c |= 1;
    a->mUnk_553 = 1;
    a->mUnk_418 &= ~0x10;
    a->mUnk_2be = 0;
    func_02040fe0(a, 0);
    func_0203fd6c(a, 0x73);
}

void func_020435f8(UnkStruct_020346f0 *a) {
    a->mUnk_4a8 &= ~0x200;
    func_02042e3c(a, 1);
    a->mUnk_65d = 0;
    a->mUnk_8c &= ~1;
    a->mUnk_553 = 0;
    a->mUnk_418 |= 0x10;
    func_0203fd6c(a, 0);
}

void func_020435ac(UnkStruct_020346f0 *a, Vec3 *b, s32 c) {
    s32 d = b->x;
    s32 e = b->z;
    s32 f = b->y;
    a->mUnk_6c4 = f;
    a->mUnk_688 = d;
    a->mUnk_68c = 0;
    a->mUnk_690 = e;
    a->mUnk_6f8 = FX_DivS32(func_020411d0(a), c);
    func_0203fd6c(a, 0x65);
}

void func_02043574(UnkStruct_020346f0 *a, s32 b) {
    if (b <= 13) {
        func_02041724(a, data_020e6968[b]);
        a->mUnk_65d = 0;
        func_0203fd6c(a, 0x72);
    } else if (b == 14) {
        func_0203fd6c(a, 0x5f);
    }
}

void func_02043568(UnkStruct_020346f0 *a) {
    func_0203fd6c(a, 8);
}

void func_0204354c(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 != 0x6a) {
        func_0203fd6c(a, 0x6a);
    }
}

void func_02043530(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 != 0x6b) {
        func_0203fd6c(a, 0x6b);
    }
}

void func_0204350c(UnkStruct_020346f0 *a, s32 b) {
    if (a->mUnk_618 != 0x6d) {
        a->mUnk_710 = b;
        func_0203fd6c(a, 0x6d);
    }
}

int func_020434f8(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 != 0x6d) {
        return 1;
    }
    return 0;
}

void func_020434d4(UnkStruct_020346f0 *a, s32 b) {
    if (a->mUnk_618 != 0x6e) {
        a->mUnk_710 = b;
        func_0203fd6c(a, 0x6e);
    }
}

int func_020434c0(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 != 0x6e) {
        return 1;
    }
    return 0;
}

void func_020434a4(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 != 0x6f) {
        func_0203fd6c(a, 0x6f);
    }
}

int func_02043490(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 != 0x6f) {
        return 1;
    }
    return 0;
}

void func_02043474(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 != 0x70) {
        func_0203fd6c(a, 0x70);
    }
}

int func_02043460(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 != 0x70) {
        return 1;
    }
    return 0;
}

void func_02043444(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 != 0x71) {
        func_0203fd6c(a, 0x71);
    }
}

int func_02043430(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 != 0x71) {
        return 1;
    }
    return 0;
}

void func_02043418(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 == 0x4a) {
        a->mUnk_61a = 10;
    }
}

void func_020433fc(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 != 0x6c) {
        func_0203fd6c(a, 0x6c);
    }
}

void func_020433dc(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 == 0x6c) {
        func_02041724(a, 0);
        func_0203fd6c(a, 2);
    }
}

s32 func_02043364(s32 a) {
    switch (a) {
        case 2:
            return 0;
        case 4:
            return 1;
        case 7:
            return 2;
        case 9:
            return 3;
        case 10:
            return 4;
        case 12:
            return 6;
        case 13:
            return 7;
        case 5:
            return 11;
        case 3:
            return 12;
        case 6:
            return 13;
        case 14:
            return 15;
        case 1:
            return 14;
        case 11:
            return 5;
        case 17:
            return 16;
        case 18:
            return 17;
        default:
            return 18;
    }
}

int func_0204334c(UnkStruct_020346f0 *a) {
    if (func_020432e0(a) > 100) {
        return 1;
    }
    return 0;
}

s32 func_020432e0(UnkStruct_020346f0 *a) {
    s32 b;
    s32 c;
    s32 d;
    UnkStruct_020346f0 *e;
    b = a->vfunc_33();
    if (func_02043364(b) == 18) {
        return 100;
    }
    c = 0;
    e = a->mUnk_48c->mUnk_00;
    while (e != 0) {
        if (e != a && (e->mUnk_418 & 0x10) != 0 && e->mUnk_4a0 == 2) {
            d = func_02043270(e, b);
            if (d > c) {
                c = d;
            }
        }
        e = e->mUnk_490;
    }
    return c;
}

// non-matching: regs, order: the +2 byte load is at +0x20, not +0x1a before the constant 20; the constant 20 is in r0,
// not r1; the sum before the +0x28 byte load is r0+r5, not r1+r0
s32 func_02043270(UnkStruct_020346f0 *a, s32 b) {
    s32 c = 0;
    s32 d = 100;
    s32 e = func_02043364(b);
    u8 f = a->mUnk_4b8->mUnk_02;
    b *= 20;
    u8 *g = data_020f398c->mUnk_08;
    u8 h = (g + f)[b];
    if (h == 0) {
        d = 0;
    } else if ((g + b)[18] != 0) {
        d = FX_DivS32(h * d, (g + b)[18]);
    }
    if (e == 6 || e == 7 || e == 12) {
        if (a->mUnk_623 == 0) {
            c = d;
        }
    } else {
        c = d;
    }
    return c;
}

void func_0204321c(UnkStruct_020346f0 *a, Unk02003260A *b) {
    Vec3 *c;
    if (a->mUnk_618 != 0x66) {
        func_02007830((Unk02003260G *) &a->mUnk_608, b);
        Vec3 d;
        c = func_020077c8((Unk02003260G *) &a->mUnk_608);
        d = *c;
        a->mUnk_6c4 = d.y;
        a->mUnk_688 = d.x;
        a->mUnk_68c = d.y;
        a->mUnk_690 = d.z;
        func_0203fd6c(a, 0x66);
    }
}

void func_020431d0(UnkStruct_020346f0 *a, Unk02003260A *b, Vec3 *c) {
    if (a->mUnk_618 != 0x67) {
        func_02007830((Unk02003260G *) &a->mUnk_608, b);
        a->mUnk_688 = c->x;
        a->mUnk_68c = c->y;
        a->mUnk_690 = c->z;
        func_0203fd6c(a, 0x67);
    }
}

void func_020431a4(UnkStruct_020346f0 *a) {
    if (a->mUnk_618 != 0x5d) {
        func_02042e3c(a, 0);
        func_02042acc(a);
        func_0203e94c(a);
        func_0203fd6c(a, 0x5d);
    }
}

void func_02043198(UnkStruct_020346f0 *a, u8 b) {
    a->mUnk_66b = b;
}

void func_02043124(UnkStruct_020346f0 *a) {
    s32 b;
    if ((a->mUnk_4a8 & 8) == 0) {
        func_020a5d28(data_020f4fb8, 0x202f);
    }
    func_02041724(a, 0);
    a->mUnk_4a8 |= 8;
    func_02005008((Unk02003260A *) a, 1);
    b = (a->mUnk_4b8->mUnk_38->mUnk_00 * 240) / 100;
    if (a->mUnk_67e < b) {
        a->mUnk_67e = b;
    }
    func_0203fd6c(a, 4);
}

void func_020430cc(UnkStruct_020346f0 *a) {
    s32 b;
    func_02041724(a, 0);
    a->mUnk_4a8 |= 4;
    func_02004f14((Unk02003260A *) a, 1);
    b = (a->mUnk_4b8->mUnk_38->mUnk_09 * 300) / 100;
    if (a->mUnk_67e < b) {
        a->mUnk_67e = b;
    }
    func_0203fd6c(a, 4);
}

void func_0204307c(UnkStruct_020346f0 *a) {
    s32 b;
    func_02041724(a, 0);
    a->mUnk_4a8 |= 2;
    b = (a->mUnk_4b8->mUnk_38->mUnk_08 * 180) / 100;
    if (a->mUnk_67e < b) {
        a->mUnk_67e = b;
    }
    func_02041ce8(a);
    func_0203fd6c(a, 0x42);
}
