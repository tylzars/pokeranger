#include "main/code_0206bfb4.h"
#include "main/code_02048acc.h"
#include "main/code_0206f520.h"
#include "main/code_0206fa00.h"
#include "fixed_vector_math.h"
#include "main/code_020655e0.h"
#include "main/code_02066774.h"
#include "main/code_02066e28.h"
#include "main/code_02069c40.h"
#include "main/code_0206e29c.h"
#include "main/code_02006fc8.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "main/code_02069c98.h"
#include "main/code_0206cb2c.h"
#include "main/code_0206d4e8.h"
#include "main/code_020698d4.h"
#include "main/code_020b2bd4.h"

#pragma thumb off

inline Unk02048accH::Unk02048accH() {
    mUnk_00 = 7;
    mUnk_04 = 7;
}

s32 func_0206ca98(s32 a) {
    switch (a) {
        case 2:
            return 0x4000;
        case 4:
            return 0x6000;
        case 8:
            return 0x8000;
        case 16:
            return 0x400000;
        case 32:
            return 0x800000;
        case 64:
            return 0x1000000;
    }
    return 0;
}

enum Unk0206c838A { Unk0206c838A_0 };

void func_0206c838(Unk020655e0B *a, s32 b) {
    Unk02003260G g;
    Unk02003260G *p;
    Unk02003260A *x;
    s32 h;
    s32 s;
    s32 r;
    u16 c;
    s32 m;
    s32 d;
    s32 e;
    Unk0206c838A f;
    if (a->mUnk_339_0 == 0) {
        return;
    }
    if (IsEffectInViewOrCull(a) == 0) {
        return;
    }
    h = func_020669bc((EffectBase *) a);
    if (h == 0) {
        return;
    }
    p = &g;
    g.mUnk_00 = (Unk02003260A *) a->mUnk_34c;
    g.mUnk_04 = a->mUnk_350;
    x = IsCharacterHandleValid(p) != 0 ? p->mUnk_00 : 0;
    if (x != 0) {
        if ((u32) (x->vfunc_08() - 3) <= 1) {
            r = x->vfunc_10();
            if (r == 30 || r == 31 || r == 178) {
                if (a->mUnk_2b6 == 101 && (x->mUnk_8c & 0x200) != 0) {
                    return;
                }
            }
            if (r == 58) {
                if (a->mUnk_2b6 == 100 && (x->mUnk_8c & 0x200) != 0) {
                    return;
                }
            }
            if (r == 59) {
                if (a->mUnk_2b6 == 0x176 && (x->mUnk_8c & 0x200) != 0) {
                    return;
                }
            }
            if (r == 124) {
                if (a->mUnk_2b6 == 0x13f && (x->mUnk_8c & 0x200) != 0) {
                    return;
                }
            }
            if (r == 125) {
                if (a->mUnk_2b6 == 0x179 && (x->mUnk_8c & 0x200) != 0) {
                    return;
                }
            }
        }
    }
    if (a->mUnk_336 != 1) {
        s = func_0206ca98(a->mUnk_336);
    } else {
        s = ((EffectBase *) a)->vfunc_08()->z;
    }
    c = a->mUnk_332;
    func_020b11e8((b & 31) * (c & 31), 31);
    f = (Unk0206c838A) (((b & 0x3e0) >> 5) * ((c & 0x3e0) >> 5));
    d = func_020b11c4();
    func_020b11e8((s32) f, 31);
    e = ((b & 0x7c00) >> 10) * ((c & 0x7c00) >> 10);
    m = func_020b11c4();
    e = FX_DivS32(e, 31);
    SetBillboardColor(a, (u16) (d | (m << 5) | (e << 10)));
    SetZSortPolygonAttr(a, 0, 0, 3, 0, (u8) h, 0);
    DrawOrAddZSort(a, s, 3);
}

void func_0206c7d0(Unk020655e0B *a) {
    s16 *p;
    if (a->mUnk_339_0 == 0) {
        return;
    }
    a->mUnk_32a = a->mUnk_32a + a->mUnk_328;
    p = &a->mUnk_32a;
    while (a->mUnk_32a >= 0x1000) {
        AdvanceEffectAnimAndEnd(a);
        func_02066a68((EffectBase *) a);
        *p = *p - 0x1000;
    }
}

