#include "main/code_02019288.h"
#include "main/code_0201a000.h"
#include "main/code_02019218.h"
#include "main/code_0201a444.h"

#pragma thumb on

static inline Unk020f4fc8B *func_020193c8_inline(s32 b) {
    Unk020f4fc8 *d = data_020f4fc8;
    return b > 0 && b < d->mUnk_00 ? &d->mUnk_10[b - 1] : 0;
}

void func_0201947c(Unk020194b0 *a, s32 b) {
    Unk020f4fc8B *e = func_020193c8_inline(b);
    func_020194d4(a, e != 0 ? e->mUnk_14 : 0, 0);
}

void func_02019448(Unk020194b0 *a, s32 b) {
    Unk020f4fc8B *e = func_020193c8_inline(b);
    func_020194d4(a, e != 0 ? e->mUnk_14 : 0, 1);
}

int func_02019408(Unk020194b0 *a, s32 b) {
    Unk020f4fc8B *e = func_020193c8_inline(b);
    if (func_020194b0(a, e != 0 ? e->mUnk_14 : 0) == 0) {
        return 1;
    }
    return 0;
}

int func_020193c8(Unk020194b0 *a, s32 b) {
    Unk020f4fc8B *e = func_020193c8_inline(b);
    if (func_020194b0(a, e != 0 ? e->mUnk_14 : 0) == 1) {
        return 1;
    }
    return 0;
}

enum Unk0201936cA { Unk0201936cA_0, Unk0201936cA_1 };

static inline Unk0201936cA func_0201936c_inline(Unk020f4fc8 *a, s32 b) {
    Unk0201936cA c = Unk0201936cA_0;
    if (b > 0 && b < a->mUnk_00) {
        c = Unk0201936cA_1;
    }
    return c;
}

static inline Unk020f4fc8B *func_0201936c_inline2(Unk020f4fc8 *a, s32 b) {
    return func_0201936c_inline(a, b) ? &a->mUnk_10[b - 1] : 0;
}

s32 func_0201936c(Unk020194b0 *a, s32 b) {
    s32 c = 0;
    for (s32 i = 0; i < 0x7e; i++) {
        Unk020f4fc8B *d = func_0201936c_inline2(data_020f4fc8, i);
        if (d != 0 && d->mUnk_04 == b) {
            if (func_020193c8(a, i) != 0) {
                c++;
            }
        }
    }
    return c;
}

void func_0201931c(Unk020194b0 *a) {
    s32 i;
    for (i = 1; i < 0xd6; i++) {
        s32 f = i == 0x5b ? 1 : i == 0xd5 ? 1 : i == 0x87 ? 1 : 0;
        if (f == 0) {
            if (a->mUnk_635[i] != 2) {
                return;
            }
        }
    }
    a->mUnk_024[0x65] = 1;
}

void func_020192f4(Unk020194b0 *a, s32 b) {
    a->mUnk_635[b] = 0;
    func_0201a444(data_020f18b0, 0x31000000, b, 0);
}

void func_020192c0(Unk020194b0 *a, s32 b) {
    if (a->mUnk_635[b] < 1) {
        a->mUnk_635[b] = 1;
    }
    func_0201a444(data_020f18b0, 0x31000000, b, 1);
}

void func_02019288(Unk020194b0 *a, s32 b) {
    if (a->mUnk_635[b] < 2) {
        a->mUnk_635[b] = 2;
    }
    func_0201a444(data_020f18b0, 0x31000000, b, 1);
    func_0201931c(a);
}
