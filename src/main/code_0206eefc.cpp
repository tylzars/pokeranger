#include "main/code_0206eefc.h"
#include "main/code_0206e838.h"

#pragma thumb off

void func_0206eefc(Unk020655e0C *a, Vec3 *b) {
    Unk020655e0B *p;
    int c;
    int d;
    c = 0;
    d = 0;
    p = a->mUnk_00;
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
