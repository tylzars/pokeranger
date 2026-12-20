#include "main/code_02091280.h"
#include "main/code_020921a4.h"
#include "main/code_0209215c.h"
#include "main/code_020346f0.h"
#include "main/code_02048acc.h"
#include "main/code_02004058.h"
#include "main/code_020053c8.h"
#include "main/code_020b132c.h"
#include "main/code_020020d4.h"
#include "main/code_02006e10.h"
#include "main/code_020070c8.h"
#include "main/code_02007010.h"
#include "main/code_02058918.h"
#include "main/code_02006dbc.h"
#include "main/code_02040018.h"
#include "main/code_02044bd4.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02059db8.h"
#include "main/code_02096248.h"
#include "main/code_02090c28.h"
#include "main/code_020701e4.h"
#include "main/code_02007bc4.h"
#include "main/code_0200a0d8.h"
#include "main/code_02006fc8.h"
#include "main/code_02058084.h"
#include "main/code_020951d8.h"

#pragma thumb off

Unk02092d04L *func_0209202c(Unk02092d04 *a, s32 b, s32 c) {
    Unk02092d04L *v1;
    s32 v2;
    s32 f;
    s32 i;
    s32 j;
    if (a->mUnk_490 != 0 && a->mUnk_494 != 0) {
        v1 = 0;
        v2 = 0;
        for (i = 0; i < 4; i++) {
            Unk02092d04L *e = &a->mUnk_494->mUnk_38[i];
            Unk020f4734C *v3 = &a->mUnk_490->mUnk_20[i];
            f = 1;
            for (j = 0; j < 4; j++) {
                if (v3->mUnk_04[j].mUnk_00 != 0) {
                    f = 0;
                    break;
                }
            }

            if (f == 0) {
                s32 k;
                for (k = 0; k < 4; k++) {
                    if (b == v3->mUnk_04[k].mUnk_00) {
                        if (v3->mUnk_00 != 0) {
                            ((Unk0209215c *) a)->mUnk_5d4[i].mUnk_00[k] += c;
                            if (((Unk0209215c *) a)->mUnk_5d4[i].mUnk_00[k] >= v3->mUnk_04[k].mUnk_01) {
                                if (v2 < v3->mUnk_04[k].mUnk_01) {
                                    v2 = v3->mUnk_04[k].mUnk_01;
                                    v1 = e;
                                }
                            }
                        } else {
                            if (c >= v3->mUnk_04[k].mUnk_01) {
                                if (v2 < v3->mUnk_04[k].mUnk_01) {
                                    v2 = v3->mUnk_04[k].mUnk_01;
                                    v1 = e;
                                }
                            }
                        }
                    }
                }
            }
        }

        return v1;
    }
    return 0;
}

s32 Unk02092d04::vfunc_27(s32 a, s32 b, s32 c) {
    s32 r;
    Unk02092d04L *p;
    if (mUnk_50c != 1) {
        return 0;
    }
    if (vfunc_26(a, b, 1) == -1) {
        data_020f18c8->vfunc_32(c, 0x12e0063, this, 0, 0);
        mUnk_4f2 = 0;
        return 0;
    }
    p = func_0209202c(this, a, b);
    if (p != 0) {
        data_020f18c8->vfunc_67(c);
        func_0209215c((Unk0209215c *) this);
        func_02091abc(this, p, c);
        mUnk_4f2 = 1;
    } else {
        p = func_02092260(this, a);
        data_020f18c8->vfunc_32(c, p->mUnk_00, this, 0, 0);
        mUnk_4f2 = 0;
    }
    return 1;
}

s32 Unk02092d04::vfunc_22() {
    return 1;
}

s32 Unk02092d04::vfunc_24() {
    if (vfunc_23() != 0 || mUnk_50c - 2 <= 3U) {
        return 0;
    }
    return 1;
}

s32 Unk02092d04::vfunc_32(s32 a) {
    Unk02092d04L *p;
    if (mUnk_2f8 != 0) {
        switch (func_020589d4(mUnk_2f8->mUnk_19e4, mUnk_516)) {
            case 0:
                return 4;
            case 1:
                return 7;
            case 2:
                return 3;
            case 3:
                return 9;
            case 4:
                return 5;
            case 5:
                return 8;
            case 6:
                return 2;
            case 7:
                return 6;
            case 8:
                return 0;
            case 9:
                return 1;
            case 10:
                return 10;
        }
    }
    p = func_02092260(this, a);
    if (p != 0) {
        return p->mUnk_1c;
    }
    return 1;
}

