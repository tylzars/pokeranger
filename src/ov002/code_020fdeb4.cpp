#include "ov002/code_020fdeb4.h"
#include "main/code_02003260.h"
#include "main/code_02007610.h"
#include "main/code_0201950c.h"
#include "main/code_02019288.h"
#include "main/code_0201a564.h"
#include "main/code_0201a654.h"
#include "main/code_0201c21c.h"
#include "main/code_0201dba4.h"
#include "main/code_0202d20c.h"
#include "main/code_02017b34.h"
#include "main/code_02047210.h"
#include "main/code_0204f568.h"
#include "main/code_0204fef8.h"
#include "main/code_02065b34.h"
#include "main/code_02065d68.h"
#include "main/code_0205f2c4.h"
#include "main/code_0205f778.h"
#include "main/code_0206a318.h"
#include "main/code_0206a390.h"
#include "main/code_02070808.h"
#include "main/code_020701e4.h"
#include "main/code_020707e8.h"
#include "main/code_0209b2f0.h"
#include "main/code_020a5d28.h"
#include "main/code_020b132c.h"
#include "main/code_020b2bb8.h"
#include "main/code_020d59ac.h"
#include "main/code_020147d4.h"
#include "main/code_02007818.h"
#include "ov002/code_0210a5c8.h"
#include "ov002/code_0210b2c0.h"
#include "ov002/code_020fd920.h"
#include "main/code_0201b854.h"
#include "main/code_02059db8.h"
#include "main/code_02012ef4.h"
#include "main/code_02047acc.h"
#include "main/code_0201c424.h"
#include "main/code_0207018c.h"
#include "main/code_0209af3c.h"
#include "main/code_02002970.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_02019218.h"
#include "main/code_02003e88.h"
#include "main/code_02002708.h"

enum Unk020fdeb4A { Unk020fdeb4A_0 };

static inline Unk0205f2c4J func_ov002_020fdeb4_inline(Vec3 *q, MapSnatch *o) {
    Unk0205f2c4J w;
    Unk020fdeb4A y = (Unk020fdeb4A) (((q->z - o->mUnk_1a10.z - o->mUnk_19ec.z) >> 9) -
                                     ((q->y - o->mUnk_1a10.y - o->mUnk_19ec.y) >> 9));
    w.mUnk_00 = ((q->x - o->mUnk_1a10.x - o->mUnk_19ec.x) >> 9) + 128;
    w.mUnk_04 = (s32) y + 96;
    return w;
}

