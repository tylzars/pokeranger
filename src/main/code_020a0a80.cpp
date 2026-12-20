#include "main/code_020a0a80.h"
#include "main/code_020a410c.h"
#include "main/code_02007818.h"
#include "main/code_0204efa8.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_020147d4.h"
#include "main/code_0209af3c.h"
#include "main/code_02007bc4.h"
#include "main/code_02001afc.h"
#include "main/code_0201f8d4.h"
#include "main/code_020029a8.h"
#include "main/code_02017b34.h"
#include "main/code_020b132c.h"

#pragma thumb on

s32 func_020a0a80(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    s32 b = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (o != 0) {
        UnkStruct_02053f40 *q = data_020f18c8->vfunc_94(p->mUnk_160);
        if (a != 0) {
            q->func_02053a20((Unk02003260A *) o, b);
        } else {
            Vec3 v = *o->vfunc_130();
            q->func_02053adc(&v, b);
        }
    }
    return 3;
}

s32 func_020a0b14(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    data_020f18c8->vfunc_95(p->mUnk_160, x);
    return 3;
}

s32 func_020a0b44(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (o != 0 && o->vfunc_b0() == 0) {
        return 1;
    }
    o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, a);
    if (o != 0 && o->vfunc_b0() == 0) {
        return 1;
    }
    return 3;
}

s32 func_020a0ba4(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    UnkStruct_020a2fb4B *q = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, a);
    if (o != 0 && q != 0) {
        func_02002c68(data_020f1884, (Unk02003260A *) o, (Unk02003260A *) q, 0x6488);
        func_02002c68(data_020f1884, (Unk02003260A *) q, (Unk02003260A *) o, 0x6488);
        o->mUnk_418 = o->mUnk_418 | 2;
        q->mUnk_418 = q->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a0c24(UnkStruct_020a2fb4 *p) {
    return 3;
}

s32 func_020a0c28(UnkStruct_020a2fb4 *p) {
    s32 r = func_0200345c(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (r != -1) {
        UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, r);
        if (o != 0) {
            o->vfunc_c0(0);
        }
    }
    return 3;
}

s32 func_020a0c6c(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (o != 0 && o->vfunc_08() == 5) {
        o->vfunc_c0(0);
    }
    return 3;
}

s32 func_020a0ca8(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (o != 0) {
        o->mUnk_46c = 0;
    }
    return 3;
}

s32 func_020a0cdc(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    s32 b = p->mUnk_34[p->mUnk_28--];
    s32 c = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    if (o != 0) {
        Unk02040018E *r = o->mUnk_2f8;
        if (r != 0) {
            Vec3 v = func_0209b054(data_020f475c, b);
            Unk0206a318C q;
            func_0206f048(&q, func_0206a390((u8 *) r + 0x19b0, c, 0, &v, 0, 0, (u16) a, 0, 0, 1));
        }
    }
    return 3;
}

s32 func_020a0d8c(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    s32 b = p->mUnk_34[p->mUnk_28--];
    s32 c = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    if (o != 0) {
        Unk02040018E *r = o->mUnk_2f8;
        if (r != 0) {
            Vec3 v = func_0209b054(data_020f475c, b);
            Unk0206a318C q;
            func_0206f048(&q, func_0206a390((u8 *) r + 0x19b0, c, 0, &v, 0, 0, (u16) a, 0, 0, 6));
        }
    }
    return 3;
}

s32 func_020a0e3c(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (o != 0) {
        o->mUnk_46c = a;
    }
    return 3;
}

s32 func_020a0e74(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    s32 n = data_020f18ac->mUnk_60dc[p->mUnk_160].mUnk_20;
    s32 c = 0;
    s32 i;
    for (i = 0; i < n; i++) {
        UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], i);
        if (o != 0 && o->vfunc_08() == 4 && a == o->vfunc_10()) {
            c++;
        }
    }
    p->mUnk_34[++p->mUnk_28] = c;
    return 3;
}

s32 func_020a0f08(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    s32 b = p->mUnk_34[p->mUnk_28--];
    Vec3 v = func_0209b054(data_020f475c, a);
    s32 r = func_02003674(data_020f1884, b, &v);
    UnkStruct_02003b30 *t = data_020f1884;
    func_02002e00(t, func_02003758(t, r));
    p->mUnk_34[++p->mUnk_28] = r;
    return 3;
}

