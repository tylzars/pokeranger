#include "main/code_0206eefc.h"
#include "main/code_0206e838.h"

#pragma thumb off

// non-matching: regs: the two flags are zeroed in r2 then r3, not r3 then r2
void func_0206eefc(Unk020655e0C *a, Vec3 *b) {
    Unk020655e0B *p = a->mUnk_00;
    int c;
    int d;
    c = d = 0;
    if (p && p->mUnk_00 != 0) {
        d = 1;
    }
    if (d) {
        if (p->mUnk_4c == a->mUnk_04) {
            c = 1;
        }
    }
    if (!c) {
        p = 0;
    }
    if (p) {
        if (func_0206e848(p->mUnk_00)) {
            p->mUnk_04 = b->x;
            p->mUnk_08 = b->y;
            p->mUnk_0c = b->z;
        } else if (!func_0206e838(p->mUnk_00)) {
            p->mUnk_04 = b->x;
            p->mUnk_08 = b->y;
            p->mUnk_0c = b->z;
        }
    }
}