s32 Unk020fb90c::func_ov002_020fdeb4() {
    s32 r4 = func_020077b8(&mUnk_5f8B);
    func_02007794(&mUnk_5f8B);
    if (r4 == 17) {
        if (mUnk_08 == 0) {
            func_0204ff28(mUnk_1cC, 0x7c1f, 30);
        } else if (mUnk_08 == 60) {
            func_ov002_020fe244(mUnk_1cC);
        } else if (mUnk_08 == 90) {
            func_0204fa44(mUnk_1cC, 1, 0);
        } else if (mUnk_08 > 120) {
            return 0;
        }
        mUnk_08++;
    } else if (r4 == 18) {
        if (mUnk_08 == 0) {
            func_02065e30(data_020f458c, 8, 32, 2, 2, 120, 127);
        } else if (mUnk_08 == 60) {
            func_ov002_020fe204(mUnk_1cC);
        } else if (mUnk_08 == 120) {
            func_02065bc8(data_020f458c, 255);
        } else if (mUnk_08 > 120) {
            return 0;
        }
        mUnk_08++;
    } else if (r4 == 48) {
        return 0;
    } else if (r4 == 29) {
        return 0;
    } else if (r4 == 23) {
        Unk020519ccC *p = &mUnk_1cC->mUnk_0374;
        if (mUnk_08 == 0) {
            Vec3 *q = func_020077c8(&mUnk_5f8B);
            MapSnatch *o = mUnk_1cC;
            Unk0205f2c4J v = func_ov002_020fdeb4_inline(q, o);
            func_0205f4e0(p, &v);
            mUnk_08++;
        } else if (mUnk_08 == 1 && func_0205ff18(&p->mUnk_03c4)) {
            func_020a5d28(data_020f4fb8, 0x202e);
            func_0204fb34(mUnk_1cC, 0, 0, 0xffff);
            s32 r1 = mUnk_1cC->mUnk_04;
            if (r1 == 36) {
                func_0201c324(data_020f18b8, 0x100006, 0);
            } else if (r1 == 51) {
                func_0201c324(data_020f18b8, 0x100007, 0);
            } else if (r1 == 161) {
                func_0201c324(data_020f18b8, 0x100009, 0);
            } else if (r1 == 0x108) {
                func_0201c324(data_020f18b8, 0x100069, 0);
            }
            mUnk_08 = 2;
        } else if (mUnk_08 == 2) {
            if (p->mUnk_03c4.mUnk_1c == 0) {
                return 0;
            }
        }
    } else if (r4 == 30) {
        if (mUnk_08 == 60) {
            Vec3 t = *func_02017b34(&data_020f18ac->mUnk_60dc[mUnk_0c])->vfunc_130();
            Unk0206a318C w;
            func_0206f048(&w, func_0206a390(&mUnk_1cC->mUnk_19b0, 0x10c, 0, &t, 0, 0, 0xffff, 0, 0, 6));
        } else if (mUnk_08 == 90) {
            Unk020f18ac *d = data_020f18ac;
            Unk020194b0 *p = &d->mUnk_56ec[d->mUnk_56e6[mUnk_0c]];
            u16 s = p->mUnk_9ec;
            func_02019920(p, s);
            func_02070884(mUnk_00->mUnk_bfa8, s);
        } else if (mUnk_08 > 120) {
            return 0;
        }
        mUnk_08++;
    } else if (r4 == 7) {
        if (mUnk_08 == 0) {
            if (func_02007738(&mUnk_5f8B)) {
                mUnk_08 = 1;
            }
        } else {
            Unk020f18ac *d = data_020f18ac;
            func_02019920(&d->mUnk_56ec[d->mUnk_56e6[mUnk_0c]], data_020f4724->mUnk_204);
            return 0;
        }
    } else if (r4 == 49) {
        s32 r1 = func_020077a8(&mUnk_5f8B);
        if (r1 == 0) {
            r1 = 1;
        }
        if (mUnk_1cC->mUnk_1ae0 != 0) {
            mUnk_1cC->mUnk_1ae0->func_v27(r1);
        }
        return 0;
    }
    return 1;
}

void func_ov002_020fe204(MapSnatch *a) {
    UnkStruct_020346f0 *p = a->vfunc_10()->mUnk_00;
    while (p != 0) {
        if (p->vfunc_99() == 255) {
            p->vfunc_76();
        }
        p = p->mUnk_490;
    }
}

void func_ov002_020fe244(MapSnatch *a) {
    UnkStruct_020346f0 *p = a->vfunc_10()->mUnk_00;
    while (p != 0) {
        if (p->vfunc_99() == 255) {
            p->vfunc_76();
        }
        p = p->mUnk_490;
    }
}

static inline void func_ov002_020fe284_inline(Vec3 *d, Vec3 s) {
    d->x = s.x;
    d->y = s.y;
    d->z = s.z;
}

