#include "main/code_02095df8.h"
#include "main/code_02096208.h"
#include "main/code_020b54bc.h"

#pragma thumb off

// non-matching: size: the byte-compare loop uses r4 and r3 for its two pointers and r2 for its counter, not fp, r4
// and r3; mov r2, #0 sits inside the list loop, not once before it with a mov r3, r2 per pass; 4 bytes smaller
Unk02095ff4B *func_02095e3c(Unk02095df8 *a, signed char *b, s32 c, u32 d) {
    Unk02095d48B *f;
    s32 e = 0;
    Unk020b5214B *h;
    Unk020b5214B *k;
    signed char *p;
    signed char *q;
    u32 i;

    if (c == 0x100) {
        if (a->func_v0() != 0) {
            e = 1;
        }
    }
    f = 0;
    if (b != 0) {
        if (e != 0) {
            f = a->mUnk_08;
        } else {
            f = a->mUnk_04;
        }
        for (; f != 0; f = f->mUnk_1c) {
            p = f->mUnk_10;
            if (p == b) {
                break;
            }
            if (p != 0 && f->mUnk_08 == d) {
                q = b;
                for (i = 0; i < d; i++) {
                    if (*p++ != *q++) {
                        break;
                    }
                }
                if (i == d) {
                    break;
                }
            }
        }
    }
    if (f == 0) {
        f = (Unk02095d48B *) func_0209602c((Unk02095ff4 *) a);
        if (f == 0) {
            return 0;
        }
        h = a->mUnk_2c.mUnk_08;
        if (h == 0) {
            return 0;
        }
        func_020b54bc((Unk020b54bc *) h);
        if (e != 0) {
            k = func_020b5354(&a->mUnk_1c, h, d, c * 2);
            if (k == 0) {
                func_020b5354(&a->mUnk_2c, h, 1, 1);
                return 0;
            }
            func_02095d7c((Unk02095d48 *) a, f);
        } else {
            k = func_020b5354(&a->mUnk_0c, h, d, c * 2);
            if (k == 0) {
                func_020b5354(&a->mUnk_2c, h, 1, 1);
                return 0;
            }
            func_02095dd4((Unk02095d48 *) a, f);
        }
        f->mUnk_04 = e;
        f->mUnk_00 = k;
        f->mUnk_05 = c;
        f->mUnk_10 = b;
        f->mUnk_08 = d;
    }
    if (f->mUnk_0c < 0xffffffff) {
        f->mUnk_0c = f->mUnk_0c + 1;
    }
    {
        Unk02095ff4B *r = func_02095ff4((Unk02095ff4 *) a);
        r->mUnk_04 = (s32) f;
        return r;
    }
}

void func_02095df8(Unk02095df8 *a, Unk02095d48B *b) {
    if (b->mUnk_00 != 0) {
        func_020b54bc((Unk020b54bc *) b->mUnk_00);
        func_020b5354(&a->mUnk_2c, b->mUnk_00, 1, 1);
    }
    func_02096208(b);
}