s32 func_020a0f7c(UnkStruct_020a2fb4 *p) {
    Unk02017450A s;
    s32 a = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], 0);
    s.mUnk_00 = a;
    s.mUnk_08 = 0;
    s.mUnk_0c.mUnk_00 = *o->vfunc_130();
    s.mUnk_24 = 0;
    s.mUnk_26 = -1;
    s.mUnk_2c = 0;
    s.mUnk_04 = 1;
    s.mUnk_28 = p->mUnk_160;
    s.mUnk_2a = 0;
    Unk02003260A *q = func_02017bac(&data_020f18ac->mUnk_60dc[p->mUnk_160],
                                    func_02017450(&data_020f18ac->mUnk_60dc[p->mUnk_160], &s, 0, -1), o->mUnk_2f8);
    func_02002e00(data_020f1884, q);
    p->mUnk_34[++p->mUnk_28] = func_02003810(data_020f1884, (s32) q);
    return 3;
}

s32 func_020a1058(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    p->mUnk_34[++p->mUnk_28] = o != 0 ? o->vfunc_08() : 0;
    return 3;
}

s32 func_020a1094(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (o != 0 && o->vfunc_08() == 5) {
        o->vfunc_c0(a);
    }
    return 3;
}

s32 func_020a10e0(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], 0);
    func_0205f778(&o->mUnk_2f8->mUnk_374, 0, a);
    return 3;
}

s32 func_020a1134(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], 0);
    func_0205f778(&o->mUnk_2f8->mUnk_374, 1, a);
    return 3;
}

s32 func_020a1188(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], 0);
    s32 a = o->mUnk_2f8->mUnk_08;
    p->mUnk_34[++p->mUnk_28] = a;
    return 3;
}

s32 func_020a11d0(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    s32 b = p->mUnk_34[p->mUnk_28--];
    s32 c = p->mUnk_34[p->mUnk_28--];
    Vec3 v = func_0209b054(data_020f475c, b);
    p->mUnk_34[++p->mUnk_28] = func_02003260(data_020f1884, c, &v, a);
    return 3;
}

// non-matching: size, frame: 0x14 bytes larger, frame 0x19c where 0xf4; the Vec3 and the Unk02092d04E results are
// loaded from a temporary into e and v
s32 func_020a123c(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    s32 b = p->mUnk_34[p->mUnk_28--];
    s32 c = p->mUnk_34[p->mUnk_28--];
    s32 d = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *x = 0;
    UnkStruct_020a2fb4B *y = 0;
    if (d != -1) {
        x = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, d);
    }
    if (c != -1) {
        y = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, c);
    }
    if (x == 0) {
        if (y == 0) {
            return 3;
        }
        x = y;
        y = 0;
    }
    Unk02040018E *k = ((UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], 0))->mUnk_2f8;
    UnkStruct_020f18c8 *g = data_020f18c8;
    Vec3 v = func_02053dd0((u8 *) g->vfunc_94(p->mUnk_160), (Unk02003260C *) k);
    Unk02092d04E e = g->vfunc_50(&v, 0);
    e.mUnk_00 = p->mUnk_160;
    e.mUnk_06 = 1;
    e.mUnk_30[0].mUnk_00 = x->vfunc_10();
    e.mUnk_30[0].mUnk_09 = 1;
    func_02007830(&e.mUnk_30[0].mUnk_0c, (Unk02003260A *) x);
    e.mUnk_30[0].mUnk_04 = x->vfunc_138();
    e.mUnk_30[0].mUnk_08 = (x->mUnk_418 & 0x1000000) != 0;
    if (y != 0) {
        e.mUnk_06 = 2;
        e.mUnk_30[1].mUnk_00 = y->vfunc_10();
        e.mUnk_30[1].mUnk_09 = 1;
        func_02007830(&e.mUnk_30[1].mUnk_0c, (Unk02003260A *) y);
        e.mUnk_30[1].mUnk_04 = y->vfunc_138();
        e.mUnk_30[1].mUnk_08 = (y->mUnk_418 & 0x1000000) != 0;
    }
    if (b != 0) {
        e.mUnk_02 = b;
    }
    if (a == -1) {
        a = 0x91003;
    }
    e.mUnk_20 = a;
    data_020f18c8->vfunc_53(&e);
    return 3;
}

// non-matching: size, frame: 0x14 bytes larger, frame 0x19c where 0xec; the Vec3 and the Unk02092d04E results are
// loaded from a temporary into v and e
s32 func_020a13f0(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    s32 b = p->mUnk_34[p->mUnk_28--];
    s32 c = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *x = 0;
    if (c != -1) {
        x = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, c);
    }
    if (x != 0) {
        Unk02040018E *k = ((UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], 0))->mUnk_2f8;
        UnkStruct_020f18c8 *g = data_020f18c8;
        Vec3 v = func_02053dd0((u8 *) g->vfunc_94(p->mUnk_160), (Unk02003260C *) k);
        Unk02092d04E e = g->vfunc_50(&v, 0);
        e.mUnk_00 = p->mUnk_160;
        e.mUnk_06 = 1;
        e.mUnk_30[0].mUnk_00 = x->vfunc_10();
        e.mUnk_30[0].mUnk_09 = 1;
        func_02007830(&e.mUnk_30[0].mUnk_0c, (Unk02003260A *) x);
        e.mUnk_30[0].mUnk_04 = x->vfunc_138();
        e.mUnk_30[0].mUnk_08 = (x->mUnk_418 & 0x1000000) != 0;
        if (b != 0) {
            e.mUnk_02 = b;
        }
        if (a == -1) {
            a = 0x91003;
        }
        e.mUnk_20 = a;
        data_020f18c8->vfunc_53(&e);
    }
    return 3;
}

