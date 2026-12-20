#include "main/code_020d9060.h"
#include "main/code_020d91e8.h"

#pragma thumb off
#pragma optimize_for_size off

extern "C" Unk020da588 __exception_table_start__;
extern "C" Unk020da588 __exception_table_end__;

// non-matching: regs, sched: the load at +0x60 is in ip, not r4, and the counter in r4, not ip; the load at +0x18 comes
// before mov #15, not after it
u32 func_020d9150(Unk020da588D *a, Unk020da588B *b) {
    s32 c;
    s32 i;
    u32 *p;
    u32 d;

    c = a->mUnk_1c.mUnk_44;
    i = 15;
    d = a->mUnk_18 + c;
    p = (u32 *) (d - (a->mUnk_1c.mUnk_4e != 0 ? 16 : 0));
    do {
        if (a->mUnk_1c.mUnk_4c & (1 << i)) {
            a->mUnk_1c.mUnk_00[i] = *--p;
        }
    } while (--i >= 0);
    a->mUnk_14 = a->mUnk_18 + c;
    return a->mUnk_1c.mUnk_00[14];
}

void func_020d90b0(Unk020da588D *a, Unk020da588B *b) {
    u8 *p;
    u32 c;
    u32 d;
    u32 e;

    p = b->mUnk_04;
    c = *p;
    d = c & 0x40;
    a->mUnk_1c.mUnk_4f = d != 0;
    a->mUnk_1c.mUnk_4e = (c & 0x20) != 0;
    e = c & 0x80;
    a->mUnk_1c.mUnk_50 = e != 0;
    a->mUnk_1c.mUnk_4c = p[1] << 4;
    a->mUnk_1c.mUnk_4c |= 0x4000;
    p = func_020d9284(p + 2, &a->mUnk_1c.mUnk_44);
    if (d != 0) {
        func_020d9284(p, &a->mUnk_1c.mUnk_48);
    }
    if (d != 0) {
        if (e != 0) {
            a->mUnk_18 = a->mUnk_1c.mUnk_00[7];
        } else {
            a->mUnk_18 = a->mUnk_1c.mUnk_00[11];
        }
    } else {
        a->mUnk_18 = a->mUnk_14;
    }
}

extern "C" s32 __FindExceptionTable(Unk020da588B *a, u32 b) {
    a->mUnk_0c = &__exception_table_start__;
    a->mUnk_10 = &__exception_table_end__;
    return 1;
}

u8 *func_020d9060(u8 *a) {
    u8 c;
    u32 d;

    c = *a;
    a = func_020d9284(a + 2, &d);
    if (c & 0x40) {
        a = func_020d9284(a, &d);
    }
    return a;
}