// non-matching: frame, pool, regs, order: the parameter copy at +0x6 in r6 vs r7; the first call result at +0x2c in r7
// vs r6; ldr r6 and ldr r3 at +0x64 and +0x66 before the stores vs ldr r0 before each store at +0x7c and +0x7e; 15
// words differ (first +0x4)
s32 Unk020fb90c::func_ov002_020fe284(s32 a, MapSnatch *b) {
    if (mUnk_a4B != 0) {
        UnkStruct_02007bc4 *r6 = func_02017b74(&data_020f18ac->mUnk_60dc[mUnk_0c], 0);
        if (r6 == 0) {
            r6 = func_02017b34(&data_020f18ac->mUnk_60dc[mUnk_0c]);
        }
        Vec3 s96;
        s96 = func_02050244(b, a);
        Vec3 s0;
        s0.x = s96.x;
        s0.y = s96.y;
        s0.z = s96.z;
        Vec3 s108;
        s108 = func_ov002_020fe478(&s0);
        Unk02017a30 *p = &data_020f18ac->mUnk_60dc[mUnk_0c];
        p->mUnk_10.x = s108.x;
        p->mUnk_10.y = s108.y;
        p->mUnk_10.z = s108.z;
        Vec3 s12 = s0;
        s12.x -= 0x14000;
        s12.y += 0x10000;
        Vec3 s24;
        func_ov002_020fe284_inline(&s24, b->mUnk_19ec);
        Vec3 s36;
        func_ov002_020fe284_inline(&s36, b->mUnk_19f8);
        func_020b1434(&s36, &s24);
        if (s12.x <= s24.x) {
            s12.x = s24.x + 0x200;
        }
        if (s12.z <= s24.z) {
            s12.z = s24.z + 0x200;
        }
        if (s12.x >= s36.x) {
            s12.x = s36.x - 0x200;
        }
        if (s12.z >= s36.z) {
            s12.z = s36.z - 0x200;
        }
        Unk02040018S s48;
        s48.mUnk_00 = (s32) mUnk_a4B;
        s48.mUnk_04 = 0;
        s48.mUnk_08 = 0;
        s48.mUnk_0c.x = s12.x;
        s48.mUnk_0c.y = s12.y;
        s48.mUnk_0c.z = s12.z;
        s48.mUnk_18 = 0x3244;
        s48.mUnk_24 = 0;
        s48.mUnk_26 = ~0;
        s48.mUnk_28 = 1;
        s48.mUnk_2c = 0;
        s48.mUnk_2a = 0;
        Unk02003260A *o = func_020038b0(data_020f1884);
        if (o != 0) {
            o = func_0202d20c(o, &s48, (Unk02040018E *) mUnk_1cC);
        }
        o->mUnk_418 |= 0x80000;
        o->mUnk_418 |= 0x200000;
        o->mUnk_418 |= 2;
        o->vfunc_fc(r6, &s0);
        r6->vfunc_160();
        r6->vfunc_128(&s12);
        func_02015b70(&data_020f18ac->mUnk_60dc[mUnk_0c], 0);
        mUnk_ab = 1;
        return 1;
    }
    return 0;
}

Vec3 func_ov002_020fe478(Vec3 *a) {
    Vec3 v;
    v.x = a->x & 0xfffffe00;
    v.y = a->y & 0xfffffe00;
    v.z = a->z & 0xfffffe00;
    return v;
}

s32 Unk020fb90c::func_ov002_020fe4a4(s32 a) {
    if (a != 0) {
        mUnk_0d &= ~16;
    } else {
        mUnk_0d |= 16;
    }
    return mUnk_0d == 0;
}

s32 Unk020fb90c::func_ov002_020fe4c8(s32 a) {
    if (a != 0) {
        mUnk_0d &= ~8;
    } else {
        mUnk_0d |= 8;
    }
    return mUnk_0d == 0;
}

s32 Unk020fb90c::func_ov002_020fe4ec(s32 a) {
    if (a != 0) {
        mUnk_0d &= ~4;
    } else {
        mUnk_0d |= 4;
    }
    return mUnk_0d == 0;
}

s32 Unk020fb90c::func_ov002_020fe510(s32 a) {
    if (a != 0) {
        mUnk_0d &= ~2;
    } else {
        mUnk_0d |= 2;
    }
    return mUnk_0d == 0;
}

s32 Unk020fb90c::func_ov002_020fe534(s32 a) {
    if (a != 0) {
        mUnk_0d &= ~32;
    } else {
        mUnk_0d |= 32;
    }
    return mUnk_0d == 0;
}

s32 Unk020fb90c::func_ov002_020fe558(s32 a) {
    if (a != 0) {
        mUnk_0d &= ~1;
    } else {
        mUnk_0d |= 1;
    }
    return mUnk_0d == 0;
}

void Unk020fb90c::func_ov002_020fe57c() {}

void Unk020fb90c::func_ov002_020fe580(s32 a) {
    if (a != 0) {
        mUnk_618 = 1;
        mUnk_61e = 0;
    }
    func_ov002_020fe57c();
}

s32 Unk020fb90c::func_ov002_020fe5a0() {
    if (mUnk_619 == 0 && mUnk_62a == 0) {
        return 1;
    }
    return 0;
}

