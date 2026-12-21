#include "main/code_0200d250.h"
#include "main/code_0201082c.h"
#include "fixed_vector_math_4.h"
#include "main/code_02002e6c.h"

#pragma thumb off

enum Unk0200d250A { Unk0200d250A_0 = 10000 };

static inline s32 func_0200d250_inline(s32 a, s32 b, s32 c, s32 d) {
    s32 r;
    if (c == 0) {
        r = 0;
    } else if (c > 0) {
        if (a <= b) {
            r = a < d && b + c > d;
        } else {
            r = 0;
        }
    } else {
        if (a >= b) {
            r = a > d && b + c < d;
        } else {
            r = 0;
        }
    }
    return r;
}

static inline Vec3 func_0200d250_inline2(s32 o) {
    s32 p;
    if (o >= 0) {
        p = data_020df688[(((o << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        p = -data_020df688[(((-o << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    Vec3 q;
    q.x = -p;
    q.y = 0;
    if (o < 0) {
        o = -o;
    }
    q.z = -data_020df688[(((o << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
    return q;
}

void func_0200d250(UnkStruct_02007bc4 *a) {
    Unk02040018F u = func_020567c4(&a->mUnk_2f8, a->vfunc_130());
    s32 b = u.mUnk_00 - 128;
    if (b < 0) {
        b = -b;
    }
    s32 c = u.mUnk_04 - 96;
    if (c < 0) {
        c = -c;
    }
    if (b <= c) {
        b = c;
    }
    s32 d;
    if (b < 80) {
        d = 127;
    } else if (b > 200) {
        d = 0;
    } else {
        Unk0200d250A t = Unk0200d250A_0;
        d = (b - 200) * 127 * t / -1200000;
    }
    s32 o;
    s32 i;
    for (i = 0; i < 2; i++) {
        (&a->mUnk_508)[i].vfunc_8(d);
    }
    if (d == 0) {
        return;
    }
    if ((a->mUnk_418 & 0xe000) != 0) {
        return;
    }
    if (a->mUnk_48c != 1) {
        if (a->mUnk_48c != 2) {
            return;
        }
        if (a->mUnk_464 == 0) {
            return;
        }
    }
    if (a->mUnk_600 == 0) {
        return;
    }
    s32 e = func_020583fc(&a->mUnk_2fc, a->vfunc_130());
    if (a->mUnk_750 == 0 || a->mUnk_6b8.mUnk_00 == 0) {
        s32 f;
        s32 g;
        f = g = 0;
        if (a->mUnk_5f0 != 62) {
            s32 h = a->mUnk_69c << 12;
            s32 j = a->mUnk_69a << 12;
            s32 k = a->mUnk_67c;
            s32 l = a->mUnk_6a0;
            if (k == 3) {
                if (func_0200d250_inline(h, j, l, 0x9000) != 0 || func_0200d250_inline(h, j, l, 0x1d000) != 0) {
                    g = 1;
                }
            } else if (k == 4) {
                if (func_0200d250_inline(h, j, l, 0xc000) != 0 || func_0200d250_inline(h, j, l, 0x20000) != 0) {
                    g = 1;
                }
            } else if (k == 15) {
                switch (*(s32 *) &a->mUnk_750) {
                    case 1:
                    case 2:
                        if (func_0200d250_inline(h, j, l, 0xa000) != 0 || func_0200d250_inline(h, j, l, 0x18000) != 0) {
                            g = 1;
                            f = func_0200dc54(a, e);
                        }
                }
            } else if (k == 8) {
                if (func_0200d250_inline(h, j, l, 0x8000) != 0 || func_0200d250_inline(h, j, l, 0x19000) != 0) {
                    f = func_02010fdc(e);
                    if (f != 0) {
                        g = 1;
                    }
                }
            }
        }
        if (g != 0) {
            if (f == 0) {
                f = func_0200dc54(a, e);
            }
            if (f != 0) {
                a->mUnk_508.vfunc_2(f);
            }
        }
    }
    Unk02003260I *n = &a->mUnk_528;
    if (a->mUnk_5f0 == 63) {
        if (n->vfunc_7(97) != 0) {
            n->vfunc_4(0);
            n->vfunc_2(97);
            a->mUnk_54c = 97;
        }
    } else if ((u32) (a->mUnk_5f0 - 3) <= 3) {
        if ((e & 0x3800) != 0) {
            Vec3 s;
            Vec3 w;
            o = a->vfunc_138();
            s = func_0200d250_inline2(o);
            w = a->mUnk_650;
            if (func_020b126c(&w) > 0) {
                w.y = 0;
                func_020b132c(&w);
                if (VEC_DotProduct(&s, &w) < 0) {
                    if (n->vfunc_7(99) != 0) {
                        n->vfunc_4(0);
                        n->vfunc_2(99);
                        a->mUnk_54c = 99;
                    }
                } else if (n->vfunc_6() != 0) {
                    n->vfunc_4(0);
                    a->mUnk_54c = 0;
                }
            }
        }
    } else if (n->vfunc_6() != 0) {
        n->vfunc_4(0);
        a->mUnk_54c = 0;
    }
    if (a->mUnk_750 == 4) {
        Unk02003260I *n = &a->mUnk_528;
        if (a->mUnk_54c == 0) {
            a->mUnk_54c = 71;
            n->vfunc_2(a->mUnk_54c);
            a->mUnk_548 = 0;
        } else if (n->vfunc_5(a->mUnk_54c) == 0) {
            n->vfunc_2(a->mUnk_54c);
            a->mUnk_548 = 0;
        }
        if (a->mUnk_548++ == 300) {
            a->mUnk_508.vfunc_2(72);
            a->mUnk_548 = 0;
        }
    }
}
