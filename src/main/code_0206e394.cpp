#include "main/code_0206e34c.h"
#include "main/code_02066cec.h"
#include "main/code_020519cc.h"
#include "code_020c1b28.h"
#include "fixed_vector_math.h"

#pragma thumb off

s16 func_0206e66c(Vec3 *a) {
    return func_020c1b28(-a->x, -a->z);
}

u8 func_0206e634(s32 a) {
    if (a < (s32) 0xffffe6de) {
        return 3;
    }
    if (a < 0) {
        return 2;
    }
    if (a < 0x1922) {
        return 1;
    }
    return 0;
}

void func_0206e5b0(Vec3 *a, s32 b) {
    a->y = 0;
    switch (b) {
        case 0:
            a->x = 0xfffff225;
            a->z = 0x800;
            break;
        case 1:
            a->x = 0xfffff225;
            a->z = -0x800;
            break;
        case 2:
            a->x = 0xddb;
            a->z = -0x800;
            break;
        case 3:
            a->x = 0xddb;
            a->z = 0x800;
            break;
    }
}

// non-matching: size, frame: the mov, strh, ldrb, bic and strb at +0x64..+0x74 are unconditional after a bne, with a b
// to the end after them, not conditional on eq followed by beq; 4 bytes larger
void func_0206e48c(Unk020655e0B *a, Vec3 *b) {
    Vec3 v;
    s32 m;
    if (a != 0) {
        v.x = b->x - a->mUnk_04;
        v.y = 0;
        v.z = b->z - a->mUnk_0c;
        if (v.x != 0 || v.z != 0) {
            v.y = b->y - a->mUnk_08;
            m = VEC_Mag(&a->mUnk_1c);
            if (m == 0) {
                a->mUnk_2a = 0;
                a->mUnk_3d_7 = 0;
            } else {
                a->mUnk_2a = FX_DivS32(VEC_Mag(&v), m);
                VEC_Normalize(&v, &v);
                v.x = MUL_FIXED12_ROUNDED(v.x, m);
                v.y = MUL_FIXED12_ROUNDED(v.y, m);
                v.z = MUL_FIXED12_ROUNDED(v.z, m);
                a->mUnk_1c.x = v.x;
                a->mUnk_1c.y = v.y;
                a->mUnk_1c.z = v.z;
                a->mUnk_30 = func_0206e66c(&v);
                a->mUnk_3d_7 = 1;
            }
        }
    }
}

Unk0206e45c *func_0206e45c(Unk020655e0B *a) {
    if (a->mUnk_364->mUnk_00 == 0) {
        return 0;
    }
    return (Unk0206e45c *) func_0206549c(a->mUnk_364->mUnk_00, a->mUnk_304);
}

void func_0206e430(Unk020655e0B *a, Unk020655e0B **b) {
    if (*b != 0) {
        (*b)->mUnk_35c = a;
        a->mUnk_360 = *b;
    } else {
        a->mUnk_360 = 0;
    }
    a->mUnk_35c = 0;
    *b = a;
}

void func_0206e3f8(Unk020655e0B *a, Unk020655e0B **b) {
    if (a->mUnk_360 != 0) {
        a->mUnk_360->mUnk_35c = a->mUnk_35c;
    }
    if (a->mUnk_35c != 0) {
        a->mUnk_35c->mUnk_360 = a->mUnk_360;
        return;
    }
    if (*b == a) {
        *b = a->mUnk_360;
    }
}

Unk020655e0B::Unk020655e0B(Unk020519ccH *a) {
    func_02066cec(this);
    mUnk_00_v = (Unk020655e0F *) data_020e8494;
    mUnk_2b6 = 0;
    mUnk_2b8 = 0;
    mUnk_339_0 = 0;
    mUnk_34c = 0;
    mUnk_354 = 0;
    mUnk_358 = 0;
    mUnk_35c = 0;
    func_0206e430(this, &a->mUnk_0008);
}
