#include "main/code_0209b2f0.h"
#include "main/code_020a410c.h"
#include "main/code_0209b0fc.h"
#include "main/code_0209b108.h"
#include "main/code_0209b284.h"
#include "main/code_02007818.h"
#include "code_020c80ec.h"
#include "main/code_0209af3c.h"
#include "main/code_020878ac.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "main/code_02002e6c.h"
#include "main/code_0206549c.h"
#include "main/code_020a2fb4.h"
#include "main/code_0201a654.h"
#include "main/code_02007bc4.h"
#include "main/code_02003e88.h"
#include "main/code_02002708.h"
#include "main/code_020b44a0.h"

#pragma thumb on

void func_0209b7a0(Unk0209b244B *a) {
    func_020a52fc((UnkStruct_020a2fb4 *) a);
}

void func_0209b788(Unk0209b244B *a, Unk02003260A *b) {
    func_02007830(&a->mUnk_154, b);
    func_020a52fc((UnkStruct_020a2fb4 *) a);
}

s32 func_0209b770(Unk0209b244B *a) {
    if (a->mUnk_14 == a->mUnk_1c && a->mUnk_24 == 0) {
        return 1;
    }
    return 0;
}

s32 func_0209b758(Unk0209b244B *a) {
    if ((u32) a->mUnk_14 >= (u32) a->mUnk_1c + a->mUnk_20 - 1) {
        return 1;
    }
    return 0;
}

void func_0209b748(Unk0209b244B *a, s32 b) {
    func_0209b244(a->mUnk_08, a, b);
}

extern const u8 *data_020eef24[];
extern const u8 *data_020eef28[];
extern u8 data_020ef08c[];
extern u8 data_020ef094[];

static inline s32 func_0209b45c_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

