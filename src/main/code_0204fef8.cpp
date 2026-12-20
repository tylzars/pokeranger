#include "main/code_0204fef8.h"
#include "main/code_020075cc.h"
#include "main/code_02058918.h"
#include "main/code_0201c21c.h"
#include "main/code_020b132c.h"
#include "main/code_02007bc4.h"
#include "fixed_vector_math.h"
#include "main/code_02040018.h"
#include "main/code_0204efa8.h"
#include "main/code_02059db8.h"
#include "main/code_02096248.h"
#include "main/code_02002970.h"

#pragma thumb off

void func_0204fef8(UnkStruct_02049e1c *a, u8 b) {
    if (a->mUnk_19dc != 0) {
        func_02054190(a->mUnk_19dc, b);
    }
}

u16 func_0204ff1c(UnkStruct_02049e1c *a) {
    return a->mUnk_1a7c[0].mUnk_00;
}

void func_0204ff28(UnkStruct_02049e1c *a, u32 b, u32 c) {
    func_020075cc(&a->mUnk_1a7c[3], b, 31, c);
}

u16 func_0204ff50(UnkStruct_02049e1c *a) {
    return a->mUnk_1a7c[3].mUnk_00;
}

u32 func_0204ff5c(Unk02003260C *a, u32 b) {
    if (a->mUnk_19e4 == 0) {
        return 0;
    }
    return func_02058b8c(a->mUnk_19e4, b);
}

static inline Unk02003260X *func_0204ff84_inline(u32 b) {
    Unk02003260F *g = data_020f44bc;
    if (b != 0) {
        s32 i;
        for (i = 0; i < 32; i++) {
            if ((b & 1) != 0) {
                return &g->mUnk_6f3c[i];
            }
            b >>= 1;
        }
    }
    return 0;
}

s32 func_0204ff84(void *a, u32 b) {
    Unk02003260X *r = func_0204ff84_inline(b);
    if (r != 0) {
        u16 v = r->mUnk_0a;
        if (v != 1000) {
            return FX_DivS32(v << 12, 1000);
        }
    }
    return 0x1000;
}

s32 func_02050008(void *a, u32 b) {
    Unk02003260X *r = func_0204ff84_inline(b);
    if (r != 0) {
        u16 v = r->mUnk_08;
        if (v != 1000) {
            return FX_DivS32(v << 12, 1000);
        }
    }
    return 0x1000;
}

s32 func_0205008c(void *a, u32 b) {
    Unk02003260X *r = func_0204ff84_inline(b);
    if (r != 0) {
        u16 v = r->mUnk_06;
        if (v != 1000) {
            return FX_DivS32(v << 12, 1000);
        }
    }
    return 0x1000;
}

s32 func_02050110(void *a, u32 b) {
    Unk02003260X *r = func_0204ff84_inline(b);
    if (r != 0) {
        s32 v = r->mUnk_04;
        if (v < 0) {
            return -v;
        }
    }
    return 0;
}

s32 func_0205017c(void *a, u32 b) {
    Unk02003260X *r = func_0204ff84_inline(b);
    if (r != 0) {
        s32 v = r->mUnk_04;
        if (v > 0) {
            return v;
        }
    }
    return 0;
}

s32 func_020501e4(void *a, s32 b) {
    s32 c = ((Unk0204fef8A *) b)->mUnk_0a;
    if (c >= 0 && c < 8) {
        s32 d = -c * 0xc91;
        if (d < -0x3244) {
            return d + 0x6488;
        }
        if (d > 0x3244) {
            d -= 0x6488;
        }
        return d;
    }
    return 0x3244;
}

Vec3 func_02050244(void *a, s32 b) {
    Unk02040018E *p = (Unk02040018E *) a;
    Unk02050244A *q = (Unk02050244A *) b;
    Vec3 v = p->mUnk_19ec;
    v.x = v.x + ((q->mUnk_08 + (q->mUnk_04 * 8 + 4)) << 9);
    v.z = v.z + ((q->mUnk_06 * 8 + 4 - q->mUnk_09) << 9);
    return v;
}

s32 func_020502bc(Unk02040018E *a, s32 b) {
    s32 r;
    if (data_020f18b8 == 0 || func_0201c21c(data_020f18b8, 0x1000d6) != 1) {
        if (a->mUnk_1a34 != 0) {
            r = a->mUnk_1a34[b];
        } else {
            r = 0;
        }
    } else {
        r = 0;
    }
    return r;
}

void func_02050318(Unk02040018E *a, s32 b, s32 c) {
    if (a->mUnk_1a34 != 0) {
        a->mUnk_1a34[b] = c;
    }
}

Vec3 func_0205032c(Unk02040018E *a, s32 b) {
    Unk020519ccM *m = ((Unk020519ccP *) ((u8 *) a + 4))->func_020568dc(b);
    Vec3 v = a->mUnk_19ec;
    v.x = v.x + (((m->mUnk_14 + m->mUnk_18 + 1) << 12) >> 1);
    v.z = v.z + (((m->mUnk_16 + m->mUnk_1a + 1) << 12) >> 1);
    return v;
}

void func_020503b4(UnkStruct_020519cc *a, s32 b) {
    UnkStruct_0205dbd4 *p = a->mUnk_1ae0;
    if (p != 0) {
        s32 c = (b * 127) >> 12;
        if (c < 0) {
            c = 0;
        } else if (c > 127) {
            c = 127;
        }
        if (p->mUnk_14 != 0) {
            p->mUnk_14->func_0205e2bc(c);
        }
    }
}
