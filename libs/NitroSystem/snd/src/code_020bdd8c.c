#include "code_020bdd8c.h"
#include "code_020cb8fc.h"
#include "code_020cb968.h"
#include "code_020bdd10.h"
#include "code_020bdd28.h"

s32 func_020bdd8c(u32 a, void *b, u32 c, u32 d) {
    Unk020f5a6c *p = sCurrent;
    Unk020f5a6cB *t = p->mUnk_80;
    Unk020f5a6cC *e;
    u32 n;

    if (a >= t->mUnk_08) {
        return -1;
    }
    e = &t->mUnk_0c[a];
    n = e->mUnk_04 - d;
    if (c > n) {
        c = n;
    }
    if (func_020cb8fc((FSFile *) p->mUnk_34, e->mUnk_00 + d, 0) == 0) {
        return -1;
    }
    return func_020cb968((FSFile *) p->mUnk_34, b, c);
}

u32 func_020bde10(u32 a) {
    Unk020f5a6cB *t = sCurrent->mUnk_80;

    if (a >= t->mUnk_08) {
        return 0;
    }
    return t->mUnk_0c[a].mUnk_04;
}
