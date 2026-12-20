#include "main/code_02029284.h"
#include "main/code_02001afc.h"
#include "main/code_0202ac08.h"
#include "main/code_02064440.h"
#include "main/code_02064478.h"
#include "main/code_02064420.h"
#include "main/code_02064494.h"
#include "main/code_0206445c.h"
#include "main/code_020646b4.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_02096248.h"
#include "main/code_0201dba4.h"

#pragma thumb off

static inline s32 func_02029390_inline(Unk0206450c *q) {
    if (q != 0) {
        if ((q->mUnk_52 & 1) != 0) {
            return 1;
        }
    }
    return 0;
}

Unk020f1984B *func_020295e4(Unk020295fc *a) {
    return func_02029284(func_0202ac08(a));
}

UnkStruct_02029434::UnkStruct_02029434(u16 a, const void *b) : Unk020295fc(a) {
    mUnk_4c = 0;
    if (b != 0) {
        Unk0206450cB *p = (Unk0206450cB *) func_020b2118(4);
        if (p != 0) {
            p = func_0206445c(p, b, 1);
        }
        mUnk_4c = p;
    }
}

UnkStruct_02029434::~UnkStruct_02029434() {
    Unk0206450cB *p = mUnk_4c;
    if (p != 0) {
        if (p != 0) {
            func_02064440(p);
            func_020b20cc(p);
        }
    }
}

void UnkStruct_02029434::func_02029390(const void *a) {
    Unk0206450cB *p = mUnk_4c;
    if (p != 0) {
        Unk0206450c *q = p->mUnk_00;
        func_02064494();
        if (func_02029390_inline(q)) {
            Unk0206450c *r = mUnk_4c->mUnk_00;
            func_02064494();
            if (r != 0) {
                func_020646b4(r, a);
            }
            return;
        }
        Unk0206450cB *t = mUnk_4c;
        if (t != 0) {
            func_02064440(t);
            func_020b20cc(t);
        }
    }
    Unk0206450cB *n = (Unk0206450cB *) func_020b2118(4);
    if (n != 0) {
        n = func_02064478(n, a);
    }
    mUnk_4c = n;
}

u8 *UnkStruct_02029434::func_02029380(u8 *a) {
    return func_02064420((Unk02064420 *) mUnk_4c, a);
}

void func_02029354(Unk020f1984 *a) {
    Unk020295fc *p = a->mUnk_408;
    while (p != 0) {
        p->vfunc_08();
        p = p->mUnk_44;
    }
}

void func_02029328(Unk020f1984 *a) {
    Unk020295fc *p = a->mUnk_408;
    while (p != 0) {
        p->vfunc_0c();
        p = p->mUnk_44;
    }
}

void func_020292a0(Unk020f1984 *a) {
    Unk020295fc *p = a->mUnk_408;
    u32 n = a->mUnk_04;
    a->mUnk_04 = 0;
    while (p != 0) {
        p->vfunc_10();
        p = p->mUnk_44;
    }
    u32 i = a->mUnk_04;
    if (n != i) {
        for (; i < 128; i++) {
            a->mUnk_08[0].mUnk_00[i].mUnk_00 = 0xc0;
        }
    }
    DC_FlushRange(&a->mUnk_08, 0x400);
    a->vfunc_0c(&a->mUnk_08, 0x400);
}

Unk020f1984B *func_02029284(Unk020f1984 *a) {
    Unk020f1984B *p = &a->mUnk_08[0].mUnk_00[a->mUnk_04];
    a->mUnk_04 = a->mUnk_04 + 1;
    return p;
}