Vec3 func_02091d78(Unk02092d04 *a) {
    Vec3 v;
    func_020b1468(&v, 0, 0, 0);
    if (a->mUnk_51c != 0) {
        v.x = a->mUnk_51c->mUnk_08 << 9;
        v.y = a->mUnk_51c->mUnk_0a << 9;
        v.z = 0;
    }
    return v;
}

Vec3 Unk02092d04::vfunc_40(s32 a) {
    Vec3 v;
    Unk02092d04L *p;
    func_020b1468(&v, 0, 0, 0);
    p = func_02092260(this, a);
    if (p != 0) {
        v.x = p->mUnk_08 << 9;
        v.y = p->mUnk_0a << 9;
        v.z = 0;
    }
    return v;
}

Vec3 Unk02092d04::vfunc_39(s32 a) {
    Vec3 v;
    Vec3 w;
    Vec3 *p = vfunc_76();
    v.x = p->x;
    v.y = p->y;
    v.z = p->z;
    w = vfunc_40(a);
    func_020b1434(&v, &w);
    return v;
}

Vec3 Unk02092d04::vfunc_42() {
    Vec3 v = *vfunc_76();
    if (mUnk_494 != 0) {
        v.x += mUnk_494->mUnk_16 << 9;
        v.y += mUnk_494->mUnk_18 << 9;
    }
    return v;
}

s32 Unk02092d04::vfunc_72() {
    func_02004058();
    return 1;
}

s32 Unk02092d04::vfunc_16(s32 a) {
    return ((UnkStruct_0200568c *) this)->UnkStruct_0200568c::func_02003e88(a);
}

// non-matching: size: the 8-byte copy at +0x34 loads into r3/r0 where ip/r3, and the second ldrsb follows the
// first store with the stack copy read again, where both ldrsb precede the first add; 4 bytes larger
void func_02091b6c(Unk02092d04 *a) {
    if (a->mUnk_2f8 != 0) {
        Unk02040018F u = func_020567c4(&a->mUnk_2f8, a->vfunc_76());
        s32 x = u.mUnk_00;
        s32 y = u.mUnk_04;
        s32 c = a->mUnk_498->mUnk_14;
        s32 d = a->mUnk_498->mUnk_15;
        a->mUnk_35c = x + c;
        a->mUnk_360 = y - d;
        a->mUnk_364 = a->vfunc_76()->z;
    }
}

void func_02091abc(Unk02092d04 *a, Unk02092d04L *b, s32 c) {
    switch (b - a->mUnk_494->mUnk_38) {
        case 0:
        default:
            a->mUnk_50c = 2;
            break;
        case 1:
            a->mUnk_50c = 3;
            break;
        case 2:
            a->mUnk_50c = 4;
            break;
        case 3:
            a->mUnk_50c = 5;
            break;
    }
    a->mUnk_51c = b;
    a->mUnk_51a = c;
    if (a->mUnk_51c->mUnk_0c != 0) {
        func_02091548(a, 1, a->mUnk_51c->mUnk_0c);
    }
    if (a->mUnk_51c->mUnk_10 != 0) {
        func_02091574(a, a->mUnk_51c->mUnk_10);
    }
}

void func_02091a84(Unk02092d04 *a, s32 b, s32 c) {
    if (a->mUnk_50c == 1 || a->mUnk_50c == 6) {
        func_02091abc(a, &a->mUnk_494->mUnk_38[b], c);
    }
}

s32 func_02091a38(Unk02092d04 *a, s32 b) {
    s32 i;
    if (func_020053c8((UnkStruct_020053c8 *) a, b) == 0) {
        for (i = 0; i < 19; i++) {
            if (a->mUnk_650[i] != 0) {
                func_020053c8((UnkStruct_020053c8 *) a, i);
                break;
            }
        }
    }
    return 1;
}

