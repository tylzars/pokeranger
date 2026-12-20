#include "main/code_0206b98c.h"
#include "fixed_vector_math.h"
#include "main/code_0206549c.h"
#include "main/code_020655e0.h"
#include "main/code_020697bc.h"
#include "main/code_020346f0.h"

#pragma thumb off

void func_0206bbec(Unk020698d4 *a, s32 b, s32 c) {
    Unk020655e0B *n = a->mUnk_0c;
    while (n != 0) {
        if (n->mUnk_339_0 != 0 && n->mUnk_2b6 == b) {
            s32 d = func_02007818(&n->mUnk_34c) != 0 ? n->mUnk_34c : 0;
            if (d == c) {
                n->mUnk_339_3 = 2;
            }
        }
        n = n->mUnk_360;
    }
}

void func_0206bae8(Unk020698d4 *a, s32 b, UnkStruct_020346f0 *c, s32 d) {
    Unk020655e0B *n;
    s32 *g;
    u32 i;
    s32 v;
    s32 z = 0;
    for (i = 0; i < a->mUnk_1a; i++) {
        u32 o = i * 96;
        g = &((Unk0206e77c *) ((u8 *) a->mUnk_04 + o))->mUnk_50;
        v = func_02007818(g) != 0 ? *g : z;
        if (v == (s32) c) {
            Unk0206e77c *q = (Unk0206e77c *) ((u8 *) a->mUnk_04 + o);
            if (b == q->mUnk_00) {
                q->mUnk_3e_0 = (u8) d;
            }
        }
    }
    for (n = a->mUnk_0c; n != 0; n = n->mUnk_360) {
        if (n->mUnk_339_0 != 0 && n->mUnk_2b6 == b) {
            v = func_02007818(&n->mUnk_34c) != 0 ? n->mUnk_34c : 0;
            if (v == (s32) c) {
                n->mUnk_2f4_0 = (u8) d;
            }
        }
    }
}

Unk020655e0B *func_0206ba70(Unk020698d4 *a, s32 b, s32 c) {
    Unk020655e0B *n;
    for (n = a->mUnk_0c; n != 0; n = n->mUnk_360) {
        if (n->mUnk_339_0 != 0 && n->mUnk_2b6 == b) {
            s32 d = func_02007818(&n->mUnk_34c) != 0 ? n->mUnk_34c : 0;
            if (d == c) {
                a->mUnk_14 = 1;
                return n;
            }
        }
    }
    return 0;
}

Unk020655e0B *func_0206b9d8(Unk020698d4 *a, s32 b, s32 c) {
    s32 i = 0;
    Unk020655e0B *n;
    for (n = a->mUnk_0c; n != 0; n = n->mUnk_360) {
        if (n->mUnk_339_0 != 0 && n->mUnk_2b6 == b) {
            s32 d = func_02007818(&n->mUnk_34c) != 0 ? n->mUnk_34c : 0;
            if (d == c) {
                if (i++ == a->mUnk_14) {
                    a->mUnk_14 = a->mUnk_14 + 1;
                    return n;
                }
            }
        }
    }
    a->mUnk_14 = 0;
    return 0;
}

s32 func_0206b98c(Unk020698d4 *a, s32 b) {
    Unk020f46b4B *p = func_020697ec(data_020f46b4, b);
    return FX_DivS32((p->mUnk_c_11 * p->mUnk_8_7) << 12, 10000);
}