void Unk020fb90c::func_ov002_020fe5c0(s32 a) {
    mUnk_619 = 1;
    mUnk_628 = a;
}

s32 Unk020fb90c::func_ov002_020fe5d4() {
    mUnk_14 = 1;
    return 1;
}

s32 Unk020fb90c::func_ov002_020fe5dc() {
    if (mUnk_12 != 0) {
        func_0204ff28(mUnk_1cC, 0x7fff, 10);
        MapSnatch *p = mUnk_1cC;
        p->mUnk_1a1c = 1;
        p->mUnk_1a20 = 10;
    }
    return 1;
}

void Unk020fb90c::func_ov002_020fe610(u8 a) {
    mUnk_13 = a;
}

s32 Unk020fb90c::func_ov002_020fe614(s32 a) {
    if (a != 0) {
        if (func_ov002_020fb82c() != 0) {
            return 0;
        }
        if (mUnk_13 != 0) {
            return 0;
        }
        if (mUnk_00->mUnk_b9a6 != 0) {
            return 0;
        }
        if (mUnk_04 == 1) {
            mUnk_12 = 1;
            return 1;
        }
        return 0;
    }
    mUnk_12 = 0;
    return 1;
}

s32 Unk020fb90c::func_ov002_020fe65c(s32 a) {
    mUnk_4f0 = a;
    return 1;
}

s32 Unk020fb90c::func_ov002_020fe668(s32 a, UnkStruct_020346f0 *b, UnkStruct_020346f0 *c, UnkStruct_020346f0 *d) {
    mUnk_4e0 = a;
    mUnk_4e4 = b != 0 ? b->vfunc_12() : 0;
    mUnk_4e8 = c != 0 ? c->vfunc_12() : 0;
    mUnk_4ec = d != 0 ? d->vfunc_12() : 0;
    return 1;
}

s32 Unk020fb90c::func_ov002_020fe6c8(UnkStruct_020346f0 *a, UnkStruct_020346f0 *b) {
    mUnk_c4[mUnk_c0].mUnk_00 = a->vfunc_12();
    mUnk_c4[mUnk_c0].mUnk_04 = b->vfunc_12();
    mUnk_c0++;
    return 1;
}

s32 Unk020fb90c::func_ov002_020fe710(s32 a, Unk02003260A *b) {
    if (mUnk_ac == 0) {
        mUnk_ac = a;
        func_02007830(&mUnk_b0B, b);
        return 1;
    }
    return 0;
}