s32 func_020a1528(UnkStruct_020a2fb4 *p) {
    s32 i;
    for (i = data_020f18ac->mUnk_60dc[p->mUnk_160].mUnk_20 - 1; i > 0; i--) {
        UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], i);
        if (o != 0 && o->vfunc_08() == 4) {
            s32 r = o->vfunc_10();
            if (r != 0xbf && r != 0xc1) {
                func_02017244(&data_020f18ac->mUnk_60dc[p->mUnk_160], (Unk02003260A *) o);
                if (o != 0) {
                    o->vfunc_04();
                }
            }
        }
    }
    return 3;
}

s32 func_020a15bc(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (o != 0) {
        Vec3 *q = o->vfunc_130();
        Vec3 a;
        a.x = q->x;
        a.y = q->y;
        a.z = q->z;
        Vec3 b;
        b = func_0209b054(data_020f475c, x);
        func_020b141c(&b, &a);
        func_020b132c(&b);
        o->vfunc_134(func_020c1b28(-b.x, -b.z));
    }
    return 3;
}

// non-matching: order: at +0x4c the result of func_02017b74 is compared in r0 where r1 (adds r1, r0, #0 before the
// cmp); the base address words after it use r1/r2 where r2/r3; 7 words differ
s32 func_020a1650(UnkStruct_020a2fb4 *p) {
    s32 n;
    s32 i;
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (o != 0) {
        n = data_020f18ac->mUnk_60dc[p->mUnk_160].mUnk_20;
        for (i = 0; i < n; i++) {
            if (o == (UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], i)) {
                func_02017244(&data_020f18ac->mUnk_60dc[p->mUnk_160], (Unk02003260A *) o);
                break;
            }
        }
        if (o != 0) {
            o->vfunc_04();
        }
    }
    return 3;
}

// non-matching: order: at +0x50 the compare is ldr r1, [sp, #0] / cmp r1, r0 where adds r1, r0, #0 / ldr r0, [sp, #0] /
// cmp r1, r0; the base address words after it use r1/r2 where r2/r3; 7 words differ
s32 func_020a16ec(UnkStruct_020a2fb4 *p) {
    s32 n;
    s32 i;
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, x);
    if (o != 0) {
        n = data_020f18ac->mUnk_60dc[p->mUnk_160].mUnk_20;
        for (i = 0; i < n; i++) {
            if (o == (UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], i)) {
                func_02017244(&data_020f18ac->mUnk_60dc[p->mUnk_160], (Unk02003260A *) o);
                break;
            }
        }
    }
    p->mUnk_34[++p->mUnk_28] = x;
    return 3;
}

s32 func_020a1790(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_28--;
    s32 f = 0;
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[x]);
    if (o != 0) {
        s32 n = data_020f18ac->mUnk_60dc[p->mUnk_160].mUnk_20;
        s32 i;
        for (i = 0; i < n; i++) {
            if (func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], i) == (UnkStruct_02007bc4 *) o) {
                f = 1;
                break;
            }
        }
    }
    p->mUnk_34[++p->mUnk_28] = f;
    return 3;
}

s32 func_020a181c(UnkStruct_020a2fb4 *p) {
    p->mUnk_28--;
    return 3;
}

s32 func_020a1828(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], 0);
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, a);
    if (o != 0 && u != 0) {
        Vec3 w = *o->vfunc_130();
        func_02002bcc(data_020f1884, (Unk02003260A *) u, &w);
        u->mUnk_418 = u->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a18b8(UnkStruct_020a2fb4 *p) {
    Unk02040018E *k = ((UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], 0))->mUnk_2f8;
    if (k != 0) {
        Unk02065784 *q = (Unk02065784 *) ((u8 *) k + 0x1948);
        if (q->mUnk_00 != 0 || q->mUnk_28 != 0) {
            return 1;
        }
    }
    return 3;
}

s32 func_020a1910(UnkStruct_020a2fb4 *p) {
    Unk02040018E *k = ((UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], 0))->mUnk_2f8;
    if (k != 0) {
        func_02065778((Unk02065784 *) ((u8 *) k + 0x1948));
    }
    return 3;
}

