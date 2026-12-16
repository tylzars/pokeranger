#include "main/code_0206bd90.h"
#include "main/code_02003260.h"

#pragma thumb off

void func_0206bd90(Unk020698d4 *a, u32 b, s32 c) {
    u32 i;
    for (i = 0; i < a->mUnk_1a; i++) {
        u32 o = i * 96;
        s32 *q = &((Unk0206e77c *) ((u8 *) a->mUnk_04 + o))->mUnk_50;
        s32 d;
        if (func_02007818(q) != 0) {
            d = *q;
        } else {
            d = 0;
        }
        if (d == c && b == *(u16 *) ((u8 *) a->mUnk_04 + o)) {
            func_0206e77c((Unk0206e77c *) ((u8 *) a->mUnk_04 + o));
        }
    }
}
