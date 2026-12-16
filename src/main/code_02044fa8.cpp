#include "main/code_02044fa8.h"
#include "main/code_02044bd4.h"
#include "code_020c1504.h"
#include "fixed_vector_math_4.h"

#pragma thumb on

void func_02044fa8(Unk02044bd4 *a, Vec3 *b) {
    if (a->mUnk_65 & 0x40) {
        a->mUnk_65 &= ~0x40;
        func_02044c94(a, b);
    }
    Vec3 d;
    Vec3 c = *func_02044bd4(a);
    VEC_Subtract(b, &c, &d);
    s32 s = FX_Sqrt(((s32) (((s64) d.z * d.z + 0x800) >> 12)) +
                    (((s32) (((s64) d.x * d.x + 0x800) >> 12)) + ((s32) (((s64) d.y * d.y + 0x800) >> 12))));
    if (s != 0 && s != 0) {
        u32 n = s / 0x800;
        u32 i;
        VEC_Normalize(&d, &d);
        d.x >>= 1;
        d.y >>= 1;
        d.z >>= 1;
        a->mUnk_65 |= 0x80;
        for (i = 0; i < n; i++) {
            c.x += d.x;
            c.y += d.y;
            c.z += d.z;
            func_02044c10(a, &c);
        }
    }
}
