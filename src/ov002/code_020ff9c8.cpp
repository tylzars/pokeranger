#include "ov002/code_020ff9c8.h"
#include "ov002/code_020fd920.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "main/code_02007818.h"
#include "main/code_02007610.h"
#include "main/code_020621c0.h"
#include "main/code_02017b34.h"
#include "main/code_02002e6c.h"
#include "main/code_02002e00.h"
#include "main/code_020a604c.h"
#include "main/code_02096248.h"
#include "main/code_02003260G.h"
#include "ov002/code_020fa3a0_ov002.h"
#include "main/code_020147d4.h"
#include "main/code_0201b854.h"
#include "main/code_0206450c.h"
#include "main/code_020a2fb4.h"
#include "ov002/code_0210b2c0.h"
#include "main/code_0204efa8.h"
#include "main/code_020b2690.h"
#include "main/code_020a6d18.h"
#include "main/code_02007bc4.h"
#include "main/code_02049e1c.h"
#include "main/code_02000b88.h"
#include "main/code_02006e80.h"

// non-matching: size: 0xb2 vs 0x94; bhi.n range check and a jump table of 78 entries vs cmp chain with jump table of 27
// entries
void func_ov002_02100110(Unk020fb90c *a) {
    switch (a->mUnk_04) {
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 40:
        case 69:
        case 70:
        case 71:
        case 73:
        case 82:
        case 83:
        case 84:
        case 88:
        case 89:
        case 90:
        case 91:
            return;
    }
}

void func_ov002_021000f0(Unk020fb90c *a) {
    if (func_02007818(&a->mUnk_44c) != 0) {
        func_02007634(&a->mUnk_44c, 0);
    }
}

void func_ov002_021000ac(Unk020fb90c *a) {
    if (func_02007818(&a->mUnk_44c) != 0) {
        func_02007634(&a->mUnk_44c, -1);
    }
    if (a->mUnk_1e8 != 0) {
        a->mUnk_1e8->func_ov002_020fa95c();
    }
    if (a->mUnk_428 != 0) {
        func_020a6364(a->mUnk_428);
    }
}

s32 func_ov002_0210009c(Unk020fb90c *a) {
    if (a->mUnk_04 == 1) {
        return 1;
    }
    return 0;
}

s32 func_ov002_02100084(Unk020fb90c *a) {
    if (a->mUnk_0e != 0) {
        return 1;
    }
    return func_ov002_020fd938(a);
}

s32 func_ov002_0210004c(Unk020fb90c *a) {
    s32 i;
    for (i = 0; i < 6; i++) {
        Unk020fb90cB *p = &a->mUnk_48c[i];
        if (func_02007818(p) != 0) {
            return func_020077b8(&p->mUnk_00);
        }
    }
    return 0;
}

static inline s32 func_ov002_020fffac_inline(UnkStruct_020346f0 *x) {
    if (x == 0) {
        return 0;
    }
    if (x->vfunc_2() != 4) {
        return 0;
    }
    if (x->vfunc_53() != 0) {
        return 0;
    }
    if (x->mUnk_65c != 0) {
        return 0;
    }
    return 1;
}

static inline UnkStruct_020346f0 *func_ov002_020fffac_inline2(Unk020fb90c *a, s32 i, Unk020fb90cB *p) {
    if (func_02007818(p) != 0) {
        return (UnkStruct_020346f0 *) a->mUnk_48c[i].mUnk_00.mUnk_00;
    }
    return 0;
}

s32 func_ov002_020fffac(Unk020fb90c *a) {
    s32 r = 0;
    s32 i;
    for (i = 0; i < 6; i++) {
        Unk020fb90cB *p = &a->mUnk_48c[i];
        if (func_02007818(p) != 0) {
            if (func_ov002_020fffac_inline(func_ov002_020fffac_inline2(a, i, p)) != 0) {
                r = 1;
            } else {
                r = 0;
                break;
            }
        }
    }
    return r;
}

s32 func_ov002_020fff98(Unk020fb90c *a) {
    if (a->mUnk_4d4 == 0) {
        return 1;
    }
    return 0;
}

