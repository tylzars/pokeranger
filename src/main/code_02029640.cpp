#include "main/code_02029640.h"
#include "main/code_0201dba4.h"
#include "main/code_0202ac08.h"

#pragma thumb off

void func_0202967c(Unk020295fc *a, s32 *b) {
    Unk020f1984 *p = func_0202ac08(a);
    Unk020f1984C *q;
    if (a->mUnk_2b == -1) {
        a->mUnk_2b = func_0202ac44(&p->mUnk_3c38);
    }
    q = &p->mUnk_08[a->mUnk_2b];
    q->mUnk_00[0].mUnk_06 = b[0] >> 4;
    q->mUnk_00[1].mUnk_06 = b[1] >> 4;
    q->mUnk_00[2].mUnk_06 = b[2] >> 4;
    q->mUnk_00[3].mUnk_06 = b[3] >> 4;
}

void func_02029640(Unk020295fc *a) {
    if (a->mUnk_2b != -1) {
        u32 *p = &func_0202ac08(a)->mUnk_3c38;
        func_0202ac2c(p, a->mUnk_2b);
        a->mUnk_2b = -1;
    }
}
