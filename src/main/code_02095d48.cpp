#include "main/code_02095d48.h"

#pragma thumb off

void func_02095d48(Unk02095d48 *p, Unk02095d48B *q) {
    if (q->mUnk_1c != 0) {
        q->mUnk_1c->mUnk_18 = q->mUnk_18;
    }
    if (q->mUnk_18 != 0) {
        q->mUnk_18->mUnk_1c = q->mUnk_1c;
    }
    if (p->mUnk_08 == q) {
        p->mUnk_08 = q->mUnk_1c;
    }
}

void func_02095d7c(Unk02095d48 *p, Unk02095d48B *q) {
    q->mUnk_1c = p->mUnk_08;
    q->mUnk_18 = 0;
    if (q->mUnk_1c != 0) {
        q->mUnk_1c->mUnk_18 = q;
    }
    p->mUnk_08 = q;
}

void func_02095da0(Unk02095d48 *p, Unk02095d48B *q) {
    if (q->mUnk_1c != 0) {
        q->mUnk_1c->mUnk_18 = q->mUnk_18;
    }
    if (q->mUnk_18 != 0) {
        q->mUnk_18->mUnk_1c = q->mUnk_1c;
    }
    if (p->mUnk_04 == q) {
        p->mUnk_04 = q->mUnk_1c;
    }
}

void func_02095dd4(Unk02095d48 *p, Unk02095d48B *q) {
    q->mUnk_1c = p->mUnk_04;
    q->mUnk_18 = 0;
    if (q->mUnk_1c != 0) {
        q->mUnk_1c->mUnk_18 = q;
    }
    p->mUnk_04 = q;
}