// non-matching: size, frame: 0x170 vs 0x14c; sub sp #420 vs #212; ldmia/stmia loop of 26 iterations at +0x24 vs no loop
void func_ov002_020ffe4c(Unk020fb90c *a, Vec3 *b, void *c, u8 d) {
    Unk02092d04E e = data_020f18c8->vfunc_50(b, c);
    a->mUnk_1ec.mUnk_00 = e.mUnk_00;
    a->mUnk_1ee = e.mUnk_02;
    a->mUnk_1f0 = e.mUnk_04;
    a->mUnk_1f2 = e.mUnk_06;
    a->mUnk_1f4.x = e.mUnk_08;
    a->mUnk_1f4.y = e.mUnk_0c;
    a->mUnk_1f4.z = e.mUnk_10;
    a->mUnk_200 = e.mUnk_14;
    a->mUnk_204 = e.mUnk_18;
    a->mUnk_208 = e.mUnk_1c;
    a->mUnk_20c = e.mUnk_20;
    a->mUnk_210 = e.mUnk_24;
    a->mUnk_212 = e.mUnk_26;
    a->mUnk_213 = e.mUnk_27;
    a->mUnk_214 = e.mUnk_28;
    a->mUnk_215 = e.mUnk_29;
    a->mUnk_216 = e.mUnk_2a;
    a->mUnk_217 = e.mUnk_2b;
    a->mUnk_218 = e.mUnk_2c;
    a->mUnk_219 = e.mUnk_2d;
    a->mUnk_21a = e.mUnk_2e;
    a->mUnk_21b = e.mUnk_2f;
    *(Unk020fb90cI *) a->mUnk_21c = *(Unk020fb90cI *) e.mUnk_30;
    a->mUnk_1ec.mUnk_00 = a->mUnk_0c;
    a->mUnk_217 = d;
    if (d != 0) {
        a->mUnk_1f2 = 1;
    }
    if (a->func_ov002_020fe738() != 0) {
        a->mUnk_215 = 1;
        a->mUnk_213 = 1;
    }
    a->mUnk_21b = 1;
    a->mUnk_10 = 1;
    a->mUnk_11 = 0;
}

// non-matching: size: 0x134 vs 0x128; the first strh base register r3 vs r4; loaded values in r4 vs r1; source
// pointer in r1 vs r3; adds r0, r1 #38 vs adds r0, r3 #38
void func_ov002_020ffd24(Unk020fb90c *a, Unk02092d04E *b, u8 c) {
    a->mUnk_1ec.mUnk_00 = b->mUnk_00;
    a->mUnk_1ee = b->mUnk_02;
    a->mUnk_1f0 = b->mUnk_04;
    a->mUnk_1f2 = b->mUnk_06;
    a->mUnk_1f4.x = b->mUnk_08;
    a->mUnk_1f4.y = b->mUnk_0c;
    a->mUnk_1f4.z = b->mUnk_10;
    a->mUnk_200 = b->mUnk_14;
    a->mUnk_204 = b->mUnk_18;
    a->mUnk_208 = b->mUnk_1c;
    a->mUnk_20c = b->mUnk_20;
    a->mUnk_210 = b->mUnk_24;
    a->mUnk_212 = b->mUnk_26;
    a->mUnk_213 = b->mUnk_27;
    a->mUnk_214 = b->mUnk_28;
    a->mUnk_215 = b->mUnk_29;
    a->mUnk_216 = b->mUnk_2a;
    a->mUnk_217 = b->mUnk_2b;
    a->mUnk_218 = b->mUnk_2c;
    a->mUnk_219 = b->mUnk_2d;
    a->mUnk_21a = b->mUnk_2e;
    a->mUnk_21b = b->mUnk_2f;
    *(Unk020fb90cI *) a->mUnk_21c = *(Unk020fb90cI *) b->mUnk_30;
    a->mUnk_10 = 1;
    a->mUnk_11 = c;
}

// non-matching: pool, regs, order: 24 words differ; ldr r1, [pc] at +0x1e vs adds r1, r5, r7; ldr r0, [pc] at +0x2c vs
// ldr r0, [r6, r7]; pool words at +0x108 and +0x110 in the order 0x1f2, 0x228 vs 0x228, 0x1f2
s32 func_ov002_020ffbe8(Unk020fb90c *a) {
    s32 i;
    s32 j;
    UnkStruct_02007bc4 *t = 0;
    for (i = 0; i < a->mUnk_1f2; i++) {
        if (a->mUnk_21c[i].mUnk_09 != 0) {
            UnkStruct_02007bc4 *x;
            if (func_02007818(&a->mUnk_21c[i].mUnk_0c) != 0) {
                x = (UnkStruct_02007bc4 *) a->mUnk_21c[i].mUnk_0c.mUnk_00;
            } else {
                x = t;
            }
            if (x != 0) {
                if (func_020401d8((UnkStruct_020346f0 *) x) != 0) {
                    continue;
                }
            }
            a->mUnk_1f2 = a->mUnk_1f2 - 1;
            for (j = i; j < a->mUnk_1f2; j++) {
                a->mUnk_21c[j].mUnk_00 = a->mUnk_21c[j + 1].mUnk_00;
                a->mUnk_21c[j].mUnk_04 = a->mUnk_21c[j + 1].mUnk_04;
                a->mUnk_21c[j].mUnk_08 = a->mUnk_21c[j + 1].mUnk_08;
                a->mUnk_21c[j].mUnk_09 = a->mUnk_21c[j + 1].mUnk_09;
                a->mUnk_21c[j].mUnk_0c.mUnk_00 = a->mUnk_21c[j + 1].mUnk_0c.mUnk_00;
                a->mUnk_21c[j].mUnk_0c.mUnk_04 = a->mUnk_21c[j + 1].mUnk_0c.mUnk_04;
            }
            i--;
        }
    }
    if (a->mUnk_1f2 == 0) {
        return 0;
    }
    {
        UnkStruct_02007bc4 *t2 = 0;
        for (i = 0; i < a->mUnk_1f2; i++) {
            UnkStruct_02007bc4 *x;
            if (func_02007818(&a->mUnk_21c[i].mUnk_0c) != 0) {
                x = (UnkStruct_02007bc4 *) a->mUnk_21c[i].mUnk_0c.mUnk_00;
            } else {
                x = t2;
            }
            if (x != 0) {
                x->vfunc_184();
            }
        }
    }
    {
        UnkStruct_02007bc4 *g = func_02017b34(&data_020f18ac->mUnk_60dc[a->mUnk_1ec.mUnk_00]);
        if (g != 0) {
            g->vfunc_184();
            func_02002e00(data_020f1884, g);
        }
    }
    return 1;
}

