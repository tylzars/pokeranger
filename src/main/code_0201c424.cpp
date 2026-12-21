#include "main/code_0201c424.h"
#include "main/code_0201c21c.h"
#include "main/code_0201b854.h"
#include "main/code_020b20e8.h"
#include "main/code_02003260.h"
#include "main/code_020a2fb4.h"
#include "main/code_02017b9c.h"
#include "main/code_020346f0.h"
#include "main/code_02003e88.h"
#include "main/code_020147d4.h"
#include "main/code_0201b174.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02096248.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_0201a654.h"
#include "main/code_02012ef4.h"
#include "main/code_02047acc.h"
#include "main/code_02007bc4.h"
#include "main/code_02001afc.h"
#include "main/code_02047210.h"
#include "main/code_0204fef8.h"
#include "main/code_02056854.h"
#include "main/code_0209b2f0.h"

#pragma thumb on

Unk0201c78c *func_0201c78c(Unk0201c78c *a, Unk0201c78c *b, Unk02014c24 *c) {
    a->mUnk_14 = 0;
    a->mUnk_18 = 0;
    a->mUnk_1c = 0;
    a->mUnk_20 = 0;
    a->mUnk_24 = 0;
    a->mUnk_28 = 0;
    data_020f18b8 = (Unk02003260A *) a;
    a->mUnk_10 = 0;
    a->mUnk_08 = 0;
    a->mUnk_18 = 0x29;
    a->mUnk_1c = 1;
    a->mUnk_20 = 0;
    a->mUnk_2c = 0;
    a->mUnk_00 = b->mUnk_00;
    a->mUnk_04 = b->mUnk_04;
    a->mUnk_08 = b->mUnk_08;
    a->mUnk_0c = b->mUnk_0c;
    a->mUnk_0d = b->mUnk_0d;
    if (b->mUnk_00 >= 0x1000) {
        Unk020f18b4 *d = data_020f18b4;
        s32 t = b->mUnk_00 - 0x1000;
        u8 *e;
        if (t < 0) {
            t = 0;
        }
        e = d->mUnk_144 + t * 100;
        a->mUnk_04 = *(u16 *) (e + 0x4c);
        a->mUnk_0c = e[0x20] == 0 && e[0x21] == 0;
    }
    a->mUnk_10 = (s32) data_020f18b4->mUnk_134;
    if (a->mUnk_10 != 0) {
        Unk0209b1a4 *t = (Unk0209b1a4 *) func_020b2118(0x46c);
        if (t != 0) {
            s16 v = data_020f18b4->mUnk_000;
            if (v == -1) {
                v = 0;
            }
            t = func_0209b45c(t, 5, v);
        }
        a->mUnk_14 = t;
    }
    if (c != 0 && c->mUnk_151c.mUnk_00 != 0) {
        a->mUnk_18 = c->mUnk_151c.mUnk_14;
        a->mUnk_1c = c->mUnk_151c.mUnk_18;
        a->mUnk_20 = c->mUnk_151c.mUnk_1c;
        a->mUnk_24 = c->mUnk_151c.mUnk_20;
        a->mUnk_28 = c->mUnk_151c.mUnk_24;
        func_0201ba6c((Unk0201b174 *) data_020f18b4, (Unk0201b854A *) c);
    } else if (a->mUnk_0c == 0) {
        func_0201baa4((Unk0201b174 *) data_020f18b4);
    }
    u32 t = b->mUnk_00;
    switch (b->mUnk_00) {
        case 0x1027:
            t = 0x1011;
            break;
        case 0x1028:
            t = 0x1013;
            break;
        case 0x1029:
            t = 0x1014;
            break;
        case 0x102a:
            t = 0x1015;
            break;
        case 0x102b:
            t = 0x1016;
            break;
        case 0x102c:
            t = 0x1017;
            break;
        case 0x102d:
            t = 0x1018;
            break;
        case 0x102e:
            t = 0x1019;
            break;
        case 0x102f:
            t = 0x101a;
            break;
        case 0x1030:
            t = 0x101a;
            break;
        case 0x1031:
            t = 0x101b;
            break;
        case 0x1032:
            t = 0x101c;
            break;
        case 0x1033:
            t = 0x101d;
            break;
        case 0x1034:
            t = 0x101e;
            break;
    }
    func_0201c324(a, 0x1000d5, t);
    return a;
}

Unk0201c78c *func_0201c760(Unk0201c78c *a) {
    Unk0209b1a4 *p;
    data_020f18b8 = 0;
    p = a->mUnk_14;
    if (p != 0) {
        if (p != 0) {
            func_0209b3c8(p);
            func_020b20cc(p);
        }
    }
    return a;
}

