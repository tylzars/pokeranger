#include "main/code_020921a4.h"
#include "main/code_02091280.h"
#include "main/code_020346f0.h"
#include "main/code_02007010.h"
#include "main/code_02006fc8.h"
#include "main/code_020071f8.h"
#include "main/code_02007484.h"
#include "main/code_02044b28.h"
#include "main/code_02045384.h"
#include "main/code_02045564.h"
#include "main/code_020b11c4.h"
#include "fixed_vector_math.h"
#include "main/code_01ff8000.h"
#include "main/code_020020d4.h"
#include "main/code_02064a28.h"
#include "main/code_020654c4.h"
#include "main/code_02065610.h"
#include "main/code_02048acc.h"
#include "main/code_02003260.h"
#include "main/code_020935ec.h"
#include "main/code_020651f8.h"
#include "main/code_02002398.h"
#include "main/code_0200568c.h"
#include "itcm/code_01ffe930.h"
#include "main/code_020951d8.h"
#include "main/code_020043d8.h"
#include "main/code_020043f4.h"
#include "main/code_02006fc0.h"
#include "main/code_02090a0c.h"
#include "main/code_02044bd4.h"
#include "main/code_0206fd84.h"

#pragma thumb off

static inline int func_02092a58_inline(s32 a) {
    if (a == 3 || a == 4 || a == 5 || a == 6 || a == 7 || a == 19 || a == 21 || a == 27 || a == 25 || a == 24 ||
        a == 30 || a == 28) {
        return 1;
    }
    return 0;
}

void func_02092c24(Yakumono *a) {
    Unk0206549cB *l;
    Unk0206549c *p;
    Yakumono *z;
    if ((a->mUnk_418 & 3) == 0) {
        return;
    }
    if (a->mUnk_4f1 == 0) {
        return;
    }
    l = &data_020f44bc->mUnk_6f2c->mUnk_798;
    if (l == 0) {
        return;
    }
    z = 0;
    for (p = l->mUnk_00; p != 0; p = func_020655d8(p)) {
        if ((p->mUnk_44 & 1) != 0) {
            if ((p->mUnk_45 & 8) != 0) {
                if (((func_02007818(&p->mUnk_2c) != 0) ? ((Yakumono *) p->mUnk_2c.mUnk_00) : (z)) != a) {
                    func_02064e58((CollCommon *) ((u8 *) a + 0x2b8));
                    if (func_01ffea60(p, &a->CollCommon::mUnk_08) != 0) {
                        func_02065610(p, (UnkStruct_02007bc4 *) a);
                        a->func_020024ac(p);
                    }
                }
            }
        }
    }
}

void Yakumono::func_020045d4() {
    if (mUnk_494 != 0 && mUnk_494->mUnk_14 != 0 && mUnk_50c == 1 &&
        ((UnkStruct_020346f0 *) this)->func_020043d8() == 0) {
        return;
    }
    if (mUnk_650[mUnk_3f8] == 0) {
        return;
    }
    Character::func_020045d4();
    if (mUnk_5c0 != 0 && (mUnk_418 & 0x400) != 0) {
        func_01ff8b04(mUnk_5c0);
    }
    if (mUnk_4f8 != 0) {
        AnimateSegmentChain((SegmentChainView *) mUnk_4f8, 0);
    }
    func_02093818(this);
    if (func_02092a58_inline(mUnk_500) != 0) {
        if (func_020020d4(&mUnk_2a0, mUnk_30) != 0) {
            mUnk_2a0.mUnk_0f |= 1;
        }
        if (func_02091910(this) == 0) {
            return;
        }
        if (mUnk_500 == 27) {
            func_02091574(this, 23);
        } else if (mUnk_500 == 24) {
            func_02091574(this, 26);
        } else if (mUnk_500 == 30) {
            func_02091574(this, 23);
        } else if (mUnk_500 == 28) {
            func_02091574(this, 29);
        } else {
            func_020918e4(this, 1);
        }
    } else {
        if ((u32) (mUnk_500 - 8) > 1) {
            return;
        }
        mUnk_2a0.mUnk_0f |= 1;
        func_020918e4(this, 1);
    }
}

enum Unk020925bcA { Unk020925bcA_0 };

static inline u16 func_020925bc_inline(s32 a, s32 b) {
    func_020b11e8((a & 31) * (b & 31), 31);
    Unk020925bcA g = (Unk020925bcA) (((a & 0x3e0) >> 5) * ((b & 0x3e0) >> 5));
    s32 j = func_020b11c4();
    func_020b11e8(g, 31);
    Unk020925bcA h = (Unk020925bcA) (((a & 0x7c00) >> 10) * ((b & 0x7c00) >> 10));
    s32 l = func_020b11c4();
    s32 k = FX_DivS32(h, 31);
    return (k << 10) | (j | l << 5);
}

static inline void func_020925bc_inline2(Billboard *a, u16 c) {
    a->mUnk_8c.mUnk_0e = c;
    a->mUnk_84 |= 0x100;
}