void func_0206c6ec(Unk020655e0B *a) {
    switch (a->mUnk_33c) {
        case 4:
            a->mUnk_340 = 0x199;
            a->mUnk_344 = 30;
            a->mUnk_348 = 0;
            break;
        case 5:
            a->mUnk_340 = 0x332;
            a->mUnk_344 = 60;
            a->mUnk_348 = 0;
            break;
        case 6:
            a->mUnk_340 = 0x597;
            a->mUnk_344 = 80;
            a->mUnk_348 = 0;
            break;
        case 7:
            a->mUnk_340 = 0x7fd;
            a->mUnk_344 = 100;
            a->mUnk_348 = 0;
            break;
        case 8:
            a->mUnk_340 = 0xffa;
            a->mUnk_344 = 200;
            a->mUnk_348 = 0;
            break;
        default:
            a->mUnk_340 = 0x7fd;
            a->mUnk_344 = 100;
            a->mUnk_348 = 0;
            break;
    }
}

void func_0206c66c(Unk020655e0B *a) {
    a->mUnk_340 = 0;
    a->mUnk_348 = 0x1000;
    switch (a->mUnk_33c) {
        case 4:
            a->mUnk_344 = 12;
            break;
        case 5:
            a->mUnk_344 = 32;
            break;
        case 6:
            a->mUnk_344 = 60;
            break;
        case 7:
            a->mUnk_344 = 100;
            break;
        case 8:
            a->mUnk_344 = 140;
            break;
        default:
            a->mUnk_344 = 61;
            break;
    }
}

void func_0206c650(Unk020655e0B *a) {
    a->mUnk_340 = a->mUnk_344 = a->mUnk_348 = 0;
}

void func_0206c598(Unk020655e0B *a) {
    s32 m;
    a->mUnk_340 = func_020b2bd4(a->mUnk_364->mUnk_20, 0x100) + 0x200;
    a->mUnk_344 = func_020b2bd4(a->mUnk_364->mUnk_20, 0xd6) + 0x8e;
    a->mUnk_348 = 0;
    switch (a->mUnk_33c) {
        case 4:
            m = 0x400;
            break;
        case 5:
            m = 0x800;
            break;
        case 6:
            m = 0x1000;
            break;
        case 7:
            m = 0x2000;
            break;
        case 8:
            m = 0x4000;
            break;
    }
    a->mUnk_340 = MUL_FIXED12_ROUNDED(a->mUnk_340, m);
}

void func_0206c58c(Unk020655e0B *a) {
    a->mUnk_340 = a->mUnk_33c;
}

void func_0206c508(Unk020655e0B *a) {
    switch (a->mUnk_337_4) {
        case 2:
        case 3:
            func_0206c6ec(a);
            break;
        case 5:
            func_0206c650(a);
            break;
        case 6:
            func_0206c598(a);
            break;
        case 8:
            func_0206c58c(a);
            break;
        case 7:
            func_0206c66c(a);
            break;
        default:
            a->mUnk_340 = 0;
            a->mUnk_344 = 0;
            a->mUnk_348 = 0;
            break;
    }
}

void func_0206c440(Unk020655e0B *a, s32 b) {
    if (a->mUnk_33c == 1) {
        if ((u32) (GetHeadingQuadrant(b) - 2) <= 1) {
            a->mUnk_2f6_0 = 1;
            func_020021e8(&a->mUnk_2a0, a->mUnk_30, a->mUnk_2f6_0);
            return;
        }
        a->mUnk_2f6_0 = 0;
        func_020021e8(&a->mUnk_2a0, a->mUnk_30, a->mUnk_2f6_0);
        return;
    }
    if (a->mUnk_33c == 2) {
        a->mUnk_2f6_0 = GetHeadingQuadrant(b);
        func_020021e8(&a->mUnk_2a0, a->mUnk_30, a->mUnk_2f6_0);
    }
}

