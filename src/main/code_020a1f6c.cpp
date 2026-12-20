#include "main/code_020a1f6c.h"
#include "main/code_0201f150.h"
#include "main/code_02016f20.h"
#include "main/code_020346f0.h"
#include "main/code_0201c21c.h"
#include "main/code_02003260.h"
#include "main/code_02053f40.h"
#include "main/code_0209b054.h"
#include "main/code_02047210.h"
#include "main/code_02065784.h"
#include "main/code_020201cc.h"
#include "main/code_020201f0.h"
#include "main/code_020202dc.h"
#include "main/code_02074ad4.h"
#include "main/code_02002e00.h"
#include "main/code_02002e90.h"
#include "main/code_020194b0.h"
#include "main/code_0200405c.h"
#include "main/code_020d93b4.h"
#include "main/code_0209b000.h"
#include "main/code_02017a30.h"
#include "main/code_02040018.h"
#include "main/code_020147d4.h"
#include "main/code_0209af3c.h"
#include "main/code_02007bc4.h"
#include "main/code_02001afc.h"
#include "main/code_02002708.h"
#include "main/code_020029a8.h"
#include "main/code_02017b34.h"

#pragma thumb on

s32 func_020a1f6c(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    Vec3 v = *o->vfunc_130();
    UnkStruct_020a2fb4B *q = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, func_02003674(data_020f1884, x, &v));
    q->vfunc_134(0);
    func_02017364((Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), (Unk02003260A *) q, -1);
    return 3;
}

s32 func_020a200c(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    Unk02003260A *q = func_02003758(data_020f1884, func_02003568(data_020f1884, x));
    func_02017364((Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), q, -1);
    return 3;
}

s32 func_020a2064(UnkStruct_020a2fb4 *p) {
    func_0201f158((Unk0201f158 *) data_020f18c8, data_020f18d4);
    return 3;
}

