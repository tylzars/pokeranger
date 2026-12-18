#include "main/code_020da5a4.h"
#include "main/code_020d9060.h"
#include "main/code_020d91e8.h"
#include "main/code_020da6b4.h"

#pragma thumb off
#pragma optimize_for_size off

void func_020da5a4(u32 a, Unk020da588B *b) {
    Unk020da588 *p;
    u32 g;
    u32 c;
    u32 d;
    u32 e;
    u32 f;
    u8 *q;

    b->mUnk_04 = 0;
    b->mUnk_08 = 0;
    if (__FindExceptionTable(b, a) == 0) {
        return;
    }
    p = func_020da6b4(b->mUnk_0c, b->mUnk_10 - b->mUnk_0c, a);
    if (p == 0) {
        return;
    }
    if ((p->mUnk_04 & 1) != 0) {
        b->mUnk_04 = (u8 *) p + 8;
    } else {
        b->mUnk_04 = (u8 *) p->mUnk_08;
    }
    b->mUnk_00 = p->mUnk_00;
    g = a - p->mUnk_00;
    q = func_020d9060(b->mUnk_04);
    c = 0;
    for (;;) {
        q = func_020d9284(q, &d);
        if (d == 0) {
            return;
        }
        q = func_020d9284(q, &e);
        q = func_020d9284(q, &f);
        if (g < c + d) {
            return;
        }
        c += d;
        c += e;
        if (g <= c) {
            break;
        }
    }
    b->mUnk_08 = b->mUnk_04 + f;
}