void func_0209193c(Unk02092d04 *a, s32 b) {
    if (a->mUnk_5c0 == 0) {
        if (a->mUnk_650[b] != 0) {
            a->mUnk_5c0 = func_02006e10((Unk02006e80 *) data_020f1888, a->mUnk_650[b]);
        }
    }
    if (a->mUnk_69c != 0) {
        if (a->mUnk_6a0[b] != 0) {
            func_020070c8(a->mUnk_5c0, a->mUnk_6a0[b]);
        }
    }
    if (a->mUnk_5c0 != 0) {
        Vec3 v;
        s32 d;
        func_02006fc8(a->mUnk_5c0, 0x7fff);
        d = a->mUnk_498->mUnk_04;
        if (d == 100) {
            d = 0x1000;
        } else {
            d = (d << 12) / 100;
        }
        func_020b1468(&v, d << 4, d << 4, 0x1000);
        Unk02007048 *p = a->mUnk_5c0;
        p->mUnk_70 = v.x;
        p->mUnk_74 = v.y;
        p->mUnk_78 = v.z;
        func_0200702c(a->mUnk_5c0, a->vfunc_76());
        a->mUnk_5c0->mUnk_87 = a->mUnk_8f;
    }
}

s32 func_02091910(Unk02092d04 *a) {
    Unk02007048 *p = a->mUnk_5c0;
    if (p == 0) {
        return 1;
    }
    return func_020020d4(&p->mUnk_2a0, p->mUnk_30);
}

void func_020918e4(Unk02092d04 *a, s32 b) {
    Unk02007048 *p = a->mUnk_5c0;
    if (p == 0) {
        return;
    }
    if (b != 0) {
        p->mUnk_2a0.mUnk_0f |= 1;
    } else {
        p->mUnk_2a0.mUnk_0f &= ~1;
    }
}

void func_02091574(Unk02092d04 *a, s32 b) {
    a->mUnk_500 = b;
    a->mUnk_404 = 0;
    a->mUnk_2b7 &= ~1;
    if (b == 1) {
        func_02091a38(a, 0);
        if (a->mUnk_4f8 != 0) {
            a->mUnk_4f8->mUnk_65 &= ~4;
        }
    } else if (b == 2) {
        func_02091a38(a, 1);
    } else if (b == 3) {
        func_02091a38(a, 2);
        func_0209193c(a, 3);
    } else if (b == 4) {
        func_02091a38(a, 4);
    } else if (b == 5) {
        func_02091a38(a, 5);
    } else if (b == 6) {
        func_02091a38(a, 6);
    } else if (b == 7) {
        func_02091a38(a, 7);
    } else if (b == 19) {
        func_02091a38(a, 15);
    } else if (b == 21) {
        func_02091a38(a, 17);
    } else if (b == 10) {
        func_02091a38(a, 8);
    } else if (b == 20) {
        func_02091a38(a, 16);
    } else if (b == 22) {
        func_02091a38(a, 18);
    } else if (b == 8) {
        a->mUnk_404 = 4;
        a->vfunc_77(0x1922);
        func_02091a38(a, 0);
    } else if (b == 9) {
        a->mUnk_404 = 4;
        a->vfunc_77(-6434);
        func_02091a38(a, 0);
    } else if (b == 11) {
        a->mUnk_404 = 4;
        a->vfunc_77(0x1922);
        func_02091a38(a, 9);
    } else if (b == 12) {
        a->mUnk_404 = 4;
        a->vfunc_77(-6434);
        func_02091a38(a, 9);
    } else if (b == 13) {
        a->mUnk_404 = 4;
        a->vfunc_77(0x1922);
        func_02091a38(a, 10);
    } else if (b == 14) {
        a->mUnk_404 = 4;
        a->vfunc_77(-6434);
        func_02091a38(a, 10);
    } else if (b == 15) {
        func_02091a38(a, 11);
    } else if (b == 16) {
        func_02091a38(a, 12);
    } else if (b == 17) {
        func_02091a38(a, 13);
        if (a->mUnk_4f8 != 0) {
            a->mUnk_4f8->mUnk_65 |= 4;
        }
    } else if (b == 18) {
        func_02091a38(a, 14);
        if (a->mUnk_4f8 != 0) {
            a->mUnk_4f8->mUnk_65 &= ~4;
        }
    } else if (b == 23) {
        func_0209193c(a, 0);
    } else if (b == 24) {
        func_0209193c(a, 1);
    } else if (b == 25) {
        func_0209193c(a, 2);
    } else if (b == 26) {
        func_0209193c(a, 2);
    } else if (b == 27) {
        func_0209193c(a, 4);
    } else if (b == 28) {
        func_0209193c(a, 5);
    } else if (b == 29) {
        func_0209193c(a, 6);
    } else if (b == 30) {
        func_0209193c(a, 7);
    }
}