s32 func_020a2084(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    UnkStruct_02003b30 *g = data_020f1884;
    UnkStruct_020a2fb4B *q = (UnkStruct_020a2fb4B *) func_02003758(g, func_02003568(g, x));
    if (o != 0 && q != 0) {
        Vec3 v = *o->vfunc_130();
        v.x = v.x - 0x6000;
        v.y = 0;
        func_02002bcc(data_020f1884, (Unk02003260A *) q, &v);
        q->mUnk_418 = q->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a212c(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    UnkStruct_02003b30 *g = data_020f1884;
    UnkStruct_020a2fb4B *q = (UnkStruct_020a2fb4B *) func_02003758(g, func_02003568(g, x));
    if (o != 0 && q != 0) {
        Vec3 v = *o->vfunc_130();
        v.x = v.x - 0x10000;
        q->vfunc_128(&v);
    }
    return 3;
}

s32 func_020a21c8(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    UnkStruct_02003b30 *g = data_020f1884;
    UnkStruct_020a2fb4B *q = (UnkStruct_020a2fb4B *) func_02003758(g, func_02003568(g, x));
    if (o != 0 && q != 0) {
        Vec3 v = *o->vfunc_130();
        v.x = v.x + 0x2000;
        v.z = v.z - 0x2000;
        q->vfunc_128(&v);
    }
    return 3;
}

s32 func_020a2268(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    UnkStruct_02003b30 *g = data_020f1884;
    UnkStruct_020a2fb4B *q = (UnkStruct_020a2fb4B *) func_02003758(g, func_02003568(g, x));
    if (o != 0 && q != 0) {
        Vec3 v = *o->vfunc_130();
        v.z = v.z + 0x6000;
        v.y = 0;
        func_02002bcc(data_020f1884, (Unk02003260A *) q, &v);
        q->mUnk_418 = q->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a2310(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    UnkStruct_02003b30 *g = data_020f1884;
    UnkStruct_020a2fb4B *q = (UnkStruct_020a2fb4B *) func_02003758(g, func_02003568(g, x));
    if (o != 0 && q != 0) {
        Vec3 v = *o->vfunc_130();
        v.z = v.z + 0x10000;
        q->vfunc_128(&v);
    }
    return 3;
}

s32 func_020a23ac(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    s32 y = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    UnkStruct_02003b30 *g = data_020f1884;
    UnkStruct_020a2fb4B *q = (UnkStruct_020a2fb4B *) func_02003758(g, func_02003568(g, x));
    UnkStruct_02003b30 *h = data_020f1884;
    UnkStruct_020a2fb4B *r = (UnkStruct_020a2fb4B *) func_02003758(h, func_02003568(h, y));
    if (o != 0 && q != 0 && r != 0) {
        Vec3 v = *o->vfunc_130();
        Vec3 w = *o->vfunc_130();
        v.x = v.x - 0x4000;
        v.z = v.z + 0x6000;
        w.x = w.x + 0x2000;
        w.z = w.z + 0x6000;
        v.y = 0;
        w.y = 0;
        func_02002bcc(data_020f1884, (Unk02003260A *) q, &v);
        func_02002bcc(data_020f1884, (Unk02003260A *) r, &w);
        q->mUnk_418 = q->mUnk_418 | 2;
        r->mUnk_418 = r->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a24c4(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    s32 y = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    UnkStruct_02003b30 *g = data_020f1884;
    UnkStruct_020a2fb4B *q = (UnkStruct_020a2fb4B *) func_02003758(g, func_02003568(g, x));
    UnkStruct_02003b30 *h = data_020f1884;
    UnkStruct_020a2fb4B *r = (UnkStruct_020a2fb4B *) func_02003758(h, func_02003568(h, y));
    if (o != 0 && q != 0 && r != 0) {
        Vec3 v = *o->vfunc_130();
        Vec3 w = *o->vfunc_130();
        v.x = v.x - 0x4000;
        v.z = v.z + 0x10000;
        w.x = w.x + 0x2000;
        w.z = w.z + 0x10000;
        q->vfunc_128(&v);
        r->vfunc_128(&w);
    }
    return 3;
}

s32 func_020a25c4(UnkStruct_020a2fb4 *p) {
    s32 r = func_0201c21c(data_020f18b8, p->mUnk_34[p->mUnk_28--]);
    p->mUnk_34[++p->mUnk_28] = r;
    return 3;
}

s32 func_020a25f4(UnkStruct_020a2fb4 *p) {
    u32 x = p->mUnk_34[p->mUnk_28--];
    u32 y = p->mUnk_34[p->mUnk_28--];
    func_0201c324(data_020f18b8, y, x);
    return 3;
}

s32 func_020a2624(UnkStruct_020a2fb4 *p) {
    data_020f18c8->vfunc_85(p->mUnk_34[p->mUnk_28--]);
    return 3;
}

s32 func_020a2650(UnkStruct_020a2fb4 *p) {
    data_020f18c8->vfunc_83(p->mUnk_34[p->mUnk_28--], 0);
    return 3;
}

s32 func_020a267c(UnkStruct_020a2fb4 *p) {
    data_020f18c8->vfunc_84(p->mUnk_34[p->mUnk_28--], 0);
    return 3;
}

s32 func_020a26a8(UnkStruct_020a2fb4 *p) {
    UnkStruct_02053f40 *r = (UnkStruct_02053f40 *) data_020f18c8->vfunc_94(p->mUnk_160);
    if (r->mUnk_8c != r->mUnk_90) {
        return 1;
    }
    return 3;
}

s32 func_020a26e4(UnkStruct_020a2fb4 *p) {
    return 3;
}

s32 func_020a26e8(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    s32 y = p->mUnk_34[p->mUnk_28--];
    UnkStruct_02003b30 *g = data_020f1884;
    UnkStruct_020a2fb4B *q = (UnkStruct_020a2fb4B *) func_02003758(g, func_02003568(g, y));
    if (q != 0) {
        Vec3 v = *q->vfunc_130();
        ((UnkStruct_02053f40 *) data_020f18c8->vfunc_94(p->mUnk_160))->func_02053adc(&v, x);
    }
    return 3;
}

s32 func_020a2764(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    if (o != 0) {
        Vec3 v = *o->vfunc_130();
        ((UnkStruct_02053f40 *) data_020f18c8->vfunc_94(p->mUnk_160))->func_02053adc(&v, x);
    }
    return 3;
}

s32 func_020a27e0(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    Vec3 t = func_0209b054(data_020f475c, p->mUnk_34[p->mUnk_28--]);
    Vec3 v = t;
    ((UnkStruct_02053f40 *) data_020f18c8->vfunc_94(p->mUnk_160))->func_02053adc(&v, x);
    return 3;
}

s32 func_020a2844(UnkStruct_020a2fb4 *p) {
    return 3;
}

s32 func_020a2848(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    s32 y = p->mUnk_34[p->mUnk_28--];
    UnkStruct_02003b30 *g = data_020f1884;
    Unk02003260A *q = func_02003758(g, func_02003568(g, y));
    UnkStruct_02053f40 *r = (UnkStruct_02053f40 *) data_020f18c8->vfunc_94(p->mUnk_160);
    if (q != 0 && r != 0) {
        r->func_02053a20(q, x);
    }
    return 3;
}

s32 func_020a28ac(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_02053f40 *r = (UnkStruct_02053f40 *) data_020f18c8->vfunc_94(p->mUnk_160);
    r->func_02053b28(x);
    return 3;
}

s32 func_020a28e4(UnkStruct_020a2fb4 *p) {
    func_02047960(data_020f44bc);
    return 3;
}

s32 func_020a28fc(UnkStruct_020a2fb4 *p) {
    s32 f = 0;
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), f);
    Unk02040018E *r = o->mUnk_2f8;
    if (r != 0) {
        Unk02065784 *t = &r->mUnk_1948;
        if (t->mUnk_00 != 0 || t->mUnk_28 != 0) {
            f = 1;
        }
    }
    p->mUnk_34[++p->mUnk_28] = f;
    return 3;
}

s32 func_020a2964(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    Unk02040018E *r = o->mUnk_2f8;
    if (r != 0) {
        func_02065784(&r->mUnk_1948, 0);
    }
    return 3;
}

s32 func_020a29b0(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    Unk02040018E *r = o->mUnk_2f8;
    if (r != 0) {
        func_02065784(&r->mUnk_1948, x);
    }
    return 3;
}

s32 func_020a2a04(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    s32 y = p->mUnk_34[p->mUnk_28--];
    data_020f18c8->vfunc_18(p->mUnk_160, y, x);
    return 3;
}

s32 func_020a2a3c(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    s32 y = p->mUnk_34[p->mUnk_28--];
    data_020f18c8->vfunc_16(p->mUnk_160, y, x, 0);
    return 3;
}

s32 func_020a2a7c(UnkStruct_020a2fb4 *p) {
    func_020201cc(data_020f18c8, func_0209b1dc(p->mUnk_08, p->mUnk_34[p->mUnk_28--]));
    return 3;
}

s32 func_020a2aa8(UnkStruct_020a2fb4 *p) {
    func_020201cc(data_020f18c8, p->mUnk_34[p->mUnk_28--]);
    return 3;
}

s32 func_020a2acc(UnkStruct_020a2fb4 *p) {
    func_02020214(data_020f18c8, func_0209b1dc(p->mUnk_08, p->mUnk_34[p->mUnk_28--]));
    return 3;
}

s32 func_020a2af8(UnkStruct_020a2fb4 *p) {
    func_02020214(data_020f18c8, p->mUnk_34[p->mUnk_28--]);
    return 3;
}

s32 func_020a2b1c(UnkStruct_020a2fb4 *p) {
    return func_02020278(data_020f18c8) ? 3 : 1;
}

s32 func_020a2b3c(UnkStruct_020a2fb4 *p) {
    func_020202dc(data_020f18c8, func_0209b1dc(p->mUnk_08, p->mUnk_34[p->mUnk_28--]));
    return 3;
}

s32 func_020a2b68(UnkStruct_020a2fb4 *p) {
    func_020202dc(data_020f18c8, p->mUnk_34[p->mUnk_28--]);
    return 3;
}

s32 func_020a2b8c(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    s32 y = p->mUnk_34[p->mUnk_28--];
    Vec3 v = func_0209b054(data_020f475c, x);
    s32 r = func_02002fa4(data_020f1884, y, &v);
    UnkStruct_02003b30 *g = data_020f1884;
    func_02002e00(g, func_02003758(g, r));
    p->mUnk_34[++p->mUnk_28] = r;
    return 3;
}

s32 func_020a2c00(UnkStruct_020a2fb4 *p) {
    s32 r = func_0200345c(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    s32 f = 0;
    if (r != -1) {
        f = 1;
    }
    p->mUnk_34[++p->mUnk_28] = f;
    return 3;
}

s32 func_020a2c38(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    s32 r = func_0200345c(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (r != -1) {
        UnkStruct_020a2fb4B *q = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, r);
        if (q != 0) {
            q->vfunc_c0(x);
        }
    }
    return 3;
}

s32 func_020a2c84(UnkStruct_020a2fb4 *p) {
    s32 i;
    s32 r;
    s32 n;
    s32 x = p->mUnk_34[p->mUnk_28--];
    i = 0;
    r = -1;
    n = ((Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340))->mUnk_20;
    for (; i < n; i++) {
        UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
            (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), i);
        if (o != 0 && o->vfunc_08() == 4 && o->vfunc_10() == x) {
            func_02017244((Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), (Unk02003260A *) o);
            func_02002e00(data_020f1884, (Unk02003260A *) o);
            r = func_02003810(data_020f1884, (s32) o);
            break;
        }
    }
    p->mUnk_34[++p->mUnk_28] = r;
    return 3;
}

s32 func_020a2d4c(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *q =
        (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, func_02003128(data_020f1884, p->mUnk_34[p->mUnk_28--]));
    if (q != 0 && q != 0) {
        q->vfunc_04();
    }
    return 3;
}

s32 func_020a2d88(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    s32 y = p->mUnk_34[p->mUnk_28--];
    Vec3 v = func_0209b054(data_020f475c, x);
    s32 r = func_0200305c(data_020f1884, y, &v);
    UnkStruct_02003b30 *g = data_020f1884;
    func_02002e00(g, func_02003758(g, r));
    p->mUnk_34[++p->mUnk_28] = r;
    return 3;
}

s32 func_020a2dfc(UnkStruct_020a2fb4 *p) {
    s32 i;
    s32 n;
    s32 r;
    s32 x = p->mUnk_34[p->mUnk_28--];
    n = ((Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340))->mUnk_20;
    i = 0;
    r = -1;
    for (; i < n; i++) {
        UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
            (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), i);
        if (o != 0 && o->vfunc_08() == 2 && o->vfunc_10() == x) {
            func_02017244((Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), (Unk02003260A *) o);
            r = func_02003810(data_020f1884, (s32) o);
            break;
        }
    }
    p->mUnk_34[++p->mUnk_28] = r;
    return 3;
}

s32 func_020a2eb8(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    if (o != 0) {
        if (o->vfunc_b0() == 0) {
            return 1;
        }
    }
    return 3;
}

s32 func_020a2f00(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    s32 x = p->mUnk_34[p->mUnk_28--];
    if (o != 0) {
        switch (x) {
            case 1:
                p->mUnk_34[++p->mUnk_28] = o->vfunc_10();
                break;
            case 2: {
                s32 v = data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[p->mUnk_160]].mUnk_9ee;
                p->mUnk_34[++p->mUnk_28] = v;
                break;
            }
            default:
                p->mUnk_34[++p->mUnk_28] = 0;
                break;
        }
    }
    return 3;
}

s32 func_020a2fac(UnkStruct_020a2fb4 *p) {
    return 3;
}

s32 func_020a2fb0(UnkStruct_020a2fb4 *p) {
    return 3;
}
