#include "main/code_0209af3c.h"
#include "main/code_02048acc.h"
#include "main/code_020b132c.h"

#pragma thumb on

s32 func_0209b00c(Unk020f475c *a, s32 b, s32 c, s32 d, s32 e) {
    s32 f;
    a->mUnk_030[a->mUnk_430].mUnk_02 = b;
    a->mUnk_030[a->mUnk_430].mUnk_04 = c;
    a->mUnk_030[a->mUnk_430].mUnk_00 = d;
    a->mUnk_030[a->mUnk_430].mUnk_06 = (u8) e;
    f = a->mUnk_430 + 0x1000;
    func_0209af3c(a);
    return f;
}

static inline Unk02003260C *func_0209af74_inline(s32 g, Unk02003260F *p) {
    s32 i;
    Unk02003260C *t;
    for (i = 0; i < 4; i++) {
        t = p->mUnk_6f1c[i];
        if (t != 0 && g == t->mUnk_08) {
            return t;
        }
    }
    return 0;
}

// non-matching: frame, regs, order: the stack word at +0x58 is loaded into r1 at +0x1c after the table pointer; here it
// is loaded into r5 at +0x8 before the first call, and the first argument copy is r6 (r5); 18 words differ
s32 func_0209af74(Unk020f475c *a, Vec3 b, s32 c, s32 d, s32 e, s32 f) {
    Vec3 v;
    Vec3 w;
    Unk02003260C *t;
    s32 z = b.z;
    func_020b1468(&v, 0, 0, 0);
    t = func_0209af74_inline(e, data_020f44bc);
    if (t != 0) {
        Vec3 u = t->mUnk_19ec;
        w = u;
        func_020b144c(&v, &w);
    }
    return func_0209b00c(a, c + ((b.x - v.x) >> 9), d + ((z - v.z) >> 9), e, f);
}

void func_0209af58(Unk020f475c *a) {
    s32 i;
    for (i = 0; i < 128; i++) {
        a->mUnk_030[i].mUnk_06 = 0;
    }
    a->mUnk_430 = 0;
}

void func_0209af3c(Unk020f475c *a) {
    a->mUnk_430 = a->mUnk_430 + 1;
    if (a->mUnk_430 >= 128) {
        a->mUnk_430 = 0;
    }
}

#pragma thumb off
