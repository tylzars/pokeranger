#include "main/code_0209b150.h"

#pragma thumb on

Unk0209b118 *func_0209b150(void *a, Unk0209b118B *b, Unk0209b118 *c, Unk0209b118 *d) {
    b->mUnk_08++;
    if (d == 0) {
        if (b->mUnk_04) {
            func_0209b1a4(a, b->mUnk_04, c);
        } else {
            c->mUnk_00 = c;
            c->mUnk_04 = c;
            b->mUnk_00 = c;
        }
        b->mUnk_04 = c;
        return b->mUnk_04;
    }
    if (c == 0) {
        if (b->mUnk_00) {
            func_0209b1a4(a, b->mUnk_00, d);
        } else {
            d->mUnk_00 = d;
            d->mUnk_04 = d;
            b->mUnk_04 = d;
        }
        b->mUnk_00 = d;
        return b->mUnk_00;
    }
    func_0209b1a4(a, c, d);
    return d;
}
