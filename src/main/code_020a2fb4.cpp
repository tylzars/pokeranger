#include "main/code_020a2fb4.h"
#include "main/code_0206be10.h"
#include "main/code_020d93b4.h"
#include "main/code_020a410c.h"
#include "main/code_020a5584.h"
#include "main/code_02017a30.h"
#include "main/code_02040018.h"
#include "main/code_020147d4.h"
#include "main/code_0209af3c.h"
#include "main/code_02007bc4.h"
#include "code_020c1750.h"
#include "main/code_02001afc.h"
#include "main/code_02002708.h"
#include "main/code_020029a8.h"
#include "main/code_02002e00.h"
#include "main/code_02002e90.h"
#include "main/code_02017b34.h"
#include "main/code_02047210.h"
#include "main/code_02056854.h"
#include "main/code_020b132c.h"
#include "code_020c80ec.h"

static const s32 data_020df228[10] = {
    0x0, 0x77, 0x78, 0x79, 0x148, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f,
};

s32 func_020a3b44(UnkStruct_020a2fb4 *p) {
    s32 a = p->mUnk_34[p->mUnk_28--];
    s32 b = p->mUnk_34[p->mUnk_28--];
    u32 c = p->mUnk_34[p->mUnk_28--];
    s32 d = p->mUnk_34[p->mUnk_28--];
    if (c >= 10) {
        func_020c80ec();
        c = 1;
    }
    s32 e = data_020df228[c];
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, d);
    if (u != 0) {
        void *q = u->mUnk_2f8;
        if (q != 0) {
            void *f = (u8 *) q + 0x19b0;
            if (c != 0) {
                if (b != -1) {
                    Vec3 w = func_0209b054(data_020f475c, b);
                    Unk0206a318C g1;
                    func_0206f048(&g1, func_0206a390(f, e, (UnkStruct_020346f0 *) u, 0, 0, &w, (u16) a, 0, 0, 6));
                } else {
                    Vec3 m = *u->vfunc_130();
                    Vec3 n = u->vfunc_124();
                    Unk0206a318C g2;
                    func_0206f048(&g2, func_0206a390(f, e, (UnkStruct_020346f0 *) u, &m, 0, &n, (u16) a, 0, 0, 6));
                }
            } else {
                func_0206be10((Unk020698d4 *) f, (s32) u);
            }
        }
    }
    return 3;
}

s32 func_020a3b40(UnkStruct_020a2fb4 *p) {
    return 3;
}

s32 func_020a3adc(UnkStruct_020a2fb4 *p) {
    s32 n = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (u != 0) {
        Vec3 v = func_0209b054(data_020f475c, n);
        u->vfunc_128(&v);
    }
    return 3;
}

s32 func_020a3a90(UnkStruct_020a2fb4 *p) {
    s32 n = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (u != 0) {
        u->vfunc_134(func_020a5304(n));
    }
    return 3;
}

s32 func_020a3a50(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (u != 0) {
        s32 v = u->vfunc_138();
        p->mUnk_28 = p->mUnk_28 + 1;
        p->mUnk_34[p->mUnk_28] = v;
    }
    return 3;
}

s32 func_020a3a18(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (u != 0) {
        u->mUnk_2bf = u->mUnk_2bf & ~1;
    }
    return 3;
}

s32 func_020a39e0(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (u != 0) {
        u->mUnk_2bf = u->mUnk_2bf | 1;
    }
    return 3;
}

s32 func_020a3988(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (u != 0) {
        s32 v = (u->mUnk_2bf & 1) ? 1 : 0;
        p->mUnk_28 = p->mUnk_28 + 1;
        p->mUnk_34[p->mUnk_28] = v;
    } else {
        p->mUnk_28 = p->mUnk_28 + 1;
        p->mUnk_34[p->mUnk_28] = 0;
    }
    return 3;
}

s32 func_020a3954(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (u != 0) {
        u->mUnk_2fc = 1;
    }
    return 3;
}

s32 func_020a3920(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (u != 0) {
        u->mUnk_2fc = 0;
    }
    return 3;
}

s32 func_020a3884(UnkStruct_020a2fb4 *p) {
    s32 n = p->mUnk_34[p->mUnk_28--];
    s32 y = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    UnkStruct_020a2fb4B *v = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, y);
    if (u != 0 && v != 0) {
        Vec3 a = *u->vfunc_130();
        Vec3 b = *v->vfunc_130();
        if (VEC_Distance(&a, &b) >> 9 <= n) {
            return 3;
        } else {
            return 1;
        }
    } else {
        return 3;
    }
}

s32 func_020a37e8(UnkStruct_020a2fb4 *p) {
    s32 n = p->mUnk_34[p->mUnk_28--];
    s32 y = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    UnkStruct_020a2fb4B *v = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, y);
    if (u != 0 && v != 0) {
        Vec3 a = *u->vfunc_130();
        Vec3 b = *v->vfunc_130();
        if (VEC_Distance(&a, &b) >> 9 >= n) {
            return 3;
        } else {
            return 1;
        }
    } else {
        return 3;
    }
}

s32 func_020a375c(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (u != 0) {
        void *q = u->mUnk_2f8;
        if (q != 0) {
            s32 r = func_0205687c((u8 *) q + 4, x);
            Vec3 w = func_02050244(q, r);
            s32 k = func_020501e4(q, r);
            u->vfunc_128(&w);
            u->vfunc_134(k);
        }
    }
    return 3;
}