static inline void func_020925bc_inline3(Billboard *a, u16 c, u8 d) {
    a->mUnk_8c.mUnk_10 = c;
    a->mUnk_8c.mUnk_0c = d;
    a->mUnk_84 |= 0x100;
}

static inline u16 func_020925bc_inline4(s32 a, s32 b) {
    s32 r = a & 31;
    s32 g = (a & 0x3e0) >> 5;
    s32 h = (a & 0x7c00) >> 10;
    s32 r2 = b & 31;
    s32 g2 = (b & 0x3e0) >> 5;
    s32 h2 = (b & 0x7c00) >> 10;
    r += r2;
    if (r > 31) {
        r = 31;
    }
    g += g2;
    if (g > 31) {
        g = 31;
    }
    h += h2;
    if (h > 31) {
        h = 31;
    }
    return r | (g << 5) | (h << 10);
}

void Yakumono::func_0200455c() {
    s32 t;
    u32 i;
    if (((UnkStruct_020346f0 *) this)->func_020043d8() == 0) {
        func_0200702c((Billboard *) ((u8 *) this + 8), vfunc_08());
        return;
    }
    if ((mUnk_418 & 0xe000) == 0) {
        if (mUnk_498 != 0) {
            u16 c3;
            u16 c4;
            u8 c5;
            s16 v;
            s32 c1 = mUnk_40c;
            s32 c2 = mUnk_520.mUnk_68.mUnk_00;
            c3 = func_020925bc_inline4(c1, c2);
            Billboard::mUnk_8c.mUnk_0e = c3;
            mUnk_84 |= 0x100;
            if (mUnk_5c0 != 0) {
                func_020925bc_inline2(mUnk_5c0, c3);
            }
            s32 d1 = mUnk_40e;
            s32 d2 = mUnk_520.mUnk_54.mUnk_00;
            c4 = func_020925bc_inline(d1, d2);
            func_02006fc8((Billboard *) ((u8 *) this + 8), c4);
            if (mUnk_5c0 != 0) {
                func_02006fc8(mUnk_5c0, c4);
            }
            c3 = mUnk_410;
            c5 = mUnk_412;
            Billboard::mUnk_8c.mUnk_10 = c3;
            Billboard::mUnk_8c.mUnk_0c = c5;
            mUnk_84 |= 0x100;
            if (mUnk_5c0 != 0) {
                func_020925bc_inline3(mUnk_5c0, c3, c5);
            }
            mUnk_41f = (((mUnk_520.mUnk_7c << 8) / 30) * mUnk_498->mUnk_0c) >> 8;
            v = mUnk_520.mUnk_8c;
            if (v == 0) {
                mUnk_84 &= ~2;
            } else {
                mUnk_84 |= 2;
                mUnk_82 = v;
            }
            Vec3 w = *vfunc_08();
            w.x += mUnk_498->mUnk_08 << 9;
            w.z -= mUnk_498->mUnk_0a << 9;
            w.x += mUnk_5b8;
            w.z += mUnk_5bc;
            w.x += mUnk_520.mUnk_48 << 9;
            w.y += (mUnk_520.mUnk_4a - v) << 9;
            func_0200702c((Billboard *) ((u8 *) this + 8), &w);
            if (mUnk_5c0 != 0) {
                func_0200702c(mUnk_5c0, &w);
            }
            t = mUnk_41f;
            if (mUnk_4f8 != 0) {
                if (func_02094288(this, vfunc_08()) != 0) {
                    t = 0;
                }
            }
            if (t > 0) {
                func_020071f8((Billboard *) ((u8 *) this + 8), 0, 0, 3, 1, t, 0);
                if (mUnk_5c0 != 0) {
                    func_020071f8(mUnk_5c0, 0, 0, 3, 1, t, 0);
                }
                if (mUnk_498->mUnk_0d == 0) {
                    func_02007484((Billboard *) ((u8 *) this + 8), w.z, 3);
                    if (mUnk_5c0 != 0) {
                        func_02007484(mUnk_5c0, w.z, 3);
                    }
                } else if (mUnk_498->mUnk_0d == 1) {
                    func_02007484((Billboard *) ((u8 *) this + 8), w.z - 0x1f4000, 3);
                    if (mUnk_5c0 != 0) {
                        func_02007484(mUnk_5c0, w.z - 0x1f4000, 3);
                    }
                } else if (mUnk_498->mUnk_0d == 2) {
                    func_02007484((Billboard *) ((u8 *) this + 8), w.z + 0x1f4000, 3);
                    if (mUnk_5c0 != 0) {
                        func_02007484(mUnk_5c0, w.z + 0x1f4000, 3);
                    }
                }
            }
            if (mUnk_4f8 != 0) {
                for (i = 0; i < mUnk_4f8->mUnk_00->mUnk_00; i++) {
                    Vec3 *e = func_02044b28(mUnk_4f8, i);
                    if (e != 0) {
                        s32 f = func_02094288(this, e);
                        if (mUnk_4f8->mUnk_00 != 0 && i <= mUnk_4f8->mUnk_00->mUnk_00) {
                            Billboard *h = mUnk_4f8->mUnk_214[i].mUnk_00;
                            if (f != 0) {
                                h->mUnk_84 |= 1;
                            } else {
                                h->mUnk_84 &= ~1;
                            }
                        }
                    }
                }
                DrawSegmentChain(mUnk_4f8);
            }
        }
        func_020951d8(&mUnk_520, 0);
    } else {
        func_020951d8(&mUnk_520, 1);
    }
}
#pragma thumb on

