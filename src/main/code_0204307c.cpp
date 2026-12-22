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
#include "main/code_020a5c54.h"
#include "fixed_vector_math.h"
#include "main/code_0204487c.h"
#include "main/code_020411d0.h"
#include "main/code_02040fe0.h"
#include "main/code_020b132c.h"
#include "main/code_02016f20.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"

#pragma thumb on

static s32 data_020e6968[14] = {0, 1, 3, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

void UnkStruct_020346f0::func_02043764(s32 b) {
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    Vec3 *h;
    mUnk_6c8 = 0;
    h = vfunc_76();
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
    g = e - ((const s16 *) data_020df688)[(((b << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
    mUnk_688 = c;
    mUnk_68c = d;
    mUnk_690 = g;
    func_0203fd6c(0x12);
}

void UnkStruct_020346f0::func_0204371c(s32 b) {
    mUnk_6f4 = 1;
    mUnk_5f4 = func_0204487c(b);
    mUnk_6c8 = 0;
    func_02042e3c(0);
    mUnk_624 = 1;
    func_02043764(b);
}

void UnkStruct_020346f0::func_02043708() {
    mUnk_6c8 = 0;
    func_0203fd6c(0xf);
}

void UnkStruct_020346f0::func_020436d4(s32 b) {
    mUnk_6c8 = 0;
    func_02042e3c(0);
    mUnk_624 = 1;
    func_02043764(b);
    func_0203fd6c(0xf);
}

void UnkStruct_020346f0::func_020436b8(Vec3 *b) {
    func_020b144c(&mUnk_6b0, b);
    func_0203fd6c(0x46);
}

void UnkStruct_020346f0::func_02043650() {
    mUnk_4a8 |= 0x200;
    func_02042e3c(0);
    mUnk_65d = 1;
    mUnk_8c |= 1;
    mUnk_520.mUnk_33 = 1;
    mUnk_418 &= ~0x10;
    mUnk_2be = 0;
    func_02040fe0(0);
    func_0203fd6c(0x73);
}

void UnkStruct_020346f0::func_020435f8() {
    mUnk_4a8 &= ~0x200;
    func_02042e3c(1);
    mUnk_65d = 0;
    mUnk_8c &= ~1;
    mUnk_520.mUnk_33 = 0;
    mUnk_418 |= 0x10;
    func_0203fd6c(0);
}

void UnkStruct_020346f0::func_020435ac(Vec3 *b, s32 c) {
    s32 d = b->x;
    s32 e = b->z;
    s32 f = b->y;
    mUnk_6c4 = f;
    mUnk_688 = d;
    mUnk_68c = 0;
    mUnk_690 = e;
    mUnk_6f8 = FX_DivS32(func_020411d0(), c);
    func_0203fd6c(0x65);
}

void UnkStruct_020346f0::func_02043574(s32 b) {
    if (b <= 13) {
        func_02041724(data_020e6968[b]);
        mUnk_65d = 0;
        func_0203fd6c(0x72);
    } else if (b == 14) {
        func_0203fd6c(0x5f);
    }
}

void UnkStruct_020346f0::func_02043568() {
    func_0203fd6c(8);
}

void UnkStruct_020346f0::func_0204354c() {
    if (mUnk_618 != 0x6a) {
        func_0203fd6c(0x6a);
    }
}

void UnkStruct_020346f0::func_02043530() {
    if (mUnk_618 != 0x6b) {
        func_0203fd6c(0x6b);
    }
}

void UnkStruct_020346f0::func_0204350c(s32 b) {
    if (mUnk_618 != 0x6d) {
        mUnk_710 = b;
        func_0203fd6c(0x6d);
    }
}

int UnkStruct_020346f0::func_020434f8() {
    if (mUnk_618 != 0x6d) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_020434d4(s32 b) {
    if (mUnk_618 != 0x6e) {
        mUnk_710 = b;
        func_0203fd6c(0x6e);
    }
}

int UnkStruct_020346f0::func_020434c0() {
    if (mUnk_618 != 0x6e) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_020434a4() {
    if (mUnk_618 != 0x6f) {
        func_0203fd6c(0x6f);
    }
}

int UnkStruct_020346f0::func_02043490() {
    if (mUnk_618 != 0x6f) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_02043474() {
    if (mUnk_618 != 0x70) {
        func_0203fd6c(0x70);
    }
}

int UnkStruct_020346f0::func_02043460() {
    if (mUnk_618 != 0x70) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_02043444() {
    if (mUnk_618 != 0x71) {
        func_0203fd6c(0x71);
    }
}

int UnkStruct_020346f0::func_02043430() {
    if (mUnk_618 != 0x71) {
        return 1;
    }
    return 0;
}

void UnkStruct_020346f0::func_02043418() {
    if (mUnk_618 == 0x4a) {
        mUnk_61a = 10;
    }
}

void UnkStruct_020346f0::func_020433fc() {
    if (mUnk_618 != 0x6c) {
        func_0203fd6c(0x6c);
    }
}

void UnkStruct_020346f0::func_020433dc() {
    if (mUnk_618 == 0x6c) {
        func_02041724(0);
        func_0203fd6c(2);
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

int UnkStruct_020346f0::func_0204334c() {
    if (func_020432e0() > 100) {
        return 1;
    }
    return 0;
}

s32 UnkStruct_020346f0::func_020432e0() {
    s32 b;
    s32 c;
    s32 d;
    UnkStruct_020346f0 *e;
    b = vfunc_33();
    if (func_02043364(b) == 18) {
        return 100;
    }
    c = 0;
    e = mUnk_48c->mUnk_00;
    while (e != 0) {
        if (e != this && (e->mUnk_418 & 0x10) != 0 && e->mUnk_4a0 == 2) {
            d = e->func_02043270(b);
            if (d > c) {
                c = d;
            }
        }
        e = e->mUnk_490;
    }
    return c;
}

enum Unk02043270A { Unk02043270A_0 };

s32 UnkStruct_020346f0::func_02043270(s32 b) {
    s32 c = 0;
    s32 d = 100;
    s32 e = func_02043364(b);
    Unk02043270A f = (Unk02043270A) mUnk_4b8->mUnk_02;
    Unk02043270A k = (Unk02043270A) (b * 20);
    b = k;
    u8 *g = data_020f398c->mUnk_08;
    u8 h = (g + f)[b];
    if (h == 0) {
        d = 0;
    } else if ((g + b)[18] != 0) {
        d = FX_DivS32(h * d, (g + b)[18]);
    }
    if (e == 6 || e == 7 || e == 12) {
        if (mUnk_623 == 0) {
            c = d;
        }
    } else {
        c = d;
    }
    return c;
}

void UnkStruct_020346f0::func_0204321c(Unk02003260A *b) {
    Vec3 *c;
    if (mUnk_618 != 0x66) {
        func_02007830((Unk02003260G *) &mUnk_608, b);
        Vec3 d;
        c = func_020077c8((Unk02003260G *) &mUnk_608);
        d = *c;
        mUnk_6c4 = d.y;
        mUnk_688 = d.x;
        mUnk_68c = d.y;
        mUnk_690 = d.z;
        func_0203fd6c(0x66);
    }
}

void UnkStruct_020346f0::func_020431d0(Unk02003260A *b, Vec3 *c) {
    if (mUnk_618 != 0x67) {
        func_02007830((Unk02003260G *) &mUnk_608, b);
        mUnk_688 = c->x;
        mUnk_68c = c->y;
        mUnk_690 = c->z;
        func_0203fd6c(0x67);
    }
}

void UnkStruct_020346f0::func_020431a4() {
    if (mUnk_618 != 0x5d) {
        func_02042e3c(0);
        func_02042acc();
        func_0203e94c();
        func_0203fd6c(0x5d);
    }
}

void UnkStruct_020346f0::func_02043198(u8 b) {
    mUnk_66b = b;
}

void UnkStruct_020346f0::func_02043124() {
    s32 b;
    if ((mUnk_4a8 & 8) == 0) {
        func_020a5d28(data_020f4fb8, 0x202f);
    }
    func_02041724(0);
    mUnk_4a8 |= 8;
    func_02005008((Unk02003260A *) this, 1);
    b = (mUnk_4b8->mUnk_38->mUnk_00 * 240) / 100;
    if (mUnk_67e < b) {
        mUnk_67e = b;
    }
    func_0203fd6c(4);
}

void UnkStruct_020346f0::func_020430cc() {
    s32 b;
    func_02041724(0);
    mUnk_4a8 |= 4;
    func_02004f14((Unk02003260A *) this, 1);
    b = (mUnk_4b8->mUnk_38->mUnk_09 * 300) / 100;
    if (mUnk_67e < b) {
        mUnk_67e = b;
    }
    func_0203fd6c(4);
}

void UnkStruct_020346f0::func_0204307c() {
    s32 b;
    func_02041724(0);
    mUnk_4a8 |= 2;
    b = (mUnk_4b8->mUnk_38->mUnk_08 * 180) / 100;
    if (mUnk_67e < b) {
        mUnk_67e = b;
    }
    func_02041ce8();
    func_0203fd6c(0x42);
}
