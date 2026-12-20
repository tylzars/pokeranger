#include "itcm/code_01ff8000.h"

#pragma thumb off

void func_01ff8000(Unk020020d4 *a, Unk02007048B *b, u32 *c, u32 *d, s32 e) {
    s32 i;
    s16 *p;

    if (a->mUnk_0f & 1) {
        return;
    }
    if (b->mUnk_00->mUnk_04 != 0) {
        if (b->mUnk_00->mUnk_04 < a->mUnk_01) {
            a->mUnk_01 = 0;
        }
    }
    p = &a->mUnk_04;
    for (i = 0; i < a->mUnk_0e; i++) {
        a->mUnk_02 = a->mUnk_02 - 1;
        if (a->mUnk_02 <= 0) {
            *p = *p + 1;
            if (b->mUnk_00->mUnk_00[a->mUnk_01][a->mUnk_04] == 0) {
                if (e == 0) {
                    a->mUnk_04 = 0;
                    a->mUnk_0c = 0;
                    a->mUnk_0a = a->mUnk_0c;
                }
            }
            func_01ff811c(a, b, c, d);
        }
        c[0] = c[0] + d[0];
        c[1] = c[1] + d[1];
        a->mUnk_0a = a->mUnk_0a + c[0];
        a->mUnk_0c = a->mUnk_0c + c[1];
    }
}

void func_01ff811c(Unk020020d4 *a, Unk02007048B *b, u32 *c, u32 *d) {
    Unk020021e8C *p;
    s32 f;

    p = b->mUnk_00->mUnk_00[a->mUnk_01][a->mUnk_04];
    if (p == 0) {
        a->mUnk_0f = a->mUnk_0f | 1;
        return;
    }
    f = 1;
    while (f != 0) {
        switch (p->mUnk_00) {
            case 0x101:
                a->mUnk_02 = p->mUnk_02;
                f = 0;
                break;
            case 0x102:
                a->mUnk_00 = p->mUnk_02;
                p++;
                break;
            case 0x103:
                c[0] = p->mUnk_02;
                p++;
                break;
            case 0x104:
                c[1] = p->mUnk_02;
                p++;
                break;
            case 0x105:
                d[0] = p->mUnk_02;
                p++;
                break;
            case 0x106:
                d[1] = p->mUnk_02;
                p++;
                break;
            case 0x110:
                p = func_01ff8334(a, b, p);
                break;
            case 0x20:
                p = func_01ff8294(a, b);
                break;
            case 0x50:
                a->mUnk_0f = a->mUnk_0f | 1;
                return;
            default:
                a->mUnk_0f = a->mUnk_0f | 1;
                return;
        }
    }
}

Unk020021e8C *func_01ff8294(Unk020020d4 *a, Unk02007048B *b) {
    Unk020021e8C *p;

    a->mUnk_06 = a->mUnk_06 - 1;
    if (a->mUnk_06 <= 0) {
        a->mUnk_04 = a->mUnk_04 + 1;
        p = b->mUnk_00->mUnk_00[a->mUnk_01][a->mUnk_04];
        if (p == 0) {
            a->mUnk_0c = 0;
            a->mUnk_0a = a->mUnk_0c;
            a->mUnk_04 = a->mUnk_0a;
            p = b->mUnk_00->mUnk_00[a->mUnk_01][a->mUnk_04];
        }
    } else {
        a->mUnk_04 = a->mUnk_08;
        p = b->mUnk_00->mUnk_00[a->mUnk_01][a->mUnk_04];
    }
    return p;
}

// non-matching: regs: the ldr at +0x28: ip vs lr; the ldrsh at +0x2c: lr vs ip; the add at +0x40: lr vs ip
Unk020021e8C *func_01ff8334(Unk020020d4 *a, Unk02007048B *b, Unk020021e8C *c) {
    s16 *p;

    p = &a->mUnk_04;
    a->mUnk_06 = c->mUnk_02;
    while (c != b->mUnk_00->mUnk_00[a->mUnk_01][a->mUnk_04]) {
        *p = *p + 1;
    }
    a->mUnk_04 = a->mUnk_04 + 1;
    a->mUnk_08 = a->mUnk_04;
    return c + 1;
}
