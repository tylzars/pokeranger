#include "main/code_0200db4c.h"

#pragma thumb off

s32 func_0200db4c(Unk02003260A *a, s32 b) {
    return a->vfunc_14(b) == 0;
}

void func_0200db74(UnkStruct_02007bc4 *a) {
    if (a->mUnk_5fa != 0) {
        a->mUnk_5fa = a->mUnk_5fa - 1;
        if (a->mUnk_5fa == 0) {
            func_0200dc0c(a);
        } else if (*(u16 *) a->mUnk_6e4 != 0) {
            *(u16 *) a->mUnk_6e4 = *(u16 *) a->mUnk_6e4 - 1;
        } else {
            func_02010b58(a);
        }
    }
    if (a->mUnk_5fc != 0) {
        a->mUnk_5fc = a->mUnk_5fc - 1;
        if (a->mUnk_5fc == 0) {
            func_0200dbf4(a);
        }
    }
}

void func_0200dbf4(UnkStruct_02007bc4 *a) {
    a->mUnk_5fc = 0;
    func_02005008(a, 0);
}

void func_0200dc0c(UnkStruct_02007bc4 *a) {
    a->mUnk_5fa = 0;
    func_02004f14(a, 0);
}

s32 func_0200dc24(Unk02003260A *a) {
    if (a->mUnk_5f0 == 9) {
        return 0;
    }
    if (a->mUnk_5f0 == 10) {
        return 0;
    }
    return func_02005668(a);
}

s32 func_0200dc54(UnkStruct_02007bc4 *a, s32 b) {
    s32 r = func_02056750(&a->mUnk_2f8);
    switch (a->mUnk_750) {
        case 1:
        case 2:
            if (r != 0x40) {
                r = 0x51;
            }
    }
    return r;
}

void func_0200dc84(UnkStruct_02007bc4 *a) {
    a->mUnk_650.z = 0;
    a->mUnk_650.y = a->mUnk_650.z;
    a->mUnk_650.x = a->mUnk_650.y;
}

s32 func_0200dca0(UnkStruct_02007bc4 *a) {
    s32 r = a->mUnk_5f0;
    if (r == 0x34 || r == 0x35 || r == 0x2c || r == 0x2a || r == 0x37 || r == 0x39 || r == 0x3b || r == 0x3d ||
        (u32) (r - 13) <= 3) {
        return 1;
    }
    return 0;
}

s32 func_0200dd00(UnkStruct_02007bc4 *a) {
    Unk02040018F u = func_020567c4(&a->mUnk_2f8, a->vfunc_130());
    if (u.mUnk_00 < 8 || u.mUnk_04 < 8 || u.mUnk_00 > 248 || u.mUnk_04 > 184) {
        return 1;
    }
    return a->mUnk_612;
}

void func_0200dd6c(UnkStruct_02007bc4 *a) {}

// non-matching: frame: the Vec3 result buffer of the func_02053dd0 call sits at +24 and the Vec3 stored from the
// mUnk_7f0 words at +12; the two are swapped; 8 words differ
s32 func_0200dd70(UnkStruct_02007bc4 *a, s32 *b) {
    if (a->mUnk_7fc != 0) {
        Vec3 q;
        q = func_02053dd0((u8 *) data_020f18c8->vfunc_94(a->mUnk_558), (Unk02003260C *) a->mUnk_2f8);
        Vec3 w;
        w.x = a->mUnk_7f0;
        w.y = a->mUnk_7f4;
        w.z = a->mUnk_7f8;
        func_020b141c(&q, &w);
        if (func_020b126c(&q) > 0) {
            q.y = 0;
            func_020b132c(&q);
            *b = func_020c1b28(-q.x, -q.z);
            return 1;
        }
    }
    return 0;
}

void func_0200de44(Unk0206a318C *a, UnkStruct_02007bc4 *b, s32 c, s32 d) {
    Unk02040018E *e = b->mUnk_2f8;
    Vec3 v;
    func_020b1468(&v, 0, c << 9, 1);
    func_0206f048(
        a, func_0206a390((u8 *) e + 0x19b0, func_0204fc68(e, d), (UnkStruct_020346f0 *) b, 0, 0, &v, 0xffff, 0, 0, 6));
}

void func_0200ded4(Unk02040018E *a, Vec3 *b) {}

static inline Vec3 func_0200ded8_inline(s32 c) {
    s32 d;
    if (c >= 0) {
        d = data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        d = -data_020df688[(((-c << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    Vec3 e;
    e.x = -d;
    e.y = 0;
    if (c < 0) {
        c = -c;
    }
    e.z = -data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
    return e;
}

// non-matching: size, frame: 8 bytes smaller; the Vec3 returned by the inline math is copied by ldm/stm to +72 and then
// by three ldr/str to +60; only one ldm/stm copy exists
void func_0200ded8(Unk02040018E *a, Vec3 *b, s32 c) {
    Unk0200db4cA t = func_0204fcc8(a, func_02057c68(b));
    Unk0200db4cA u = t;
    if (u.mUnk_00 != 0 || u.mUnk_02 != 0) {
        Vec3 p = *b;
        Vec3 v = func_0200ded8_inline(c);
        Vec3 q = v;
        Unk0206a318C r;
        Unk0206a318C s;
        func_020b13b4(&q, -256);
        if (u.mUnk_00 != 0) {
            func_0206f048(&r, func_0206a390((u8 *) a + 0x19b0, u.mUnk_00, 0, &p, &q, 0, 0xffff, 0, 0, 6));
        }
        if (u.mUnk_02 != 0) {
            func_0206f048(&s, func_0206a390((u8 *) a + 0x19b0, u.mUnk_02, 0, &p, &q, 0, 0xffff, 0, 0, 6));
        }
    }
}

// non-matching: size: the five instructions after the first strbeq are movne, strbne, ldrhne, subne, strhne;
// a bxeq lr after the strbeq and then unpredicated mov, strb, ldrh, sub, strh (4 bytes more)
void func_0200e0d8(UnkStruct_02007bc4 *a) {
    if (a->mUnk_610 == 0) {
        a->mUnk_60e = 0;
        return;
    }
    a->mUnk_60e = 1;
    a->mUnk_610 = a->mUnk_610 - 1;
}

void func_0200e108(UnkStruct_02007bc4 *a) {
    a->mUnk_614 = 0;
}

void func_0200e114(UnkStruct_02007bc4 *a) {
    if (a->mUnk_618 != 0) {
        a->mUnk_615 = 1;
        if (a->mUnk_616 == 0) {
            a->mUnk_618 = a->mUnk_618 - 1;
        }
    } else {
        a->mUnk_615 = 0;
    }
    if (a->mUnk_61a != 0) {
        a->mUnk_61a = a->mUnk_61a - 1;
    }
}