// non-matching: regs, order: in the 0x1a0-byte object the zero store at +0x154 (zero copied by movs r1, r0 at +0x1d0)
// comes before the store at +0x15c; here the zero is reloaded from the stack by ldr r1, [sp, #8] and its store comes
// after the stores up to +0x16c and the constructor call at +0x170 (18 words differ, same size)
Unk0209b1a4 *func_0209b45c(Unk0209b1a4 *a, s32 b, s32 c) {
    FSFile f;
    Unk020b4f84 g;
    Unk020b4f84 h;
    Unk020b4f84 k;
    Unk020b4f84 l;
    const u8 *r4;
    const u8 *r6;
    s32 v;
    u32 n;
    void *q;
    s32 i;
    s32 j;
    s32 m;
    Unk0209b244B *e;
    a->mUnk_18 = 0;
    a->mUnk_1c = 0;
    a->mUnk_20 = 0;
    a->mUnk_24 = 0;
    a->mUnk_28 = 0;
    a->mUnk_2c = 0;
    data_020f475c = (Unk020f475c *) a;
    func_0209af58((Unk020f475c *) a);
    v = c;
    if (c > 0) {
        if (c < 0x1039 || c > 0x103f) {
            if (c < 0x1000) {
                if (c == 100) {
                    v = 0;
                }
                if (c == 200) {
                    v = 25;
                }
                if (c == 201) {
                    v = 26;
                }
                if (c == 202) {
                    v = 27;
                }
                if (c >= 50 && c < 100) {
                    v = c - 22;
                }
                r4 = data_020eef24[v * 2];
                r6 = data_020eef28[v * 2];
            } else {
                r4 = OFFSET_PTR(const u8, data_020f18b4, 0x1a4);
                r6 = OFFSET_PTR(const u8, data_020f18b4, 0x1e4);
            }
            func_020cbe2c(&f);
            if (func_020b45b8(&f, r4)) {
                a->mUnk_18 = func_020b20e8((func_020b4554(&f) + 4) >> 2 << 2);
                func_020b44a0(&f, a->mUnk_18, 0);
                DC_FlushRange(a->mUnk_18, func_020b4554(&f));
                n = func_020b4554(&f);
                q = a->mUnk_18;
                func_020b5124(&g);
                func_020b5148(&g, q, n);
                a->mUnk_1c = (Unk0209b1a4B **) func_020b4fb0(&g, data_020ef08c);
                a->mUnk_28 = *(s32 *) a->mUnk_1c;
            }
            if (func_020b45b8(&f, r6)) {
                a->mUnk_20 = func_020b20e8((func_020b4554(&f) + 4) >> 2 << 2);
                func_020b44a0(&f, a->mUnk_20, 0);
                DC_FlushRange(a->mUnk_20, func_020b4554(&f));
                n = func_020b4554(&f);
                q = a->mUnk_20;
                func_020b5124(&h);
                func_020b5148(&h, q, n);
                a->mUnk_24 = (s32 *) func_020b4fb0(&h, data_020ef094);
            }
            if (func_0209b45c_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        } else {
            r4 = (const u8 *) data_020f18b4->mUnk_14c;
            r6 = (const u8 *) data_020f18b4->mUnk_158;
            func_020b5124(&k);
            func_020b5148(&k, r4, r6);
            a->mUnk_1c = (Unk0209b1a4B **) func_020b4fb0(&k, data_020ef08c);
            a->mUnk_28 = *(s32 *) a->mUnk_1c;
            r4 = (const u8 *) data_020f18b4->mUnk_150;
            r6 = (const u8 *) data_020f18b4->mUnk_15c;
            func_020b5124(&l);
            func_020b5148(&l, r4, r6);
            a->mUnk_24 = (s32 *) func_020b4fb0(&l, data_020ef094);
        }
    }
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_08 = 0;
    a->mUnk_0c.mUnk_00 = 0;
    a->mUnk_0c.mUnk_04 = 0;
    a->mUnk_0c.mUnk_08 = 0;
    m = 1;
    for (i = 0; i < b; i++) {
        e = new Unk0209b244B(a, m++);
        func_0209b108(a, &a->mUnk_0c, (Unk0209b118 *) e);
    }
    for (j = 0; j < 8; j++) {
        a->mUnk_434[j] = -1;
    }
    a->mUnk_454 = 0;
    a->mUnk_458 = 0;
    a->mUnk_45c = 0;
    a->mUnk_460 = 0;
    a->mUnk_464 = 0;
    a->mUnk_468 = -1;
    return a;
}

Unk0209b1a4 *func_0209b3c8(Unk0209b1a4 *a) {
    Unk0209b244B *p;
    if (a->mUnk_20 != 0) {
        func_020b20b0(a->mUnk_20);
    }
    if (a->mUnk_18 != 0) {
        func_020b20b0(a->mUnk_18);
    }
    while (a->mUnk_00 != 0) {
        p = (Unk0209b244B *) func_0209b0fc(a, a);
        if (p != 0) {
            p->mUnk_170.UnkStruct_020e71a0::~UnkStruct_020e71a0();
            func_020b20cc(p);
        }
    }
    while (a->mUnk_0c.mUnk_00 != 0) {
        p = (Unk0209b244B *) func_0209b0fc(a, &a->mUnk_0c);
        if (p != 0) {
            p->mUnk_170.UnkStruct_020e71a0::~UnkStruct_020e71a0();
            func_020b20cc(p);
        }
    }
    data_020f475c = 0;
    return a;
}

void func_0209b390(Unk0209b1a4 *a) {
    Unk0209b244B *p = (Unk0209b244B *) a->mUnk_00;
    s32 i;
    for (i = 0; i < a->mUnk_08; i++) {
        if (p->mUnk_0c == 1) {
            func_0209b7a0(p);
        }
        if (func_0209b758(p) != 0) {
            Unk0209b244B *q = p;
            p = p->mUnk_04;
            func_0209b284(a, (Unk0209b118 *) q);
        } else {
            p = p->mUnk_04;
        }
    }
}

void func_0209b34c(Unk0209b1a4 *a) {
    Unk0209b244B *p = (Unk0209b244B *) a->mUnk_00;
    s32 i;
    for (i = 0; i < a->mUnk_08; i++) {
        if (p->mUnk_0c == 1) {
            if (func_0209b770(p) != 0) {
                func_0209b7a0(p);
            }
        }
        if (func_0209b758(p) != 0) {
            Unk0209b244B *q = p;
            p = p->mUnk_04;
            func_0209b284(a, (Unk0209b118 *) q);
        } else {
            p = p->mUnk_04;
        }
    }
}

s32 func_0209b2f0(Unk0209b1a4 *a, s32 b, s32 c, Unk02003260A *d) {
    Unk0209b244B *e = (Unk0209b244B *) func_0209b0fc(a, &a->mUnk_0c);
    if (e != 0) {
        e->mUnk_160 = c;
        func_02007830(&e->mUnk_154, d);
        e->mUnk_0c = 1;
        func_0209b244(a, e, b);
        func_0209b108(a, a, (Unk0209b118 *) e);
    } else {
        func_020c80ec();
    }
    return e->mUnk_15c;
}

#pragma thumb off
