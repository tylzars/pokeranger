#include "main/code_02028004.h"
#include "main/code_02027124.h"
#include "main/code_02006fc8.h"
#include "main/code_01ff8000.h"
#include "main/code_02044000.h"
#include "main/code_020b11c4.h"
#include "main/code_02006e80.h"
#include "main/code_02002274.h"
#include "main/code_02007574.h"
#include "main/code_02006f38.h"
#include "main/code_020b6494.h"
#include "main/code_020dab14.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b5148.h"
#include "main/code_020878ac.h"
#include "fixed_vector_math.h"
#include "registers.h"

#pragma thumb on

inline Unk02007048::Unk02007048() {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

static inline s32 func_02028cd4_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void func_02028d8c(Unk02028d70 *a) {
    s32 i;
    for (i = 0; i < 4; i++) {
        func_02029078(&a[i]);
    }
}

void func_02028d70(Unk02028d70 *a) {
    s32 i;
    for (i = 0; i < 4; i++) {
        func_0202904c(&a[i]);
    }
}

void func_02028d54(Unk02007048 *a) {
    reg_G3_POLYGON_ATTR = 0x151e00c0;
    a->vfunc_0c();
}

void func_02028cd4(const u8 *a, void **b, Unk02007048B **c) {
    FSFile f;
    Unk020b4f84 d;
    u32 s;
    u8 *p;
    func_020b46d8(&f, a);
    *b = func_020b20e8(((func_020b4554(&f) >> 2) + 1) << 2);
    func_020b44a0(&f, *b, 0);
    DC_FlushRange(*b, func_020b4554(&f));
    s = func_020b4554(&f);
    p = (u8 *) *b;
    func_020b5124(&d);
    func_020b5148(&d, p, s);
    *c = (Unk02007048B *) func_020b4f84(&d, 0);
    if (func_02028cd4_inline(&f)) {
        FS_CloseFile(&f);
    }
}

s32 func_02028c7c(u32 a) {
    switch (a) {
        case 15:
            return 5242;
        case 14:
            return 5958;
        case 13:
            return 6530;
        case 3:
            return 6530;
        case 2:
            return 5958;
        case 1:
            return 5242;
        default:
            return 6960;
    }
}

// non-matching: size: cmp r4, #0 / beq before the base constructor call; 4 bytes larger
Unk02007048 *func_02028c3c(Unk02007048 *a) {
    new (a) Unk02007048;
    *(void **) a = data_020e6338;
    return a;
}

// non-matching: size: each of the two member sequences starts with cmp r5, #0 / beq and stores the vtable pointer with
// str r0, [r5, #0] against str r1, [r4, r0] with the offset in a register
Unk02027124C *func_02028b94(Unk02027124C *a) {
    func_020dab14((u8 *) a->mUnk_01c, 4, 0x2b0, (void (*)(void *)) func_02028c3c, (void (*)(void *)) func_02027774);
    new (&a->mUnk_adc) Unk02007048;
    *(void **) &a->mUnk_adc = data_020e6338;
    new (&a->mUnk_d8c) Unk02007048;
    *(void **) &a->mUnk_d8c = data_020e6338;
    return a;
}

Unk02028004 *func_02028b1c(Unk02028004 *a) {
    a->mUnk_1c = 0x7dc0;
    a->mUnk_1e = 0x25f;
    func_020dab14((u8 *) a->mUnk_20, 8, 0x103c, (void (*)(void *)) func_02028b94, (void (*)(void *)) func_020276ec);
    func_0202803c(a);
    func_02028cd4(data_020e642c, &a->mUnk_10, &a->mUnk_00);
    func_02028cd4(data_020e6434, &a->mUnk_14, &a->mUnk_08);
    func_02028cd4(data_020e6440, &a->mUnk_18, &a->mUnk_0c);
    a->mUnk_04 = a->mUnk_00;
    return a;
}

s32 func_02028b14(Unk02028004 *a) {
    return -1024;
}

static inline Vec3 func_02028a74_inline(UnkStruct_020f44bc_2 *p) {
    return p->mUnk_19ec;
}

void func_02028a74(Unk02028004 *a, Vec3 *b, UnkStruct_020346f0 *c) {
    Vec3 v;
    Vec3 *p;
    if (c) {
        v = func_02028a74_inline(data_020f44bc->mUnk_6f30);
        p = c->vfunc_76();
        b->x = p->x;
        b->y = p->y;
        b->z = p->z;
        b->x = (b->x - v.x) >> 9;
        b->y = ((b->z - v.z) - b->y) >> 9;
        b->z = 10;
        b->x = (b->x - 128) << 5;
        b->y = (b->y - 96) << 5;
        b->y = b->y + func_02028b14(a);
        b->x = b->x - 0x100;
    } else {
        b->z = 0;
        b->y = b->z;
        b->x = b->y;
    }
}

void func_02028a14(Vec3 *a, u32 b, s32 c) {
    s32 d;
    s32 e;
    s32 f;
    if (b > 999) {
        d = 4;
    } else if (b > 99) {
        d = 3;
    } else if (b > 9) {
        d = 2;
    } else {
        d = 1;
    }
    if (c) {
        d++;
    }
    e = a->x;
    f = d << 8;
    if (e - f < -0x1000) {
        a->x = f - 0x1000;
    } else if (e + f > 0x1000) {
        a->x = 0x1000 - f;
    }
    if (a->y < -0xa00) {
        a->y = -0xa00;
    }
}

void func_02028924(Unk02028004 *a, Unk02027124C *b, UnkStruct_020346f0 *c, s32 d) {
    u32 i;
    b->mUnk_008a |= 1;
    for (i = 0; i < 4; i++) {
        func_020070c8(&b->mUnk_01c[i], a->mUnk_04);
    }
    func_020070c8(&b->mUnk_adc, a->mUnk_08);
    b->mUnk_adc.mUnk_80 = -0x8000;
    b->mUnk_adc.mUnk_70 = -0x1000;
    b->mUnk_adc.mUnk_74 = 0x1000;
    b->mUnk_adc.mUnk_78 = 0x1000;
    func_020070c8(&b->mUnk_d8c, a->mUnk_0c);
    b->mUnk_d8c.mUnk_80 = -0x8000;
    b->mUnk_008e = d;
    b->mUnk_008b = 7;
    b->mUnk_008c = 0;
    b->mUnk_008d = (u8) func_02044038(c);
    func_020280dc(a, b);
}

// non-matching: regs, sched: the loop counter and the element temporaries use other registers (r5, r4, r1 against r0,
// r4, r6)
void func_020288b0(Unk02028004 *a, UnkStruct_020346f0 *b) {
    u32 i;
    u32 j;
    for (i = 0; i < 8; i++) {
        if (a->mUnk_20[i].mUnk_004 != 0 && *(s32 *) b->mUnk_04 == a->mUnk_20[i].mUnk_000) {
            func_02028924(a, &a->mUnk_20[i], b, 0x3c);
            return;
        }
    }
    for (j = 0; j < 8; j++) {
        if (a->mUnk_20[j].mUnk_004 == 0) {
            a->mUnk_20[j].mUnk_004 = b;
            a->mUnk_20[j].mUnk_000 = *(s32 *) b->mUnk_04;
            a->mUnk_20[j].mUnk_008a = 0;
            func_02028924(a, &a->mUnk_20[j], b, 0x3c);
            return;
        }
    }
}

// non-matching: regs, sched: the loop counter and the element temporaries use other registers (r2, r3, r1 against r0,
// r2, r3)
void func_02028814(Unk02028004 *a, UnkStruct_020346f0 *b) {
    u32 i;
    Vec3 v;
    for (i = 0; i < 8; i++) {
        if (a->mUnk_20[i].mUnk_004 != 0 && *(s32 *) b->mUnk_04 == a->mUnk_20[i].mUnk_000) {
            a->mUnk_20[i].mUnk_008a = 4;
            func_02028924(a, &a->mUnk_20[i], b, 0xf0);
            a->mUnk_20[i].mUnk_008c = 0x34;
            func_02028a74(a, &v, b);
            func_02028a14(&v, 999, 0);
            a->mUnk_20[i].mUnk_018 = v.x;
            a->mUnk_20[i].mUnk_014 = v.y;
            func_020280a4(a, &a->mUnk_20[i], 0x25f);
            break;
        }
    }
}

s32 func_020287fc(u32 a, s32 b) {
    u32 c = a + 1;
    s32 d = (b - (c >> 1)) << 1;
    if ((c & 1) == 0) {
        d++;
    }
    return d << 8;
}

// non-matching: sched: the ldr of the constant before muls and the adds r1, r7, #0 are swapped at +0x58
void func_02028780(Unk02028004 *a, Unk02027124C *b, Vec3 *c, s32 d, u8 e) {
    Vec3 v = *c;
    s32 f = d;
    u32 i;
    d++;
    if (e) {
        i = 1;
        v.x = c->x + func_020287fc(d, 0);
        func_0200702c(&b->mUnk_d8c, &v);
    } else {
        i = 0;
        d--;
    }
    for (; i <= d; i++) {
        v.x = c->x + func_020287fc(d, i);
        func_0200702c(&b->mUnk_01c[f--], &v);
    }
}

void func_02028710(Unk02028004 *a, Unk02027124C *b, s32 c, s32 d) {
    u32 i;
    for (i = 0; i <= c; i++) {
        Unk02007048 *e = &b->mUnk_01c[i];
        if (func_020020d4(&e->mUnk_2a0, b->mUnk_01c[i].mUnk_30) == 0) {
            func_01ff8b04(e);
        }
        b->mUnk_01c[i].mUnk_80 = -0x8000;
        b->mUnk_01c[i].mUnk_70 = -d;
        b->mUnk_01c[i].mUnk_74 = d;
        b->mUnk_01c[i].mUnk_78 = 0x1000;
    }
}

void func_0202857c(Unk02028004 *a, Unk02027124C *b, Vec3 *c, s32 d, u8 e) {
    u32 f = b->mUnk_00c;
    u32 q;
    u32 r;
    if (f > 999) {
        func_020b11e8(f, 1000);
        func_02028780(a, b, c, 3, e);
        func_020b117c(&q, &r);
        func_020021e8(&b->mUnk_01c[3].mUnk_2a0, (u32) b->mUnk_01c[3].mUnk_30, q);
        func_020b11e8(r, 100);
        func_02028710(a, b, 3, d);
        func_020b117c(&q, &r);
        func_020021e8(&b->mUnk_01c[2].mUnk_2a0, (u32) b->mUnk_01c[2].mUnk_30, q);
        func_020b11e8(r, 10);
        func_020b117c(&q, &r);
        func_020021e8(&b->mUnk_01c[1].mUnk_2a0, (u32) b->mUnk_01c[1].mUnk_30, q);
        func_020021e8(&b->mUnk_01c[0].mUnk_2a0, (u32) b->mUnk_01c[0].mUnk_30, r);
    } else if (f > 99) {
        func_020b11e8(f, 100);
        func_02028780(a, b, c, 2, e);
        func_020b117c(&q, &r);
        func_020021e8(&b->mUnk_01c[2].mUnk_2a0, (u32) b->mUnk_01c[2].mUnk_30, q);
        func_020b11e8(r, 10);
        func_02028710(a, b, 2, d);
        func_020b117c(&q, &r);
        func_020021e8(&b->mUnk_01c[1].mUnk_2a0, (u32) b->mUnk_01c[1].mUnk_30, q);
        func_020021e8(&b->mUnk_01c[0].mUnk_2a0, (u32) b->mUnk_01c[0].mUnk_30, r);
    } else if (f > 9) {
        func_020b11e8(f, 10);
        func_02028780(a, b, c, 1, e);
        func_02028710(a, b, 1, d);
        func_020b117c(&q, &r);
        func_020021e8(&b->mUnk_01c[1].mUnk_2a0, (u32) b->mUnk_01c[1].mUnk_30, q);
        func_020021e8(&b->mUnk_01c[0].mUnk_2a0, (u32) b->mUnk_01c[0].mUnk_30, r);
    } else {
        func_02028780(a, b, c, 0, e);
        func_02028710(a, b, 0, d);
        func_020021e8(&b->mUnk_01c[0].mUnk_2a0, (u32) b->mUnk_01c[0].mUnk_30, b->mUnk_00c);
    }
}

// non-matching: regs, sched: the first three loads use r6, r7 against r7, r6 and the stores to sp+4 .. sp+12 are
// ordered differently
void func_020284d4(Unk02028004 *a, Unk02027124C *b) {
    Vec3 v;
    s32 d = b->mUnk_018;
    s32 c = b->mUnk_014;
    s32 e;
    e = b->mUnk_01c[0].mUnk_54;
    s32 f;
    if (func_020020d4(&b->mUnk_adc.mUnk_2a0, b->mUnk_adc.mUnk_30) == 0) {
        func_01ff8b04(&b->mUnk_adc);
    }
    v.x = d;
    v.y = c - func_020281c4(a, b);
    v.z = e;
    func_0200702c(&b->mUnk_adc, &v);
    f = func_0202818c(a, b);
    b->mUnk_adc.mUnk_70 = -f;
    b->mUnk_adc.mUnk_74 = f;
    b->mUnk_adc.mUnk_78 = 0x1000;
    if (b->mUnk_008e != 0) {
        b->mUnk_008e = b->mUnk_008e - 1;
    } else {
        func_02028064(a, b);
    }
}

u8 func_020284c8(UnkStruct_020346f0 *a) {
    return a->mUnk_635;
}

void func_02028370(Unk02028004 *a, Unk02027124C *b) {
    Vec3 v;
    s32 c;
    s32 d;
    UnkStruct_020346f0 *p = b->mUnk_004;
    if (p->mUnk_63d == 0 || p->vfunc_36() != 0) {
        func_02028064(a, b);
        return;
    }
    d = b->mUnk_008e;
    b->mUnk_008e = d - 1;
    if (d != 0 && b->mUnk_008e == 0) {
        b->mUnk_008a &= ~1;
        return;
    }
    c = b->mUnk_008d - b->mUnk_004->mUnk_63d;
    if (c > 0) {
        b->mUnk_00c = c;
        b->mUnk_008a &= ~2;
    } else {
        if (data_020f18c8->vfunc_24(0)) {
            b->mUnk_00c = -c;
            if (b->mUnk_00c > 10) {
                b->mUnk_00c = 10;
            }
        } else {
            b->mUnk_00c = func_02043c40(b->mUnk_004);
        }
        b->mUnk_008a |= 2;
    }
    if (b->mUnk_00c > 9999) {
        b->mUnk_00c = 9999;
    }
    func_020280f8(a, b);
    func_02028a74(a, &v, b->mUnk_004);
    v.y = v.y - func_020281c4(a, b);
    if ((b->mUnk_008a & 2) == 0) {
        func_02028a14(&v, b->mUnk_00c, 0);
        func_0202857c(a, b, &v, 0x1000, 0);
    } else {
        func_02028a14(&v, b->mUnk_00c, 1);
        func_0202857c(a, b, &v, 0x1000, 1);
    }
}

void func_02028320(Unk02028004 *a) {
    u32 i;
    for (i = 0; i < 8; i++) {
        u32 f = a->mUnk_20[i].mUnk_008a;
        if ((f & 1) != 0) {
            if ((f & 4) != 0) {
                func_020284d4(a, &a->mUnk_20[i]);
            } else {
                func_02028370(a, &a->mUnk_20[i]);
            }
        }
    }
}

void func_020282c0(Unk02028004 *a, Unk02027124C *b, s32 c) {
    if (b->mUnk_00c > 999) {
        func_02028d54(&b->mUnk_01c[3]);
    }
    if (b->mUnk_00c > 99) {
        func_02028d54(&b->mUnk_01c[2]);
    }
    if (b->mUnk_00c > 9) {
        func_02028d54(&b->mUnk_01c[1]);
    }
    func_02028d54(&b->mUnk_01c[0]);
    if (c) {
        func_02028d54(&b->mUnk_d8c);
    }
}

void func_02028228(Unk02028004 *a) {
    u32 i;
    u32 j = 0;
    for (i = 0; i < 8; i++) {
        u32 f = a->mUnk_20[i].mUnk_008a;
        if ((f & 1) != 0) {
            if ((f & 4) != 0) {
                func_02028d54(&a->mUnk_20[i].mUnk_adc);
            } else if ((f & 2) != 0) {
                if (data_020f44bc->mUnk_6f30->mUnk_1a2b == 0 && a->mUnk_20[i].mUnk_00c != 0) {
                    func_020282c0(a, &a->mUnk_20[i], 1);
                }
            } else if (a->mUnk_20[i].mUnk_00c != 0) {
                func_020282c0(a, &a->mUnk_20[i], j);
            }
        }
    }
}

s32 func_020281c4(Unk02028004 *a, Unk02027124C *b) {
    s32 c = 0;
    if (b->mUnk_00e != 0) {
        s32 d = -func_02028b14(a);
        b->mUnk_010a = b->mUnk_010a - 56;
        b->mUnk_00e = b->mUnk_00e + b->mUnk_010a;
        if (b->mUnk_010a < 0 && b->mUnk_00e <= d) {
            b->mUnk_00e = c;
        } else {
            c = b->mUnk_00e - d;
        }
    }
    return c;
}

s32 func_0202818c(Unk02028004 *a, Unk02027124C *b) {
    s32 c;
    if (b->mUnk_008c != 0) {
        c = func_02028c7c(b->mUnk_008c);
        b->mUnk_008c = b->mUnk_008c - 1;
        return c;
    }
    return 0x1000;
}

u8 func_0202817c(Unk0202817c *a) {
    return a->mUnk_4b8->mUnk_30->mUnk_0c;
}

void func_020280f8(Unk02028004 *a, Unk02027124C *b) {
    u16 c;
    u32 d;
    if ((b->mUnk_008a & 2) != 0) {
        if (data_020f18c8->vfunc_24(0)) {
            if (b->mUnk_004 && b->mUnk_004->vfunc_33() == 11) {
                c = 0x3ff;
            } else {
                c = 0x3e0;
            }
        } else {
            c = a->mUnk_1e;
        }
    } else {
        c = a->mUnk_1c;
    }
    d = b->mUnk_008b;
    if (d != 0) {
        if (d < 5) {
            c = 0x7fff;
        }
        b->mUnk_008b = d - 1;
    }
    func_020280a4(a, b, c);
}

void func_020280dc(Unk02028004 *a, Unk02027124C *b) {
    b->mUnk_00e = 1;
    b->mUnk_010a = 0x1b8;
}

void func_020280a4(Unk02028004 *a, Unk02027124C *b, u16 c) {
    u32 i;
    for (i = 0; i < 4; i++) {
        func_02006fc8((Unk02006fc8 *) &b->mUnk_01c[i], c);
    }
    func_02006fc8((Unk02006fc8 *) &b->mUnk_d8c, c);
}

void func_02028064(Unk02028004 *a, Unk02027124C *b) {
    b->mUnk_004 = 0;
    b->mUnk_000 = 0;
    b->mUnk_008a = 0;
    b->mUnk_00c = 0;
    b->mUnk_008c = 0;
    b->mUnk_008b = 0;
    b->mUnk_008e = 0;
    b->mUnk_010a = 0;
    b->mUnk_00e = 0;
}

void func_0202803c(Unk02028004 *a) {
    u32 i;
    for (i = 0; i < 8; i++) {
        func_02028064(a, &a->mUnk_20[i]);
    }
}

UnkStruct_02066b4c *func_02028020(UnkStruct_02066b4c *a) {
    *(void **) a = data_020e636c;
    a->UnkStruct_02066b4c::~UnkStruct_02066b4c();
    func_020b20cc(a);
    return a;
}

UnkStruct_02066b4c *func_02028004(UnkStruct_02066b4c *a) {
    *(void **) a = data_020e639c;
    a->UnkStruct_02066b4c::~UnkStruct_02066b4c();
    func_020b20cc(a);
    return a;
}