void func_0201c69c(Unk0201c78c *a, Unk02014c24 *b) {
    s32 i;
    b->mUnk_151c.mUnk_00 = 1;
    b->mUnk_151c.mUnk_04 = a->mUnk_00;
    b->mUnk_151c.mUnk_08 = a->mUnk_04;
    b->mUnk_151c.mUnk_0c = a->mUnk_08;
    b->mUnk_151c.mUnk_10 = a->mUnk_0c;
    b->mUnk_151c.mUnk_11 = a->mUnk_0d;
    b->mUnk_151c.mUnk_14 = a->mUnk_18;
    b->mUnk_151c.mUnk_18 = a->mUnk_1c;
    b->mUnk_151c.mUnk_1c = a->mUnk_20;
    b->mUnk_151c.mUnk_20 = a->mUnk_24;
    b->mUnk_151c.mUnk_24 = a->mUnk_28;
    for (i = 0; i < 32; i++) {
        b->mUnk_151c.mUnk_28[i] = data_020f18b4->mUnk_004[i & 0xffff];
    }
    for (i = 0; i < 32; i++) {
        b->mUnk_151c.mUnk_a8[i] = data_020f18b4->mUnk_084[0][i & 0xffff];
    }
}

s32 func_0201c66c(s32 a) {
    a = -a * 3217;
    if (a < -12868) {
        return a + 25736;
    }
    if (a > 12868) {
        a -= 25736;
    }
    return a;
}

void func_0201c668() {}

void func_0201c64c(Unk02004000 *a, s32 b, s32 c, s32 d) {
    if (a->mUnk_64 != 0) {
        a->mUnk_64->vfunc_111(b, c, d);
    }
}

// non-matching: size, frame: ldr r4 at +0x4 vs ldr r1; no movs r4, #0 and no cmp r4, #0 vs movs r4, #0 at +0xa and cmp
// r4, #0 at +0x1c; str to sp+12 at +0x26 vs sp+16; str of the zeros to sp+0, sp+4, sp+8 vs sp+4, sp+8, sp+12; size
// 0x1c4 vs 0x1e0; 98 words differ (first +0x4)
Unk02040018E *func_0201c46c(Unk0201c46c *a) {
    Unk0201c46cA l;
    Unk02040018E *r;
    Unk020f18b4E *e;
    s32 i;
    Vec3 z;
    Vec3 u;
    Vec3 w;
    Vec3 x;
    s32 k = a->mUnk_04;
    Unk020f18b4 *d = data_020f18b4;
    s32 f = 0;
    if (d->mUnk_134 != 0 && d->mUnk_134->mUnk_00 != 0) {
        f = 1;
    }
    if (f != 0) {
        e = &d->mUnk_134->mUnk_00[k];
    } else {
        e = 0;
    }
    if (a->mUnk_08 != 0) {
        l.mUnk_00 = a->mUnk_08;
    } else if (e != 0) {
        l.mUnk_00 = e->mUnk_00;
    } else {
        l.mUnk_00 = 0x1d;
    }
    l.mUnk_08 = 2;
    l.mUnk_0c = 1;
    l.mUnk_0d = a->mUnk_0c;
    l.mUnk_0f = 0;
    if (a->mUnk_0d != 0) {
        l.mUnk_0e = 1;
        l.mUnk_04 = a->mUnk_00;
        l.mUnk_10 = a->mUnk_00 == 0;
    } else {
        s32 y = d->mUnk_000;
        l.mUnk_0e = 0;
        if (y >= 0x1000) {
            y -= 0x1000;
            if (y < 0) {
                y = 0;
            }
            y = *(u16 *) (data_020f18b4->mUnk_144 + y * 100 + 0x2a);
        }
        l.mUnk_04 = y;
        l.mUnk_10 = 0;
    }
    r = (Unk02040018E *) func_02047814(data_020f44bc, (Unk0204efa8A *) &l, (Unk020519ccB *) 0);
    z.x = 0;
    z.y = 0;
    z.z = 0;
    if (e != 0) {
        for (i = 0; i < data_020f18ac->mUnk_56e2; i++) {
            s32 q = z.x;
            s32 v = e->mUnk_0c[i];
            if (v != ~z.z) {
                if (v == 0) {
                    v = 1;
                }
                q = func_0205687c((u8 *) r + 4, v);
            }
            if (q != 0) {
                u = func_02050244(r, q);
                func_02017bdc(&data_020f18ac->mUnk_60dc[i], &u, func_0201c66c(*(u8 *) (q + 10)));
            } else {
                w = func_0201bac8(r);
                func_02017bdc(&data_020f18ac->mUnk_60dc[i], &w, z.y);
            }
        }
        if (e->mUnk_08 != 0) {
            data_020f18c8->vfunc_111(data_020f18ac->mUnk_56e4, e->mUnk_08, 0);
        }
    } else {
        x = func_0201bac8(r);
        for (i = 0; i < data_020f18ac->mUnk_56e2; i++) {
            func_02017bdc(&data_020f18ac->mUnk_60dc[i], &x, 0);
        }
    }
    return r;
}

s32 func_0201c43c(Unk0201c46c *a) {
    Unk020f18b4E *t;
    s32 i = a->mUnk_04;
    Unk020f18b4B *u = data_020f18b4->mUnk_134;
    if (u != 0 && u->mUnk_00 != 0) {
        t = &u->mUnk_00[i];
    } else {
        t = 0;
    }
    if (t != 0) {
        return t->mUnk_04;
    }
    return 0;
}

void func_0201c424(Unk0201c78c *a) {
    if (a->mUnk_10 != 0 && a->mUnk_14 != 0) {
        func_0209b390(a->mUnk_14);
    }
}
