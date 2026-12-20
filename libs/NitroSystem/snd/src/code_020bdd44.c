#include "code_020bdd44.h"
#include "code_020bdd28.h"

void func_020bdd6c(Unk020f5a6cF *a) {
    *a = sCurrent->mUnk_78;
}

void *func_020bdd44(u32 a) {
    Unk020f5a6cB *p = sCurrent->mUnk_80;

    if (a >= p->mUnk_08) {
        return 0;
    }
    return p->mUnk_0c[a].mUnk_08;
}
