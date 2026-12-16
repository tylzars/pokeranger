#include "main/code_0200783c.h"
#include "main/code_01ff8000.h"
#include "main/code_020346f0.h"

// non-matching: order: the loop at +0xd0 loads the +0x2a0 pool word into r0 each pass, not once into r7 before the
// loop; the movs r6 at +0x70 comes after the adds r7 setup, not before it
void func_0200783c(Unk0200783c *a) {
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s16 *q;

    if (a->mUnk_00 != 0) {
        b = 0;
        a->mUnk_10 = a->mUnk_0e;
        a->mUnk_18 = a->mUnk_18 + a->mUnk_14;
        if (a->mUnk_14 > 0) {
            while (a->mUnk_18 >= 0x1000) {
                b++;
                a->mUnk_18 -= 0x1000;
            }
        } else if (a->mUnk_14 < 0) {
            while (a->mUnk_18 < 0) {
                b--;
                a->mUnk_18 += 0x1000;
            }
        }
        if (a->mUnk_0c != a->mUnk_0a && b == 0) {
            a->mUnk_18 = 0;
            b = 1;
        }
        if (b == 0) {
            return;
        }
        if (b > 0) {
            e = 0;
            f = 0;
            q = &a->mUnk_0e;
            for (c = 0; c < b; c++) {
                func_01ff8b04(a->mUnk_00);
                if (func_020020d4(&a->mUnk_00->mUnk_2a0, a->mUnk_00->mUnk_30) != 0) {
                    a->mUnk_0e = e;
                } else {
                    *(s16 *) ((u8 *) q + f) = *(s16 *) ((u8 *) q + f) + 1;
                }
            }
        } else {
            c = a->mUnk_0e;
            if (c + b >= 0) {
                a->mUnk_0e = c + b;
                func_02007088(a->mUnk_00);
                for (d = 1; d < a->mUnk_0e; d++) {
                    func_01ff8b04(a->mUnk_00);
                }
            } else {
                for (; func_020020d4(&a->mUnk_00->mUnk_2a0, a->mUnk_00->mUnk_30) == 0; c++) {
                    func_01ff8b04(a->mUnk_00);
                }
                a->mUnk_0e = a->mUnk_0e + b;
                a->mUnk_0e = a->mUnk_0e + c;
                func_02007088(a->mUnk_00);
                for (d = 1; d < a->mUnk_0e; d++) {
                    func_01ff8b04(a->mUnk_00);
                }
            }
        }
        a->mUnk_0c = a->mUnk_0a;
    }
}