void func_0206c2fc(Unk020655e0B *a, s32 b, s32 c) {
    s32 d = 0;
    if (a->mUnk_33c == 1) {
        switch (c) {
            case 0:
            case 1:
            case 2:
            case 3:
                break;
            case 4:
                if (b > 1) {
                    d = 1;
                }
                break;
            case 5:
                break;
        }
        a->mUnk_2f6_0 = (u8) d;
        func_020021e8(&a->mUnk_2a0, a->mUnk_30, a->mUnk_2f6_0);
    } else if (a->mUnk_33c == 2) {
        switch (c) {
            case 0:
                break;
            case 1:
                d = b >> 1;
                break;
            case 2:
                switch (b) {
                    case 0:
                    case 1:
                        d = 0;
                        break;
                    case 2:
                    case 3:
                        d = 1;
                        break;
                    case 4:
                        d = 2;
                        break;
                    case 5:
                        d = 3;
                        break;
                }
                break;
            case 3:
                d = b;
                break;
            case 4:
                d = b;
                break;
            case 5:
                if (b != 0) {
                    d = 3;
                }
                break;
        }
        a->mUnk_2f6_0 = (u8) d;
        func_020021e8(&a->mUnk_2a0, a->mUnk_30, a->mUnk_2f6_0);
    }
}

void func_0206c2f0(Unk0206e77c *a) {
    a->mUnk_50 = 0;
}

Unk020519ccH::Unk020519ccH(s32 a, s32 b, s32 c, Unk020519ccD *d)
    : mUnk_0000(d), mUnk_0008(0), mUnk_000c(0), mUnk_0010(0), mUnk_0014(0), mUnk_0018(a), mUnk_001a(b), mUnk_001c(0),
      mUnk_001e(mUnk_0018), mUnk_0024(c) {
    u32 i;
    u32 j;
    for (i = 0; i < mUnk_0018; i++) {
        new Unk020655e0B(this);
    }
    mUnk_0004 = (Unk0206e77c *) __cxa_vec_new(mUnk_001a, 0x60, 0, (void (*)(void *)) func_0206c2f0, 0);
    for (j = 0; j < mUnk_001a; j++) {
        u32 o = j * 96;
        ((Unk0206e77c *) ((u8 *) mUnk_0004 + o))->mEffectId = 0;
    }
    if (data_020f44bc != 0) {
        mUnk_0020 = &data_020f44bc->mUnk_04;
    } else {
        mUnk_0020 = new Unk02048accH();
    }
    data_020f46b8.mUnk_00 = 0;
}

Unk020519ccH::~Unk020519ccH() {
    Unk020655e0B *n;
    Unk020655e0B *next;
    if (data_020f44bc == 0) {
        ::operator delete(mUnk_0020);
    }
    func_02066e70(data_020f46b0);
    func_020b20b0(mUnk_0004);
    for (n = mUnk_000c; n != 0; n = next) {
        next = n->mUnk_360;
        if (n != 0) {
            n->mUnk_00_v->mUnk_04(n);
        }
    }
    for (n = mUnk_0008; n != 0; n = next) {
        next = n->mUnk_360;
        if (n != 0) {
            n->mUnk_00_v->mUnk_04(n);
        }
    }
}

void func_0206c054(Unk020519ccH *a) {
    Unk020655e0B *n;
    Unk020655e0B *v1;
    if (gEffectSequencePool != 0) {
        AdvanceEffectSequences(gEffectSequencePool, a);
    }
    if (data_020f46b0 != 0) {
        func_020671b0(data_020f46b0);
    }
    AdvanceEffectEmitters(a);
    for (n = a->mUnk_000c; n != 0; n = v1) {
        v1 = n->mUnk_360;
        AdvanceActiveEffect(n);
        if (n->mUnk_339_0 == 2) {
            n->mUnk_339_0 = 0;
            RemoveEffectFromList(n, &a->mUnk_000c);
            AddEffectToList(n, &a->mUnk_0008);
            a->mUnk_001e++;
        }
    }
    AdvanceEffectSoundQueue(gEffectSoundQueue);
    a->mUnk_001c = 0;
}

void func_0206c018(Unk020519ccH *a) {
    Unk020655e0B *n;
    Unk020655e0B *v1 = 0;
    for (n = a->mUnk_000c; n != 0; n = n->mUnk_360) {
        func_0206c7d0(n);
        v1 = n;
    }
    a->mUnk_0010 = v1;
}

void func_0206bfcc(Unk020519ccH *a, s32 b) {
    Unk020655e0B *n;
    for (n = a->mUnk_0010; n != 0; n = n->mUnk_35c) {
        func_0206c838(n, b);
    }
    if (data_020f46b0 != 0) {
        func_02067164(data_020f46b0);
    }
}

void func_0206bfb4(Unk020519ccH *a, s32 b) {
    func_02067118(data_020f46b0);
}

Unk020f46b8 data_020f46b8;
