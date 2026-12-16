#include "main/code_0206b4ac.h"
#include "main/code_0206e29c.h"

#pragma thumb off

void func_0206b4ac(Unk0206b4ac *a, Unk0206b4acB *b) {
    Unk020655e0B *p;
    u32 i;
    for (p = a->mUnk_0c; p != 0; p = p->mUnk_360) {
        if (b->mUnk_04 == p->mUnk_354) {
            func_0206e29c(p);
        }
    }
    for (i = 0; i < a->mUnk_1a; i++) {
        Unk0206b4acC *q = &a->mUnk_04[i];
        if (q->mUnk_00 != 0) {
            if (b->mUnk_04 == q->mUnk_4c) {
                q->mUnk_00 = 0;
            }
        }
    }
}