s32 func_02091548(Unk02092d04 *a, s32 b, s32 c) {
    if (c == 0) {
        return 0;
    }
    func_02095240(&a->mUnk_520, b, c, a);
    return 1;
}

s32 func_020914f8(Unk02092d04 *a, s32 b, s32 c) {
    if (c > 0 && c < 23) {
        s32 d = data_020f4734->mUnk_0c[c].mUnk_00;
        if (d == 0) {
            return 0;
        }
        func_02091548(a, b, d);
        return 1;
    }
    return 0;
}

void func_020914e4(Unk02092d04 *a, s32 b) {
    func_020914f8(a, 0, b);
}

s32 func_0209149c(Unk02092d04 *a) {
    if (a->mUnk_520.mUnk_00[0].mUnk_00 == 0) {
        return 1;
    }
    if (a->mUnk_520.mUnk_00[0].mUnk_0a == -1) {
        s32 x = a->mUnk_520.mUnk_00[0].mUnk_00->mUnk_00;
        s32 r = 1;
        if (x != 2 && x != 24) {
            r = 0;
        }
        return r;
    }
    return 0;
}

// non-matching: regs: the object pointer is in r5 where r7, the first local in r4 where r6, the pointer loaded from
// data_020f44bc in r7 where r4, the loop counter in r6 where r5, the four div results in r9/r8/r7/r6 where r5/r4/r9/r8
s32 func_02091280(Unk02092d04 *a) {
    Unk02003260C *r6;
    if ((a->mUnk_418 & 4) != 0) {
        return 0;
    }
    if (a->mUnk_480 == 0) {
        return 0;
    }
    if (a->mUnk_494 != 0 && a->mUnk_494->mUnk_23 == 1) {
        r6 = (Unk02003260C *) a->mUnk_2f8;
        if (r6 == 0) {
            Unk02003260F *g = data_020f44bc;
            Vec3 *v = a->vfunc_76();
            s32 i;
            for (i = 0; i < 4; i++) {
                if (g->mUnk_6f1c[i] != 0) {
                    if (g->mUnk_6f1c[i]->vfunc_34(v) != 0) {
                        r6 = g->mUnk_6f1c[i];
                        goto found;
                    }
                }
            }
            r6 = 0;
        }
    found:
        if (a->mUnk_644 == 0) {
            Vec3 w = *a->vfunc_76();
            Unk02092d04I *p;
            Unk0204fc00B *n;
            s32 x0;
            s32 x1;
            s32 z0;
            s32 z1;
            s32 j;
            s32 k;
            a->mUnk_648.mUnk_00 = a->mUnk_494->mUnk_24;
            a->mUnk_648.mUnk_04 = a->mUnk_494->mUnk_28;
            p = a->mUnk_494;
            x0 = (w.x + (p->mUnk_2e << 9)) / 0x1000;
            x1 = (w.x + (p->mUnk_30 << 9)) / 0x1000;
            z0 = (w.z - (p->mUnk_32 << 9)) / 0x1000;
            z1 = (w.z - (p->mUnk_34 << 9)) / 0x1000;
            a->mUnk_644 = func_0204fc00(a->mUnk_2f8, (z1 - z0 + 1) * (x1 - x0 + 1));
            n = a->mUnk_644;
            for (j = z0; j <= z1; j++) {
                for (k = x0; k <= x1; k++) {
                    n->mUnk_08 = k;
                    n->mUnk_0a = j;
                    n->mUnk_0c = &a->mUnk_648;
                    n = n->mUnk_04;
                }
            }
        }
        {
            Unk0204fc00B *n;
            Unk02058450D s;
            for (n = a->mUnk_644; n != 0; n = n->mUnk_04) {
                s.mUnk_00 = n->mUnk_08;
                s.mUnk_04 = n->mUnk_0a;
                func_02058298(&a->mUnk_2fc, r6, &s, n);
            }
        }
        return 1;
    }
    return 0;
}