void func_ov002_020ffb50(Unk020fb90c *a, s32 b) {
    s32 i;
    UnkStruct_02007bc4 *t = 0;
    for (i = 0; i < a->mUnk_1f2; i++) {
        UnkStruct_02007bc4 *x;
        if (func_02007818(&a->mUnk_21c[i].mUnk_0c) != 0) {
            x = (UnkStruct_02007bc4 *) a->mUnk_21c[i].mUnk_0c.mUnk_00;
        } else {
            x = t;
        }
        if (x != 0) {
            x->vfunc_188(b);
        }
    }
    {
        UnkStruct_02007bc4 *g = func_02017b34(&data_020f18ac->mUnk_60dc[a->mUnk_1ec.mUnk_00]);
        if (g != 0) {
            g->vfunc_188(b);
            func_02002e6c(data_020f1884, g);
        }
    }
}

void func_ov002_020ff9c8(Unk020fb90c *a) {
    Unk020ff9c8K k;
    Unk020fae10B b;
    UnkStruct_020fae10 *p;
    u8 *g;
    s32 i;
    Unk02003260A *t = 0;
    func_020644a0(func_02064494(), 1);
    a->mUnk_1d8 = a->func_ov002_020fed34();
    switch (a->mUnk_210) {
        case 0:
            b.mUnk_00 = 0;
            break;
        case 1:
            b.mUnk_00 = 1;
            break;
        case 2:
            b.mUnk_00 = 2;
            break;
    }
    b.mUnk_04 = a->mUnk_1cB;
    b.mUnk_08 = a->mUnk_1d8B;
    b.mUnk_0c = a->mUnk_20c;
    b.mUnk_10 = a->mUnk_1f4.x;
    b.mUnk_14 = a->mUnk_1f4.y;
    b.mUnk_18 = a->mUnk_1f4.z;
    if (a->mUnk_204 != 0) {
        b.mUnk_1c = a->mUnk_204;
    } else {
        Unk02003260A *x;
        if (func_02007818(&a->mUnk_21c[0].mUnk_0c) != 0) {
            x = a->mUnk_21c[0].mUnk_0c.mUnk_00;
        } else {
            x = 0;
        }
        if (x != 0) {
            b.mUnk_1c = x->vfunc_30();
        } else {
            b.mUnk_1c = 0;
        }
    }
    if (a->mUnk_200 != 0) {
        b.mUnk_20 = a->mUnk_200;
    } else if (a->mUnk_1f2 == 1) {
        b.mUnk_20 = 0x012e0049;
    } else {
        b.mUnk_20 = 0x012e004a;
    }
    k.mUnk_00 = 0;
    g = (u8 *) data_020f1864->mUnk_00;
    k.mUnk_04 = g;
    k.mUnk_01 = 4;
    k.mUnk_08 = func_020621c0(g + 32, &k.mUnk_01);
    k.mUnk_09 = func_020621cc(g + 34, &k.mUnk_00);
    p = new UnkStruct_020fae10(&b);
    k.mUnk_04[34] = k.mUnk_09;
    k.mUnk_04[32] = k.mUnk_08;
    a->mUnk_1e8 = p;
    for (i = 0; i < a->mUnk_1f2; i++) {
        Unk02003260A *x;
        if (func_02007818(&a->mUnk_21c[i].mUnk_0c) != 0) {
            x = a->mUnk_21c[i].mUnk_0c.mUnk_00;
        } else {
            x = t;
        }
        if (x != 0) {
            x->mUnk_418 |= 0x100000;
        }
    }
}
