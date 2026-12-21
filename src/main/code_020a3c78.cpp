#include "main/code_020a3c78.h"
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
#include "main/code_02040018.h"
#include "main/code_02002398.h"
#include "main/code_02007bc4.h"
#include "main/code_020029a8.h"

#pragma thumb on

enum Unk020a3c78B { Unk020a3c78B_0 };

struct Unk020a3c78A {
    s32 x;
    s32 y;
};

static inline s32 func_020a3c78_inline2(Unk020a3c78A a, s32 &f) {
    if (a.x >= 0 && a.x < 0x100 && a.y >= 0 && a.y < 192) {
        f = 1;
    }
    return f;
}

static inline Unk020a3c78A func_020a3c78_inline(Unk020a3c78B y, s32 x) {
    Unk020a3c78A t;
    t.x = x + 128;
    t.y = (s32) y + 96;
    return t;
}

s32 func_020a3c78(UnkStruct_020a2fb4 *p) {
    s32 x = p->mUnk_34[p->mUnk_28--];
    s32 f = 0;
    UnkStruct_020a2fb4B *q = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, x);
    if (q != 0 && (q->mUnk_418 & 0xe000) == 0) {
        Unk02040018E *r = q->mUnk_2f8;
        Vec3 *v = q->vfunc_130();
        func_020a3c78_inline2(func_020a3c78_inline((Unk020a3c78B) (((v->z - r->mUnk_1a10.z - r->mUnk_19ec.z) >> 9) -
                                                                   ((v->y - r->mUnk_1a10.y - r->mUnk_19ec.y) >> 9)),
                                                   ((v->x - r->mUnk_1a10.x - r->mUnk_19ec.x) >> 9)),
                              f);
    }
    p->mUnk_34[++p->mUnk_28] = f;
    return 3;
}

s32 func_020a3d48(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *q = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (q != 0) {
        if (q->vfunc_08() == 3 || q->vfunc_08() == 4) {
            s32 v = q->vfunc_d4();
            p->mUnk_34[++p->mUnk_28] = v;
        } else {
            s32 v = (q->mUnk_418 & 0xe000) != 0 ? 1 : 0;
            p->mUnk_34[++p->mUnk_28] = v;
        }
    } else {
        p->mUnk_34[++p->mUnk_28] = 0;
    }
    return 3;
}

s32 func_020a3ddc(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *q = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (q != 0) {
        q->mUnk_418 = q->mUnk_418 & 0xffdfffff;
        func_02004150((UnkStruct_0200568c *) q, 0);
    }
    return 3;
}

s32 func_020a3e20(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *q = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (q != 0) {
        q->mUnk_418 = q->mUnk_418 | 0x200000;
        func_02004150((UnkStruct_0200568c *) q, 1);
    }
    return 3;
}

s32 func_020a3e64(UnkStruct_020a2fb4 *p) {
    Unk02003260A *q = func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (q != 0) {
        func_02002e00(data_020f1884, q);
    }
    return 3;
}

s32 func_020a3e98(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *q = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (q != 0) {
        if (q->vfunc_b0() == 0) {
            return 1;
        }
    }
    return 3;
}

s32 func_020a3ed0(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (o != 0) {
        s32 a = o->vfunc_138();
        Vec3 v;
        func_020d93b4(&v, 12);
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

s32 func_020a3fec(UnkStruct_020a2fb4 *p) {
    UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, p->mUnk_34[p->mUnk_28--]);
    if (o != 0) {
        s32 a = o->vfunc_138() + 0x3244;
        Vec3 v;
        func_020d93b4(&v, 12);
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