s32 Unk020fb90c::func_ov002_020fe738() {
    MapSnatch *p = mUnk_1cC;
    if (p != 0) {
        if (p->mUnk_1a2b != 0 && mUnk_608 != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 Unk020fb90c::func_ov002_020fe764() {
    func_02070788(mUnk_00->mUnk_bfa8);
    mUnk_60d = 1;
    mUnk_aa = 0;
    mUnk_608 = 0;
    Unk020f18ac *d = data_020f18ac;
    Unk020194b0 *p = &d->mUnk_56ec[d->mUnk_56e6[mUnk_0c]];
    func_02019920(p, p->mUnk_9ec);
    return 1;
}

s32 Unk020fb90c::func_ov002_020fe7c8(s32 a) {
    if (mUnk_68 == 0) {
        mUnk_aa = 1;
        mUnk_608 = a;
        return 1;
    }
    return 0;
}

s32 Unk020fb90c::func_ov002_020fe7e8(s32 a, u8 b) {
    if (mUnk_68 == 0) {
        mUnk_9cB = a;
        mUnk_a0 = b;
        mUnk_a8 = 0;
        mUnk_a9 = 0;
        mUnk_a2 = 0;
        mUnk_7c = 0;
        return 1;
    }
    return 0;
}

s32 Unk020fb90c::func_ov002_020fe81c(s32 a, const u8 *b, s32 c) {
    if (mUnk_68 == 0) {
        mUnk_68 = a;
        func_020d59ac(mUnk_6c, b);
        mUnk_7d = 0;
        mUnk_7e = 0;
        mUnk_84 = 0;
        mUnk_80 = 0;
        mUnk_86 = c;
        func_02007830(&mUnk_88B, 0);
        mUnk_90 = 0;
        mUnk_94 = 0;
        mUnk_98 = 0;
        mUnk_7c = 1;
        return 1;
    }
    return 0;
}

s32 Unk020fb90c::func_ov002_020fe880(s32 a, u8 b, u8 c) {
    if (mUnk_68 == 0) {
        mUnk_9cB = a;
        mUnk_a0 = b;
        mUnk_a8 = c;
        mUnk_a9 = 1;
        mUnk_a2 = 0;
        mUnk_7c = 0;
        return 1;
    }
    return 0;
}

s32 Unk020fb90c::func_ov002_020fe8b8(s32 a, UnkStruct_020346f0 *b, u8 c, u8 d) {
    if (mUnk_68 == 0) {
        if (a == 0) {
            if (b->vfunc_5() == 16) {
                a = 87;
            } else if (b->vfunc_5() == 171) {
                a = 100;
            } else if (b->vfunc_5() == 204) {
                a = 177;
            }
        }
        u8 e;
        u32 f;
        enum Unk020fe8b8D { Unk020fe8b8D_0 };
        Unk020fe8b8D g = (Unk020fe8b8D) mUnk_1cC->mUnk_04;
        if (func_0201ae9c(data_020f18b4, g, 0, &f, &e)) {
            if (f != 0) {
                if (e != 0) {
                    data_020f18c8->vfunc_111(mUnk_0c, f, 0);
                    func_0209b34c((Unk0209b1a4 *) data_020f475c);
                } else {
                    data_020f18c8->vfunc_112(mUnk_0c, f, 0, 0);
                }
            }
            if (e == 0) {
                return 0;
            }
        }
        if (d != 0) {
            func_0204fa44(mUnk_1cC, 1, 0);
            func_ov002_020fc014(this, 1, 0, (Unk02003260A *) b, 0, 0);
        }
        mUnk_68 = a;
        func_020d59ac(mUnk_6c, data_ov002_0210ca94);
        mUnk_7d = 0;
        mUnk_7e = 0;
        mUnk_84 = 0;
        mUnk_80 = 0;
        mUnk_86 = 0;
        func_02007830(&mUnk_88B, (Unk02003260A *) b);
        mUnk_7f = c;
        mUnk_7c = c;
    }
    return 1;
}

s32 Unk020fb90c::func_ov002_020fe9e4(s32 a, const u8 *b, s32 c) {
    if (mUnk_68 == 0) {
        u8 e;
        u32 f;
        enum Unk020fe9e4B { Unk020fe9e4B_0 };
        Unk020fe9e4B g = (Unk020fe9e4B) mUnk_1cC->mUnk_04;
        if (func_0201ae9c(data_020f18b4, g, 0, &f, &e)) {
            if (f != 0) {
                if (e != 0) {
                    data_020f18c8->vfunc_111(mUnk_0c, f, 0);
                    func_0209b34c((Unk0209b1a4 *) data_020f475c);
                } else {
                    data_020f18c8->vfunc_112(mUnk_0c, f, 0, 0);
                }
            }
            if (e == 0) {
                return 0;
            }
        }
        mUnk_68 = a;
        func_020d59ac(mUnk_6c, b);
        mUnk_7d = 0;
        mUnk_7e = 0;
        mUnk_84 = c;
        mUnk_80 = 0;
        mUnk_86 = 0;
        func_02007830(&mUnk_88B, 0);
        mUnk_90 = 0;
        mUnk_94 = 0;
        mUnk_98 = 0;
        mUnk_7c = 1;
    }
    return 1;
}

static inline Map *func_ov002_020feac0_inline(s32 a) {
    s32 i;
    for (i = 0; i < 4; i++) {
        Map *t = (Map *) data_020f44bc->mUnk_6f1c[i];
        if (t != 0 && a == t->mUnk_04) {
            return t;
        }
    }
    return 0;
}

// non-matching: size, frame: 0x12c vs 0x130; the call result at +0x96 in r6 vs str r0, [sp, #16]; the
// fields at +0x98 to +0xa6: r7 and stores to [sp, #8], [sp, #12], [sp, #16] vs stores to [sp, #12] and [sp, #8] with r7
// and r6; 48 words differ (first +0x8c)
s32 Unk020fb90c::func_ov002_020feac0(s32 a, s32 b) {
    if (mUnk_68 == 0) {
        u8 e;
        u32 f;
        if (func_0201ae9c(data_020f18b4, a, b, &f, &e)) {
            if (f != 0) {
                if (e != 0) {
                    data_020f18c8->vfunc_111(mUnk_0c, f, 0);
                    func_0209b34c((Unk0209b1a4 *) data_020f475c);
                } else {
                    data_020f18c8->vfunc_112(mUnk_0c, f, 0, 0);
                }
            }
            if (e == 0) {
                return 0;
            }
        }
        Map *r4 = func_ov002_020feac0_inline(a);
        if (r4 != 0) {
            Unk020519ccM *m = r4->func_020568dc(b);
            s32 r12 = m->mUnk_0d;
            s32 r8 = m->mUnk_10;
            u8 r7 = m->mUnk_0b;
            u8 r6 = m->mUnk_08;
            const Vec3 &v = func_0205032c((Unk02040018E *) r4, b);
            mUnk_68 = m->mUnk_00;
            func_020d59ac(mUnk_6c, (const u8 *) m->mUnk_04);
            mUnk_7d = r6;
            mUnk_7e = r12;
            mUnk_84 = r7;
            mUnk_80 = r8;
            mUnk_86 = 0;
            func_02007830(&mUnk_88B, 0);
            mUnk_90 = v.x;
            mUnk_94 = v.y;
            mUnk_98 = v.z;
            mUnk_7c = 1;
        }
    }
    return 1;
}

s32 Unk020fb90c::func_ov002_020febf0(u32 a) {
    UnkStruct_02007bc4 *r4 = func_02017b74(&data_020f18ac->mUnk_60dc[mUnk_0c], a);
    if (r4 != 0 && r4->vfunc_08() == 4) {
        s32 r;
        s32 t = r4->vfunc_44();
        if (t == 23) {
            r = 1;
        } else if (t == 24) {
            r = 0;
        } else if (t == 29) {
            r = 1;
        } else if (t == 30) {
            r = 1;
        } else if (t == 48) {
            r = 1;
        } else if (t == 49) {
            r = 1;
        } else if (t == 7) {
            r = 1;
        } else if (t > 16 && t < 21) {
            r = 1;
        } else {
            r = 0;
        }
        if (r != 0 && mUnk_04 == 1 && func_ov002_020fd938(this) == 0) {
            func_02007830(&mUnk_5f8B, r4);
            return 1;
        }
    }
    return 0;
}

s32 Unk020fb90c::func_ov002_020feca0(u32 a, s32 b) {
    if (b != 0) {
        UnkStruct_02007bc4 *r6 = func_02017b74(&data_020f18ac->mUnk_60dc[mUnk_0c], a);
        if (r6 != 0 && r6->vfunc_08() == 4) {
            s32 t = r6->vfunc_44();
            if (t > 32 && t < 36 && mUnk_04 == 1 && func_ov002_020fd938(this) == 0 &&
                func_02017b34(&data_020f18ac->mUnk_60dc[mUnk_0c])->mUnk_750 == 0) {
                mUnk_5f2 = 1;
                mUnk_5f4 = a;
                return 1;
            }
        }
    }
    return 0;
}

// non-matching: size, frame: 0x338 vs 0x35c; sub sp #212 vs #196; the member address at +0x1f4 loaded at each use vs
// held in r7 from the start; the loop start zero in r4 vs r6; the loop pointer in r7 vs stored to sp+20; 172 words
// differ
Unk02003260C *Unk020fb90c::func_ov002_020fed34() {

    func_02015834(&data_020f18ac->mUnk_60dc[mUnk_0c]);
    Unk0204efa8A s = func_020479ac(mUnk_0c, mUnk_1cC, &mUnk_1f4);
    s.mUnk_20 = func_ov002_020fe738();
    s.mUnk_1c = mUnk_1f0;
    s.mUnk_18 = mUnk_208;
    if (mUnk_1ee != 0) {
        s.mUnk_00 = mUnk_1ee;
    }
    if (mUnk_212 != 0) {
        s.mUnk_25 = 0;
    }
    if (mUnk_214 != 0) {
        s.mUnk_29 = 0;
    }
    if (mUnk_215 != 0) {
        s.mUnk_2a = 0;
    }
    func_0201a564(data_020f18b0, 0x11200001, mUnk_1f2);
    s32 i;
    s32 z = 0;
    s.mUnk_30 = 0;
    if (mUnk_213 == 0) {
        Unk02017a30 *p = &data_020f18ac->mUnk_60dc[mUnk_0c];
        s32 n = p->mUnk_20;
        for (i = 0; i < n; i++) {
            UnkStruct_02007bc4 *o = func_02017b74(p, i);
            if (o != 0 && o->vfunc_08() == 4) {
                if (func_02017a5c(&data_020f18ac->mUnk_60dc[mUnk_0c], i) != 0) {
                    s.mUnk_134[s.mUnk_30].mUnk_00 = o->vfunc_14(0);
                    s.mUnk_134[s.mUnk_30].mUnk_04 = 1;
                    s.mUnk_134[s.mUnk_30].mUnk_06 = 0;
                    s.mUnk_30++;
                } else if (o->vfunc_84() != 0 && o->vfunc_84() != 17 && o->vfunc_84() != 18 &&
                           func_ov002_0210a7d4(o) != 0) {
                    s.mUnk_134[s.mUnk_30].mUnk_00 = o->vfunc_14(0);
                    s.mUnk_134[s.mUnk_30].mUnk_04 = z;
                    s.mUnk_134[s.mUnk_30].mUnk_06 = 0;
                    s.mUnk_30++;
                }
            }
        }
    }
    if (mUnk_1f2 == 0) {
        s.mUnk_2e = 1;
        Unk020fdeb4F f;
        f.mUnk_00 = data_020f18ac->mUnk_7470;
        f.mUnk_04 = 0;
        f.mUnk_08 = 0;
        f.mUnk_0c = 0;
        f.mUnk_10 = 0;
        f.mUnk_14 = 0x3244;
        f.mUnk_18 = 0;
        f.mUnk_1c = 0;
    } else {
        s32 c = 0;
        s.mUnk_2e = mUnk_1f2;
        i = c;
        s32 g = c;
        Unk02003260A *q = 0;
        Vec3 w;
        while (i < s.mUnk_2e) {
            Unk020fb90cH *e = &mUnk_21c[i];
            UnkStruct_020346f0 *r6;
            if (func_02007818(&e->mUnk_0c) != 0) {
                r6 = (UnkStruct_020346f0 *) e->mUnk_0c.mUnk_00;
            } else {
                r6 = (UnkStruct_020346f0 *) q;
            }
            w.x = g;
            w.y = g;
            w.z = g;
            if (r6 != 0) {
                s.mUnk_34[i].mUnk_00 = r6->vfunc_5();
                s.mUnk_34[i].mUnk_04 = r6->mUnk_4a8;
                r6->vfunc_56();
                Vec3 t = *r6->vfunc_76();
                Vec3 u;
                u.x = t.x;
                u.y = t.y;
                u.z = t.z;
                func_020b144c(&w, &u);
                Vec3 v;
                v.x = mUnk_1f4.x;
                v.y = mUnk_1f4.y;
                v.z = mUnk_1f4.z;
                func_020b141c(&w, &v);
            } else {
                s.mUnk_34[i].mUnk_00 = e->mUnk_00;
                s.mUnk_34[i].mUnk_04 = g;
                if (c == 0) {
                    w.x = g;
                    w.y = g;
                    w.z = g;
                } else {
                    w.x = func_020b2bb8(&data_020f44bc->mUnk_04, 96) << 9;
                    w.y = g;
                    w.z = func_020b2bb8(&data_020f44bc->mUnk_04, 64) << 9;
                }
                c++;
            }
            s.mUnk_34[i].mUnk_08 = w.x;
            s.mUnk_34[i].mUnk_0c = w.y;
            s.mUnk_34[i].mUnk_10 = w.z;
            s.mUnk_34[i].mUnk_14 = e->mUnk_04;
            s.mUnk_34[i].mUnk_18 = g;
            s.mUnk_34[i].mUnk_1c = e->mUnk_08;
            i++;
        }
    }
    return func_0204774c(data_020f44bc, &s);
}