s32 func_020a195c(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    o->vfunc_134(func_020a5304(a));
    return 3;
}

s32 func_020a19a4(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], 0);
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, a);
    if (o != 0 && u != 0) {
        func_02002cd8(data_020f1884, (Unk02003260A *) o, (Unk02003260A *) u, 0x6488);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a1a1c(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (o != 0) {
        Vec3 v = func_0209b054(data_020f475c, a);
        func_02002af4(data_020f1884, (Unk02003260A *) o, &v);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a1a8c(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (o != 0) {
        Vec3 v = func_0209b054(data_020f475c, a);
        func_02002bcc(data_020f1884, (Unk02003260A *) o, &v);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a1afc(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (o != 0 && o->vfunc_b0() == 0) {
        return 1;
    }
    return 3;
}

s32 func_020a1b34(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (o->vfunc_60() != 0) {
        return 3;
    }
    return 1;
}

s32 func_020a1b68(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    UnkStruct_02003b30 *t = data_020f1884;
    Unk02003260A *u = func_02003758(t, func_0200345c(t, a));
    if (o != 0) {
        o->vfunc_4c(u, 0);
        o->vfunc_58();
    }
    return 3;
}

s32 func_020a1bc4(UnkStruct_020a2fb4 *p) {
    s32 i = 0;
    do {
        UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], i);
        if (o != 0 && o->vfunc_08() == 4 && o->vfunc_10() == 0x3a) {
            func_02017244(&data_020f18ac->mUnk_60dc[p->mUnk_160], (Unk02003260A *) o);
            if (o != 0) {
                o->vfunc_04();
            }
        } else {
            i++;
        }
    } while (i < (s32) data_020f18ac->mUnk_60dc[p->mUnk_160].mUnk_20);
    return 3;
}

s32 func_020a1c54(UnkStruct_020a2fb4 *p) {
    func_02002708(data_020f1884, (Unk02002708 *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]));
    return 3;
}

s32 func_020a1c84(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    func_02002770(data_020f1884, (Unk02002708 *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]), a);
    return 3;
}

s32 func_020a1cbc(UnkStruct_020a2fb4 *p) {
    func_020a5fa8(data_020f4fb4, p->mUnk_34[p->mUnk_28--], 0);
    return 3;
}

s32 func_020a1ce4(UnkStruct_020a2fb4 *p) {
    s32 n;
    s32 f;
    s32 i;
    s32 x = p->mUnk_34[p->mUnk_28--];
    n = data_020f18ac->mUnk_60dc[p->mUnk_160].mUnk_20;
    f = 0;
    for (i = 0; i < n; i++) {
        UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], i);
        if (o != 0 && o->vfunc_08() == 2 && x == o->vfunc_10()) {
            f = 1;
            break;
        }
    }
    p->mUnk_34[++p->mUnk_28] = f;
    return 3;
}

s32 func_020a1d78(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[0], 0);
    Vec3 v = func_0209b054(data_020f475c, a);
    o->vfunc_128(&v);
    return 3;
}

s32 func_020a1dd4(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    s32 j = p->mUnk_28--;
    UnkStruct_02003b30 *t = data_020f1884;
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(t, func_02003568(t, p->mUnk_34[j]));
    Vec3 v = func_0209b054(data_020f475c, a);
    o->vfunc_128(&v);
    return 3;
}

s32 func_020a1e40(UnkStruct_020a2fb4 *p) {
    s32 n;
    s32 f;
    s32 i;
    s32 x = p->mUnk_34[p->mUnk_28--];
    n = data_020f18ac->mUnk_60dc[p->mUnk_160].mUnk_20;
    f = 0;
    for (i = 0; i < n; i++) {
        UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], i);
        if (o != 0 && o->vfunc_08() == 4 && x == o->vfunc_10()) {
            f = 1;
            break;
        }
    }
    p->mUnk_34[++p->mUnk_28] = f;
    return 3;
}

s32 func_020a1ed4(UnkStruct_020a2fb4 *p) {
    s32 n;
    s32 x = p->mUnk_34[p->mUnk_28--];
    s32 i;
    n = data_020f18ac->mUnk_60dc[p->mUnk_160].mUnk_20;
    for (i = 0; i < n; i++) {
        UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(&data_020f18ac->mUnk_60dc[p->mUnk_160], i);
        if (o != 0 && o->vfunc_08() == 2 && x == o->vfunc_10()) {
            func_02017244(&data_020f18ac->mUnk_60dc[p->mUnk_160], (Unk02003260A *) o);
            break;
        }
    }
    return 3;
}

#pragma thumb off