#pragma thumb off

void func_0209248c(Billboard *a, s32 b, s32 c) {
    u16 r4;
    a->mUnk_48 = b;
    Vec3 v = *(Vec3 *) &a->mUnk_4c;
    Vec3 w = v;
    r4 = func_02006fc0((Unk02006fc8 *) a);
    func_02006fc8(a, 0x7fff);
    w.x += c;
    func_0200702c(a, &w);
    func_01ff838c(a);
    w.x = v.x;
    w.y = v.y;
    w.z = v.z;
    w.y += c;
    func_0200702c(a, &w);
    func_01ff838c(a);
    w.x = v.x;
    w.y = v.y;
    w.z = v.z;
    w.x -= c;
    func_0200702c(a, &w);
    func_01ff838c(a);
    w.x = v.x;
    w.y = v.y;
    w.z = v.z;
    w.y -= c;
    func_0200702c(a, &w);
    func_01ff838c(a);
    func_02006fc8(a, r4);
    a->mUnk_48 = 0;
    func_0200702c(a, &v);
}

void Yakumono::vfunc_0c() {
    s32 r6;
    s32 i;
    s32 f;
    func_020937bc(this);
    Character::vfunc_0c();
    if ((mUnk_418 & 0x3e0) == 0) {
        return;
    }
    r6 = func_0200446c(this);
    if (r6 == 0) {
        return;
    }
    if (mUnk_5c0 != 0) {
        func_0209248c(mUnk_5c0, r6, mUnk_408);
    }
    f = 0;
    if (mUnk_494 != 0) {
        if (mUnk_494->mUnk_36 == 1) {
            f = 1;
        }
    }
    if (f == 0) {
        return;
    }
    for (i = 0; i < 3; i++) {
        if (mUnk_5c4[i] != 0) {
            func_0209248c((Billboard *) mUnk_5c4[i], r6, mUnk_408);
        }
    }
}

void func_020922dc(Yakumono *a) {
    s32 r5;
    s32 r1;
    if (((UnkStruct_020346f0 *) a)->func_020043d8() != 0) {
        if ((a->mUnk_418 & 0xe000) == 0) {
            Vec3 v = *a->vfunc_08();
            v.y = 0;
            if (a->mUnk_498 != 0) {
                v.x += a->mUnk_498->mUnk_11 << 9;
                v.z -= a->mUnk_498->mUnk_12 << 9;
            }
            a->mUnk_49c.mUnk_04 = v;
            r5 = a->mUnk_520.mUnk_7c;
            r1 = (r5 - 1) * ((func_02090bfc(&a->mUnk_49c) - 1) * 10000) / 29 / 10000 + 1;
            if (r1 > 30) {
                r1 = 30;
            } else if (r1 < 1) {
                r1 = 1;
            }
            a->mUnk_49c.mAlpha = r1;
            func_01ffef2c(&a->mUnk_49c);
            func_020951d8(&a->mUnk_520, 0);
        } else {
            func_020951d8(&a->mUnk_520, 1);
        }
    }
}

Unk02092d04L *func_02092260(Yakumono *a, s32 b) {
    s32 i;
    Unk020f4734C *v1;
    s32 j;
    if (a->mUnk_490 != 0 && a->mUnk_494 != 0) {
        for (i = 0; i < 4; i++) {
            v1 = &(*(Unk020f4734B **) &a->mUnk_490)->mUnk_20[i];
            for (j = 0; j < 4; j++) {
                if (b == v1->mUnk_04[j].mUnk_00) {
                    return &a->mUnk_494->mUnk_38[i];
                }
            }
        }
    }
    return 0;
}

s32 Yakumono::func_02002324(s32 a, u32 b, s32 c) {
    s32 r = -1;
    s32 i;
    if (mUnk_50c != 1) {
        return -1;
    }
    if (a == 0) {
        return -1;
    }
    Unk020f4734B *p = mUnk_490;
    if (p != 0 && mUnk_494 != 0) {
        for (i = 0; i < 4; i++) {
            Unk020f4734C *q = &p->mUnk_20[i];
            s32 j;
            for (j = 0; j < 4; j++) {
                if (a == q->mUnk_04[j].mUnk_00) {
                    if (b >= q->mUnk_04[j].mUnk_01) {
                        if (q->mUnk_00 != 0 || c == 1) {
                            return 1;
                        }
                    }
                    r = 0;
                }
            }
        }
    }
    return r;
}
#pragma thumb on
