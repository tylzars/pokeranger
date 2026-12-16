#include "main/code_0206be70.h"
#include "main/code_02003260.h"
#include "main/unk_types.h"

#pragma thumb off

void func_0206be70(Unk020698d4 *a, s32 b) {
    s32 i;
    for (i = 0; i < a->mUnk_1a; i++) {
        u32 o = i * 96;
        s32 *q = &((Unk0206e77c *) ((u8 *) a->mUnk_04 + o))->mUnk_50;
        s32 d;
        if (func_02007818(q) != 0) {
            d = *q;
        } else {
            d = 0;
        }
        if (d == b) {
            func_0206e77c((Unk0206e77c *) ((u8 *) a->mUnk_04 + o));
        }
    }
}

void func_0206bed8(Unk020698d4 *a, u16 b, s32 c) {
    Unk020f46b4A *p = func_020697e4(data_020f46b4, b);
    u32 i;
    func_02069928(a, b, p->mUnk_34, p->mUnk_36, p->mUnk_38_0, p->mUnk_38_11, c);
    for (i = 0; i < a->mUnk_1a; i++) {
        u32 o = i * 96;
        u16 d = *(u16 *) ((u8 *) a->mUnk_04 + o);
        Unk0206e77c *q = (Unk0206e77c *) ((u8 *) a->mUnk_04 + o);
        if (b == d || p->mUnk_34 == d || p->mUnk_36 == d || p->mUnk_38_0 == d || p->mUnk_38_11 == d) {
            func_0206e77c(q);
        }
    }
}
