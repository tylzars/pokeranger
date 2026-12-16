#include "main/code_0206549c.h"

#pragma thumb off

Unk0206549c *func_0206549c(Unk0206549cB *p, s32 q) {
    Unk0206549c *n = p->mUnk_00;
    while (n != 0) {
        if (n->mUnk_4c == q) {
            return n;
        }
        n = n->mUnk_3c;
    }
    return 0;
}
