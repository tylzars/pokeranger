#include "code_020c6d00.h"

void func_020c6d4c(Unk020c6d00 *a, Unk020c6d00B *b) {
    Unk020c6d00B *t = a->mUnk_80;

    if (t == 0) {
        a->mUnk_7c = b;
    } else {
        t->mUnk_10 = b;
    }
    b->mUnk_0c = t;
    b->mUnk_10 = 0;
    a->mUnk_80 = b;
}

void func_020c6d28(Unk020c6d00 *a, Unk020c6d00B *b) {
    Unk020c6d00B *n = b->mUnk_10;
    Unk020c6d00B *p = b->mUnk_0c;

    if (n == 0) {
        a->mUnk_80 = p;
    } else {
        n->mUnk_0c = p;
    }
    if (p == 0) {
        a->mUnk_7c = n;
    } else {
        p->mUnk_10 = n;
    }
}

Unk020c6d00B *func_020c6d00(Unk020c6d00 *a) {
    Unk020c6d00B *h = a->mUnk_7c;
    Unk020c6d00B *n = h->mUnk_10;

    if (n == 0) {
        a->mUnk_80 = 0;
    } else {
        n->mUnk_0c = 0;
    }
    a->mUnk_7c = n;
    return h;
}