s32 func_020a3710(UnkStruct_020a2fb4 *p) {
    s32 v = func_02003810(
        data_020f1884, (s32) func_02017b74((Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0));
    p->mUnk_28 = p->mUnk_28 + 1;
    p->mUnk_34[p->mUnk_28] = v;
    return 3;
}

s32 func_020a36e0(UnkStruct_020a2fb4 *p) {
    s32 v = func_02003568(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    p->mUnk_28 = p->mUnk_28 + 1;
    p->mUnk_34[p->mUnk_28] = v;
    return 3;
}

s32 func_020a36b0(UnkStruct_020a2fb4 *p) {
    s32 v = func_02003128(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    p->mUnk_28 = p->mUnk_28 + 1;
    p->mUnk_34[p->mUnk_28] = v;
    return 3;
}

s32 func_020a3680(UnkStruct_020a2fb4 *p) {
    s32 v = func_0200345c(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    p->mUnk_28 = p->mUnk_28 + 1;
    p->mUnk_34[p->mUnk_28] = v;
    return 3;
}

s32 func_020a3600(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    if (o != 0) {
        Vec3 v = func_0209b054(data_020f475c, x);
        func_02002bcc(data_020f1884, (Unk02003260A *) o, &v);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a3580(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    if (o != 0) {
        Vec3 v = func_0209b054(data_020f475c, x);
        func_02002bcc(data_020f1884, (Unk02003260A *) o, &v);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a353c(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    if (o != 0) {
        func_02002e00(data_020f1884, (Unk02003260A *) o);
    }
    return 3;
}

s32 func_020a34cc(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    if (o != 0) {
        CharacterMgr *t = data_020f1884;
        func_02002d48(t, (Unk02003260A *) o, func_020a5304(x), 0x6488);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a344c(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    CharacterMgr *t = data_020f1884;
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(t, func_02003568(t, x));
    if (o != 0 && u != 0) {
        func_02002c68(data_020f1884, (Unk02003260A *) o, (Unk02003260A *) u, 0x6488);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a3448(UnkStruct_020a2fb4 *p) {
    return 3;
}

s32 func_020a33c8(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    CharacterMgr *t = data_020f1884;
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(t, func_02003568(t, x));
    if (o != 0 && u != 0) {
        func_02002cd8(data_020f1884, (Unk02003260A *) o, (Unk02003260A *) u, 0x6488);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a33c4(UnkStruct_020a2fb4 *p) {
    return 3;
}

s32 func_020a3388(UnkStruct_020a2fb4 *p) {
    ((UnkStruct_020a2fb4B *) func_02017b74((Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0))
        ->vfunc_bc(1);
    return 3;
}

s32 func_020a334c(UnkStruct_020a2fb4 *p) {
    ((UnkStruct_020a2fb4B *) func_02017b74((Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0))
        ->vfunc_bc(0);
    return 3;
}

s32 func_020a32f0(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    if (o != 0) {
        o->vfunc_134(func_020a5304(x));
    }
    return 3;
}

s32 func_020a3224(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    CharacterMgr *t = data_020f1884;
    UnkStruct_020a2fb4B *u = (UnkStruct_020a2fb4B *) func_02003758(t, func_02003568(t, x));
    if (o != 0 && u != 0) {
        Vec3 *q = o->vfunc_130();
        Vec3 a;
        a.x = q->x;
        a.y = q->y;
        a.z = q->z;
        q = u->vfunc_130();
        Vec3 b;
        b.x = q->x;
        b.y = q->y;
        b.z = q->z;
        func_020b141c(&b, &a);
        func_020b132c(&b);
        o->vfunc_134(func_020c1b28(-b.x, -b.z));
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a3220(UnkStruct_020a2fb4 *p) {
    return 3;
}

s32 func_020a321c(UnkStruct_020a2fb4 *p) {
    return 3;
}

s32 func_020a30e8(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    if (o != 0) {
        s32 a = func_020a5304(x);
        Vec3 v;
        __clear(&v, 12);
        s32 c;
        if (a >= 0) {
            c = data_020df688[(((a << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            c = -data_020df688[(((-a << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        v.x = -c;
        if (a < 0) {
            a = -a;
        }
        v.z = -data_020df688[(((a << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
        Vec3 w = *o->vfunc_130();
        w.x = w.x + (s32) (((s64) v.x * 0x2000 + 0x800) >> 12);
        w.z = w.z + (s32) (((s64) v.z * 0x2000 + 0x800) >> 12);
        func_02002bcc(data_020f1884, (Unk02003260A *) o, &w);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}

s32 func_020a2fb4(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02017b74(
        (Unk02017a30 *) ((u8 *) data_020f18ac + 0x60dc + p->mUnk_160 * 0x1340), 0);
    if (o != 0) {
        s32 a = o->vfunc_138() + 0x3244;
        Vec3 v;
        __clear(&v, 12);
        s32 c;
        if (a >= 0) {
            c = data_020df688[(((a << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            c = -data_020df688[(((-a << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        v.x = -c;
        if (a < 0) {
            a = -a;
        }
        v.z = -data_020df688[(((a << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
        Vec3 w = *o->vfunc_130();
        w.x = w.x + (s32) (((s64) v.x * 0x2000 + 0x800) >> 12);
        w.z = w.z + (s32) (((s64) v.z * 0x2000 + 0x800) >> 12);
        func_02002bcc(data_020f1884, (Unk02003260A *) o, &w);
        o->mUnk_418 = o->mUnk_418 | 2;
    }
    return 3;
}
