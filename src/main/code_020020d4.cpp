#include "main/code_020020d4.h"

#pragma thumb off

void func_020021c4(Unk020020d4 *a) {
    a->mUnk_02 = 0;
    a->mUnk_04 = -1;
    a->mUnk_08 = 0;
    a->mUnk_0a = 0;
    a->mUnk_0c = 0;
    a->mUnk_06 = 0;
}

void func_020021b0(Unk020020d4 *a) {
    a->mUnk_00 = 0;
    func_020021c4(a);
}

void func_02002194(Unk020020d4 *a) {
    a->mUnk_0e = 1;
    a->mUnk_0f = 0;
    func_020021b0(a);
}

// non-matching: size: the loop reloads the byte at +1 and the halfword at +4 each pass and keeps the double-loaded
// pointer in r1; 12 bytes smaller, the first compare and the pool word use other registers
int func_020020d4(void *a, void *b) {
    Unk020020d4 *x = (Unk020020d4 *) a;
    u16 *p;
    u16 *e;
    int i;
    if (x->mUnk_04 >= 0 && x->mUnk_02 <= x->mUnk_0e) {
        p = (**(u16 *****) b)[x->mUnk_01][x->mUnk_04 + 1];
        if (p == 0) {
            return 1;
        }
        if (x->mUnk_06 == 1) {
            e = 0;
            i = 1;
            for (;;) {
                u16 h;
                if (p >= e) {
                    i++;
                    if (i >= 3) {
                        return 0;
                    }
                    e = (**(u16 *****) b)[x->mUnk_01][x->mUnk_04 + i];
                    if (e == 0) {
                        return 1;
                    }
                }
                h = *p;
                if (h == 0x101) {
                    return 0;
                }
                p += (h >> 8) + 1;
            }
        }
    }
    return 0;
}
